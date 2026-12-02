#!/usr/bin/env python3
"""Build Tiva firmware on Mac and program it through ICDI."""
import argparse
import os
import pathlib
import shutil
import subprocess
import sys

REPO = pathlib.Path(__file__).resolve().parent.parent
LOCAL = REPO / '.vscode'
TOOLS = pathlib.Path.home() / 'Documents/Codex/2026-10-21/can-t-complete-intellisense-yet-because/outputs'
SDK = pathlib.Path(os.environ.get('TIVAWARE_ROOT') or TOOLS / 'TivaWare_C_Series-2.2.0.295')
CGT = pathlib.Path(os.environ.get('TI_ARM_CGT') or TOOLS / 'ti-cgt-arm/ti-cgt-arm_20.2.7.LTS')
OPENOCD = '/opt/homebrew/bin/openocd'
BOARD = 'board/ti_ek-tm4c123gxl.cfg'

def run(args, cwd=None):
    print('+ ' + ' '.join(map(str, args)), flush=True)
    subprocess.run(list(map(str, args)), cwd=cwd, check=True)

def build(project=None):
    project = project or REPO / 'Lab8'
    out = LOCAL / 'tiva-build' / project.name
    out.mkdir(parents=True, exist_ok=True)
    image = out / (project.name + '.out')
    image.unlink(missing_ok=True)
    compiler = CGT / 'bin' / 'armcl'
    if not compiler.is_file():
        raise RuntimeError('TI ARM compiler is missing: ' + str(compiler))
    flags = ['-mv7M4', '--code_state=16', '--float_support=FPv4SPD16', '-me', '--abi=eabi',
             '--define=ccs="ccs"', '--define=PART_TM4C123GH6PM', '-g', '--gcc',
             '--diag_warning=225', '--diag_wrap=off', '--display_error_number']
    includes = ['--include_path=' + str(p) for p in (project, SDK, CGT / 'include')]
    sources = sorted(project.glob('*.c'))
    if not sources:
        raise RuntimeError(f'No C sources found in {project}')
    objects = []
    for source in sources:
        obj = out / (source.stem + '.obj')
        run([compiler, *flags, *includes, '--compile_only', '--output_file=' + str(obj), source], out)
        objects.append(obj)
    libraries = [project / 'libcybotScan.lib'] if project == REPO / 'Lab8' else []
    run([compiler, *flags, '-z', '--map_file=' + str(image.with_suffix('.map')),
         '--heap_size=1024', '--stack_size=2048', '--search_path=' + str(CGT / 'lib'),
         '--search_path=' + str(CGT / 'include'), '--reread_libs', '--diag_wrap=off',
         '--display_error_number', '--warn_sections', '--xml_link_info=' + str(out / (project.name + '_linkInfo.xml')),
         '--rom_model', '--output_file=' + str(image), *objects, *libraries,
         project / 'tm4c123gh6pm.cmd', '--library=libc.a',
         '--library=' + str(SDK / 'driverlib/ccs/Debug/driverlib.lib')], out)
    print('Built firmware: ' + str(image), flush=True)
    return image

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('action', choices=['build', 'build-final', 'probe', 'flash', 'flash-final'])
    args = parser.parse_args()
    if args.action == 'build':
        build()
    elif args.action == 'build-final':
        build(REPO.parent / 'final_proj')
    elif args.action == 'probe':
        run([OPENOCD, '-f', BOARD, '-c', 'init; shutdown'])
    else:
        # Never flash an old image after a failed build.
        project = REPO.parent / 'final_proj' if args.action == 'flash-final' else REPO / 'Lab8'
        image = build(project)
        print(f'Programming {project.name} firmware via ICDI, then verifying and resetting.', flush=True)
        run([OPENOCD, '-f', BOARD, '-c', 'program {' + str(image) + '} verify reset exit'])

if __name__ == '__main__':
    try:
        main()
    except (subprocess.CalledProcessError, RuntimeError, OSError) as error:
        print('Tiva setup: ' + str(error), file=sys.stderr)
        sys.exit(1)
