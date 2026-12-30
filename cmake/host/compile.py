import argparse
from pathlib import Path
import subprocess


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--clang', required=True)
    parser.add_argument('--iconv', default='iconv')
    parser.add_argument('--source', type=Path, required=True)
    parser.add_argument('--output', type=Path, required=True)
    parser.add_argument('--source-dir', type=Path, required=True)
    parser.add_argument('--sdk-dir', type=Path, required=True)
    parser.add_argument('--sdk-source', type=Path, required=True)
    parser.add_argument('--mode', choices=['resident', 'windows'], default='resident')
    parser.add_argument('--target', choices=['S2_JP_GAMEJAM', 'S2_JP_1001', 'S2_US', 'S2_EU', 'S1_US_SHENMUE', 'S1_US', 'WHATS'], default='S2_JP_GAMEJAM')
    parser.add_argument('--heap-begin', default='')
    parser.add_argument('--include', type=Path, action='append', default=[])
    parser.add_argument('--define', action='append', default=[])
    parser.add_argument('--platform', choices=['windows', 'linux'], default='windows')
    args = parser.parse_args()
    args.output.parent.mkdir(parents=True, exist_ok=True)
    host = args.source_dir / 'src/platform/dc/host'
    title1 = not args.target.startswith('S2_')
    linux = args.platform == 'linux'
    if linux:
        triple = 'i686-pc-linux-gnu'
        graphics = [] if 'SHENMUE_GFX_OPENGL=1' in args.define else ['-DSHENMUE_GFX_DXVK_NATIVE=1']
        runtime = ['-fno-pic', '-fno-pie', *graphics] + ([] if title1 else ['-msse2', '-mfpmath=sse'])
    else:
        triple = 'i686-pc-windows-msvc'
        runtime = ['-fms-runtime-lib=static']
    common = ['-target', triple, '-O2', '-DNDEBUG', '-ffunction-sections', '-fdata-sections', *runtime, *['-D' + definition for definition in args.define]]
    options = ['-std=c11' if args.source.suffix == '.c' else '-std=c++20', '-DSHENMUE_DC_HOST=1', '-DMATCHING=0', '-DNOMINMAX']
    includes = [args.source_dir / 'src', host, host / 'render', args.sdk_dir, args.sdk_source, *args.include]
    headers = []
    if title1:
        definition = 'SHENMUE_TARGET_WHATS_DC=1' if args.target == 'WHATS' else 'SHENMUE_TARGET_S1_DC_' + args.target.removeprefix('S1_') + '=1'
        title = ['-D' + definition, '-DSHENMUE_DC_HOST_S1=1', '-DSHENMUE_DC_HOST_HEAP_BEGIN=' + args.heap_begin, '-fms-extensions', '-fpack-struct=4',
                 '-fno-strict-aliasing', '-fwrapv', '-fno-delete-null-pointer-checks', '-w', '-g', '-g' if linux else '-gcodeview']
        if args.mode == 'resident' and args.source.suffix == '.c':
            options = ['-std=gnu11', '-DSHENMUE_DC_HOST=1', '-DMATCHING=0', *title, '-D_STRICT_UNION_',
                       '-Werror=implicit-function-declaration', '-Wno-incompatible-function-pointer-types', '-Wno-int-conversion']
            headers = ['-include', str(host / 'shc/dc_host_c.h')]
            includes = [host / 'shc', args.source_dir / 'src', host, args.sdk_dir, args.sdk_source, *args.include]
        elif args.mode == 'resident':
            options = ['-std=c++14', '-DSHENMUE_DC_HOST=1', '-DMATCHING=0', *title, '-mno-ms-bitfields']
            headers = ['-include', str(host / 'prelude.hpp')]
        else:
            options += ['-DSHENMUE_TARGET_S2_PC=1', '-DSHENMUE_GFX_STANDALONE=1', '-DSHENMUE_DC_HOST_S1=1', '-Dstatic_assert(...)=',
                        '-D_ALLOW_KEYWORD_MACROS', '-Wno-keyword-macro', '-Wno-c++11-narrowing']
            if linux and args.source.suffix != '.c':
                options += ['-include', str(host / 'linux/compat.hpp')]
    elif args.mode == 'resident':
        definition = 'SHENMUE_TARGET_S2_DC_' + args.target.removeprefix('S2_') + '=1'
        options = ['-std=c11' if args.source.suffix == '.c' else '-std=c++14',
                   '-DSHENMUE_DC_HOST=1', '-DMATCHING=0', '-D' + definition, '-DSHENMUE_DC_BUILD_HASH=0',
                   '-fpack-struct=4', '-mno-ms-bitfields', '-fms-extensions',
                   '-fno-strict-aliasing', '-fwrapv', '-fno-delete-null-pointer-checks',
                   '-Wno-unknown-attributes', '-Wno-microsoft-cast', '-Wno-pragma-pack']
        headers = ['-include', str(host / 'prelude.hpp')]
        if linux:
            options.append('-fno-trigraphs')
            if args.source.suffix != '.c':
                headers += ['-include', 'new']
    else:
        options += ['-DSHENMUE_TARGET_S2_PC=1', '-DSHENMUE_GFX_STANDALONE=1']
        if args.source.suffix != '.c':
            options += ['-Dstatic_assert(...)=', '-D_ALLOW_KEYWORD_MACROS', '-Wno-keyword-macro', '-Wno-c++11-narrowing']
        if linux and args.source.suffix != '.c':
            options += ['-include', str(host / 'linux/compat.hpp')]
    if args.source.name == 'ahx.cpp':
        options += ['-ffp-contract=off']
    if linux and args.mode == 'windows':
        includes.insert(0, host / 'linux')
    compiler = [args.clang, *common, *options]
    inputs = [*headers, *['-I' + str(path) for path in includes]]
    inputs += ['-MD', '-MF', args.output.with_suffix('.d'), '-MT', args.output]
    if args.mode != 'resident':
        subprocess.run([*compiler, *inputs, '-c', args.source, '-o', args.output], check=True)
        return

    utf8 = args.output.with_suffix('.utf8')
    preprocessed = args.output.with_suffix('.i' if args.source.suffix == '.c' else '.ii')
    subprocess.run([*compiler, *inputs, '-E', args.source, '-o', utf8], check=True)
    with preprocessed.open('wb') as stream:
        subprocess.run([args.iconv, '-f', 'UTF-8', '-t', 'EUC-JP', utf8], stdout=stream, check=True)
    subprocess.run([*compiler, '-Wno-invalid-source-encoding', '-c', preprocessed, '-o', args.output], check=True)
    utf8.unlink()
    preprocessed.unlink()


if __name__ == '__main__':
    main()
