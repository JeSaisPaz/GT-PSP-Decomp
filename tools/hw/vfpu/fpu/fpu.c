/* Scalar FPU probe: NaN rules, rounding, conversion modes and denormals. */
#include <pspkernel.h>
#include <stdio.h>
#include <stdint.h>

PSP_MODULE_INFO("gt_fpu", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

#define BIN_FN(fn, insn) \
static uint32_t fn(uint32_t a, uint32_t b, uint32_t fs, uint32_t *ofs) { \
    uint32_t o, f; \
    asm volatile("ctc1 %[c],$31\n\tnop\n\tmtc1 %[a],$f0\n\tmtc1 %[b],$f1\n\tnop\n\t" \
                 insn " $f2,$f0,$f1\n\tnop\n\tmfc1 %[o],$f2\n\tcfc1 %[f],$31\n\tnop" \
                 : [o] "=r"(o), [f] "=r"(f) \
                 : [a] "r"(a), [b] "r"(b), [c] "r"(fs) \
                 : "$f0", "$f1", "$f2", "memory"); \
    *ofs = f; return o; \
}

#define UN_FN(fn, insn) \
static uint32_t fn(uint32_t a, uint32_t fs, uint32_t *ofs) { \
    uint32_t o, f; \
    asm volatile("ctc1 %[c],$31\n\tnop\n\tmtc1 %[a],$f0\n\tnop\n\t" \
                 insn " $f2,$f0\n\tnop\n\tmfc1 %[o],$f2\n\tcfc1 %[f],$31\n\tnop" \
                 : [o] "=r"(o), [f] "=r"(f) \
                 : [a] "r"(a), [c] "r"(fs) \
                 : "$f0", "$f1", "$f2", "memory"); \
    *ofs = f; return o; \
}

BIN_FN(fpu_add, "add.s")
BIN_FN(fpu_sub, "sub.s")
BIN_FN(fpu_mul, "mul.s")
BIN_FN(fpu_div, "div.s")
UN_FN(fpu_abs, "abs.s")
UN_FN(fpu_neg, "neg.s")
UN_FN(fpu_mov, "mov.s")
UN_FN(fpu_sqrt, "sqrt.s")
UN_FN(fpu_round, "round.w.s")
UN_FN(fpu_trunc, "trunc.w.s")
UN_FN(fpu_ceil, "ceil.w.s")
UN_FN(fpu_floor, "floor.w.s")
UN_FN(fpu_cvtws, "cvt.w.s")
UN_FN(fpu_cvtsw, "cvt.s.w")

static const uint32_t specials[] = {
    0x7FC00000u, 0x7F800001u, 0x7F800123u, 0xFFC00000u, 0xFF800001u, 0xFF800123u,
    0x7F800000u, 0xFF800000u, 0x00000000u, 0x80000000u, 0x00000001u, 0x80000001u,
    0x007FFFFFu, 0x00800000u, 0x80800000u, 0x3F800000u, 0xBF800000u, 0x40000000u,
    0x3F000000u, 0x7F7FFFFFu, 0xFF7FFFFFu,
};
#define NSPEC (sizeof(specials)/sizeof(specials[0]))

typedef uint32_t (*bin_fn)(uint32_t, uint32_t, uint32_t, uint32_t *);
typedef uint32_t (*un_fn)(uint32_t, uint32_t, uint32_t *);

static void put(FILE *f, uint32_t v) { fwrite(&v, 4, 1, f); }

static void emit_result(FILE *f, uint32_t r, uint32_t fs) { put(f, r); put(f, fs); }

int main(void) {
    FILE *f = fopen("host0:/gtvfpu/fpu.bin", "wb");
    if (!f) return 1;
    put(f, 0x46505531u); /* FPU1 */

    /* A: unary ops over specials at fcsr=0 */
    const un_fn un[] = {fpu_abs, fpu_neg, fpu_mov, fpu_sqrt, fpu_round,
                        fpu_trunc, fpu_ceil, fpu_floor, fpu_cvtws};
    put(f, 9u); put(f, (uint32_t)NSPEC);
    for (unsigned i = 0; i < 9; ++i)
        for (unsigned j = 0; j < NSPEC; ++j) {
            uint32_t fs;
            uint32_t r = un[i](specials[j], 0u, &fs);
            emit_result(f, r, fs);
        }

    /* B: binary ops over all special pairs at fcsr=0 */
    const bin_fn bin[] = {fpu_add, fpu_sub, fpu_mul, fpu_div};
    put(f, 4u); put(f, (uint32_t)NSPEC);
    for (unsigned i = 0; i < 4; ++i)
        for (unsigned a = 0; a < NSPEC; ++a)
            for (unsigned b = 0; b < NSPEC; ++b) {
                uint32_t fs;
                uint32_t r = bin[i](specials[a], specials[b], 0u, &fs);
                emit_result(f, r, fs);
            }

    /* C: conversions over rounding modes and edge values */
    static const uint32_t conv_in[] = {
        0x00000000u, 0x80000000u, 0x3F000000u, 0xBF000000u, 0x3FC00000u,
        0xBFC00000u, 0x40000000u, 0xC0000000u, 0x40200000u, 0xC0200000u,
        0x3F7FFFFFu, 0xBF7FFFFFu, 0x40200001u, 0xC0200001u, 0x4F000000u,
        0xCF000000u, 0x4EFFFFFFu, 0xCEFFFFFFu, 0x4F7FFFFFu, 0xCF7FFFFFu,
        0x7F800000u, 0xFF800000u, 0x7FC00000u, 0x7F800001u, 0xFFC00000u,
        0x00000001u, 0x80000001u, 0x3F800001u, 0x4B000000u, 0xCB000000u,
    };
    const unsigned NCONV = sizeof(conv_in) / sizeof(conv_in[0]);
    put(f, 4u); put(f, 5u); put(f, NCONV);
    for (uint32_t rm = 0; rm < 4; ++rm)
        for (unsigned op = 0; op < 5; ++op)
            for (unsigned j = 0; j < NCONV; ++j) {
                const un_fn cvt = op == 0 ? fpu_round : op == 1 ? fpu_trunc :
                                  op == 2 ? fpu_ceil : op == 3 ? fpu_floor : fpu_cvtws;
                uint32_t fs;
                uint32_t r = cvt(conv_in[j], rm, &fs);
                emit_result(f, r, fs);
            }

    /* D: denormals with FS=0 and FS=1 */
    static const uint32_t den_in[] = {
        0x00000000u, 0x80000000u, 0x00000001u, 0x80000001u, 0x007FFFFFu,
        0x807FFFFFu, 0x00800000u, 0x80800000u, 0x3F800000u, 0xBF800000u,
        0x3F000000u, 0x40000000u, 0x00000002u, 0x00400000u, 0x3F000000u,
    };
    const unsigned NDEN = sizeof(den_in) / sizeof(den_in[0]);
    put(f, 2u); put(f, 4u); put(f, NDEN); put(f, NDEN);
    for (unsigned fsbit = 0; fsbit < 2; ++fsbit) {
        const uint32_t fs = fsbit ? 0x01000000u : 0u;
        for (unsigned i = 0; i < 4; ++i)
            for (unsigned a = 0; a < NDEN; ++a)
                for (unsigned b = 0; b < NDEN; ++b) {
                    uint32_t ofs;
                    uint32_t r = bin[i](den_in[a], den_in[b], fs, &ofs);
                    emit_result(f, r, ofs);
                }
        for (unsigned j = 0; j < NDEN; ++j) {
            uint32_t ofs;
            uint32_t r = fpu_sqrt(den_in[j], fs, &ofs);
            emit_result(f, r, ofs);
        }
    }

    /* E: sqrt/div/add/mul rounding sweep, 1024 values per op */
    put(f, 4u); put(f, 1024u);
    uint32_t seed = 0x12345678u;
    for (unsigned op = 0; op < 4; ++op)
        for (unsigned i = 0; i < 1024; ++i) {
            seed = seed * 1664525u + 1013904223u;
            uint32_t m = seed;
            /* keep finite normal values mostly in 2^-60..2^60 */
            uint32_t a = ((m >> 9) & 0x80000000u) | (((m >> 1) & 0xFFu) << 23) | (m & 0x7FFFFFu);
            seed = seed * 1664525u + 1013904223u;
            uint32_t n = seed;
            uint32_t b = ((n >> 9) & 0x80000000u) | (((n >> 1) & 0xFFu) << 23) | (n & 0x7FFFFFu);
            if (((a >> 23) & 0xFFu) == 0u || ((a >> 23) & 0xFFu) == 0xFFu) a = 0x3F800000u;
            if (((b >> 23) & 0xFFu) == 0u || ((b >> 23) & 0xFFu) == 0xFFu) b = 0x40100000u;
            uint32_t ofs;
            uint32_t r;
            if (op == 0) r = fpu_sqrt(a, 0u, &ofs);
            else r = bin[op - 1](a, b, 0u, &ofs);
            emit_result(f, r, ofs);
        }

    /* F: each arithmetic rounding mode on the same 64 pairs/inputs */
    put(f, 4u); put(f, 4u); put(f, 64u);
    for (unsigned op = 0; op < 4; ++op) {
        static uint32_t fa[64], fb[64];
        uint32_t local = 0x9E3779B9u;
        for (unsigned i = 0; i < 64; ++i) {
            local = local * 1664525u + 1013904223u;
            fa[i] = 0x3F800000u | (local & 0x007FFFFFu);
            local = local * 1664525u + 1013904223u;
            fb[i] = 0x3F800000u | (local & 0x007FFFFFu);
        }
        for (uint32_t rm = 0; rm < 4; ++rm)
            for (unsigned i = 0; i < 64; ++i) {
                uint32_t ofs;
                uint32_t r = op == 0 ? fpu_sqrt(fa[i], rm, &ofs)
                           : op == 1 ? fpu_add(fa[i], fb[i], rm, &ofs)
                           : op == 2 ? fpu_mul(fa[i], fb[i], rm, &ofs)
                                     : fpu_div(fa[i], fb[i], rm, &ofs);
                emit_result(f, r, ofs);
            }
    }

    /* G: cvt.s.w over integer bit patterns */
    static const uint32_t int_in[] = {
        0x00000000u, 0x00000001u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u,
        0x01000001u, 0x01000003u, 0x01000005u, 0x7FFFFF80u, 0x7FFFFF81u,
        0x80000080u, 0x80000081u, 0x00FFFFFFu, 0x01000000u,
    };
    const unsigned NINT = sizeof(int_in) / sizeof(int_in[0]);
    put(f, NINT);
    for (unsigned i = 0; i < NINT; ++i) {
        uint32_t ofs;
        uint32_t r = fpu_cvtsw(int_in[i], 0u, &ofs);
        emit_result(f, r, ofs);
    }

    put(f, 0x454E44u);
    fclose(f);
    return 0;
}
