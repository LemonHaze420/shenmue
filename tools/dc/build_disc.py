#!/usr/bin/env python3
"""Repack a Dreamcast GDI with a new executable and optional file or SCN3 replacements."""

import argparse
import base64
from dataclasses import dataclass
from functools import cached_property
import hashlib
import json
import os
from pathlib import Path
import shlex
import shutil
import struct
import subprocess
import tempfile
import zlib


@dataclass
class Track:
    number: int
    lba: int
    kind: int
    stride: int
    path: Path
    offset: int

    @cached_property
    def count(self):
        return (self.path.stat().st_size - self.offset) // self.stride


def read_tracks(gdi):
    lines = gdi.read_text().splitlines()
    tracks = []
    for line in lines[1:]:
        fields = shlex.split(line)
        if fields:
            if len(fields) != 6:
                raise ValueError("Invalid GDI track entry")
            number, lba, kind, stride = map(int, fields[:4])
            tracks.append(Track(number, lba, kind, stride, (gdi.parent / fields[4]).resolve(), int(fields[5])))
    if not tracks or len(tracks) != int(lines[0]) or len({t.number for t in tracks}) != len(tracks):
        raise ValueError("GDI track count does not match its entries")
    return tracks


def find_track(tracks, lba):
    for track in tracks:
        if track.kind == 4 and track.lba <= lba < track.lba + track.count:
            return track
    raise ValueError(f"No data track contains LBA {lba}")


def raw_sector(track, lba):
    with track.path.open("rb") as source:
        source.seek(track.offset + (lba - track.lba) * track.stride)
        sector = source.read(track.stride)
    if len(sector) != track.stride:
        raise ValueError("Truncated sector")
    return sector


@dataclass
class IsoEntry:
    path: Path
    extent: int
    size: int
    record_lba: int
    record_offset: int
    directory: bool

    @property
    def end(self):
        return self.extent + (self.size + 2047) // 2048


def component(value):
    name = value.rstrip(b'\0 ').decode('ascii')
    if not name or name in ('.', '..') or any(c in name for c in '/\\:'):
        raise ValueError('Invalid archive filename')
    return name


def payload(raw, stride):
    if stride == 2048:
        return raw
    if stride != 2352 or len(raw) % stride:
        raise ValueError('Invalid data-sector extent')
    parts = []
    for offset in range(0, len(raw), stride):
        if raw[offset:offset + 12] != b'\0' + b'\xff' * 10 + b'\0' or raw[offset + 15] != 1:
            raise ValueError('Expected Mode 1 data sectors')
        parts.append(raw[offset + 16:offset + 2064])
    return b''.join(parts)


def iso_entries(read, session=45000):
    volume = read(session + 16, 2048)
    if volume[:7] != b'\x01CD001\x01' or struct.unpack_from('<H', volume, 128)[0] != 2048:
        raise ValueError('Missing ISO9660 primary volume descriptor')
    pending = [(Path(), struct.unpack_from('<I', volume, 158)[0], struct.unpack_from('<I', volume, 166)[0])]
    visited = set()
    while pending:
        path, extent, size = pending.pop()
        if (extent, size) in visited:
            raise ValueError('Repeated ISO9660 directory extent')
        visited.add((extent, size))
        data = read(extent, size)
        if len(data) != size:
            raise ValueError('Truncated ISO9660 directory')
        offset = 0
        while offset < size:
            length = data[offset]
            if not length:
                offset = (offset // 2048 + 1) * 2048
                continue
            record = data[offset:offset + length]
            if length < 34 or offset + length > size or offset % 2048 + length > 2048 or 33 + record[32] > length:
                raise ValueError('Invalid ISO9660 directory record')
            sector, index = divmod(offset, 2048)
            offset += length
            name = record[33:33 + record[32]]
            if name in (b'\0', b'\1'):
                continue
            child = path / component(name.split(b';')[0])
            position, length = struct.unpack_from('<I', record, 2)[0], struct.unpack_from('<I', record, 10)[0]
            if record[25] & 0x80:
                raise ValueError('Multi-extent ISO9660 files are unsupported')
            directory = bool(record[25] & 2)
            yield IsoEntry(child, position, length, extent + sector, index, directory)
            if directory:
                pending.append((child, position, length))


def read_extent(tracks, extent, size):
    track = find_track(tracks, extent)
    count = (size + 2047) // 2048
    if extent + count > track.lba + track.count:
        raise ValueError("ISO extent is outside its data track")
    with track.path.open("rb") as source:
        source.seek(track.offset + (extent - track.lba) * track.stride)
        raw = source.read(count * track.stride)
    if len(raw) != count * track.stride:
        raise ValueError("Truncated ISO extent")
    return payload(raw, track.stride)[:size]


def payload_sector(tracks, lba):
    return read_extent(tracks, lba, 2048)


def find_boot_file(tracks):
    session = next((t.lba for t in tracks if t.kind == 4 and t.lba >= 45000), None)
    if session is None:
        raise ValueError("Missing high-density data track")
    boot_name = payload_sector(tracks, session)[0x60:0x70].decode("ascii").strip()
    for entry in iso_entries(lambda lba, size: read_extent(tracks, lba, size), session):
        if entry.path.as_posix() == boot_name and not entry.directory:
            root = struct.unpack_from("<I", payload_sector(tracks, session + 16), 158)[0]
            return boot_name, entry.extent, entry.size, session + 16, root
    raise ValueError(f"Boot file {boot_name!r} is absent from the root directory")


def checksum_tables():
    edc, forward, reverse = [], [], [0] * 256
    for value in range(256):
        doubled = ((value << 1) ^ (0x11d if value & 0x80 else 0)) & 255
        forward.append(doubled)
        reverse[value ^ doubled] = value
        crc = value
        for bit in range(8):
            crc = (crc >> 1) ^ (0xd8018001 if crc & 1 else 0)
        edc.append(crc)
    return edc, forward, reverse


EDC, GF_FORWARD, GF_REVERSE = checksum_tables()


def write_parity(sector, columns, rows, column_stride, row_stride, destination):
    length = columns * rows
    for column in range(columns):
        index = (column // 2) * column_stride + column % 2
        first, second = 0, 0
        for row in range(rows):
            value = sector[12 + index]
            index = (index + row_stride) % length
            first = GF_FORWARD[first ^ value]
            second ^= value
        first = GF_REVERSE[GF_FORWARD[first] ^ second]
        sector[destination + column] = first
        sector[destination + columns + column] = first ^ second


def finish_sector(sector):
    crc = 0
    for value in sector[:2064]:
        crc = (crc >> 8) ^ EDC[(crc ^ value) & 255]
    struct.pack_into("<I", sector, 2064, crc)
    sector[2068:2076] = bytes(8)
    write_parity(sector, 86, 24, 2, 86, 2076)
    write_parity(sector, 52, 43, 86, 88, 2248)


def confirm_sector_checksums(track, lba):
    sector = raw_sector(track, lba)
    rebuilt = bytearray(sector)
    finish_sector(rebuilt)
    if rebuilt != sector:
        raise ValueError(f"Source sector {lba} does not match the Mode 1 checksum format")


def reference_directory(destination, source):
    if destination.exists():
        if not destination.samefile(source):
            raise ValueError(f"Existing track reference points elsewhere: {destination}")
        return
    if os.name == "nt":
        subprocess.run(["cmd.exe", "/d", "/c", "mklink", "/J", str(destination), str(source)], check=True, capture_output=True)
    elif os.environ.get("WSL_DISTRO_NAME"):
        windows_destination = subprocess.check_output(["wslpath", "-w", str(destination)]).decode().strip()
        windows_source = subprocess.check_output(["wslpath", "-w", str(source)]).decode().strip()
        if windows_destination.startswith("\\\\") or windows_source.startswith("\\\\"):
            destination.symlink_to(source, target_is_directory=True)
            return
        quote = lambda value: "'" + value.replace("'", "''") + "'"
        command = "$ErrorActionPreference='Stop'; New-Item -ItemType Junction -Path " + quote(windows_destination)
        command += " -Target " + quote(windows_source) + " | Out-Null"
        encoded = base64.b64encode(command.encode("utf-16le")).decode()
        subprocess.run(["powershell.exe", "-NoProfile", "-NonInteractive", "-EncodedCommand", encoded], check=True, capture_output=True)
    else:
        destination.symlink_to(source, target_is_directory=True)


def script_replacements(patches, files, tracks):
    from extract_scenarios import scn3_chunk

    sets = [patches / "patch.txt"] if (patches / "patch.txt").is_file() else sorted(patches.glob("*/patch.txt"))
    matches = []
    for manifest in sets:
        changes = {}
        for line in manifest.read_text().splitlines():
            if not line.strip():
                continue
            kind, path, size, crc, name = line.split()
            path = path.replace("\\", "/").upper()
            if kind != "scn3" or path in changes or Path(name).name != name:
                raise ValueError(f"Invalid SCN3 patch in {manifest}")
            entry = files.get(path)
            if not entry:
                break
            data = read_extent(tracks, entry.extent, entry.size)
            start, length = scn3_chunk(data, path)
            end = start + length
            if length != int(size) or zlib.crc32(data[start:end]) != int(crc, 16):
                break
            script = (manifest.parent / name).read_bytes()
            if scn3_chunk(script, name) != (0, len(script)):
                raise ValueError(f"Invalid SCN3 replacement: {name}")
            changes[path] = data[:start] + script + data[end:]
        else:
            if changes:
                matches.append(changes)
    if len(matches) != 1:
        raise ValueError(f"Expected one matching patch set in {patches}, found {len(matches)}")
    return matches[0]


def disc_files(tracks, volume_lba):
    track = find_track(tracks, volume_lba)
    volume = payload_sector(tracks, volume_lba)
    root, root_size = (struct.unpack_from("<I", volume, at)[0] for at in (158, 166))
    free = root + (root_size + 2047) // 2048
    limit = track.lba + track.count
    files = {}
    for entry in iso_entries(lambda lba, size: read_extent(tracks, lba, size), volume_lba - 16):
        if entry.directory:
            free = max(free, entry.end)
        else:
            key = entry.path.as_posix().upper()
            if key in files:
                raise ValueError(f"Ambiguous disc path: {key}")
            files[key] = entry
            if entry.size:
                limit = min(limit, entry.extent)
    return files, free, limit


def plan_replacements(tracks, files, free, limit, changes):
    writes, directories, locations = {}, {}, {}
    for name, data in changes.items():
        if not data:
            raise ValueError(f"Empty replacement for {name}")
        entry = files[name]
        count = (len(data) + 2047) // 2048
        extent = entry.extent
        if extent + count > entry.end:
            if free + count > limit or any(read_extent(tracks, free, count * 2048)):
                raise ValueError(f"No empty space before the first disc file for {name}")
            extent = free
            free += count
        elif any(other is not entry and other.size and other.extent < entry.end and extent < other.end
                 for other in files.values()):
            raise ValueError(f"Shared disc extent for {name}")
        if extent != entry.extent or len(data) != entry.size:
            if entry.record_lba not in directories:
                directories[entry.record_lba] = bytearray(payload_sector(tracks, entry.record_lba))
            record = directories[entry.record_lba]
            for offset, value in ((2, extent), (10, len(data))):
                struct.pack_into("<I", record, entry.record_offset + offset, value)
                struct.pack_into(">I", record, entry.record_offset + offset + 4, value)
        locations[name] = extent
        writes[extent] = data.ljust(count * 2048, b"\0")
    writes.update(directories)
    return writes, locations


def write_track(track, destination, writes):
    shutil.copyfile(track.path, destination)
    with destination.open("r+b") as image:
        for lba, data in writes:
            offset = track.offset + (lba - track.lba) * track.stride
            count = len(data) // 2048
            if lba + count > track.lba + track.count:
                raise ValueError("Replacement crosses a track boundary")
            image.seek(offset)
            raw = bytearray(image.read(count * track.stride))
            payload(raw, track.stride)
            if track.stride == 2352:
                for index in range(count):
                    begin = index * 2352
                    sector = memoryview(raw)[begin:begin + 2352]
                    sector[16:2064] = data[index * 2048:(index + 1) * 2048]
                    finish_sector(sector)
            else:
                raw = data
            image.seek(offset)
            image.write(raw)
            image.seek(offset)
            if image.read(len(raw)) != raw:
                raise ValueError(f"Track {track.number} verification failed at LBA {lba}")


def build(gdi, binary, output, files=None, patches=None):
    tracks = read_tracks(gdi)
    boot_name, _, _, volume_lba, root = find_boot_file(tracks)
    if output == gdi.parent or any(t.path.parent == output for t in tracks):
        raise ValueError("Output must be separate from the source image")
    if len({t.path.name.lower() for t in tracks}) != len(tracks):
        raise ValueError("Expected distinct GDI track filenames")
    for lba in (volume_lba, root):
        track = find_track(tracks, lba)
        if track.stride == 2352:
            confirm_sector_checksums(track, lba)
    executable = binary.read_bytes()
    if not executable or executable.startswith(b"\x7fELF"):
        raise ValueError("Supply a nonempty flat binary")
    catalogue, free, limit = disc_files(tracks, volume_lba)
    changes = {boot_name.upper(): executable}
    if files:
        if not files.is_dir():
            raise ValueError(f"Missing replacement directory: {files}")
        for path in sorted(files.rglob("*")):
            if path.is_file():
                name = path.relative_to(files).as_posix().upper()
                if name not in catalogue:
                    raise ValueError(f"File not found on disc: {name}")
                if name in changes:
                    raise ValueError(f"Duplicate replacement for {name}")
                changes[name] = path.read_bytes()
    if patches:
        scripts = script_replacements(patches, catalogue, tracks)
        if changes.keys() & scripts.keys():
            raise ValueError("Multiple replacements for the same disc file")
        changes.update(scripts)

    writes, locations = plan_replacements(tracks, catalogue, free, limit, changes)
    modified = {}
    for lba, data in sorted(writes.items()):
        modified.setdefault(find_track(tracks, lba).number, []).append((lba, data))

    output.mkdir(parents=True, exist_ok=True)
    source = Path("source_tracks")
    if gdi.parent in output.parents:
        source = Path(os.path.relpath(gdi.parent, output))
    elif len(modified) < len(tracks):
        reference_directory(output / source, gdi.parent)
    rows = [str(len(tracks))]
    with tempfile.TemporaryDirectory(dir=output) as tmp:
        for track in tracks:
            if track.number in modified:
                filename = track.path.name
                write_track(track, Path(tmp) / filename, modified[track.number])
            else:
                filename = (source / track.path.relative_to(gdi.parent)).as_posix()
            if any(c.isspace() for c in filename) or "'" in filename:
                filename = f'"{filename}"'
            rows.append(f"{track.number} {track.lba} {track.kind} {track.stride} {filename} {track.offset}")
        for file in Path(tmp).iterdir():
            file.replace(output / file.name)
        sheet = Path(tmp) / "shenmue.gdi"
        sheet.write_text("\n".join(rows) + "\n")
        sheet.replace(output / sheet.name)
    extent = locations[boot_name.upper()]
    count = (len(executable) + 2047) // 2048
    return {"image": str(output / "shenmue.gdi"), "boot_file": boot_name, "extent_lba": extent, "iso_file_size": len(executable),
            "binary_size": len(executable), "binary_sha256": hashlib.sha256(executable).hexdigest(),
            "replaced_sectors": count, "zero_padding_bytes": count * 2048 - len(executable),
            "copied_track": find_track(tracks, extent).number,
            "replacements": locations, "copied_tracks": sorted(modified)}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--gdi", required=True, type=Path)
    parser.add_argument("--binary", required=True, type=Path)
    parser.add_argument("--output", required=True, type=Path)
    parser.add_argument("--files", type=Path, help="Directory of replacements using paths relative to the disc root")
    parser.add_argument("--patches", type=Path, help="SCN3 patch set or directory of per-disc sets")
    args = parser.parse_args()
    try:
        result = build(args.gdi.resolve(), args.binary.resolve(), args.output.resolve(), args.files, args.patches)
    except (OSError, ValueError) as error:
        parser.error(str(error))
    print(json.dumps(result, indent=2))


if __name__ == "__main__":
    main()
