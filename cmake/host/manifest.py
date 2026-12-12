"""Derive native module bindings from byte-verified Dreamcast event builds."""

import argparse
import hashlib
import json
from pathlib import Path
import re
import subprocess
import sys


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--source-dir', type=Path, required=True)
    parser.add_argument('--event-build', type=Path, required=True)
    parser.add_argument('--target', choices=['S2_JP_GAMEJAM', 'S2_JP_1001', 'S2_US', 'S2_EU'], required=True)
    parser.add_argument('--clang', default='clang')
    parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args()
    repository = args.source_dir.resolve()
    sys.path.insert(0, str(repository / 'tools/dc'))
    from match_image import Elf

    definition = 'SHENMUE_TARGET_S2_DC_' + args.target.removeprefix('S2_') + '=1'
    result = subprocess.run([args.clang, '-E', '-P', '-x', 'c', '-D' + definition,
                             '-include', str(repository / 'src/shenmue.h'), '-'],
                            input='SHENMUE_EV_SCRIPT_FUNC_COUNT\n', text=True, capture_output=True, check=True)
    table_entries = int(result.stdout.strip())
    catalog = json.loads((repository / 'src/platform/dc/host/events/modules.json').read_text())
    shared = ['SHENMUE_EVENT_OVERLAY=1', '__sh__', '__ELF__', '__LITTLE_ENDIAN__', '__SH4_SINGLE_ONLY__']
    modules, skipped = [], []
    for template in catalog['modules']:
        name = template['name']
        registrations = list((args.event_build / 'events').glob(name + '.EV*.args'))
        if len(registrations) != 1:
            skipped.append((name, 'no unique event registration'))
            continue
        registration = registrations[0]
        link, _, reference = registration.read_text().splitlines()
        payload = Path(str(registration)[:-5])
        if not reference or not Path(reference).is_file() or payload.read_bytes() != Path(reference).read_bytes():
            raise ValueError(f'Event has not round-tripped against its reference: {name}')
        image = Elf(registration.with_name(name + '.elf').read_bytes())
        symbols = {}
        for _, symbol_name, symbol in image.symbols():
            symbols.setdefault(symbol_name, []).append(symbol)
        if '_' + template['entry']['name'] not in symbols:
            skipped.append((name, 'different entry point'))
            continue
        if any('.' in symbol_name and any(symbol[3] & 15 == 1 for symbol in values)
               for symbol_name, values in symbols.items()):
            skipped.append((name, 'function-local static bindings'))
            continue
        units = []
        for argument in link.split(';'):
            if not argument.endswith('.o') or '/runtime/' in argument:
                continue
            obj = Path(argument)
            lines = Path(argument + '.args').read_text().splitlines()
            preprocess = lines[1].split(';')
            if '-DSHENMUE_EVENT_OVERLAY=1' not in preprocess:
                continue
            source = Path(preprocess[-1])
            if not source.is_absolute():
                source = Path(lines[0]) / source
            source = 'src/' + source.resolve().as_posix().split('/src/', 1)[1]
            if not (repository / source).is_file():
                raise ValueError(f'Missing native event source: {source}')
            definitions = [item[2:] for item in preprocess if item.startswith('-D')]
            definitions = [item for item in definitions if item not in shared and not item.startswith('SHENMUE_TARGET_S2_DC_')]
            owner = Elf(obj.read_bytes())
            bindings = []
            for _, symbol_name, symbol in owner.symbols():
                _, _, size, info, _, section = symbol
                if info & 15 != 1 or not section or not size:
                    continue
                matches = [value for value in symbols.get(symbol_name, []) if value[2] == size and 0 < value[5] < 0xff00]
                if len(matches) != 1 or not re.fullmatch(r'_[A-Za-z_][A-Za-z_0-9]*', symbol_name):
                    raise ValueError(f'Ambiguous native data binding: {name}/{symbol_name}')
                section_name = '.bss' if section == 0xfff2 else owner.names[section]
                if section_name not in ('.data', '.rodata', '.bss'):
                    raise ValueError(f'Unsupported native data section: {name}/{symbol_name}/{section_name}')
                bindings.append([symbol_name[1:], hex(matches[0][1]), size, section_name])
            units.append({'name': obj.stem, 'source': source, 'definitions': definitions,
                          'file': preprocess[-1] if not Path(preprocess[-1]).is_absolute() else source, 'globals': bindings})
        module = dict(template)
        module.update(bytes=payload.stat().st_size, sha256=hashlib.sha256(payload.read_bytes()).hexdigest(), units=units)
        modules.append(module)
    manifest = {'version': 1, 'target': args.target.replace('S2_', 'S2_DC_', 1), 'table_entries': table_entries,
                'definitions': shared + [definition], 'modules': modules}
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(manifest, indent=2) + '\n')
    print(f'Generated {len(modules)} native modules; {len(skipped)} catalog entries unavailable')
    for name, reason in skipped:
        print(f'  {name}: {reason}')


if __name__ == '__main__':
    main()
