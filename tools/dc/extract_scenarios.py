#!/usr/bin/env python3
"""Extract original SCN3 chunks from a Dreamcast disc into a build cache."""

import argparse
import hashlib
import json
from pathlib import Path
import shlex
import struct
import zipfile

from extract_events import extract_directory, extract_gdi, extract_track, extract_zip, sector_lba, write


def scn3_chunk(data, path):
    offset, chunks = 0, []
    while offset + 8 <= len(data):
        tag, length = struct.unpack_from('<4sI', data, offset)
        if length < 8 or offset + length > len(data):
            break
        if tag == b'SCN3':
            chunks.append((offset, length))
        offset += length
    if len(chunks) != 1 or chunks[0][1] < 12:
        raise ValueError(f'Expected one bounded SCN3 chunk: {path}')
    return chunks[0]


class Scenarios:
    def __init__(self, destination):
        self.destination = destination
        self.entries = []

    def accepts(self, path, head):
        return path.name.upper() == 'MAPINFO.BIN' or path.suffix.upper() == '.SCN'

    def file(self, read, size, path):
        if not self.accepts(path, b''):
            return
        data = read(0, size)
        if len(data) != size:
            raise ValueError(f'Truncated scenario container: {path}')
        offset, length = scn3_chunk(data, path)
        blob = data[offset:offset + length]
        name = path.stem.lower()
        if path.name.upper() == 'MAPINFO.BIN':
            if len(path.parts) != 4 or path.parts[0].upper() != 'SCENE' or not path.parts[1].isdigit():
                raise ValueError(f'Unexpected scenario path: {path}')
            name = f'act{path.parts[1]}_{path.parts[2].lower()}'
        output = path.with_suffix('.scn')
        write(self.destination / output, blob)
        self.entries.append({'path': output.as_posix(), 'name': name, 'bytes': len(blob),
                             'sha256': hashlib.sha256(blob).hexdigest(),
                             'native': bool(struct.unpack_from('<I', blob, 8)[0] & 0x00ff0000)})


def extract_cue_zip(source, scenarios):
    with zipfile.ZipFile(source) as archive:
        cues = [name for name in archive.namelist() if name.lower().endswith('.cue')]
        if len(cues) != 1:
            raise ValueError('Expected one CUE in the ZIP archive')
        tracks, member, track = [], None, None
        for line in archive.read(cues[0]).decode('utf-8-sig').splitlines():
            fields = shlex.split(line)
            if not fields:
                continue
            if fields[0] == 'FILE':
                member, track = fields[1], None
            elif fields[0] == 'TRACK':
                if int(fields[1]) >= 3 and fields[2] == 'MODE1/2352':
                    matches = [name for name in archive.namelist() if Path(name).name == member]
                    if len(matches) != 1:
                        raise ValueError('Missing or ambiguous CUE data track')
                    track = {'member': matches[0], 'stride': 2352, 'offset': 0,
                             'size': archive.getinfo(matches[0]).file_size}
                    tracks.append(track)
                else:
                    track = None
            elif fields[:2] == ['INDEX', '01'] and track is not None:
                minute, second, frame = map(int, fields[2].split(':'))
                if minute < 0 or not 0 <= second < 60 or not 0 <= frame < 75:
                    raise ValueError('Invalid CUE index')
                track['offset'] = ((minute * 60 + second) * 75 + frame) * 2352
        if not tracks:
            raise ValueError('No high-density data tracks in CUE')
        catalogue = None
        for track in tracks:
            with archive.open(track['member']) as stream:
                stream.seek(track['offset'])
                track['lba'] = sector_lba(stream.read(track['stride']))
                stream.seek(0)
                catalogue = extract_track(stream, track, scenarios, catalogue)


def extract(source, destination):
    source, destination = source.resolve(), destination.resolve()
    if source == destination or source in destination.parents:
        raise ValueError('Extraction output must be outside its input')
    scenarios = Scenarios(destination)
    if source.is_dir():
        extract_directory(source, scenarios)
    elif source.suffix.lower() == '.zip':
        with zipfile.ZipFile(source) as archive:
            has_gdi = any(name.lower().endswith('.gdi') for name in archive.namelist())
        if has_gdi:
            extract_zip(source, scenarios)
        else:
            extract_cue_zip(source, scenarios)
    else:
        extract_gdi(source, scenarios)
    if not scenarios.entries:
        raise ValueError('No SCN3 scenarios found')
    entries = sorted(scenarios.entries, key=lambda row: row['path'])
    names = [row['name'] for row in entries]
    if len(set(names)) != len(names):
        raise ValueError('Duplicate scenario names in disc')
    manifest = {'source': str(source), 'total': len(entries), 'scenarios': entries}
    write(destination / 'scenario-manifest.json', (json.dumps(manifest, indent=2) + '\n').encode())
    print(f'[scenario] extracted {len(entries)} original SCN3 chunks', flush=True)
    return manifest


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('source', type=Path)
    parser.add_argument('destination', type=Path)
    args = parser.parse_args()
    try:
        extract(args.source, args.destination)
    except (OSError, ValueError, IndexError, KeyError, StopIteration, struct.error, zipfile.BadZipFile) as error:
        parser.exit(1, f'[scenario] extraction failed: {error}\n')
