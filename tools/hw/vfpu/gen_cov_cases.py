#!/usr/bin/env python3
"""Generate hardware cases covering the VFPU encodings used by the EBOOT
.text census, with emphasis on game-used prefix/conversion forms, vfad, and
scalar/partial memory lowering."""
import os
import struct
import subprocess
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
PSPDIR = os.environ.get('RELEAN_PSPDEV', os.path.expanduser('~/pspdev'))
PSPGCC = PSPDIR + '/bin/psp-gcc'
PSPOBJCOPY = PSPDIR + '/bin/psp-objcopy'
OUT = os.path.join(ROOT, 'tools/hw/vfpu/cases/vfpu_cov.txt')
ZERO_GPR = ','.join(['0'] * 32)
ZERO_FPR = ','.join(['0'] * 32)


def assemble(seq):
    with tempfile.TemporaryDirectory() as td:
        s = td + '/a.s'
        o = td + '/a.o'
        b = td + '/a.bin'
        open(s, 'w').write('.set noreorder\n' + '\n'.join(seq) + '\n')
        subprocess.check_call([PSPGCC, '-c', '-x', 'assembler', s, '-o', o])
        subprocess.check_call([PSPOBJCOPY, '-O', 'binary', '-j', '.text', o, b])
        d = open(b, 'rb').read()
        assert len(d) % 4 == 0
        return [d[i] | (d[i + 1] << 8) | (d[i + 2] << 16) | (d[i + 3] << 24)
                for i in range(0, len(d), 4)]


def fbits(vals):
    return [struct.unpack('<I', struct.pack('<f', v))[0] for v in vals]


def pattern(i):
    return (i * 37 + 11) & 0xff


def memhex(inputs):
    if not inputs:
        return '-'
    end = max(off + len(data) for off, data in inputs.items())
    buf = bytearray(pattern(i) for i in range(end))
    for off, data in inputs.items():
        buf[off:off + len(data)] = data
    return buf.hex()


def put_u32(inputs, off, value):
    inputs[off] = struct.pack('<I', value & 0xffffffff)


def add_case(lines, name, seq, inputs):
    words = assemble(seq)
    assert len(words) <= 94, (name, len(words))
    lines.append('%s:n:%d:%s:%s:0:0:0:%s:%s' % (
        name, len(words), ZERO_GPR, ZERO_FPR, memhex(inputs),
        ','.join('%08x' % w for w in words)))


# ---- storage/register mapping mirrors runtime/vfpu/vfpu.hpp ----
def scalar_index(field):
    return 4 * (field & 31) + ((field >> 5) & 3)


def vector_lane_index(field, length, lane):
    if length == 1:
        return scalar_index(field)
    mtx = (field >> 2) & 7
    col = field & 3
    transpose = ((field >> 5) & 1) != 0
    row = ((field >> 6) & 1) if length == 3 else ((field >> 5) & 2)
    if transpose:
        return mtx * 16 + col + (((row + lane) & 3) * 4)
    return mtx * 16 + col * 4 + ((row + lane) & 3)


def field_from_storage(k):
    return ((k >> 2) & 0x1f) | ((k & 3) << 5)


def lv_s_word(k, off, base=16):
    f = field_from_storage(k)
    return ((0x32 << 26) | ((base & 31) << 21) | ((f & 0x1f) << 16) |
            (((f >> 5) & 3) << 0) | (off & 0xfffc))


def sv_s_word(k, off, base=17):
    f = field_from_storage(k)
    return ((0x3a << 26) | ((base & 31) << 21) | ((f & 0x1f) << 16) |
            (((f >> 5) & 3) << 0) | (off & 0xfffc))


def svl_word(field, off, base=17, right=False):
    return ((0x3d << 26) | ((base & 31) << 21) | ((field & 0x1f) << 16) |
            (((field >> 5) & 1) << 0) | ((1 if right else 0) << 1) |
            (off & 0xfffc))


def decode_vec(word):
    vd = word & 0x7f
    vs = (word >> 8) & 0x7f
    vc0 = (word >> 7) & 1
    vc1 = (word >> 15) & 1
    length = (vc0 | (vc1 << 1)) + 1
    return vd, vs, length


def candidate_storages(vd, length):
    s = {scalar_index(vd)}
    for l in (length, 4):
        for lane in range(l):
            s.add(vector_lane_index(vd, l, lane))
    return sorted(s)


def raw_op_blocks(name, blocks, lines):
    """blocks: list of (word, [source lane words]).  Initialises candidate
    destinations to a sentinel, source lanes, runs the raw word, and stores
    every candidate destination lane.  This captures scalar/vector destination
    semantics without encoding assumptions about the operation result."""
    seq = []
    inputs = {}
    for bi, (word, src_vals) in enumerate(blocks):
        vd, vs, length = decode_vec(word)
        src_k = []
        if length == 1:
            src_k = [scalar_index(vs)]
        else:
            src_k = [vector_lane_index(vs, length, lane) for lane in range(length)]
        cands = candidate_storages(vd, length)
        inbase = bi * 64
        outbase = bi * 64
        sentinel = 0xDEADBEEF
        put_u32(inputs, inbase + 0, sentinel)
        for lane, val in enumerate(src_vals):
            put_u32(inputs, inbase + 4 + 4 * lane, val)
        for k in cands:
            seq.append('.word 0x%08x' % lv_s_word(k, inbase))
        for lane, k in enumerate(src_k[:len(src_vals)]):
            seq.append('.word 0x%08x' % lv_s_word(k, inbase + 4 + 4 * lane))
        seq.append('.word 0x%08x' % word)
        for j, k in enumerate(cands):
            off = outbase + 4 * j
            assert off < 256
            seq.append('.word 0x%08x' % sv_s_word(k, off))
    add_case(lines, name, seq, inputs)


# ---- game-used prefixes (distinct raw words from the EBOOT .text census) ----
PREFIX_GAME = [
    0xdc0000ff, 0xdc000fe4, 0xdc0000c6, 0xdc0000d8, 0xdc001058,
    0xdc0020b0, 0xdc0200e4, 0xdc009004, 0xdc00a010, 0xdc00c001,
    0xdc01c004, 0xdc029010, 0xdc04a001, 0xdc000000, 0xdc0a00e4,
    0xdd0000e0, 0xdd0000e5, 0xdd0000e1, 0xdd0000c6, 0xdd0000d8,
    0xdd0010bc, 0xdd002001, 0xdd000044, 0xdd0000ff, 0xdd00c004,
    0xdd0700ff, 0xdd0000ee, 0xdd0f00ff,
    0xde000500, 0xde000a00,
]


def prefix_cases(lines):
    vals0 = fbits([1.5, -2.25, 3.0, -4.5])
    vals1 = fbits([0.25, 0.5, -1.25, 2.75])
    vals2 = fbits([100.0, -100.0, 0.5, 2.0])
    inputs = {}
    for i, v in enumerate(vals0 + vals1 + vals2):
        put_u32(inputs, 4 * i, v)
    for ci in range(2):
        group = PREFIX_GAME[ci * 15:(ci + 1) * 15]
        seq = ['lv.q C000, 0($s0)', 'lv.q C010, 16($s0)', 'lv.q C030, 32($s0)']
        for j, p in enumerate(group):
            seq += ['vmov.q C020, C030', '.word 0x%08x' % p,
                    'vadd.q C020, C000, C010', 'sv.q C020, %d($s1)' % (16 * j)]
        add_case(lines, 'pfx_game_%d' % ci, seq, inputs)
    # shorter vector lengths (p/t) and a vpfxs+vpfxt pair; also vflush prefix use
    seq = ['lv.q C000, 0($s0)', 'lv.q C010, 16($s0)', 'lv.q C030, 32($s0)',
           'vmov.q C020, C030', '.word 0xdc0000ff', 'vadd.p C020, C000, C010',
           'sv.q C020, 0($s1)',
           'vmov.q C020, C030', '.word 0xde000500', 'vadd.p C020, C000, C010',
           'sv.q C020, 16($s1)',
           'vmov.q C020, C030', '.word 0xde000a00', 'vadd.t C020, C000, C010',
           'sv.q C020, 32($s1)',
           'vmov.q C020, C030', '.word 0xdc000fe4', '.word 0xdd0010bc',
           'vadd.q C020, C000, C010', 'sv.q C020, 48($s1)',
           'vmov.q C020, C030', '.word 0xdc0000ff', '.word 0xffff040d',
           'vadd.q C020, C000, C010', 'sv.q C020, 64($s1)']
    add_case(lines, 'pfx_short', seq, inputs)


# ---- game-used conversion words ----
def conversion_cases(lines):
    # vuc2i: only .s form in game; test packed bytes and float bit patterns
    w_vuc2i = 0xd0380100
    raw_op_blocks('conv_vuc2i', [
        (w_vuc2i, [0x04030201]),
        (w_vuc2i, [0x80ff7f00]),
        (w_vuc2i, [0x3f800000]),
    ], lines)

    # vs2i.p in game; packed signed/unsigned 16-bit pairs
    w_vs2i = 0xd03b0281
    raw_op_blocks('conv_vs2i', [
        (w_vs2i, [0x00010002, 0x7fff8000]),
        (w_vs2i, [0xffff0000, 0x80008000]),
    ], lines)

    # vi2uc/vi2c/vi2s.q in game; floats and integers / edge packed values
    w_vi2uc = 0xd03c8080
    raw_op_blocks('conv_vi2uc', [
        (w_vi2uc, fbits([0.0, 0.5, 1.0, -1.0])),
        (w_vi2uc, [0x00000000, 0x007fffff, 0x00800000, 0x7f800000]),
    ], lines)
    w_vi2c = 0xd03d8080
    raw_op_blocks('conv_vi2c', [
        (w_vi2c, fbits([0.0, 0.5, 1.0, -1.0])),
        (w_vi2c, [0x7fffffff, 0x80000000, 0x00ffffff, 0xff000000]),
    ], lines)
    w_vi2s = 0xd03f8181
    raw_op_blocks('conv_vi2s', [
        (w_vi2s, fbits([0.0, 0.5, 1.0, -1.0])),
        (w_vi2s, [0x0000ffff, 0xffff0000, 0x7fff8000, 0x80007fff]),
    ], lines)

    # vf2in: q, scale 16 and 23 used by game
    w_vf2in16 = 0xd2108191
    raw_op_blocks('conv_vf2in16', [
        (w_vf2in16, fbits([1.5, -1.5, 0.25, -0.25])),
        (w_vf2in16, fbits([0.5, 2.5, 30000.0, -30000.0])),
    ], lines)
    w_vf2in23 = 0xd2178181
    raw_op_blocks('conv_vf2in23', [
        (w_vf2in23, fbits([1.5, -1.5, 0.5, -0.5])),
        (w_vf2in23, fbits([1.0, -1.0, 0.0000001, -0.0000001])),
    ], lines)

    # vf2iz: s/p scale 0, q scale 23 and 31
    raw_op_blocks('conv_vf2iz_sp', [
        (0xd2202828, fbits([2.5])),
        (0xd22040c0, fbits([2.5, -2.5])),
    ], lines)
    raw_op_blocks('conv_vf2iz_q', [
        (0xd2378080, fbits([1.5, -1.5, 0.5, -0.5])),
        (0xd23f8081, fbits([0.25, -0.25, 0.5, -0.5])),
    ], lines)

    # vi2f: s/p/t/q scale 0 and q scale 31
    raw_op_blocks('conv_vi2f_sp', [
        (0xd2802828, [0x01000003]),
        (0xd28040c0, [0x01000003, 0xff000001]),
    ], lines)
    raw_op_blocks('conv_vi2f_tq', [
        (0xd2808000, [1, -1, 0x01000001]),
        (0xd2808080, [1, -1, 0x01000001, 0x7fffffff]),
        (0xd29f8080, [1, -1, 0x01000001, 0x80000000]),
    ], lines)


# ---- unary / init / constant ops used by game ----
def init_const_cases(lines):
    # vidt/vsat0/vzero/vone and vmov/vabs/vneg, using exact game encodings
    raw_op_blocks('init_ops_0', [
        (0xd0038080, fbits([1.5, -2.5, 3.5, -4.5])),
        (0xd0048080, fbits([-2.0, -0.5, 0.5, 3.0])),
        (0xd0068090, []),
        (0xd0078081, []),
    ], lines)
    raw_op_blocks('init_ops_1', [
        (0xd0008280, fbits([1.5, -2.5, 3.5, -4.5])),
        (0xd0010080, fbits([-1.5, 2.5])),
        (0xd0028181, fbits([1.5, -2.5, 3.5, -4.5])),
    ], lines)

    # all game-used vfim.s encodings plus viim.s
    seq = []
    inputs = {}
    words = [0xdf803400, 0xdf804400, 0xdf815bf8, 0xdf845bf8,
             0xdf883400, 0xdf884400, 0xdfa45bf8, 0xdfc03800,
             0xdfc43800, 0xdfc45bf8, 0xdfc83800, 0xdf0100ff]
    for i, w in enumerate(words):
        vt = (w >> 16) & 0x7f
        seq.append('.word 0x%08x' % w)
        seq.append('.word 0x%08x' % sv_s_word(scalar_index(vt), 4 * i))
    add_case(lines, 'const_imm', seq, inputs)


# ---- vfad (remaining runtime-unhandled game opcode) ----
def vfad_word(vd, vs, vc0, vc1):
    return ((0x34 << 26) | (0x46 << 16) | ((vs & 0x7f) << 8) |
            (vd & 0x7f) | ((vc0 & 1) << 7) | ((vc1 & 1) << 15))


def vfad_block(seq, inputs, bi, word, vals, prefix=None):
    vd = word & 0x7f
    vs = (word >> 8) & 0x7f
    length = (((word >> 7) & 1) | (((word >> 15) & 1) << 1)) + 1
    if length == 1:
        src = [scalar_index(vs)]
    else:
        src = [vector_lane_index(vs, length, lane) for lane in range(length)]
    # also initialize the next lane if the field maps one (detect wrong length)
    if length == 3:
        try:
            src_all = [vector_lane_index(vs, length, lane) for lane in range(4)]
        except Exception:
            src_all = src
    else:
        src_all = src
    dst = [scalar_index(vd)]
    inbase = bi * 64
    outbase = bi * 64
    sentinel = 0xDEADBEEF
    put_u32(inputs, inbase, sentinel)
    for lane, val in enumerate(vals):
        put_u32(inputs, inbase + 4 + 4 * lane, val)
    # preload destination candidate scalar with sentinel
    for k in dst:
        seq.append('.word 0x%08x' % lv_s_word(k, inbase))
    for lane, k in enumerate(src_all[:len(vals)]):
        seq.append('.word 0x%08x' % lv_s_word(k, inbase + 4 + 4 * lane))
    if prefix is not None:
        seq.append('.word 0x%08x' % prefix)
    seq.append('.word 0x%08x' % word)
    for j, k in enumerate(dst):
        off = outbase + 4 * j
        seq.append('.word 0x%08x' % sv_s_word(k, off))


def vfad_cases(lines):
    seq, inputs = [], {}
    # exact game encodings; lane values distinguish order/length/transpose
    vfad_block(seq, inputs, 0, 0xd046ad0d, fbits([1.0, 2.0, 4.0, 100.0]))
    vfad_block(seq, inputs, 1, 0xd046a909, fbits([1e30, 1.0, -1e30, 7.0]))
    vfad_block(seq, inputs, 2, 0xd046a588, fbits([1.0, 2.0, 4.0, 8.0]))
    add_case(lines, 'vfad_game', seq, inputs)

    seq, inputs = [], {}
    # plain C000 source (storage 0..3), .p/.t/.q
    for bi, (vc0, vc1, vals) in enumerate([
        (1, 0, fbits([1.0, 2.0, 4.0, 8.0])),
        (0, 1, fbits([1.0, 2.0, 4.0, 8.0])),
        (1, 1, fbits([1.0, 2.0, 4.0, 8.0])),
    ]):
        vfad_block(seq, inputs, bi, vfad_word(8, 0, vc0, vc1), vals)
    add_case(lines, 'vfad_lengths', seq, inputs)

    seq, inputs = [], {}
    # source prefix then dest prefix on vfad.q
    vfad_block(seq, inputs, 0, 0xd0468088, fbits([1.0, 2.0, 4.0, 8.0]), prefix=0xdc0000ff)
    vfad_block(seq, inputs, 1, 0xd0468088, fbits([1.5, 2.5, 3.5, 4.5]), prefix=0xde000500)
    vfad_block(seq, inputs, 2, 0xd0468088, fbits([1.5, 2.5, 3.5, 4.5]), prefix=0xde000a00)
    add_case(lines, 'vfad_prefix', seq, inputs)


# ---- scalar memory and partial-store memory lowering ----
def memory_cases(lines):
    # lv.s / sv.s scalar register field + offset encoding over several lanes
    seq = []
    inputs = {}
    ks = [0, 1, 6, 17, 40, 127]
    for i, k in enumerate(ks):
        put_u32(inputs, 4 * i, 0x3f800000 + i)
    for i, k in enumerate(ks):
        seq.append('.word 0x%08x' % lv_s_word(k, 4 * i))
    for i, k in enumerate(ks):
        seq.append('.word 0x%08x' % sv_s_word(k, 4 * i))
    add_case(lines, 'mem_scalar', seq, inputs)

    # svl.q / svr.q partial-store lowering at offsets 0,4,8,12 on s1
    vals = fbits([1.0, 2.0, 3.0, 4.0])
    inputs = {}
    for i, v in enumerate(vals):
        put_u32(inputs, 4 * i, v)
    seq = ['lv.q C000, 0($s0)']
    # six distinct output offsets to expose lane placement without overlap
    for i, (off, dst, right) in enumerate([(0, 0, False), (0, 16, True),
                                            (4, 32, False), (4, 48, True),
                                            (8, 64, False), (12, 80, True)]):
        seq.append('.word 0x%08x' % svl_word(0, dst, 17, right))
    # also unaligned base offsets 4/12 for left and right
    seq += ['.word 0x%08x' % svl_word(0, 4, 17, False),
            '.word 0x%08x' % svl_word(0, 12, 17, True)]
    add_case(lines, 'mem_svl', seq, inputs)


def main():
    lines = []
    prefix_cases(lines)
    conversion_cases(lines)
    init_const_cases(lines)
    vfad_cases(lines)
    memory_cases(lines)
    os.makedirs(os.path.dirname(OUT), exist_ok=True)
    with open(OUT, 'w') as f:
        f.write('\n'.join(lines) + '\n')
    print('wrote', OUT, 'cases', len(lines))


if __name__ == '__main__':
    main()
