/* Staged VFPU special-function probe.
 * argv[1] selects one stage (0 unary specials, 1 exponent/mantissa grid,
 * 2 binary specials); each stage writes its own file and footer so a hang
 * identifies the last reached stage. */
#include <pspkernel.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

PSP_MODULE_INFO("gt_vfpu_extra", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER | THREAD_ATTR_VFPU);

#define VOP1(name, insn) \
static uint32_t name(uint32_t a) { \
    uint32_t o; \
    asm volatile("mtv %1, S000.s\n\t" insn " S000.s, S000.s\n\tmfv %0, S000.s" \
                 : "=r"(o) : "r"(a) : "memory"); \
    return o; \
}
#define VOP2(name, insn) \
static uint32_t name(uint32_t a, uint32_t b) { \
    uint32_t o; \
    asm volatile("mtv %1, S000.s\n\tmtv %2, S001.s\n\t" \
                 insn " S002.s, S000.s, S001.s\n\tmfv %0, S002.s" \
                 : "=r"(o) : "r"(a), "r"(b) : "memory"); \
    return o; \
}

VOP1(vop_rcp, "vrcp.s")
VOP1(vop_rsq, "vrsq.s")
VOP1(vop_sqrt, "vsqrt.s")
VOP1(vop_exp2, "vexp2.s")
VOP1(vop_log2, "vlog2.s")
VOP1(vop_sin, "vsin.s")
VOP1(vop_cos, "vcos.s")
VOP1(vop_nrcp, "vnrcp.s")
VOP1(vop_nsin, "vnsin.s")
VOP1(vop_rexp2, "vrexp2.s")

VOP2(vop_add, "vadd.s")
VOP2(vop_sub, "vsub.s")
VOP2(vop_mul, "vmul.s")
VOP2(vop_div, "vdiv.s")

typedef uint32_t (*op1_fn)(uint32_t);
typedef uint32_t (*op2_fn)(uint32_t, uint32_t);

static const uint32_t specials[] = {
    0x7FC00000u, 0x7F800001u, 0x7F800123u, 0xFFC00000u, 0xFF800001u, 0xFF800123u,
    0x7F800000u, 0xFF800000u, 0x00000000u, 0x80000000u, 0x00000001u, 0x80000001u,
    0x007FFFFFu, 0x807FFFFFu, 0x00800000u, 0x80800000u, 0x3F800000u, 0xBF800000u,
    0x3F000000u, 0xBF000000u, 0x40000000u, 0xC0000000u, 0x7F7FFFFFu, 0xFF7FFFFFu,
    0x3FC00000u, 0x40200000u, 0x4B000000u, 0xCF000000u,
};
#define NSPEC (sizeof(specials) / sizeof(specials[0]))

static const uint32_t exps[] = {0u, 1u, 2u, 63u, 100u, 104u, 120u, 126u, 127u, 128u, 129u,
                                130u, 133u, 134u, 150u, 200u, 252u, 253u, 254u, 255u};
static const uint32_t mants[] = {0u, 1u, 2u, 3u, 0x000100u, 0x123456u, 0x2AAAAAu,
                                 0x400000u, 0x555555u, 0x7FFFFFu};

static void put32(FILE *f, uint32_t v) { fwrite(&v, 4u, 1u, f); }

int main(int argc, char **argv) {
    if (argc < 2) return 2;
    const int stage = atoi(argv[1]);
    char path[64];
    snprintf(path, sizeof(path), "host0:/gtvfpu/extra_s%d.bin", stage);
    FILE *f = fopen(path, "wb");
    if (!f) return 1;

    const op1_fn ops[] = {vop_rcp, vop_rsq, vop_sqrt, vop_exp2, vop_log2,
                          vop_sin, vop_cos, vop_nrcp, vop_nsin, vop_rexp2};
    const uint32_t n_ops = sizeof(ops) / sizeof(ops[0]);
    const uint32_t nspec = NSPEC;

    if (stage == 0) {
        put32(f, 0x30525458u); /* XTR0 */
        put32(f, n_ops);
        put32(f, nspec);
        for (unsigned i = 0; i < n_ops; ++i)
            for (unsigned j = 0; j < NSPEC; ++j)
                put32(f, ops[i](specials[j]));
    } else if (stage == 1) {
        const uint32_t nex = sizeof(exps) / sizeof(exps[0]);
        const uint32_t nman = sizeof(mants) / sizeof(mants[0]);
        put32(f, 0x31525458u); /* XTR1 */
        put32(f, n_ops);
        put32(f, nex);
        put32(f, nman);
        for (unsigned i = 0; i < n_ops; ++i)
            for (unsigned e = 0; e < nex; ++e)
                for (uint32_t sign = 0; sign < 2; ++sign)
                    for (unsigned m = 0; m < nman; ++m) {
                        uint32_t in = (sign << 31) | (exps[e] << 23) | mants[m];
                        put32(f, ops[i](in));
                    }
    } else if (stage == 2) {
        const op2_fn ops2[] = {vop_add, vop_sub, vop_mul, vop_div};
        const uint32_t n2 = sizeof(ops2) / sizeof(ops2[0]);
        put32(f, 0x32525458u); /* XTR2 */
        put32(f, n2);
        put32(f, nspec);
        for (unsigned i = 0; i < n2; ++i)
            for (unsigned a = 0; a < NSPEC; ++a)
                for (unsigned b = 0; b < NSPEC; ++b)
                    put32(f, ops2[i](specials[a], specials[b]));
    } else {
        fclose(f);
        return 3;
    }

    put32(f, 0x00444E58u); /* XND */
    fflush(f);
    fclose(f);
    return 0;
}
