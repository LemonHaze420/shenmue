import argparse
import re
from pathlib import Path
import struct


def write_changed(path, data):
    if not path.exists() or path.read_bytes() != data:
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(data)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--sdk', type=Path, required=True)
    parser.add_argument('--font', type=Path, required=True)
    parser.add_argument('--output', type=Path, required=True)
    parser.add_argument('--platform', choices=['windows', 'linux'], default='windows')
    args = parser.parse_args()
    args.output.mkdir(parents=True, exist_ok=True)
    for source in args.sdk.rglob('*'):
        if source.is_file() and source.suffix.lower() in ('.h', '.hpp', '.inc'):
            data = source.read_bytes()
            if source.relative_to(args.sdk).as_posix() == 'sg_xpt.h':
                data, count = re.subn(rb'(?m)^(typedef (?:un)?signed )long( +[SU]int32;)', rb'\1int \2', data)
                if count != 2:
                    raise SystemExit('Unsupported external SDK header version: ' + str(source))
            write_changed(args.output / source.relative_to(args.sdk), data)
    if args.platform == 'linux':
        for header in args.output.rglob('*'):
            if header.is_file() and header.suffix.lower() in ('.h', '.hpp', '.inc'):
                data = header.read_bytes()
                lines = data.split(b'\n')
                for index, line in enumerate(lines):
                    if not re.search(rb'typedef\s+unsigned\s+long\s+size_t\b', line):
                        lines[index] = re.sub(rb'(?<!long )(?<!long\t)\blong\b(?!\s+(long|double)\b)', b'int', line)
                write_changed(header, b'\n'.join(lines))
    font = args.font.read_bytes()
    if len(font) != 8192 * 2:
        raise SystemExit('The external debug font must contain 8192 16-bit pixels')
    values = struct.unpack('<8192H', font)
    lines = ['extern "C" const unsigned short shenmue_s2_debug_screen_font[8192] = {']
    lines += [','.join(str(value) for value in values[start:start + 16]) + ',' for start in range(0, len(values), 16)]
    write_changed(args.output / 'font.cpp', ('\n'.join(lines) + '\n};\n').encode('ascii'))


if __name__ == '__main__':
    main()
