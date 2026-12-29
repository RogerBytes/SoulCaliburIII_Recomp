"""Build and run an independent differential test of every lifted routine in a local SC3 build."""
import argparse
from pathlib import Path
import re
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
PAIR = re.compile(r'^static (?:void|uint64_t) original_0x([0-9a-f]+)\(.*?^static void body_0x\1\(.*?^\}', re.M | re.S)
ORIGINAL = re.compile(r'^static void body_0x([0-9a-f]+)\([^\n]*\n\{(.*?)^\}', re.M | re.S)


def tail_case(pair, source):
    setup = pair.split('{', 1)[1].split('\n}', 1)[0].rstrip()
    dispatch = pair.rsplit('\n', 2)[1].strip()
    if not source.startswith(setup) or not source[len(setup):].lstrip().startswith(dispatch + ' return;'):
        raise ValueError('tail setup or destination differs from the original')
    return pair.rsplit('\n', 2)[0] + '\n        ++tailCalls;\n}'


CHECKPOINT = re.compile(r'bozo::checkpoint\(rdram, ctx, rt, (\d+), (0x[0-9a-f]+u|target)\)\) return; '
                        r'(\w+_0x[0-9a-f]+\(rdram, ctx, rt\)|bozo_call_indirect\(rdram, ctx, rt, \2\)); '
                        r'if \(BOZO_UNLIKELY\(ctx->pc != 0x([0-9a-f]+)u')
TRANSFER = r'(?:\w+_0x[0-9a-f]+\(rdram, ctx, rt\)|bozo_tail_call\(rdram, ctx, rt, 0x[0-9a-f]+u\));'


def call_case(pair, source, address, *, tail=False, routes=False):
    calls = CHECKPOINT.findall(source)
    if not calls or len(calls) > 16 or len(calls) != source.count('bozo::checkpoint('):
        raise ValueError('expected direct calls at all checkpoints')
    if CHECKPOINT.findall(pair) != calls or pair.count('bozo::checkpoint(') != len(calls):
        raise ValueError('changed call order, cycle charge, destination or resume point')
    if tail:
        destination = pair.rsplit('\n', 2)[1].strip()
        match = re.search(TRANSFER + ' return;', source)
        if not match or match[0] != destination + ' return;':
            raise ValueError('changed final transfer')
        original = source[:match.start()] + '++tailCalls;'
        pair = pair.rsplit('\n', 2)[0] + '\n    ++tailCalls;\n}'
    elif routes:
        pair, original = stub_transfers(pair, source)
    else:
        end = 'ctx->pc = target; return; }'
        original = source[:source.rindex(end) + len(end)]
    reference = f'static void reference_0x{address}(uint8_t *rdram, R5900Context *ctx, Runtime *rt, uint32_t entry)\n'
    code = reference + '{' + original + '\n}\n' + pair
    resumes = []
    for i, (cycles, target, dispatch, resume) in enumerate(calls, 1):
        stub = 'simulateCall(ctx, target);' if target == 'target' else 'simulateCall(ctx);'
        code = code.replace(dispatch + ';', stub)
        suffix = '' if i == 1 else f'_{i}'
        resumes.append(f'    {{continuation_0x{address}{suffix}, 0x{resume}, {cycles}}},')
    code += f'\nstatic const Resume resumes_0x{address}[] = {{\n' + '\n'.join(resumes) + '\n};'
    return code, f'resumes_0x{address}'


def stub_transfers(pair, source):
    original = re.sub(r'\n\s*' + TRANSFER + r'\s*\Z', '', source)
    transfer = re.compile(TRANSFER + ' return;')
    calls = transfer.findall(original)
    if not calls or transfer.findall(pair) != calls:
        raise ValueError('changed conditional destinations')

    def replace(code):
        numbers = iter(range(1, len(calls) + 1))
        return transfer.sub(lambda _: f'tailCalls = {next(numbers)}; return;', code)

    return replace(pair), replace(original)


def guarded_case(pair, source, address):
    pair, original = stub_transfers(pair, source)
    reference = f'static void reference_0x{address}(uint8_t *rdram, R5900Context *ctx, Runtime *rt, uint32_t entry)\n'
    return reference + '{' + original + '\n}\n' + pair


def loop_case(pair, source, address):
    checkpoint = re.compile(r'bozo::checkpoint\(rdram, ctx, rt, (\d+), (0x[0-9a-f]+)u\)')
    edges = checkpoint.findall(source)
    if len(edges) != 1 or checkpoint.findall(pair) != edges:
        raise ValueError('changed loop checkpoint or cycle charge')
    cycles, pc = edges[0]
    end = 'ctx->pc = target; return; }'
    original = source[:source.rindex(end) + len(end)]
    reference = f'static void reference_0x{address}(uint8_t *rdram, R5900Context *ctx, Runtime *rt, uint32_t entry)\n'
    entries = re.findall(r'case (0x[0-9a-f]+)u: goto L_', original)
    if not entries or entries[0] != pc:
        raise ValueError('unexpected loop entries')
    labels = re.findall(r'L_([0-9a-f]+):;', original[checkpoint.search(original).end():])
    if len(labels) > 1:
        raise ValueError('unexpected loop cleanup')
    cleanup = '0x' + labels[0] if labels else '0'
    loop = f'{{step_0x{address}, continuation_0x{address}, {pc}, {cycles}, {cleanup}}}'
    return reference + '{' + original + '\n}\n' + pair, loop


def write_cases(folder, count, out):
    if (folder / 'sc3_globals.h').exists():
        out.write('#include "sc3_globals.h"\n')
    expected = {}
    for line in (folder / 'coverage.txt').read_text().splitlines():
        start, _, kind = line.split()
        if kind in ('leaf', 'tail', 'call', 'call-tail', 'call-guard', 'call-rejoin', 'call-dispatch', 'guarded', 'conditional', 'loop',
                    'heap-header', 'heap-operation', 'ring-operation', 'colour-lerp', 'mesh-lights'):
            expected[int(start, 16)] = kind
    cases = {}
    for index in range(count):
        path = folder / f'sc3_{index:03d}.cpp'
        originals = None
        for match in PAIR.finditer(path.read_text(encoding='utf-8')):
            address = match[1]
            start = int(address, 16)
            if start in cases:
                raise ValueError(f'duplicate lifted body 0x{address} in {path.name}')
            leaf = 'sc3::decomp::colourLerp' if expected.get(start) == 'colour-lerp' else f'leaf_0x{address}'
            tail = expected.get(start) in ('tail', 'call-tail')
            routes = expected.get(start) == 'call-dispatch'
            call = routes or expected.get(start) in ('call', 'call-tail', 'call-guard', 'call-rejoin')
            pair = match[0]
            original = f'original_0x{address}'
            extra = ''
            guarded = expected.get(start) == 'guarded'
            loop = expected.get(start) == 'loop'
            if tail or call or guarded or loop:
                if originals is None:
                    source = folder.parent / 'sc3_gen' / path.name
                    originals = dict(ORIGINAL.findall(source.read_text(encoding='utf-8')))
            if loop:
                pair, steps = loop_case(pair, originals[address], address)
                original = f'reference_0x{address}'
                extra = ', {}, false, nullptr, false, 0, ' + steps
            if guarded:
                pair = guarded_case(pair, originals[address], address)
                original = f'reference_0x{address}'
                extra = ', {}, true'
            if tail and not call:
                pair = tail_case(pair, originals[address])
            if call:
                pair, resumes = call_case(pair, originals[address], address, tail=tail, routes=routes)
                original = f'reference_0x{address}'
                extra = f', {resumes}'
                if routes:
                    extra += ', true'
                if expected[start] == 'call-rejoin':
                    code = originals[address].split('default: bozo_resume_failed')[-1]
                    targets = re.findall(r'goto L_([0-9a-f]+);', code)
                    calls = CHECKPOINT.findall(code)
                    block = code.partition('goto L_')[0].count('bozo::checkpoint(')
                    if block + 1 >= len(calls) or targets != [calls[block][-1]]:
                        raise ValueError('invalid checkpoint rejoin')
                    extra += f', false, nullptr, false, {1 << block}, {{}}, true'
                if expected[start] == 'call-guard':
                    source = originals[address]
                    calls = CHECKPOINT.findall(source)
                    target = re.findall(r'case 0x([0-9a-f]+)u: goto L_', source)[-1]
                    joined = target == calls[-1][-1]
                    code = source.split('default: bozo_resume_failed')[-1]
                    blocks = {code.count('bozo::checkpoint(', 0, jump.start())
                              for jump in re.finditer(f'goto L_{target};', code)}
                    if not blocks or max(blocks) >= len(calls):
                        raise ValueError('missing checkpoint guard')
                    guards = sum(1 << block for block in blocks)
                    index = len(calls) if joined else len(calls) + 1
                    suffix = f'_{index}' if index > 1 else ''
                    extra += f', false, continuation_0x{address}{suffix}, {str(joined).lower()}, {guards}'
            cases[start] = f'    {{0x{address}, {original}, body_0x{address}, {leaf}, {int(tail)}{extra}}},'
            out.write(pair + '\n')
    if not expected or cases.keys() != expected.keys():
        raise ValueError('lifted sources and coverage.txt disagree')
    out.write('static const Case cases[] = {\n' + '\n'.join(cases.values()) + '\n};\n')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('build', type=Path)
    parser.add_argument('--engine', type=Path)
    parser.add_argument('--cxx', default='c++')
    parser.add_argument('--native', action='store_true', help='exercise native storage and global bindings')
    args = parser.parse_args()
    cache = (args.build / 'CMakeCache.txt').read_text(encoding='utf-8')
    count = re.search(r'^SC3_GEN_FILES:STRING=(\d+)$', cache, re.M)
    if not count:
        parser.error('expected SC3_GEN_FILES in the SC3 build cache')
    memory = re.search(r'^SC3_EFFECTIVE_RAM_MB:INTERNAL=(32|64|128)$', cache, re.M)
    if not memory:
        memory = re.search(r'^BOZO_EE_RAM_MB:STRING=(32|64|128)$', cache, re.M)
    if not memory:
        parser.error('expected an EE memory size in the SC3 build cache')
    if not args.engine:
        engine = re.search(r'^BOZO_ENGINE_DIR:PATH=(.+)$', cache, re.M)
        args.engine = Path(engine[1]) if engine else ROOT / 'BozoEngine'
    extra = []
    if args.native:
        overlay = args.build / 'sc3_runtime/include'
        if not (overlay / 'bozo/ops_mem.h').is_file():
            parser.error('--native requires a build configured with native memory')
        extra = ['-DSC3_NATIVE_MEMORY', '-I', overlay, '-I', ROOT / 'bozo/port']
    with tempfile.TemporaryDirectory() as temp:
        folder = Path(temp)
        with (folder / 'leaf_cases.inc').open('w', encoding='utf-8') as out:
            write_cases(args.build / 'sc3_decomp', int(count[1]), out)
        exe = folder / 'verify.exe'
        subprocess.run([args.cxx, '-std=c++20', '-O0', f'-DBOZO_EE_RAM_MB={memory[1]}',
                        *extra, '-I', args.engine / 'tests/decomp',
                        '-I', args.engine / 'runtime/include', '-I', args.build / 'sc3_gen',
                        '-I', ROOT / 'bozo/decomp', '-I', args.build / 'sc3_decomp', '-I', folder,
                        ROOT / 'tests/decomp_verify.cpp',
                        ROOT / 'bozo/decomp/sc3_decomp.cpp', '-o', exe], check=True)
        subprocess.run([exe], check=True)


if __name__ == '__main__':
    main()
