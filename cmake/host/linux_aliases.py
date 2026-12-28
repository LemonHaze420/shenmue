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


OVERLOADS = {
    '_RequestPakFromAfs__Q27shenmue2s2PQ37shenmue2s215PakAfsPartitionll': '(shenmue::s2::PakAfsPartition*, int, int)',
    '_mtwkGetBoneTransform__Q27shenmue2s2PCQ37shenmue2s210MotionWorkl': '(shenmue::s2::MotionWork const*, int)',
    '_preTranslate__Q27shenmue9Matrix4x4fff': '(float, float, float)',
    '_shenLoadFile__Q27shenmue2s2PCcT1PvUl': '(char const*, char const*, void*, unsigned int)',
    '_shenLoadFile__Q27shenmue2s2PCcT1Ul': '(char const*, char const*, unsigned int)',
}


def resident_aliases(defined, undefined, by_name):
    # The host and GCC 2.95 objects call each other in both directions.
    for line in Path(__file__).with_name('names.rsp').read_text().splitlines():
        source, target = line.strip('"').removeprefix('/ALTERNATENAME:').split('=')
        if source.startswith('?') == target.startswith('?'):
            continue
        msvc, legacy = (source, target) if source.startswith('?') else (target, source)
        parts = msvc[1:].split('@@', 1)[0].replace('?$Vector3T@M', 'Vector3T<float>').split('@')
        name = '::'.join(reversed(parts)) + OVERLOADS.get(legacy, '')
        if source == legacy:
            if legacy not in undefined and legacy.startswith('_') and legacy[1:] in undefined:
                legacy = legacy[1:]
            if legacy not in undefined:
                continue
            candidates = [sym for sym in by_name.get(name, []) if sym in defined]
            if len(candidates) == 1:
                yield legacy, candidates[0]
        elif legacy in defined:
            candidates = [sym for sym in by_name.get(name, []) if sym in undefined]
            if len(candidates) == 1:
                yield candidates[0], legacy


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
    undefined = symbols('--undefined-only') - defined
    for name in sorted(undefined):
        if '_' + name in defined:
            script.append(f'"{name}" = "_{name}";')
        elif name.startswith('_') and name[1:] in defined:
            script.append(f'"{name}" = "{name[1:]}";')
    if args.cxxfilt:
        names = sorted(defined | undefined)
        demangled = subprocess.run([args.cxxfilt], input='\n'.join(names) + '\n', capture_output=True, text=True, check=True).stdout.splitlines()
        by_name = {}
        for symbol, text in zip(names, demangled):
            by_name.setdefault(text, []).append(symbol)
            if '(' in text:
                by_name.setdefault(text.partition('(')[0], []).append(symbol)
        for alias, symbol in resident_aliases(defined, undefined, by_name):
            script.append(f'"{alias}" = "{symbol}";')
        if 'shenmue::s2::g_movieBootStatus' in by_name:
            EXPORTS['g_hotLoadModule'] = 'shenmue::s2::g_movieBootStatus'
        missing = []
        for old, target in EXPORTS.items():
            candidates = [target] if target in defined else [sym for sym in by_name.get(target, []) if sym in defined]
            if len(candidates) == 1:
                script.append(f'"{old}" = "{candidates[0]}";')
            else:
                missing.append(f'{old} -> {target}')
        if missing:
            raise SystemExit('Unresolved host exports:\n' + '\n'.join(missing))
    args.output.write_text('\n'.join(script) + '\n')


if __name__ == '__main__':
    main()
