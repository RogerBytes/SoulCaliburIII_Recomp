"""Lift SC3 leaf functions from bozo-recomp's generated C++."""
import argparse
from collections import Counter
import hashlib
from pathlib import Path
import re
from textwrap import indent
from typing import NamedTuple


RANGE = re.compile(r'^    \{0x([0-9a-f]+)u, 0x([0-9a-f]+)u, resume_0x\1\},$', re.M)
BODY = re.compile(r'^static void body_0x([0-9a-f]+)\([^\n]*\n\{(.*?)^\}', re.S | re.M)
RETURN = re.compile(r'\{ const uint32_t target = BZ_W\(31\); (.*?)ctx->pc = target; return; \}')
DISPATCH = r'(?:\w+_0x[0-9a-f]+\(rdram, ctx, rt\)|bozo_tail_call\(rdram, ctx, rt, 0x[0-9a-f]+u\));'
TAIL = re.compile(r'(?P<call>' + DISPATCH + r') return;\s*(?:' + DISPATCH + r')?\s*\Z')
CALL = re.compile(
    r'(?:\{ const uint32_t target = BZ_W\((?P<register>\d+)\); )?'
    r'BZ_D\(31\) = 0x(?P<resume>[0-9a-f]+)ull; (?P<delay>.*?)'
    r'(?P<transfer>if \(bozo::checkpoint\(rdram, ctx, rt, (?P<cycles>\d+), '
    r'(?(register)target|0x(?P<target>[0-9a-f]+)u)\)\) return; '
    r'(?(register)bozo_call_indirect\(rdram, ctx, rt, target\)|'
    r'(?:\w+_0x(?P=target)\(rdram, ctx, rt\)|bozo_call_indirect\(rdram, ctx, rt, 0x(?P=target)u\))); '
    r'if \(BOZO_UNLIKELY\(ctx->pc != 0x(?P=resume)u \|\| ctx->leaving\)\) return;(?(register) \})\nL_(?P=resume):;)')
RESUME = re.compile(r'        case 0x([0-9a-f]+)u: goto L_\1;\n')
BRANCH = re.compile(r'\{ const bool c = (BZ_D\(\d+\) (?:==|!=) BZ_D\(\d+\)|BZ_SD\(\d+\) (?:<=|>=|<|>) 0|'
                    r'!?bozo::fcond\(ctx\)); '
                    r'(.*?)if \(c\) \{ (.*?)goto L_([0-9a-f]+); \} \}')
REGISTER = re.compile(r'BZ_(S?[DW]|F)\((\d+)\)')
LOCAL_VALUE = re.compile(r'\bvalue\d+\b')
MEMORY = r'bozo::{}<(uint(?:8|16|32|64)_t)>\(rdram, ctx, rt, '
POINTER = r'(BZ_W\(\d+\)|\(BZ_W\(\d+\) \+ 0x[0-9a-f]+u\))'
LOAD = re.compile(MEMORY.format('load') + POINTER + r'\)')
STORE = re.compile(MEMORY.format('store') + r'(.+?), (.+)\)')
PARTIAL = re.compile(r'(?:BZ_D\((\d+)\) = )?bozo::([ls][wd][lr])\(rdram, ctx, rt, ' + POINTER + r', (BZ_D\(\d+\))\)')
QUAD = re.compile(r'bozo::(load|store)128\(rdram, ctx, rt, ' + POINTER + r', &BZ_(Q|VF)\((\d+)\)\)')
PACKED = re.compile(r'BZ_Q\((\d+)\) = bozo::mmi::(p(?:add[su]?[bhw]|sub[su]?[bhw]|max[hw]|min[hw]|'
                    r'ext[lu][bhw]|pac[bhw]|cpy[lu]d|and|or|nor|xor|ceq[bhw]|cgt[bhw]|s(?:ll|rl|ra)vw))'
                    r'\(BZ_Q\((\d+)\), BZ_Q\((\d+)\)\)')
PACKED_SHIFT = re.compile(r'BZ_Q\((\d+)\) = bozo::mmi::(ps(?:ll|rl|ra)[hw])\(BZ_Q\((\d+)\), (\d+)\)')
PACKED_UNARY = re.compile(r'BZ_Q\((\d+)\) = bozo::mmi::(pcpyh|pabsw|prot3w|pexcw|pexew)\(BZ_Q\((\d+)\)\)')
VECTOR = r'BZ_VF\((?:[0-9]|[12][0-9]|3[01])\)'
VECTOR_OUT = r'BZ_VF\((?:[1-9]|[12][0-9]|3[01])\)'
VECTOR_MASK = r'(?:[0-9]|1[0-5])'
VECTOR_LANE = VECTOR + r'\.u\[[0-3]\]'
VECTOR_RHS = rf'(?:{VECTOR}|bozo::vu0::bc\({VECTOR}, [0-3]\)|bozo::vu0::broadcast\(ctx->vu0_[qi]_bits\))'
VECTOR_OP = re.compile(
    rf'bozo::vu0::(?:(?:add|sub|mul)\(ctx, (?:ctx->vu0_acc|{VECTOR_OUT}), {VECTOR}, {VECTOR_RHS}, {VECTOR_MASK}|'
    rf'm(?:add|sub)\(ctx, (?:ctx->vu0_acc|{VECTOR_OUT}), ctx->vu0_acc, {VECTOR}, {VECTOR_RHS}, {VECTOR_MASK}|'
    rf'(?:move|abs|mr32)\({VECTOR_OUT}, {VECTOR}, {VECTOR_MASK}|'
    rf'(?:itof|ftoi)\({VECTOR_OUT}, {VECTOR}, {VECTOR_MASK}, (?:0|4|12|15)|'
    rf'(?:max|mini)\({VECTOR_OUT}, {VECTOR}, {VECTOR_RHS}, {VECTOR_MASK}|'
    rf'opmula\(ctx, ctx->vu0_acc, {VECTOR}, {VECTOR}|opmsub\(ctx, {VECTOR_OUT}, ctx->vu0_acc, {VECTOR}, {VECTOR})\)')
VECTOR_DIV = re.compile(rf'ctx->vu0_q_bits = bozo::vu0::(?:(?:div|rsqrt)\(ctx, {VECTOR_LANE}, {VECTOR_LANE}|'
                         rf'sqrt\(ctx, {VECTOR_LANE})\)')
VECTOR_COPY = re.compile(r'std::memcpy\(&BZ_(VF|Q)\((\d+)\), &BZ_(VF|Q)\((\d+)\), 16\)')
VECTOR_INT = re.compile(r'ctx->vi\[([1-9]|1[0-5])\] = BZ_W\(\d+\) & 0xFFFFu')
VECTOR_READ = re.compile(r'bozo::sx32\(bozo::vu0::readControl\(ctx, rt, (18|22)\)\)')
VECTOR_WRITE_I = re.compile(r'bozo::vu0::writeControl\(ctx, rt, 21, (BZ_W\(\d+\))\)')
VECTOR_CLIP = re.compile(
    rf'\{{ const uint32_t w = ({VECTOR})\.u\[3\] & 0x7FFFFFFFu; uint32_t c = 0; '
    rf'for \(int k = 0; k < 3; \+\+k\) \{{ const uint32_t v = ({VECTOR})\.u\[k\]; '
    r'if \(bozo::ps2f::lt\(w, v\)\) c \|= 1u << \(2 \* k\); '
    r'if \(bozo::ps2f::lt\(v, w \^ 0x80000000u\)\) c \|= 2u << \(2 \* k\); \} '
    r'ctx->vu0_clip_flags = \(\(ctx->vu0_clip_flags << 6\) \| c\) & 0xFFFFFFu; \}')
ASSIGN = re.compile(r'BZ_([DF])\((\d+)\) = (.+)')
MOVE = re.compile(r'if \((BZ_D\(\d+\)) (==|!=) 0\) BZ_D\((\d+)\) = (BZ_D\(\d+\))')
HILO = r'\(ctx->hi(1?), ctx->lo\1, BZ_W\(\d+\), BZ_W\(\d+\)\)'
PRODUCT = re.compile(r'bozo::(?:mult|madd)u?' + HILO)
DIVISION = re.compile(r'bozo::divu?' + HILO)
FLOAT_REG = r'BZ_F\(\d+\)'
FLOAT_PAIR = rf'{FLOAT_REG}, {FLOAT_REG}'
FLOAT_ARITHMETIC = re.compile(rf'bozo::f(?:(?:add|sub|mul|div|rsqrt)\(ctx, {FLOAT_PAIR}\)|'
                              rf'm(?:add|sub)\(ctx, ctx->facc, {FLOAT_PAIR}\)|sqrt\(ctx, {FLOAT_REG}\))')
FLOAT_ACCUMULATE = re.compile('ctx->facc = ' + FLOAT_ARITHMETIC.pattern)
FLOAT_VALUE = re.compile(rf'bozo::ps2f::(?:(?:fromInt|toInt)\({FLOAT_REG}\)|(?:min|max)\({FLOAT_PAIR}\))')
FLOAT_COMPARE = re.compile(rf'bozo::fcompare\(ctx, bozo::ps2f::(?:lt|le|eq)\({FLOAT_PAIR}\)\)')
PREDICATE = re.compile(r'(?:BZ_D\(\d+\) < (?:BZ_D\(\d+\)|0x[0-9a-f]+ull)|'
                       r'BZ_SD\(\d+\) < (?:BZ_SD\(\d+\)|-?\d+ll)) \? 1u : 0u')
VALUE = re.compile(r'(?:BZ_(?:S?[DW]|F)\(\d+\)|bozo::sx32|static_cast<(?:u?int(?:8|16|32|64)_t)>|'
                   r'0x[0-9a-fA-F]+u(?:ll)?|\d+u?|[ ()~&|^+\-]|<<|>>)+')
COLOUR_LERP = '3d0f3610658ffc11e4063943e994297cc1aa9fed7e5aeb2b7ee7283fbd2041d0'
MESH_LIGHTS = 'bd4fe8c088891d40a45320e980b62a89df14f86389c2337fb2a8de4378abad03'
HEAP_HEADERS = {
    '14f0a0': ('0d90c1bcbe42b2bcdbd66d45910cdef6e593ad71a77ffe83acd3eead06d47466', 0x4e4d3250),
    '14f0d8': ('b33c9361fabd40ebcb847368e615ef35312582d7f42a398329fe1dc7e0ec8ecc', 0x454d3250),
    '14f110': ('67873e95c2ae8544b0eaa13bdff6efdd95d8bc1de719a921406afc646294f794', 0x444d3250),
}
RING_OPERATIONS = {
    '1b5100': ('54eb4f4bfa4e54015da28e275720726c7c469acb41c149e37326a6d3286baf30', 'pushRing16'),
    '1b5130': ('e4519c1836b3aca2c753d52f4d859fc53690a9d1e726b03ffa9c3f73934079db', 'popRing16'),
}
HEAP_OPERATIONS = {
    '14f148': ('45c9281a979039f52a7cee32f15efd23b46648e97c1ba85835be3dd48dbde19e', 'unlinkHeapBlock'),
    '14f318': ('c9b2d98244a414de662c1367e7e3cff4d2c0ecd3aa674b4626af271c95f0050c', 'advanceHeapCursor'),
    '14f5d0': ('1b97b8184a17440f58e9de330479e5e0a055b6d5517bc5d95d41da25ed54bc40', 'resetHeap'),
}


def register(kind, index):
    if kind == 'Q':
        return f'cpu.r[{index}]'
    if kind == 'VF':
        return f'cpu.vu0_vf[{index}]'
    return f'cpu.fu[{index}]' if kind == 'F' else f'cpu.r[{index}].ud[0]'


class Unsupported(Exception):
    pass


DIRECT = re.compile(r'(?:BZ_W\((\d+)\)|\(BZ_W\((\d+)\) \+ (0x[0-9a-f]+)u\))')
ADD_IMMEDIATE = re.compile(r'bozo::sx32\(BZ_W\((\d+)\) \+ (0x[0-9a-f]+)u\)')
ADD_REGISTERS = re.compile(r'bozo::sx32\(BZ_W\((\d+)\) \+ BZ_W\((\d+)\)\)')
COPY = re.compile(r'BZ_D\((\d+)\)(?: \+ BZ_D\(0\))?')
OR_IMMEDIATE = re.compile(r'BZ_D\((\d+)\) \| (0x[0-9a-f]+)ull')


DATA = 0x467100
DATA_END = 0x6556c0
FRAME = 0x46e5c0
ALLOCATOR = 0x470fe0
SCRATCHPAD = 0x70000000
SCRATCHPAD_END = SCRATCHPAD + 0x4000

GLOBAL_NAMES = {
    0x46e5ce: 'finished', 0x46e5d1: 'inlineByte', 0x46e5db: 'noPackets', 0x46e5dc: 'overBudget',
    0x46e5dd: 'skipped', 0x46e608: 'frameNumber', 0x46e60c: 'finishCount',
    0x470ff0: 'heapCapacity', 0x470ff4: 'heapAllocated', 0x471000: 'heapUsed',
    0x471030: 'heapStatus', 0x471080: 'heapCursor',
    SCRATCHPAD + 0x24: 'shadowTask', SCRATCHPAD + 0x30: 'movieState',
    SCRATCHPAD + 0x2b0: 'scrollU', SCRATCHPAD + 0x2b4: 'scrollV', SCRATCHPAD + 0x1bfc: 'partFlags',
}


def binding(address):
    if SCRATCHPAD <= address < SCRATCHPAD_END:
        return f'Scratchpad<0x{address - SCRATCHPAD:x}u>'
    if FRAME <= address < FRAME + 0x50:
        return f'FrameField<0x{address - FRAME:x}u>'
    if ALLOCATOR <= address < ALLOCATOR + 0xb0:
        return f'HeapField<0x{address - ALLOCATOR:x}u>'
    if DATA <= address < DATA_END:
        return f'DataField<0x{address - DATA:x}u>'
    raise Unsupported


class Indexed(NamedTuple):
    base: int
    index: str


class Aligned(NamedTuple):
    source: int | str
    skew: int
    width: int


class ObjectView:
    def __init__(self, index, base):
        self.name = f'object{index}'
        self.base = base
        self.fields = []

    def use(self, line, displacement, size):
        offset = displacement
        if offset >= 0x80000000:
            offset -= 0x100000000
        self.fields.append((line, offset, size))
        return self.name + ', {offset}'

    def emit(self, lines):
        start = min(offset for _, offset, _ in self.fields)
        end = max(offset + size for _, offset, size in self.fields)
        if end - start > 0xffffffff:
            raise Unsupported
        if self.base is None:
            expression = f'memory.frame(cpu, {start}, 0x{end - start:x}u)'
        elif isinstance(self.base, int):
            expression = f'memory.record(cpu, {self.base}, {start}, 0x{end - start:x}u)'
        elif isinstance(self.base, Indexed):
            field = binding((self.base.base + start) & 0xffffffff)
            expression = f'memory.indexed<0x{end - start:x}u>(sc3::decomp::{field}{{}}, {self.base.index})'
        elif isinstance(self.base, Aligned):
            source, skew, width = self.base
            argument = f'cpu, {source}' if isinstance(source, int) else source
            expression = f'memory.aligned<{width}>({argument}, {skew}u, {start}, 0x{end - start:x}u)'
        else:
            expression = f'memory.record({self.base}, {start}, 0x{end - start:x}u)'
        for line, offset, _ in self.fields:
            lines[line] = lines[line].replace('{offset}', f'0x{offset - start:x}u')
        return self.fields[0][0], f'const auto {self.name} = {expression};'


class Leaf:
    def __init__(self, symbols, *, allow_link=False):
        self.symbols = symbols
        self.allow_link = allow_link
        self.pending = {}
        self.lines = []
        self.values = {}
        self.elidable = {}
        self.word_values = set()
        self.pointers = {}
        self.writebacks = {}
        self.stores = 0
        self.constants = {'0': 0}
        self.origins = {}
        self.views = {}

    def constant_word(self, expr):
        if re.fullmatch(r'0x[0-9a-f]+ull', expr):
            return int(expr[:-3], 16) & 0xffffffff
        copy = COPY.fullmatch(expr)
        if copy:
            return self.constants.get(copy[1])
        add = ADD_IMMEDIATE.fullmatch(expr)
        if add and add[1] in self.constants:
            return (self.constants[add[1]] + int(add[2], 16)) & 0xffffffff
        union = OR_IMMEDIATE.fullmatch(expr)
        if union and union[1] in self.constants:
            return (self.constants[union[1]] | int(union[2], 16)) & 0xffffffff
        return None

    def origin(self, reg):
        if reg in self.origins:
            return self.origins[reg]
        if reg != '0' and ('D', reg) not in self.values and ('Q', reg) not in self.values:
            return (None if reg == '29' else int(reg)), 0
        return self.value(f'BZ_W({reg})'), 0

    def split_field(self, expr, constant):
        if constant is None or not (DATA <= constant < DATA_END or SCRATCHPAD <= constant < SCRATCHPAD_END):
            return None
        add = ADD_IMMEDIATE.fullmatch(expr)
        if add and self.constants.get(add[1]) == (constant + 0x8000) & 0xffff0000:
            return binding(constant)
        copy = COPY.fullmatch(expr)
        if copy:
            return self.pointers.get(self.values.get(('D', copy[1])))
        union = OR_IMMEDIATE.fullmatch(expr)
        if union and self.values.get(('D', union[1])) in self.word_values and int(union[2], 16) <= 0xffff:
            if self.constants.get(union[1]) == constant & 0xffff0000:
                return binding(constant)
        return None

    def derived_pointer(self, expr):
        copy = COPY.fullmatch(expr)
        if copy:
            return self.origin(copy[1])
        add = ADD_IMMEDIATE.fullmatch(expr)
        if add:
            base, offset = self.origin(add[1])
            return base, (offset + int(add[2], 16)) & 0xffffffff
        pair = ADD_REGISTERS.fullmatch(expr)
        if pair:
            for base, index in (pair.groups(), pair.groups()[::-1]):
                value = self.constants.get(base)
                if value is not None and index not in self.constants:
                    return Indexed(value, self.value(f'BZ_W({index})')), 0
        return None

    def address(self, expr, width):
        return self.location(expr, int(width[4:-2]) // 8)[0]

    def location(self, expr, size, mask=0):
        direct = DIRECT.fullmatch(expr)
        if direct:
            reg, base, displacement = direct.groups()
            reg = reg or base
            displacement = int(displacement or '0', 16)
            value = self.constants.get(reg)
            if value is not None:
                addr = (value + displacement) & 0xffffffff
                lane = addr & mask
                addr &= ~mask
                if DATA <= addr < DATA_END or SCRATCHPAD <= addr < SCRATCHPAD_END:
                    if addr not in self.symbols and addr not in self.pending:
                        index = len(self.symbols) + len(self.pending)
                        self.pending[addr] = GLOBAL_NAMES.get(addr, f'field{index}')
                    name = self.symbols.get(addr) or self.pending[addr]
                    field = f'sc3::decomp::globals::{name}'
                    local = self.values.get(('D', reg))
                    if local in self.word_values:
                        if value == addr:
                            self.writebacks[local] = f'{field}.writeAddress(cpu, {reg});'
                        elif value == (addr + 0x8000) & 0xffff0000:
                            self.writebacks[local] = f'{field}.writeBase(cpu, {reg});'
                    return field, f'{lane}u'
            source, offset = self.origin(reg)
            if isinstance(source, Indexed):
                address = (source.base + offset + displacement) & 0xffffffff
                if mask or not (DATA <= address < DATA_END or SCRATCHPAD <= address < SCRATCHPAD_END):
                    source, offset = self.value(f'BZ_W({reg})'), 0
            displacement = (offset + displacement) & 0xffffffff
        else:
            source, displacement = self.value(expr), 0
        if mask:
            source = Aligned(29 if source is None else source, displacement & mask, mask + 1)
            displacement &= ~mask
        if source not in self.views:
            self.views[source] = ObjectView(len(self.views), source)
        view = self.views[source]
        return view.use(len(self.lines), displacement, size), f'{view.name}.lane' if mask else '0u'

    def write(self, kind, address, value, pointer=None):
        if self.stores == 128:
            raise Unsupported
        if pointer:
            self.lines.append(f'memory.writeAddress({address}, sc3::decomp::{pointer}{{}});')
        else:
            self.lines.append(f'memory.write<{kind}>({address}, {value});')
        self.stores += 1

    def operand(self, match):
        kind, index = match.groups()
        key = ('F' if kind == 'F' else 'D', index)
        value = self.values.get(key)
        if value is None:
            value = register(*key)
            if kind != 'F' and ('Q', index) in self.values:
                value = self.values['Q', index] + '.ud[0]'
        if key == ('D', '0'):
            value = '0ull'
        if kind == 'SW':
            return f'int32_t({value})'
        if kind == 'SD':
            return f'int64_t({value})'
        if key == ('D', '0') and kind == 'W':
            return '0u'
        return f'uint32_t({value})' if kind == 'W' else value

    def quad(self, index):
        full = self.values.get(('Q', index), register('Q', index))
        low = self.values.get(('D', index))
        if low is not None:
            return f'Gpr128{{{{{low}, {full}.ud[1]}}}}'
        return full

    def vector_operation(self, text):
        immediate = VECTOR_WRITE_I.fullmatch(text)
        if immediate:
            self.lines.append(f'cpu.vu0_i_bits = {self.value(immediate[1])};')
            return True
        copy = VECTOR_COPY.fullmatch(text)
        if copy:
            dest, index, source, reg = copy.groups()
            if dest == source or int(index) > 31 or int(reg) > 31:
                raise Unsupported
            if source == 'Q':
                value = self.quad(reg)
                kind = 'Vu0Vector'
            else:
                value = self.values.get(('VF', reg), register('VF', reg))
                kind = 'Gpr128'
            self.define(dest, index, f'std::bit_cast<{kind}>({value})')
            return True
        if VECTOR_INT.fullmatch(text):
            self.lines.append(self.operation(text) + ';')
            return True
        clip = VECTOR_CLIP.fullmatch(text)
        if clip:
            text = f'sc3::decomp::clipVector(cpu, {clip[2]}, {clip[1]})'
        elif not VECTOR_OP.fullmatch(text) and not VECTOR_DIV.fullmatch(text):
            return False

        def vector(match):
            index = match[1]
            target = register('VF', index)
            previous = self.values.pop(('VF', index), None)
            if previous is not None:
                self.lines.append(f'{target} = {previous};')
            return target

        operation = re.sub(r'BZ_VF\((\d+)\)', vector, text)
        self.lines.append(self.operation(operation) + ';')
        return True

    def wide_operation(self, text):
        unary = PACKED_UNARY.fullmatch(text)
        if unary:
            dest, op, source = unary.groups()
            self.define('Q', dest, f'bozo::mmi::{op}({self.quad(source)})')
            return True
        transfer = QUAD.fullmatch(text)
        if transfer:
            op, address, bank, index = transfer.groups()
            field, _ = self.location(address, 16, 15)
            kind = 'Gpr128' if bank == 'Q' else 'Vu0Vector'
            if op == 'load':
                self.define(bank, index, f'memory.read<{kind}>({field})')
            else:
                value = self.quad(index) if bank == 'Q' else self.values.get((bank, index), register(bank, index))
                self.write(kind, field, value)
            return True
        packed = PACKED.fullmatch(text)
        match = packed or PACKED_SHIFT.fullmatch(text)
        if not match:
            return False
        dest, op, left, right = match.groups()
        second = self.quad(right) if packed else right
        self.define('Q', dest, f'bozo::mmi::{op}({self.quad(left)}, {second})')
        return True

    def operation(self, expr):
        return REGISTER.sub(self.operand, expr.replace('(ctx, ', '(&cpu, ').replace('ctx->', 'cpu.'))

    def value(self, expr):
        control = VECTOR_READ.fullmatch(expr)
        if control:
            return 'bozo::sx32(cpu.vu0_clip_flags)' if control[1] == '18' else 'bozo::sx32(cpu.vu0_q_bits)'
        if FLOAT_ARITHMETIC.fullmatch(expr) or PRODUCT.fullmatch(expr) or re.fullmatch(r'ctx->(?:hi|lo)1?', expr):
            return self.operation(expr)
        if not VALUE.fullmatch(expr) and not PREDICATE.fullmatch(expr) and not FLOAT_VALUE.fullmatch(expr):
            raise Unsupported
        return REGISTER.sub(self.operand, expr)

    def statement(self, text):
        if self.wide_operation(text) or self.vector_operation(text):
            return
        partial = PARTIAL.fullmatch(text)
        if partial:
            dest, op, address, operand = partial.groups()
            if bool(dest) != op.startswith('l'):
                raise Unsupported
            size = 8 if op[1] == 'd' else 4
            kind = f'uint{size * 8}_t'
            field, lane = self.location(address, size, size - 1)
            word = f'memory.read<{kind}>({field})'
            merged = f'bozo::unaligned::{op}({word}, {lane}, {self.value(operand)})'
            if dest:
                self.define('D', dest, merged)
            else:
                self.write(kind, field, merged)
            return
        if any(pattern.fullmatch(text) for pattern in (DIVISION, PRODUCT, FLOAT_COMPARE, FLOAT_ACCUMULATE)):
            self.lines.append(self.operation(text) + ';')
            return
        move = MOVE.fullmatch(text)
        if move:
            test, op, dest, source = move.groups()
            previous = self.value(f'BZ_D({dest})')
            value = f'{self.value(test)} {op} 0 ? {self.value(source)} : {previous}'
            self.define('D', dest, value)
            return
        store = STORE.fullmatch(text)
        if store:
            kind, address, value = store.groups()
            word = re.fullmatch(r'BZ_W\((\d+)\)', value) if kind == 'uint32_t' else None
            pointer = self.pointers.get(self.values.get(('D', word[1]))) if word else None
            self.write(kind, self.address(address, kind), self.value(value), pointer)
            return
        assign = ASSIGN.fullmatch(text)
        if not assign:
            raise Unsupported
        kind, index, expr = assign.groups()
        constant = self.constant_word(expr) if kind == 'D' else None
        field = self.split_field(expr, constant)
        origin = self.derived_pointer(expr) if kind == 'D' and constant is None else None
        load = LOAD.search(expr)
        if load:
            width, address = load.groups()
            before, after = expr[:load.start()], expr[load.end():]
            read = f'memory.read<{width}>({self.address(address, width)})'
            expr = (self.value(before) if before else '') + read + (self.value(after) if after else '')
        else:
            expr = self.value(expr)
        self.define(kind, index, expr, constant, origin)
        if field or constant is not None and constant <= 0x7fffffff and (
                expr == f'0x{constant:x}ull' or expr.startswith('bozo::sx32(')):
            self.word_values.add(self.values[kind, index])
        if field:
            self.pointers[self.values[kind, index]] = field
            self.writebacks[self.values[kind, index]] = f'sc3::decomp::{field}{{}}.writeAddress(cpu, {index});'

    def define(self, kind, index, expr, constant=None, origin=None):
        if kind != 'F' and index == '0':
            raise Unsupported
        if kind in ('D', 'Q') and index == '31' and not self.allow_link:
            raise Unsupported
        name = f'value{len(self.lines)}'
        width = {'F': 'uint32_t', 'D': 'uint64_t', 'Q': 'Gpr128', 'VF': 'Vu0Vector'}[kind]
        self.lines.append(f'const {width} {name} = {expr};')
        if constant is not None or origin is not None:
            self.elidable[self.lines[-1]] = name
        if kind == 'Q':
            self.values.pop(('D', index), None)
        self.values[kind, index] = name
        if kind in ('D', 'Q'):
            self.origins.pop(index, None)
            if origin is not None:
                self.origins[index] = origin
            self.constants.pop(index, None)
            if constant is not None:
                self.constants[index] = constant

    def statements(self, lines):
        for line in lines:
            statement = line.strip()
            if statement in ('/* vnop */', '/* vwaitq: Q is ready at once */',
                             '/* no caches, no pipeline to drain */'):
                continue
            if VECTOR_CLIP.fullmatch(statement):
                self.vector_operation(statement)
                continue
            if not statement.endswith(';'):
                raise Unsupported
            self.statement(statement[:-1])

    def emit(self):
        bindings = [view.emit(self.lines) for view in self.views.values()]
        for line, declaration in reversed(bindings):
            self.lines.insert(line, declaration)
        self.symbols.update(self.pending)
        for key, name in self.values.items():
            self.lines.append(self.writebacks.get(name, f'{register(*key)} = {name};'))
        if self.elidable:
            live = set()
            kept = []
            for line in reversed(self.lines):
                name = self.elidable.get(line)
                if name and name not in live:
                    continue
                live.update(LOCAL_VALUE.findall(line))
                kept.append(line)
            self.lines = kept[::-1]
        return '\n'.join('    ' + line for line in self.lines)


JUMP = re.compile(r'(?:(.*?;) )?goto L_([0-9a-f]+);$')
TERMINAL = re.compile(r'(?P<call>' + DISPATCH + r') return;$')


def split_routes(lines):
    dispatch = {}
    raw = []
    for index, line in enumerate(lines):
        match = TERMINAL.search(line)
        if match:
            route = len(dispatch) + 1
            dispatch[index] = (route, match['call'])
            raw.append(line[:match.start()] + f'return {route}u;')
        else:
            raw.append(line)
    return dispatch, raw


def dispatch_cases(dispatch):
    return '\n'.join(f'    case {route}: {call} return;' for route, call in dispatch.values())


def guarded(address, prologue, lines, targets, symbols):
    dispatch, raw = split_routes(lines)
    if not dispatch:
        return None
    lifted = conditional(lines, targets, symbols, dispatch)
    reference = (prologue + indent('\n'.join(raw), '    ')).replace('return;', 'return 0u;')
    args = 'uint8_t *rdram, R5900Context *ctx, Runtime *rt, uint32_t entry'
    return f"""static uint64_t original_0x{address}({args})
{{{reference}
}}

static void leaf_0x{address}(sc3::decomp::Memory &memory, R5900Context &cpu)
{{
{lifted}
}}

static void body_0x{address}({args})
{{
    switch (sc3::decomp::runGuarded(0x{address}u, rdram, ctx, rt, entry, original_0x{address}, leaf_0x{address}))
    {{
{dispatch_cases(dispatch)}
    default: return;
    }}
}}"""


def branch_prefix(leaf, condition, delay):
    test = REGISTER.sub(leaf.operand, condition).replace('fcond(ctx)', 'fcond(&cpu)')
    leaf.lines.append(f'const bool taken = {test};')
    if delay:
        leaf.statements([delay])
    return leaf.emit()


class Crossing(Unsupported):
    pass


def conditional(lines, targets, symbols, dispatch=None, *, allow_link=False, link=None, follow=None):
    labels = {f'L_{target}:;': target for target in targets}
    positions = {labels[line]: i for i, line in enumerate(lines) if line in labels}
    if len(positions) != len(targets):
        raise Unsupported
    staged = symbols.copy()

    def block(previous):
        leaf = Leaf(staged, allow_link=allow_link or bool(dispatch))
        if previous is not None:
            leaf.constants = previous.constants.copy()
            leaf.stores = previous.stores
        return leaf

    def merge(joined, skipped):
        if skipped is not None:
            joined.constants = {k: v for k, v in joined.constants.items() if skipped.constants.get(k) == v}
            joined.stores = max(skipped.stores, joined.stores)
        return joined

    def forward():
        incoming = {}
        output = []
        current = block(None)

        def jump(index, target, state):
            position = positions.get(target, -1)
            if position <= index:
                raise Unsupported
            incoming[target] = merge(block(state), incoming.get(target))
            return f'goto path_{position};'

        def emit(state, end=''):
            code = state.emit()
            if code or end:
                output.append('    {\n' + indent(code + end, '    ') + '\n    }')

        for i, line in enumerate(lines):
            if line in labels:
                target = labels[line]
                if target not in incoming:
                    raise Unsupported
                if current is not None:
                    emit(current)
                current = merge(incoming.pop(target), current)
                output.append(f'    path_{i}:;')
                continue
            if current is None:
                raise Unsupported
            branch = BRANCH.fullmatch(line)
            direct = JUMP.fullmatch(line)
            early = RETURN.fullmatch(line)
            if branch:
                condition, delay, likely, target = (part.strip() for part in branch.groups())
                if delay and likely:
                    raise Unsupported
                head = branch_prefix(current, condition, delay)
                taken = block(current)
                if likely:
                    taken.statements([likely])
                edge = jump(i, target, taken)
                body = taken.emit() + '\n    ' + edge
                code = head + '\n    if (taken)\n    {\n' + indent(body, '    ') + '\n    }'
                output.append('    {\n' + indent(code, '    ') + '\n    }')
                current = block(current)
            elif direct:
                if direct[1]:
                    current.statements([direct[1]])
                emit(current, '\n    ' + jump(i, direct[2], current))
                current = None
            elif dispatch and i in dispatch:
                route, call = dispatch[i]
                delay = line[:-len(call + ' return;')].strip()
                if delay:
                    current.statements([delay])
                emit(current, f'\n    memory.transfer = {route}u;\n    return;')
                current = None
            elif early and not link:
                current.allow_link = False
                if early[1].strip():
                    current.statements([early[1]])
                emit(current, '\n    return;')
                current = None
            else:
                current.statements([line])
        if incoming:
            raise Unsupported
        if current is not None:
            emit(current)
        return '\n'.join(output), current

    def suffix(code, split, end, joined):
        if split < end:
            rest, joined = span(split + 1, end, joined)
            if rest:
                code.extend(['    {', indent(rest, '    '), '    }'])
        return '\n'.join(code), joined

    def span(start, end, previous):
        prefix = block(previous)
        branch = next((i for i in range(start, end) if lines[i].startswith('{ const bool c = ')), None)
        if branch is None:
            if dispatch and start < end and end - 1 in dispatch:
                route, call = dispatch[end - 1]
                prefix.statements(lines[start:end - 1])
                delay = lines[end - 1][:-len(call + ' return;')].strip()
                if delay:
                    prefix.statements([delay])
                return prefix.emit() + f'\n    memory.transfer = {route}u;\n    return;', None
            early = RETURN.fullmatch(lines[end - 1]) if start < end else None
            prefix.statements(lines[start:end - 1] if early else lines[start:end])
            if early:
                prefix.allow_link = False
                if early[1].strip():
                    prefix.statements([early[1]])
                return prefix.emit() + '\n    return;', None
            return prefix.emit(), prefix

        match = BRANCH.fullmatch(lines[branch])
        if not match:
            raise Unsupported
        condition, delay, likely, target = (part.strip() for part in match.groups())
        split = positions.get(target, -1)
        if split > end:
            raise Crossing
        if not branch < split <= end or (delay and likely):
            raise Unsupported
        prefix.statements(lines[start:branch])
        code = [branch_prefix(prefix, condition, delay)]
        jump = JUMP.fullmatch(lines[split - 1]) if branch + 1 < split else None
        if jump:
            join = positions.get(jump[2], -1)
            if join > end:
                raise Crossing
            if not split < join <= end:
                raise Unsupported
            left = block(prefix)
            left.statements(lines[branch + 1:split - 1])
            if jump[1]:
                left.statements([jump[1]])
            code.extend(['    if (!taken)\n    {', indent(left.emit(), '    '), '    }'])
            right = block(prefix)
            if likely:
                right.statements([likely])
            first = right.emit()
            alternate, reached = span(split + 1, join, right)
            code.append('    else\n    {')
            if first:
                code.extend([indent(first, '    '), '        {', indent(alternate, '        '), '        }'])
            else:
                code.append(indent(alternate, '    '))
            code.append('    }')
            return suffix(code, join, end, merge(left, reached))
        fallthrough, skipped = span(branch + 1, split, prefix)
        if fallthrough:
            code.extend(['    if (!taken)\n    {', indent(fallthrough, '    '), '    }'])
        joined = block(prefix)
        if likely:
            joined.statements([likely])
            guard = 'else' if fallthrough else 'if (taken)'
            code.extend([f'    {guard}\n    {{', indent(joined.emit(), '    '), '    }'])
        return suffix(code, split, end, merge(joined, skipped))

    try:
        code, reached = span(0, len(lines), None)
    except Crossing:
        staged = symbols.copy()
        code, reached = forward()
    if link or follow is not None:
        if not reached or any('return;' in line for line in lines):
            raise Unsupported
    if follow is not None:
        follow.stores = reached.stores
        follow.constants = reached.constants.copy()
    if link:
        setup = block(reached)
        prepare_link(setup, *link)
        code += '\n    {\n' + indent(setup.emit(), '    ') + '\n    }'
    symbols.update(staged)
    return code


def guarded_prefix(setup, guard, staged, *, bypass='1u'):
    branch = next((i for i, line in enumerate(setup) if line.strip().startswith('{ const bool c = ')), None)
    if branch is None:
        raise Unsupported
    match = BRANCH.fullmatch(setup[branch].strip())
    if not match or match[4] != guard:
        raise Unsupported
    condition, delay, likely = (part.strip() for part in match.groups()[:3])
    if delay and likely:
        raise Unsupported
    if 'fcond(ctx)' in condition and any(
            re.search(r'bozo::ps2f::eq\((BZ_F\(\d+\)), \1\)', line) for line in setup[:branch]):
        raise Unsupported
    head = Leaf(staged, allow_link=True)
    head.statements(setup[:branch])
    test = REGISTER.sub(head.operand, condition).replace('fcond(ctx)', 'fcond(&cpu)')
    head.lines.append(f'const bool skip = {test};')
    if delay:
        head.statements([delay])
    code = [head.emit(), '    if (skip)\n    {']
    if likely:
        taken = Leaf(staged, allow_link=True)
        taken.stores = head.stores
        taken.statements([likely])
        code.append(indent(taken.emit(), '        '))
    code.append(f'        memory.transfer = {bypass};\n        return;\n    }}')
    return '\n'.join(code), setup[branch + 1:], head.stores


def prepare_link(leaf, offset, delay, *, rejoin=False):
    base = 'memory.linkBase(cpu)' if rejoin else 'cpu.pc'
    leaf.define('D', '31', f'{base} + 0x{offset:x}u')
    if delay.strip():
        leaf.statements([delay])


def original_entries(raw, targets):
    labels = '\n'.join(f'        case 0x{target}u: goto L_{target};' for target in targets)
    return f"""if (entry)
    {{
        switch (entry)
        {{
{labels}
        default: bozo_resume_failed(rdram, ctx, rt, entry); return;
        }}
    }}
    {raw}"""


def block_name(address, index, *, original):
    if original:
        prefix = 'finish' if index else 'original'
    else:
        prefix = 'continuation' if index else 'leaf'
    suffix = f'_{index}' if index > 1 else ''
    return f'{prefix}_0x{address}{suffix}'


BACK_EDGE = re.compile(
    r'if \(bozo::checkpoint\(rdram, ctx, rt, ([1-9]\d*), 0x([0-9a-f]+)u\)\) return; goto L_\2;')


def loop_step(lines, label, staged, internal):
    branch = lines[-1]
    edge = BACK_EDGE.search(branch)
    if not edge or edge[2] != label:
        raise Unsupported
    match = BRANCH.fullmatch(branch.replace(edge[0], f'goto L_{label};'))
    if not match:
        raise Unsupported
    condition, delay, likely = (part.strip() for part in match.groups()[:3])
    if delay and likely:
        raise Unsupported
    step = Leaf(staged, allow_link=True)
    if internal:
        body = conditional(lines[:-1], internal, staged, allow_link=True, follow=step)
    else:
        step.statements(lines[:-1])
    test = REGISTER.sub(step.operand, condition).replace('fcond(ctx)', 'fcond(&cpu)')
    step.lines.append(f'const bool repeat = {test};')
    if delay:
        step.statements([delay])
    emitted = step.emit()
    if likely:
        slot = Leaf(staged, allow_link=True)
        slot.stores = step.stores
        slot.statements([likely])
        emitted += '\n    if (repeat)\n    {\n' + indent(slot.emit(), '    ') + '\n    }'
    original = '\n    '.join(lines[:-1] + [branch.replace(edge[0], 'return 1u;'), 'return 0u;'])
    if internal:
        original = original_entries(original, internal).replace('return;', 'return 0u;')
        emitted = '    {\n' + indent(body, '    ') + '\n    }\n' + emitted
    return original, emitted + '\n    memory.transfer = repeat;', edge[1]


def lift_loop(address, prologue, code, targets, symbols):
    if not targets or code.count('bozo::checkpoint(') != 1:
        return None
    label = targets[0]
    lines = [line.strip() for line in code.splitlines()]
    if re.fullmatch(DISPATCH, lines[-1]):
        lines.pop()
    ret = RETURN.fullmatch(lines[-1]) if lines else None
    if not ret or f'L_{label}:;' not in lines:
        return None
    start = lines.index(f'L_{label}:;')
    end = next(i for i, line in enumerate(lines) if 'bozo::checkpoint(' in line)
    if end <= start:
        return None
    internal = [target for target in targets[1:] if f'L_{target}:;' in lines[start + 1:end]]
    guard = targets[-1] if len(targets) > len(internal) + 1 else None
    if targets != [label, *internal] + ([guard] if guard else []):
        return None
    if guard and lines[end + 1] != f'L_{guard}:;':
        return None
    staged = symbols.copy()
    try:
        setup = Leaf(staged, allow_link=True)
        initial = lines[:start]
        if guard:
            skip, initial, setup.stores = guarded_prefix(initial, guard, staged)
        setup.statements(initial)
        prefix = setup.emit()
        if guard:
            prefix = skip + '\n    {\n' + indent(prefix, '    ') + '\n    }'
        raw, step, cycles = loop_step(lines[start + 1:end + 1], label, staged, internal)
        if guard:
            end += 1
        finish = Leaf(staged, allow_link=True)
        finish.statements(lines[end + 1:-1])
        finish.allow_link = False
        if ret[1].strip():
            finish.statements([ret[1]])
        suffix = finish.emit()
    except Unsupported:
        return None
    symbols.update(staged)
    before = '\n    '.join(lines[:start])
    after = '\n    '.join(lines[end + 1:])
    args = 'uint8_t *rdram, R5900Context *ctx, Runtime *rt, uint32_t entry'
    native = 'sc3::decomp::Memory &memory, R5900Context &cpu'
    invoke = f'0x{address}u, rdram, ctx, rt, 0'
    step_invoke = invoke
    step_entry = reset = ''
    if internal:
        for target in internal:
            prologue = prologue.replace(f'goto L_{target};', 'goto step_entry;')
        step_invoke = f'0x{address}u, rdram, ctx, rt, entry'
        step_entry = '    entry = 0;\nstep_entry:;\n'
        reset = '        entry = 0;\n'
    setup_call = f'{invoke}, original_0x{address}, leaf_0x{address}, sc3::decomp::Exit::Continue, &bindings'
    if guard:
        before = before.replace(f'goto L_{guard};', 'return 1u;') + '\n    return 0u;'
        enter = f'if (sc3::decomp::runGuarded({setup_call})) goto L_{guard};'
        cleanup = f'L_{guard}:;\n'
    else:
        enter = f'sc3::decomp::run({setup_call});'
        cleanup = ''
    return 'loop', f"""static {'uint64_t' if guard else 'void'} original_0x{address}({args})
{{
    {before}
}}

static void leaf_0x{address}({native})
{{
{prefix}
}}

static uint64_t originalStep_0x{address}({args})
{{
    {raw}
}}

static void step_0x{address}({native})
{{
{step}
}}

static void finish_0x{address}({args})
{{
    {after}
}}

static void continuation_0x{address}({native})
{{
{suffix}
}}

static void body_0x{address}({args})
{{
    sc3::decomp::Memory::Bindings bindings;{prologue}
    {enter}
L_{label}:;
{step_entry}    while (sc3::decomp::runGuarded({step_invoke}, originalStep_0x{address}, step_0x{address}, sc3::decomp::Exit::Continue, &bindings))
    {{
{reset}        if (bozo::checkpoint(rdram, ctx, rt, {cycles}, 0x{label}u)) return;
    }}
{cleanup}    sc3::decomp::run({invoke}, finish_0x{address}, continuation_0x{address}, sc3::decomp::Exit::Return, &bindings);
}}"""


def lift_call(address, prologue, code, targets, symbols):
    calls = list(CALL.finditer(code))
    resumes = [call['resume'] for call in calls]
    if not calls or [target for target in targets if target in resumes] != resumes:
        return None
    final = code[calls[-1].end():].strip()
    internal = targets[targets.index(resumes[-1]) + 1:]
    guard = None
    guarded_blocks = set()
    if len(internal) <= 1:
        target = internal[0] if internal else resumes[-1]
        for jump in re.finditer(f'goto L_{target};', code[:calls[-1].start()]):
            guard = target
            guarded_blocks.add(sum(call.end() <= jump.start() for call in calls))
    dispatch = {}
    rejoin = None
    if not guard and targets == resumes:
        for i, call in enumerate(calls[:-1]):
            start = calls[i - 1].end() if i else 0
            if f'goto L_{resumes[i]};' in code[start:call.start()]:
                guard = resumes[i]
                guarded_blocks.add(i)
                rejoin = i + 1
                break
    tail = TAIL.search(final) if not internal else None
    if tail and guard:
        return None
    if tail:
        finish = final[:tail.start()].strip().splitlines()
        ret = None
    else:
        finish = final.splitlines()
        if finish and re.fullmatch(DISPATCH, finish[-1].strip()):
            finish.pop()
        ret = RETURN.fullmatch(finish[-1].strip()) if finish else None
        if ret:
            finish.pop()
        elif not (internal and not guard and finish and TERMINAL.search(finish[-1].strip())):
            return None
    if not finish:
        return None
    staged = symbols.copy()
    blocks = []
    start, pc, first = 0, int(address, 16), 0
    try:
        for call in calls:
            setup = code[start:call.start()].strip()
            resume = int(call['resume'], 16)
            offset = resume - pc
            if (not start and not setup) or offset <= 0 or offset % 4:
                return None
            stop = targets.index(call['resume'])
            local = targets[first:stop]
            first = stop + 1
            lines = setup.splitlines()
            raw = code[start:call.start('transfer')].strip()
            transfer = call['transfer']
            register = call['register']
            guarded_setup = len(blocks) in guarded_blocks
            if register and (local or int(register) > 31):
                return None
            if local:
                lifted = conditional([line.strip() for line in lines], local, staged, allow_link=True,
                                     link=(offset, call['delay']))
                raw = original_entries(raw, local)
                index = len(blocks)
                helper = block_name(address, index, original=True)
                for target in local:
                    prologue = prologue.replace(f'goto L_{target};',
                                                f'{helper}(rdram, ctx, rt, entry); goto checkpoint_{index};')
                transfer = f'checkpoint_{index}:;\n    ' + transfer
            else:
                before = Leaf(staged, allow_link=True)
                prefix = None
                if guarded_setup:
                    prefix, lines, before.stores = guarded_prefix(lines, guard, staged, bypass='sc3::decomp::skipCall')
                before.statements(lines)
                if register:
                    destination = before.value(f'BZ_W({register})')
                    before.lines.append(f'memory.transfer = {destination};')
                    raw += ' return target; }'
                prepare_link(before, offset, call['delay'], rejoin=len(blocks) == rejoin)
                lifted = before.emit()
                if prefix:
                    raw = raw.replace(f'goto L_{guard};', 'return sc3::decomp::skipCall;')
                    if not register:
                        raw += '\n    return 0u;'
                    lifted = prefix + '\n    {\n' + indent(lifted, '    ') + '\n    }'
            blocks.append((raw, lifted, transfer))
            start, pc = call.end(), resume
        if guard and internal:
            location = next((i for i, line in enumerate(finish) if line.strip() == f'L_{guard}:;'), None)
            if not location or location + 1 == len(finish):
                return None
            last = Leaf(staged, allow_link=True)
            last.statements(finish[:location])
            blocks.append(('\n'.join(finish[:location]), last.emit(), f'L_{guard}:;'))
            finish = finish[location + 1:]
        if internal and not guard:
            if ret:
                finish.append('    ' + ret[0])
            lines = [line.strip() for line in finish]
            dispatch, raw = split_routes(lines)
            lifted = conditional(lines, internal, staged, dispatch, allow_link=True)
            helper = block_name(address, len(calls), original=True)
            resume = 'goto dispatch;' if dispatch else f'return {helper}(rdram, ctx, rt, entry);'
            for target in internal:
                jump = f'goto L_{target};'
                prologue = prologue.replace(jump, resume)
            if dispatch:
                finish = [raw[0], *('    ' + line for line in raw[1:])]
            finish[0] = original_entries(finish[0], internal)
            if dispatch:
                finish = [line.replace('return;', 'return 0u;') for line in finish]
        else:
            after = Leaf(staged, allow_link=True)
            after.statements(finish)
            after.allow_link = False
            if ret:
                if ret[1].strip():
                    after.statements([ret[1]])
                finish.append('    ' + ret[0])
            lifted = after.emit()
        blocks.append(('\n'.join(finish), lifted, tail['call'] if tail else None))
    except Unsupported:
        return None
    symbols.update(staged)
    args = 'uint8_t *rdram, R5900Context *ctx, Runtime *rt, uint32_t entry'
    helpers = []
    bypass = f'goto L_{guard};'
    if rejoin:
        base = resumes[rejoin - 2] if rejoin > 1 else address
        distance = int(guard, 16) - int(base, 16)
        bypass = f'{{ bindings.skippedBytes = 0x{distance:x}u; goto L_{guard}; }}'
    driver = [f'static void body_0x{address}({args})\n{{\n    sc3::decomp::Memory::Bindings bindings;{prologue}']
    for i, (raw, lifted, transfer) in enumerate(blocks):
        original = block_name(address, i, original=True)
        replacement = block_name(address, i, original=False)
        indirect = i < len(calls) and calls[i]['register']
        routes = dispatch and i == len(calls)
        result = 'uint64_t' if indirect or i in guarded_blocks or routes else 'void'
        helpers.append(f"""static {result} {original}({args})
{{
    {raw}
}}

static void {replacement}(sc3::decomp::Memory &memory, R5900Context &cpu)
{{
{lifted}
}}
""")
        if routes:
            driver.append(f"""    entry = 0;
dispatch:;
    switch (sc3::decomp::runGuarded(0x{address}u, rdram, ctx, rt, entry, {original}, {replacement}, sc3::decomp::Exit::Dispatch, &bindings))
    {{
{dispatch_cases(dispatch)}
    default: return;
    }}""")
            continue
        if indirect:
            driver.append('    {')
            driver.append(f'        const auto destination = sc3::decomp::runGuarded(0x{address}u, rdram, ctx, rt, 0, '
                          f'{original}, {replacement}, sc3::decomp::Exit::Continue, &bindings);')
            if i in guarded_blocks:
                driver.append(f'        if (destination == sc3::decomp::skipCall) {bypass}')
            driver.append('        const auto target = static_cast<uint32_t>(destination);')
            driver.append('        ' + transfer)
            continue
        if i in guarded_blocks:
            driver.append(f'    if (sc3::decomp::runGuarded(0x{address}u, rdram, ctx, rt, 0, {original}, '
                          f'{replacement}, sc3::decomp::Exit::Continue, &bindings)) {bypass}')
            driver.append('    ' + transfer)
            continue
        exit_kind = 'Continue' if transfer else 'Return'
        driver.append(f'    sc3::decomp::run(0x{address}u, rdram, ctx, rt, 0, {original}, {replacement}, '
                      f'sc3::decomp::Exit::{exit_kind}, &bindings);')
        if transfer:
            driver.append('    ' + transfer)
    kind = 'call-dispatch' if dispatch else 'call-guard' if guard else 'call-tail' if tail else 'call'
    if rejoin:
        kind = 'call-rejoin'
    return kind, '\n'.join(helpers + driver + ['}'])


def lift(address, body, symbols=None):
    if address == '10af28' and hashlib.sha256(' '.join(body.split()).encode()).hexdigest() == MESH_LIGHTS:
        return 'mesh-lights', '    sc3::decomp::copyMeshLights(memory, cpu);'
    if address in RING_OPERATIONS:
        expected, function = RING_OPERATIONS[address]
        if hashlib.sha256(' '.join(body.split()).encode()).hexdigest() == expected:
            return 'ring-operation', f'    sc3::decomp::{function}(memory, cpu);'
    if address in HEAP_OPERATIONS:
        expected, function = HEAP_OPERATIONS[address]
        if hashlib.sha256(' '.join(body.split()).encode()).hexdigest() == expected:
            return 'heap-operation', f'    sc3::decomp::{function}(memory, cpu);'
    if address in HEAP_HEADERS:
        expected, tag = HEAP_HEADERS[address]
        if hashlib.sha256(' '.join(body.split()).encode()).hexdigest() == expected:
            return 'heap-header', f'    sc3::decomp::heapHeader(memory, cpu, 0x{tag:x}u);'
    prologue = f"""
    ctx->pc = entry ? entry : 0x{address}u;
    if (BOZO_UNLIKELY(entry != 0))
    {{
        switch (entry)
        {{
        case 0x{address}u: break;
        default: bozo_resume_failed(rdram, ctx, rt, entry); return;
        }}
    }}
"""
    targets = []
    if not body.startswith(prologue):
        resumes = list(RESUME.finditer(body))
        targets = [match[1] for match in resumes]
        if not targets or len(targets) > 16 or body.count('const bool c = ') > 32:
            return 'other-entry', None
        cases = ''.join(match[0] for match in resumes)
        prologue = prologue.replace('        case ', cases + '        case ')
        if not body.startswith(prologue):
            return 'other-entry', None
    code = body[len(prologue):].strip()
    if address == '102fa0' and hashlib.sha256(' '.join(code.split()).encode()).hexdigest() == COLOUR_LERP:
        return 'colour-lerp', 'sc3::decomp::colourLerp'
    if 'bozo_syscall(' in code:
        return 'syscall', None
    if '0x10000000ull;' in code:
        return 'device-base', None
    if symbols is None:
        symbols = {}
    if 'bozo::checkpoint(' in code:
        lifted = lift_loop(address, prologue, code, targets, symbols) or lift_call(
            address, prologue, code, targets, symbols)
        if not lifted:
            return 'checkpoint', None
        return lifted
    tail = TAIL.search(code) if not targets else None
    if tail:
        setup = code[:tail.start()].strip()
        if not setup:
            return 'control-flow', None
        leaf = Leaf(symbols, allow_link=True)
        try:
            leaf.statements(setup.splitlines())
            return 'tail', leaf.emit()
        except Unsupported:
            return 'unsupported', None
    lines = code.splitlines()
    if lines and re.fullmatch(DISPATCH, lines[-1].strip()):
        lines.pop()
    ret = RETURN.fullmatch(lines[-1].strip()) if lines else None
    statements = [line.strip() for line in lines]
    if targets and statements and (ret or TERMINAL.search(statements[-1])):
        try:
            choice = guarded(address, prologue, statements, targets, symbols)
            if choice:
                return 'guarded', choice
        except Unsupported:
            return 'unsupported', None
    if not ret:
        return 'control-flow', None
    statements.pop()
    if ret[1].strip():
        statements.append(ret[1].strip())
    if not statements:
        return 'empty', None
    try:
        if targets:
            return 'conditional', conditional(statements, targets, symbols)
        leaf = Leaf(symbols)
        leaf.statements(statements)
        return 'leaf', leaf.emit()
    except Unsupported:
        return 'unsupported', None


def convert(source, ranges, externals, report, symbols):
    def replace(match):
        address, body = match.groups()
        start = int(address, 16)
        if start not in ranges or start in report:
            raise ValueError(f'unexpected or duplicate body 0x{address}')
        kind, code = ('external', None) if start in externals else lift(address, body, symbols)
        report[start] = kind
        if not code:
            return match[0]
        if kind in ('call', 'call-tail', 'call-guard', 'call-rejoin', 'call-dispatch', 'guarded', 'loop'):
            return code
        original = match[0].replace('void body_', 'void original_', 1)
        function = ''
        continuation = ''
        if kind == 'tail':
            tail = TAIL.search(body)
            original = original[:original.index('{') + 1] + body[:tail.start()].rstrip() + '\n}'
            continuation = f"""
    if (!entry || entry == 0x{address}u)
        {tail['call']}"""
        if kind in ('leaf', 'tail', 'conditional', 'heap-header', 'heap-operation', 'ring-operation', 'mesh-lights'):
            function = f"""
static void leaf_0x{address}(sc3::decomp::Memory &memory, R5900Context &cpu)
{{
{code}
}}
"""
            code = f'leaf_0x{address}'
            if kind == 'tail':
                code += ', sc3::decomp::Exit::Tail'
        return f"""{original}
{function}
static void body_0x{address}(uint8_t *rdram, R5900Context *ctx, Runtime *rt, uint32_t entry)
{{
    sc3::decomp::run(0x{address}u, rdram, ctx, rt, entry, original_0x{address}, {code});{continuation}
}}"""

    return '#include <bit>\n#include "sc3_globals.h"\n' + BODY.sub(replace, source)


def generate(folder, out, sources):
    table = (folder / 'sc3_table.cpp').read_text(encoding='utf-8')
    ranges = {int(a, 16): int(b, 16) for a, b in RANGE.findall(table)}
    if not ranges or table.count(', resume_0x') != len(ranges):
        raise ValueError('incomplete BozoEngine resume table')
    externals = {int(x, 16) for x in re.findall(r'\{0x([0-9a-f]+)u, \d+u\}', table)}
    report = {}
    symbols = {}
    out.mkdir(parents=True, exist_ok=True)
    for path in sources:
        result = convert(path.read_text(encoding='utf-8'), ranges, externals, report, symbols)
        (out / path.name).write_text(result, encoding='utf-8')
    if report.keys() != ranges.keys():
        raise ValueError(f'missing bodies: {len(ranges.keys() - report.keys())}')
    header = ['#pragma once', '#include "sc3_decomp.h"', '', 'namespace sc3::decomp::globals', '{']
    for address, name in symbols.items():
        header.append(f'    inline constexpr {binding(address)} {name}{{}};')
    header.append('}')
    (out / 'sc3_globals.h').write_text('\n'.join(header) + '\n', encoding='utf-8')
    lines = [f'0x{a:08x} 0x{ranges[a]:08x} {report[a]}\n' for a in sorted(report)]
    (out / 'coverage.txt').write_text(''.join(lines), encoding='utf-8')
    print(f'SC3 decomp: {len(report)} bodies, {dict(Counter(report.values()))}')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('folder', type=Path)
    parser.add_argument('out', type=Path)
    parser.add_argument('sources', type=Path, nargs='+')
    args = parser.parse_args()
    generate(args.folder, args.out, args.sources)
