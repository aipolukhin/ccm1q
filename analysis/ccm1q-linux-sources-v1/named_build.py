"""Build ccm1q as an i386 ELF executable."""
import argparse,hashlib,json,re,shutil,subprocess,sys
from concurrent.futures import ThreadPoolExecutor
from functools import cache
from pathlib import Path
from tempfile import TemporaryDirectory
HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[1]
sys.path[:0]=[str(HERE),str(ROOT/'scripts/ccm1q_ship'),str(ROOT/'tools')]
import ccm1q_inventory as sources
from compile_check import compile_source,write_bound_headers
import toolchain
from host_bindings import RUNTIME_BINDINGS, symbol


def compile_objects(out,jobs):
    objects=out/'objects';objects.mkdir(parents=True,exist_ok=True)
    stamp = out / 'forward-toolchain.txt'
    stamp.unlink(missing_ok=True)
    index = sources.layout()
    problems = sources.validate(index)
    if problems:
        raise ValueError('\n'.join(problems))
    headers = write_bound_headers(out/'host-include', (sources.PROJECT / index['headers']).glob('*.h'))

    def one(entry):
        address, path = entry
        work = objects / address
        work.mkdir(exist_ok=True)
        obj = compile_source(address, path, work, named_headers=headers)
        final = objects / (address + '.o')
        shutil.move(str(obj), final)
        shutil.rmtree(work)
        return address, final

    with ThreadPoolExecutor(jobs) as pool:
        built = dict(pool.map(one, sources.forward_sources(index).items()))
    stamp.write_text(toolchain.build_key())
    return built

@cache
def link_list(name):
    return tuple(line for line in (toolchain.CONFIG/name).read_text().splitlines() if line and not line.startswith('#'))

def restored(built):
    """Compiler functions restored after the reference object order was captured."""
    return sorted(set(built)-set(link_list('link-order.txt')))

def default_traps(out,built,runtime_labels=()):
    """The m3 trap object after removing bindings provided by the build."""
    return trap_object(out,restored(built),runtime_labels)

def link(out,built,binary,extra=(),traps=None,runtime=None):
    data_objects = compiler_data_objects(out)
    section_script = (toolchain.CONFIG/'original-sections.ld').read_text()
    for token, name in (('@DATA@','data.o'),('@RDATA@','rdata.o')):
        section_script = section_script.replace(json.dumps(token), json.dumps(str(data_objects[name])))
    sections = out/'original-sections.ld'
    sections.write_text(section_script)

    runtime = runtime or runtime_object(out)
    jump = jump_object(out)
    # Test links may override symbols with a wrapper.
    definitions = subprocess.check_output([toolchain.binary('nm'),'-g','--defined-only',runtime,jump],text=True)
    provided = {fields[-1] for line in definitions.splitlines() if len(fields := line.split()) == 3}
    runtime_aliases={symbol(label):target for label,target in RUNTIME_BINDINGS if target in provided}
    if traps is None:traps=default_traps(out,built,runtime_aliases)
    trap_imports=subprocess.check_output([toolchain.binary('nm'),'-u',traps],text=True)
    if re.search(r'\bU native_trap_\d+\b',trap_imports):
        raise ValueError(f'Unresolved legacy trap bodies in {traps}')
    # 00499250 was the only reader of this PE IAT slot. The recovered
    # console_key_hit uses the native non-consuming terminal queue check.
    legacy_console_slot = f'--defsym="{symbol("PTR_PeekConsoleInputA_004c0170")}"='
    files=toolchain.runtime_files()
    lib=files['ld-linux.so.2'].parent
    search_path=['-rpath',lib,'-rpath-link',lib] if toolchain.KIT else []
    trace=support_object(out,'trace',TRACE_SOURCE)
    aliases=[arg for arg in link_list('link-symbols.txt') if not arg.startswith(legacy_console_slot)]
    linked=[toolchain.binary('ld'),'-m','elf_i386','--error-rwx-segments','--dynamic-linker',files['ld-linux.so.2'],
            *search_path,'-o',binary,files['crt1.o'],files['crti.o'],files['crtbegin.o'],
            *(built[a] for a in link_list('link-order.txt')),data_objects['data.o'],data_objects['rdata.o'],
            runtime,trace,traps,jump,*(built[a] for a in restored(built)),*extra,
            '-Ttext=0x100000','-T',sections,f'-Map={binary}.map',*aliases,
            files['libgcc.a'],files['libc.so.6'],files['libm.so.6'],files['libgcc.a'],files['crtend.o'],files['crtn.o'],
            *(f'--defsym={label}={target}' for label,target in runtime_aliases.items())]
    result=subprocess.run(linked,capture_output=True,text=True,env=toolchain.compile_environment())
    Path(str(binary)+'.link.log').write_text(result.stdout+result.stderr)
    if result.returncode:raise SystemExit('link failed: '+result.stderr[-1500:])
    return binary

TRAPS_ASM=HERE/'link/traps-m3-v6.s'
CLANG=toolchain.binary('clang')


def compiler_data_objects(out):
    """Compile the recovered data definitions with their original entry labels."""
    directory = sources.PROJECT / 'data'
    flags = ['-m32', '-std=gnu11', '-mlong-double-64', '-fno-pic', '-fno-pie',
             '-fno-addrsig', '-fno-ident', '-include', str(HERE / 'linux_abi.h')]
    flags.extend(toolchain.project_includes(('hexrays', 'host', 'ida')))
    flags.extend(toolchain.system_includes(runtime=True))
    objects = {}
    for source_name, object_name in (('compiler_data.c', 'data.o'), ('readonly_data.c', 'rdata.o')):
        obj = out / object_name
        subprocess.run([CLANG, *flags, '-c', directory / source_name, '-o', obj],
                       check=True, env=toolchain.compile_environment())
        objects[obj.name] = obj
    return objects

def trap_object(out,restored,runtime_labels=()):
    # traps-m3-v6.s is a run of `.text / .globl L / L: / jmp native_trap_N` blocks, L either
    # FUN_<addr> or its binding ccm_<hex>; drop the blocks of the restored functions.
    labels={'FUN_'+a for a in restored}|{'ccm_'+('FUN_'+a).encode().hex() for a in restored}|set(runtime_labels)
    # Keep the trailing import cells and GNU-stack note when the last text
    # entry is replaced too.
    blocks=re.split(r'(?m)^(?=\.(?:text$|data$|section\s))',TRAPS_ASM.read_text())
    kept=[b for b in blocks if not re.search(r'(?m)^\.globl (\S+)$',b) or re.search(r'(?m)^\.globl (\S+)$',b).group(1) not in labels]
    # (a restored function the oracle never linked, a NOT_REACHED callee of another restored
    # one, had no trap: nothing to drop for it)
    source=out/'traps-asm.s';source.write_text(''.join(kept))
    obj=out/'traps-asm.o'
    subprocess.run([str(CLANG),'-m32','-c',str(source),'-o',str(obj)],check=True)
    return obj

RUNTIME_DIR=sources.PROJECT / sources.layout()['runtime_directory']
RUNTIME_SOURCE=RUNTIME_DIR/'linux_runtime_v1.c'
TRACE_SOURCE=RUNTIME_DIR/'linux_trace_v1.c'
JUMP_SOURCE=RUNTIME_DIR/'linux_jmp_v1.s'

def jump_object(out):
    obj=out/'jmp.o'
    subprocess.run([str(CLANG),'-m32','-c',str(JUMP_SOURCE),'-o',str(obj)],check=True)
    return obj

def support_object(out, stem, source):
    obj=out/(stem+'.o')
    prefix_map=[f'-fdebug-prefix-map={toolchain.KIT}=/ccm1q-kit'] if toolchain.KIT else []
    command=[CLANG,*toolchain.profiles()['runtime_flags'],*toolchain.system_includes(runtime=True),
             f'-fdebug-prefix-map={ROOT}=/ccm1q-source',*prefix_map,
             '-c',source,'-o',obj]
    subprocess.run(command,check=True,env=toolchain.compile_environment())
    return obj

def runtime_object(out):
    return support_object(out,'runtime',RUNTIME_SOURCE)

EXTRA_TRAPS=HERE/'link/traps-phase8.c'

def extra_trap_object(out):
    # Phase 8: traps for functions the restored C paths call only on their C++ branches (they had
    # no source and no trap); each is its own label calling ccm_trap.
    obj=out/'traps-phase8.o'
    subprocess.run([str(CLANG),'-m32','-O1','-fno-pie','-c',str(EXTRA_TRAPS),'-o',str(obj)],check=True)
    return obj

def build(out,jobs):
    toolchain.verify_host()
    built=compile_objects(out,jobs)
    return link(out,built,out/'ccm1q-named',extra=[extra_trap_object(out)],runtime=runtime_object(out)),len(built)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('out', type=Path)
    parser.add_argument('jobs', type=int, nargs='?', default=4)
    args = parser.parse_args()
    if args.jobs < 1:
        parser.error('jobs must be positive')
    binary, count = build(args.out.resolve(), args.jobs)
    with binary.open('rb') as artifact:
        digest = hashlib.file_digest(artifact, 'sha256').hexdigest()
    report = {'binary': str(binary), 'objects': count, 'elf_sha256': digest}
    if toolchain.KIT is not None:
        strip = [str(toolchain.binary('objcopy')), '--strip-debug', str(binary), 'ccm1q-stripped']
        with TemporaryDirectory(prefix='ccm1q-elf-') as name:
            subprocess.run(strip, cwd=name, check=True, env=toolchain.compile_environment())
            with (Path(name) / strip[-1]).open('rb') as artifact:
                report['pinned'] = {
                    'host_kit': str(toolchain.KIT),
                    'strip_command': strip,
                    'stripped_elf_sha256': hashlib.file_digest(artifact, 'sha256').hexdigest(),
                }
    (args.out / 'report.json').write_text(json.dumps(report, indent=2) + '\n')
    print(json.dumps(report, indent=2))


if __name__ == '__main__':
    main()
