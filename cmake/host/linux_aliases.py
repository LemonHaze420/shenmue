import argparse
from pathlib import Path
import re
import subprocess

EXPORTS = {
    'FTBL': '_shenmue_s2_event_function_table',
    'g_frameCounter': 'shenmue::s2::g_frameCounter',
    'g_actNumber': 'shenmue::s2::g_actNumber',
    'g_currentMap': 'shenmue::s2::g_currentMap',
    'g_entryPoint': 'shenmue::s2::g_entryPoint',
    'g_storyStep': 'shenmue::s2::g_storyStep',
    'g_eventTaskFlags1': 'shenmue::s2::g_eventTaskFlags1',
    'g_eventTaskFlags2': 'shenmue::s2::g_eventTaskFlags2',
    'g_eventTaskFlags3': 'shenmue::s2::g_eventTaskFlags3',
}


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--nm', required=True)
    parser.add_argument('--cxxfilt')
    parser.add_argument('--output', type=Path, required=True)
    parser.add_argument('objects', nargs='+')
    args = parser.parse_args()

    def symbols(kind):
        found = set()
        for line in subprocess.run([args.nm, kind, '--extern-only', '--format=just-symbols', *args.objects],
                                   capture_output=True, text=True, check=True).stdout.splitlines():
            if line and not line.endswith(':'):
                found.add(line.strip())
        return found

    defined = symbols('--defined-only')
    script = []
    for name in sorted(symbols('--undefined-only') - defined):
        if '_' + name in defined:
            script.append(f'"{name}" = "_{name}";')
        elif name.startswith('_') and name[1:] in defined:
            script.append(f'"{name}" = "{name[1:]}";')
    if args.cxxfilt:
        names = sorted(defined)
        demangled = subprocess.run([args.cxxfilt], input='\n'.join(names) + '\n', capture_output=True, text=True, check=True).stdout.splitlines()
        by_name = {}
        for symbol, text in zip(names, demangled):
            by_name.setdefault(re.sub(r'\(.*$', '', text), []).append(symbol)
        missing = []
        for old, target in EXPORTS.items():
            candidates = [target] if target in defined else by_name.get(target, [])
            if len(candidates) == 1:
                script.append(f'"{old}" = "{candidates[0]}";')
            else:
                missing.append(f'{old} -> {target}')
        if missing:
            raise SystemExit('Unresolved host exports:\n' + '\n'.join(missing))
    args.output.write_text('\n'.join(script) + '\n')


if __name__ == '__main__':
    main()
