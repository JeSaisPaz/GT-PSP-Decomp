/* GT PSP EBOOT (EU UCES01245 v2.00) - Allegrex VFPU matrix stack functions. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef GT_P2_VFPU_MAT_A_H
#define GT_P2_VFPU_MAT_A_H

#include "../include/gt_types.h"
#include "../include/gt_fpu.h"

/* A 4x4 matrix in the VFPU's memory layout: column c occupies words 4c..4c+3 (rows 0..3). */
typedef struct GtMat4 {
    float v[16];
} GtMat4;

/* State filled in by FUN_00352a10 at block + 0xd28 (three words and a zero word). */
typedef struct GtMatHelperState {
    float f0;       /* +0x00 */
    float f4;       /* +0x04 */
    u8 pad_08[8];   /* +0x08 */
    u32 f10;        /* +0x10 */
} GtMatHelperState;

/* Matrix stack state block used by the 0x00352xxx helpers (PSP pointer layout: 4-byte slots). */
typedef struct GtMatBlock {
    GtMat4 base;             /* 0x000: stack slot 0 (the block itself) */
    u8 pad_040[0x3c0];       /* 0x040..0x3ff */
    GtMat4 slot_matrix1;     /* 0x400: pointed to by +0xd04 */
    u8 pad_440[0xc0];        /* 0x440..0x4ff */
    GtMat4 slot_matrix2;     /* 0x500: pointed to by +0xd08 */
    u8 pad_540[0x40];        /* 0x540..0x57f */
    GtMat4 slot_matrix3;     /* 0x580: pointed to by +0xd0c */
    u8 pad_5c0[0xc0];        /* 0x5c0..0x67f */
    GtMat4 product_680;      /* 0x680 */
    GtMat4 product_6c0;      /* 0x6c0 */
    GtMat4 matrix_700;       /* 0x700 */
    GtMat4 product_740;      /* 0x740 */
    GtMat4 product_780;      /* 0x780 */
    u8 pad_7c0[0x80];        /* 0x7c0..0x83f */
    GtMat4 matrix_840;       /* 0x840 */
    GtMat4 product_880;      /* 0x880 */
    GtMat4 matrix_8c0;       /* 0x8c0 */
    u8 pad_900[0x180];       /* 0x900..0xa7f */
    GtMat4 matrix_a80;       /* 0xa80 */
    u8 pad_ac0[0x240];       /* 0xac0..0xcff */
    GT_PTR32(GtMat4) slots[4];        /* 0xd00: pointer table of matrices */
    u32 stack_index;         /* 0xd10 */
    u32 pad_d14;             /* 0xd14 */
    u32 pending_low;         /* 0xd18 */
    u32 pending_high;        /* 0xd1c */
    u32 merge_low;           /* 0xd20 */
    u32 merge_high;          /* 0xd24 */
    GtMatHelperState helper; /* 0xd28..0xd3b */
    u32 zero_words[16];      /* 0xd3c..0xd7b */
} GtMatBlock;

extern void FUN_00352a10(GtMatHelperState *state);

/* Scalar (host) 4x4 matrix product: out = a * b, overlap-safe. */
static __inline__ __attribute__((unused)) void gt_vfpu_mat4_mul_scalar(GtMat4 *out, const GtMat4 *a, const GtMat4 *b)
{
    GtMat4 lhs;
    GtMat4 rhs;
    GtMat4 res;
    int col, row;
    __builtin_memcpy(&lhs, a, sizeof(lhs));
    __builtin_memcpy(&rhs, b, sizeof(rhs));
    for (col = 0; col < 4; ++col) {
        for (row = 0; row < 4; ++row) {
            res.v[col * 4 + row] = gt_vdot4(lhs.v[0 * 4 + row], rhs.v[col * 4 + 0], lhs.v[1 * 4 + row], rhs.v[col * 4 + 1],
                lhs.v[2 * 4 + row], rhs.v[col * 4 + 2], lhs.v[3 * 4 + row], rhs.v[col * 4 + 3]);
        }
    }
    __builtin_memcpy(out, &res, sizeof(res));
}

/* Exact identity (vmidt.q M000; M000 is left as the identity). */
static __inline__ __attribute__((unused)) void gt_vfpu_mat4_identity(GtMat4 *m)
{
#if defined(__mips__)
    __asm__ volatile(
        "vmidt.q M000\n\t"
        "sv.q C000.q, 0(%0)\n\t"
        "sv.q C010.q, 16(%0)\n\t"
        "sv.q C020.q, 32(%0)\n\t"
        "sv.q C030.q, 48(%0)\n\t"
        : : "r"(m) : "memory");
#else
    int col, row;
    for (col = 0; col < 4; ++col)
        for (row = 0; row < 4; ++row)
            m->v[col * 4 + row] = (col == row) ? 1.0f : 0.0f;
#endif
}

/* out = a * b with a in M200 and b in M000, result in M100 (vmmul.q M100, M200, M000). */
static __inline__ __attribute__((unused)) void gt_vfpu_mat4_mul_m200_m000(GtMat4 *out, const GtMat4 *a, const GtMat4 *b)
{
#if defined(__mips__)
    __asm__ volatile(
        "lv.q C200.q, 0(%1)\n\t"
        "lv.q C210.q, 16(%1)\n\t"
        "lv.q C220.q, 32(%1)\n\t"
        "lv.q C230.q, 48(%1)\n\t"
        "lv.q C000.q, 0(%2)\n\t"
        "lv.q C010.q, 16(%2)\n\t"
        "lv.q C020.q, 32(%2)\n\t"
        "lv.q C030.q, 48(%2)\n\t"
        "vmmul.q M100, M200, M000\n\t"
        "sv.q C130.q, 48(%0)\n\t"
        "sv.q C100.q, 0(%0)\n\t"
        "sv.q C110.q, 16(%0)\n\t"
        "sv.q C120.q, 32(%0)\n\t"
        : : "r"(out), "r"(a), "r"(b) : "memory");
#else
    gt_vfpu_mat4_mul_scalar(out, a, b);
#endif
}

/* out = a * b with a in M200 and b in M100, result in M000 (vmmul.q M000, M200, M100). */
static __inline__ __attribute__((unused)) void gt_vfpu_mat4_mul_m200_m100(GtMat4 *out, const GtMat4 *a, const GtMat4 *b)
{
#if defined(__mips__)
    __asm__ volatile(
        "lv.q C200.q, 0(%1)\n\t"
        "lv.q C210.q, 16(%1)\n\t"
        "lv.q C220.q, 32(%1)\n\t"
        "lv.q C230.q, 48(%1)\n\t"
        "lv.q C100.q, 0(%2)\n\t"
        "lv.q C110.q, 16(%2)\n\t"
        "lv.q C120.q, 32(%2)\n\t"
        "lv.q C130.q, 48(%2)\n\t"
        "vmmul.q M000, M200, M100\n\t"
        "sv.q C000.q, 0(%0)\n\t"
        "sv.q C010.q, 16(%0)\n\t"
        "sv.q C020.q, 32(%0)\n\t"
        "sv.q C030.q, 48(%0)\n\t"
        : : "r"(out), "r"(a), "r"(b) : "memory");
#else
    gt_vfpu_mat4_mul_scalar(out, a, b);
#endif
}

/* out = a * M000 (vmmul.q M100, M200, M000); PSP uses the live register, the host path takes m000. */
static __inline__ __attribute__((unused)) void gt_vfpu_mat4_mul_live_m000(GtMat4 *out, const GtMat4 *a,
                                                                          const GtMat4 *m000)
{
    (void)m000;
#if defined(__mips__)
    __asm__ volatile(
        "lv.q C200.q, 0(%1)\n\t"
        "lv.q C210.q, 16(%1)\n\t"
        "lv.q C220.q, 32(%1)\n\t"
        "lv.q C230.q, 48(%1)\n\t"
        "vmmul.q M100, M200, M000\n\t"
        "sv.q C130.q, 48(%0)\n\t"
        "sv.q C100.q, 0(%0)\n\t"
        "sv.q C110.q, 16(%0)\n\t"
        "sv.q C120.q, 32(%0)\n\t"
        : : "r"(out), "r"(a) : "memory");
#else
    gt_vfpu_mat4_mul_scalar(out, a, m000);
#endif
}

/* out = m * (x, y, z, 1) (vhtfm4.q C010, E100, C000). */
static __inline__ __attribute__((unused)) void gt_vfpu_mat4_transform_point(float out[4], const GtMat4 *m,
                                                                            float x, float y, float z)
{
#if defined(__mips__)
    __asm__ volatile(
        "lv.q C100.q, 0(%1)\n\t"
        "lv.q C110.q, 16(%1)\n\t"
        "lv.q C120.q, 32(%1)\n\t"
        "lv.q C130.q, 48(%1)\n\t"
        "mtv %2, S000.s\n\t"
        "mtv %3, S001.s\n\t"
        "mtv %4, S002.s\n\t"
        "vhtfm4.q C010.q, E100.q, C000.q\n\t"
        "sv.q C010.q, 0(%0)\n\t"
        : : "r"(out), "r"(m), "r"(gt_fpu_bits(x)), "r"(gt_fpu_bits(y)), "r"(gt_fpu_bits(z)) : "memory");
#else
    int row;
    for (row = 0; row < 4; ++row) {
        out[row] = gt_vdot4(m->v[0 * 4 + row], x, m->v[1 * 4 + row], y,
            m->v[2 * 4 + row], z, m->v[3 * 4 + row], 1.0f);
    }
#endif
}

void vfpu_mat4_identity_0034a648(GtMat4 *m);
void vfpu_mat4_mul_0034a994(GtMat4 *out, const GtMat4 *a, const GtMat4 *b);
void vfpu_mat4_transform_point_00346ce0(float *out, const GtMat4 *m, const float *p);
void vfpu_stack_set_point_column_00352300(GtMatBlock *block, float x, float y, float z);
void vfpu_stack_identity_003524c8(GtMatBlock *block);
void vfpu_stack_mul_active_0035261c(GtMatBlock *block, const GtMat4 *m000);
GtMat4 *vfpu_stack_product_00352b10(GtMatBlock *block);
GtMat4 *vfpu_stack_product_00352c34(GtMatBlock *block);
GtMat4 *vfpu_stack_product_00352c94(GtMatBlock *block);
GtMat4 *vfpu_stack_product_00352cf4(GtMatBlock *block);
void vfpu_stack_init_00352b70(GtMatBlock *block);

#endif
