/* GT PSP EBOOT leaf operations (Range 2). */
#ifndef R2_LEAF_OPS_H
#define R2_LEAF_OPS_H

#include "../include/gt_types.h"
#include "../include/gt_fpu.h"
typedef void (*GenCode)(void);
#define GenSqrtF gt_fpu_sqrt
#define GenAbsF gt_fpu_abs
#define GenNegF gt_fpu_neg
#define GenAddF gt_fpu_add
#define GenSubF gt_fpu_sub
#define GenMulF gt_fpu_mul
#define GenDivF gt_fpu_div
#define GenBitsF32 gt_fpu_from_bits
static __inline__ __attribute__((unused)) s32 GenSrem(s32 a, s32 b)
{
    if (b == 0) return a;
    if (b == -1) return 0;
    return a % b;
}
typedef struct GenObj_mech_lo_arg0_9a82ad GenObj_mech_lo_arg0_9a82ad;
typedef struct GenObj_mech_lo_000b8a5c_tmp GenObj_mech_lo_000b8a5c_tmp;
typedef struct GenObj_mech_lo_GenObjNest_000b8a5c_1 GenObj_mech_lo_GenObjNest_000b8a5c_1;
typedef struct GenObj_mech_lo_arg0_c77ae2 GenObj_mech_lo_arg0_c77ae2;
typedef struct GenObj_mech_lo_arg0_602a0e GenObj_mech_lo_arg0_602a0e;
typedef struct GenObj_mech_lo_000d3f54_tmp2 GenObj_mech_lo_000d3f54_tmp2;
typedef struct GenObj_mech_lo_arg0_f80f23 GenObj_mech_lo_arg0_f80f23;
typedef struct GenObj_mech_lo_000d88c0_tmp GenObj_mech_lo_000d88c0_tmp;
typedef struct GenObj_mech_lo_arg1_387d25 GenObj_mech_lo_arg1_387d25;
typedef struct GenObj_mech_lo_arg0_8aee0e GenObj_mech_lo_arg0_8aee0e;
typedef struct GenObj_mech_lo_arg0_df27a9 GenObj_mech_lo_arg0_df27a9;
typedef struct GenObj_mech_lo_arg0_d32f23 GenObj_mech_lo_arg0_d32f23;
typedef struct GenObj_mech_lo_arg0_5ea8dd GenObj_mech_lo_arg0_5ea8dd;
typedef struct GenObj_mech_lo_001023a8_tmp GenObj_mech_lo_001023a8_tmp;
typedef struct GenObj_mech_lo_arg1_60635a GenObj_mech_lo_arg1_60635a;
typedef struct GenObj_mech_lo_arg0_f01abd GenObj_mech_lo_arg0_f01abd;
typedef struct GenObj_mech_lo_arg2_4e0763 GenObj_mech_lo_arg2_4e0763;
typedef struct GenObj_mech_lo_arg0_fc5cb8 GenObj_mech_lo_arg0_fc5cb8;
typedef struct GenTailObj_001220f4 GenTailObj_001220f4;
typedef struct GenTailObj_001232f4 GenTailObj_001232f4;
typedef struct GenTailObj_001232fc GenTailObj_001232fc;
struct GenTailObj_001220f4 {
    u8 pad_0[480];
    u32 f_1e0;
};
struct GenTailObj_001232f4 {
    u8 pad_0[1];
};
struct GenTailObj_001232fc {
    u8 pad_0[1];
};
struct __attribute__((may_alias)) GenObj_mech_lo_arg0_9a82ad {
    u8 pad_0[8];
    GT_PTR32(GenObj_mech_lo_GenObjNest_000b8a5c_1) f_8;
    u8 pad_c[24];
    union __attribute__((packed)) {
        u32 f_24;
        GT_PTR32(void) f_24_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lo_arg0_9a82ad, f_8) == 0x8, "GenObj_mech_lo_arg0_9a82ad.f_8");
_Static_assert(offsetof(GenObj_mech_lo_arg0_9a82ad, f_24) == 0x24, "GenObj_mech_lo_arg0_9a82ad.f_24");
#endif
struct __attribute__((may_alias)) GenObj_mech_lo_000b8a5c_tmp {
    u8 pad_0[36];
    u32 f_24;
    u32 f_28;
    u32 f_2c;
    u32 f_30;
    u32 f_34;
    u8 pad_38[2];
    u8 f_3a;
    u8 pad_3b[90];
    u8 f_95;
    u8 pad_96[18];
    u32 f_a8;
};
_Static_assert(offsetof(GenObj_mech_lo_000b8a5c_tmp, f_24) == 0x24, "GenObj_mech_lo_000b8a5c_tmp.f_24");
_Static_assert(offsetof(GenObj_mech_lo_000b8a5c_tmp, f_28) == 0x28, "GenObj_mech_lo_000b8a5c_tmp.f_28");
_Static_assert(offsetof(GenObj_mech_lo_000b8a5c_tmp, f_2c) == 0x2c, "GenObj_mech_lo_000b8a5c_tmp.f_2c");
_Static_assert(offsetof(GenObj_mech_lo_000b8a5c_tmp, f_30) == 0x30, "GenObj_mech_lo_000b8a5c_tmp.f_30");
_Static_assert(offsetof(GenObj_mech_lo_000b8a5c_tmp, f_34) == 0x34, "GenObj_mech_lo_000b8a5c_tmp.f_34");
_Static_assert(offsetof(GenObj_mech_lo_000b8a5c_tmp, f_3a) == 0x3a, "GenObj_mech_lo_000b8a5c_tmp.f_3a");
_Static_assert(offsetof(GenObj_mech_lo_000b8a5c_tmp, f_95) == 0x95, "GenObj_mech_lo_000b8a5c_tmp.f_95");
_Static_assert(offsetof(GenObj_mech_lo_000b8a5c_tmp, f_a8) == 0xa8, "GenObj_mech_lo_000b8a5c_tmp.f_a8");
struct __attribute__((may_alias)) GenObj_mech_lo_GenObjNest_000b8a5c_1 {
    u8 pad_0[1312];
    union __attribute__((packed)) {
        float f_520;
        u32 f_520_u32;
    };
};
_Static_assert(offsetof(GenObj_mech_lo_GenObjNest_000b8a5c_1, f_520) == 0x520, "GenObj_mech_lo_GenObjNest_000b8a5c_1.f_520");
struct __attribute__((may_alias)) GenObj_mech_lo_arg0_c77ae2 {
    u8 pad_0[16];
    union __attribute__((packed)) {
        u32 f_10;
        GT_PTR32(void) f_10_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lo_arg0_c77ae2, f_10) == 0x10, "GenObj_mech_lo_arg0_c77ae2.f_10");
#endif
struct __attribute__((may_alias)) GenObj_mech_lo_arg0_602a0e {
    u8 pad_0[192];
    union __attribute__((packed)) {
        u32 f_c0;
        GT_PTR32(void) f_c0_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lo_arg0_602a0e, f_c0) == 0xc0, "GenObj_mech_lo_arg0_602a0e.f_c0");
#endif
struct __attribute__((may_alias)) GenObj_mech_lo_000d3f54_tmp2 {
    u8 pad_0[12];
    s32 f_c;
    s8 f_10;
};
_Static_assert(offsetof(GenObj_mech_lo_000d3f54_tmp2, f_c) == 0xc, "GenObj_mech_lo_000d3f54_tmp2.f_c");
_Static_assert(offsetof(GenObj_mech_lo_000d3f54_tmp2, f_10) == 0x10, "GenObj_mech_lo_000d3f54_tmp2.f_10");
struct __attribute__((may_alias)) GenObj_mech_lo_arg0_f80f23 {
    u8 pad_0[192];
    union __attribute__((packed)) {
        u32 f_c0;
        GT_PTR32(void) f_c0_ptr;
    };
    u8 pad_c4[1272];
    u8 f_5bc;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lo_arg0_f80f23, f_c0) == 0xc0, "GenObj_mech_lo_arg0_f80f23.f_c0");
_Static_assert(offsetof(GenObj_mech_lo_arg0_f80f23, f_5bc) == 0x5bc, "GenObj_mech_lo_arg0_f80f23.f_5bc");
#endif
struct __attribute__((may_alias)) GenObj_mech_lo_000d88c0_tmp {
    u8 pad_0[28];
    s32 f_1c;
    u8 pad_20[708];
    s32 f_2e4;
};
_Static_assert(offsetof(GenObj_mech_lo_000d88c0_tmp, f_1c) == 0x1c, "GenObj_mech_lo_000d88c0_tmp.f_1c");
_Static_assert(offsetof(GenObj_mech_lo_000d88c0_tmp, f_2e4) == 0x2e4, "GenObj_mech_lo_000d88c0_tmp.f_2e4");
struct __attribute__((may_alias)) GenObj_mech_lo_arg1_387d25 {
    u8 pad_0[2488];
    union __attribute__((packed)) {
        GT_PTR32(void) f_9b8;
        GT_PTR32(void) f_9b8_ptr1;
    };
    union __attribute__((packed)) {
        GT_PTR32(GenObj_mech_lo_arg0_8aee0e) f_9bc;
        GT_PTR32(GenObj_mech_lo_arg0_8aee0e) f_9bc_ptr1;
    };
    union __attribute__((packed)) {
        float f_9c0;
        u32 f_9c0_u32;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lo_arg1_387d25, f_9b8) == 0x9b8, "GenObj_mech_lo_arg1_387d25.f_9b8");
_Static_assert(offsetof(GenObj_mech_lo_arg1_387d25, f_9bc) == 0x9bc, "GenObj_mech_lo_arg1_387d25.f_9bc");
_Static_assert(offsetof(GenObj_mech_lo_arg1_387d25, f_9c0) == 0x9c0, "GenObj_mech_lo_arg1_387d25.f_9c0");
#endif
struct __attribute__((may_alias)) GenObj_mech_lo_arg0_8aee0e {
    u8 pad_0[2488];
    float f_9b8;
    float f_9bc;
    float f_9c0;
};
_Static_assert(offsetof(GenObj_mech_lo_arg0_8aee0e, f_9b8) == 0x9b8, "GenObj_mech_lo_arg0_8aee0e.f_9b8");
_Static_assert(offsetof(GenObj_mech_lo_arg0_8aee0e, f_9bc) == 0x9bc, "GenObj_mech_lo_arg0_8aee0e.f_9bc");
_Static_assert(offsetof(GenObj_mech_lo_arg0_8aee0e, f_9c0) == 0x9c0, "GenObj_mech_lo_arg0_8aee0e.f_9c0");
struct __attribute__((may_alias)) GenObj_mech_lo_arg0_df27a9 {
    u8 pad_0[68];
    union __attribute__((packed)) {
        s32 f_44;
        u32 f_44_u32;
    };
    union __attribute__((packed)) {
        u32 f_48;
        GT_PTR32(void) f_48_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lo_arg0_df27a9, f_44) == 0x44, "GenObj_mech_lo_arg0_df27a9.f_44");
_Static_assert(offsetof(GenObj_mech_lo_arg0_df27a9, f_48) == 0x48, "GenObj_mech_lo_arg0_df27a9.f_48");
#endif
struct __attribute__((may_alias)) GenObj_mech_lo_arg0_d32f23 {
    u8 pad_0[56];
    u16 f_38;
    u8 pad_3a[30];
    union __attribute__((packed)) {
        u32 f_58;
        GT_PTR32(void) f_58_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lo_arg0_d32f23, f_38) == 0x38, "GenObj_mech_lo_arg0_d32f23.f_38");
_Static_assert(offsetof(GenObj_mech_lo_arg0_d32f23, f_58) == 0x58, "GenObj_mech_lo_arg0_d32f23.f_58");
#endif
struct __attribute__((may_alias)) GenObj_mech_lo_arg0_5ea8dd {
    u8 pad_0[48];
    union __attribute__((packed)) {
        u32 f_30;
        GT_PTR32(void) f_30_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lo_arg0_5ea8dd, f_30) == 0x30, "GenObj_mech_lo_arg0_5ea8dd.f_30");
#endif
struct __attribute__((may_alias)) GenObj_mech_lo_001023a8_tmp {
    u8 pad_0[46];
    u16 f_2e;
};
_Static_assert(offsetof(GenObj_mech_lo_001023a8_tmp, f_2e) == 0x2e, "GenObj_mech_lo_001023a8_tmp.f_2e");
struct __attribute__((may_alias)) GenObj_mech_lo_arg1_60635a {
    u8 pad_0[4];
    union __attribute__((packed)) {
        GT_PTR32(GenObj_mech_lo_arg0_f01abd) f_4;
        GT_PTR32(GenObj_mech_lo_arg0_f01abd) f_4_ptr1;
    };
    union __attribute__((packed)) {
        GT_PTR32(GenObj_mech_lo_arg0_f01abd) f_8;
        GT_PTR32(GenObj_mech_lo_arg0_f01abd) f_8_ptr1;
    };
    u32 f_c;
    union __attribute__((packed)) {
        GT_PTR32(GenObj_mech_lo_arg0_f01abd) f_10;
        GT_PTR32(GenObj_mech_lo_arg0_f01abd) f_10_ptr1;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lo_arg1_60635a, f_4) == 0x4, "GenObj_mech_lo_arg1_60635a.f_4");
_Static_assert(offsetof(GenObj_mech_lo_arg1_60635a, f_8) == 0x8, "GenObj_mech_lo_arg1_60635a.f_8");
_Static_assert(offsetof(GenObj_mech_lo_arg1_60635a, f_c) == 0xc, "GenObj_mech_lo_arg1_60635a.f_c");
_Static_assert(offsetof(GenObj_mech_lo_arg1_60635a, f_10) == 0x10, "GenObj_mech_lo_arg1_60635a.f_10");
#endif
struct __attribute__((may_alias)) GenObj_mech_lo_arg0_f01abd {
    u8 pad_0[4];
    float f_4;
    float f_8;
    u32 f_c;
    float f_10;
};
_Static_assert(offsetof(GenObj_mech_lo_arg0_f01abd, f_4) == 0x4, "GenObj_mech_lo_arg0_f01abd.f_4");
_Static_assert(offsetof(GenObj_mech_lo_arg0_f01abd, f_8) == 0x8, "GenObj_mech_lo_arg0_f01abd.f_8");
_Static_assert(offsetof(GenObj_mech_lo_arg0_f01abd, f_c) == 0xc, "GenObj_mech_lo_arg0_f01abd.f_c");
_Static_assert(offsetof(GenObj_mech_lo_arg0_f01abd, f_10) == 0x10, "GenObj_mech_lo_arg0_f01abd.f_10");
struct __attribute__((may_alias)) GenObj_mech_lo_arg2_4e0763 {
    u8 pad_0[4];
    union __attribute__((packed)) {
        GT_PTR32(GenObj_mech_lo_arg0_f01abd) f_4;
        GT_PTR32(GenObj_mech_lo_arg0_f01abd) f_4_ptr1;
    };
    u32 f_8;
    u32 f_c;
    u32 f_10;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lo_arg2_4e0763, f_4) == 0x4, "GenObj_mech_lo_arg2_4e0763.f_4");
_Static_assert(offsetof(GenObj_mech_lo_arg2_4e0763, f_8) == 0x8, "GenObj_mech_lo_arg2_4e0763.f_8");
_Static_assert(offsetof(GenObj_mech_lo_arg2_4e0763, f_c) == 0xc, "GenObj_mech_lo_arg2_4e0763.f_c");
_Static_assert(offsetof(GenObj_mech_lo_arg2_4e0763, f_10) == 0x10, "GenObj_mech_lo_arg2_4e0763.f_10");
#endif
struct __attribute__((may_alias)) GenObj_mech_lo_arg0_fc5cb8 {
    u8 pad_0[4];
    union __attribute__((packed)) {
        u32 f_4;
        GT_PTR32(void) f_4_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lo_arg0_fc5cb8, f_4) == 0x4, "GenObj_mech_lo_arg0_fc5cb8.f_4");
#endif
extern u32 r2_tailcallee_001220f4_0012379c(u32 value1);
extern u32 r2_tailcallee_001232f4_00121ba4(void *value1);
extern void r2_tailcallee_001232fc_00121b68(void *value1, u32 value2);

typedef struct R2LeafOpObjA R2LeafOpObjA;
typedef struct R2LeafOpObjB R2LeafOpObjB;
typedef struct R2LeafOpObjC R2LeafOpObjC;
typedef struct R2LeafOpObjD R2LeafOpObjD;
typedef struct R2LeafOpObjE R2LeafOpObjE;
typedef struct R2LeafOpObjF R2LeafOpObjF;
typedef struct R2LeafOpObjG R2LeafOpObjG;
typedef struct R2LeafOpObjH R2LeafOpObjH;
typedef struct R2LeafOpObjI R2LeafOpObjI;
typedef struct R2LeafOpObjJ R2LeafOpObjJ;
typedef struct R2LeafOpObjK R2LeafOpObjK;
typedef struct R2LeafOpObjL R2LeafOpObjL;
typedef struct R2LeafOpObjM R2LeafOpObjM;
typedef struct R2LeafOpObjN R2LeafOpObjN;
typedef struct R2LeafOpObjO R2LeafOpObjO;
typedef struct R2LeafOpObjP R2LeafOpObjP;
typedef struct R2LeafOpObjQ R2LeafOpObjQ;
typedef struct R2LeafOpObjR R2LeafOpObjR;
typedef struct R2LeafOpObjS R2LeafOpObjS;
typedef struct R2LeafOpObjT R2LeafOpObjT;
typedef struct R2LeafOpObjU R2LeafOpObjU;
typedef struct R2LeafOpObjV R2LeafOpObjV;
typedef struct R2LeafOpObjW R2LeafOpObjW;
typedef struct R2LeafOpObjX R2LeafOpObjX;
typedef struct R2LeafOpObjY R2LeafOpObjY;
typedef struct R2LeafOpObjZ R2LeafOpObjZ;
typedef struct R2LeafOpObjAA R2LeafOpObjAA;
typedef struct R2LeafOpObjAB R2LeafOpObjAB;
typedef struct R2LeafOpObjAC R2LeafOpObjAC;
typedef struct R2LeafOpObjAD R2LeafOpObjAD;
typedef struct R2LeafOpObjAE R2LeafOpObjAE;
typedef struct R2LeafOpObjAF R2LeafOpObjAF;
typedef struct R2LeafOpObjAG R2LeafOpObjAG;
typedef struct R2LeafOpObjAH R2LeafOpObjAH;
typedef struct R2LeafOpObjAI R2LeafOpObjAI;
typedef struct R2LeafOpObjAJ R2LeafOpObjAJ;
typedef struct R2LeafOpObjAK R2LeafOpObjAK;
typedef struct R2LeafOpObjAL R2LeafOpObjAL;
typedef struct R2LeafOpObjAM R2LeafOpObjAM;

static __inline__ __attribute__((unused)) float r2_bits_f32(u32 v) { float f; __builtin_memcpy(&f, &v, 4); return f; }
static __inline__ __attribute__((unused)) s32 r2_allegrex_srem(s32 a, s32 b) { if (b == 0) return a; if (b == -1) return 0; return a % b; }

typedef struct R2LeafObj {
    u8 bytes[0x4000];
} R2LeafObj;
_Static_assert(sizeof(R2LeafObj) == 0x4000, "R2LeafObj size");
_Static_assert(offsetof(R2LeafObj, bytes) == 0, "R2LeafObj bytes");

/* Float triad at +0x9b8..+0x9c0 (0x000edac4). */
typedef struct R2FloatState {
    u8 pad[0x9b8];
    float value_9b8;
    float value_9bc;
    float value_9c0;
} R2FloatState;
_Static_assert(offsetof(R2FloatState, value_9b8) == 0x9b8, "R2FloatState value_9b8");
_Static_assert(offsetof(R2FloatState, value_9c0) == 0x9c0, "R2FloatState value_9c0");

/* Row-of-floats table (0x000ff37c): u16 count at +0x38, rows at +0x58. */
typedef struct R2GridRow {
    u32 field_0;
    GT_PTR32(float) values_4;
} R2GridRow;
typedef struct R2FloatGrid {
    u8 pad_000[0x38];
    u16 row_count_38;
    u8 pad_03a[0x58 - 0x3a];
    GT_PTR32(R2GridRow) rows_58;
} R2FloatGrid;
_Static_assert(offsetof(R2FloatGrid, row_count_38) == 0x38, "R2FloatGrid row_count_38");
_Static_assert(offsetof(R2FloatGrid, rows_58) == 0x58, "R2FloatGrid rows_58");

/* Four words +4..+0x10 (0x00122384 / 0x00122440). */
typedef struct R2ClearBlock {
    u32 word_0;
    float value_4;
    float value_8;
    float value_c;
    float value_10;
} R2ClearBlock;
_Static_assert(offsetof(R2ClearBlock, value_4) == 4, "R2ClearBlock value_4");
_Static_assert(offsetof(R2ClearBlock, value_10) == 0x10, "R2ClearBlock value_10");
static __inline__ __attribute__((unused)) u32 r2_f32_bits(float f) { u32 u; __builtin_memcpy(&u, &f, 4); return u; }

void r2_leaf_000b8a5c_store_int_0x24(GenObj_mech_lo_arg0_9a82ad *value);
u32 r2_leaf_000c147c_get_int_0x10(GenObj_mech_lo_arg0_c77ae2 *value, s32 value2);
u32 r2_leaf_000d3f54_get_int_0xc0(GenObj_mech_lo_arg0_602a0e *value, s32 value2);
u32 r2_leaf_000d88c0_get_int_0xc0(GenObj_mech_lo_arg0_f80f23 *value, s32 value2);
void r2_leaf_000edac4_op(R2FloatState *state, float value);
float r2_leaf_000fce14_get_int_0x44(GenObj_mech_lo_arg0_df27a9 *value, s32 value2, s32 value3);
float r2_leaf_000ff37c_get_ushort_0x38(R2FloatGrid *grid, s32 column, s32 row);
u32 r2_leaf_001023a8_get_int_0x30(GenObj_mech_lo_arg0_5ea8dd *value, s32 value2, s32 value3);
u32 r2_leaf_001220f4_get_int_0x1e0(GenTailObj_001220f4 *value);
void r2_leaf_00122384_op(R2ClearBlock *block, float value);
void r2_leaf_00122440_op(R2ClearBlock *block, float value12, float value13);
u32 r2_leaf_001232f4_op(GenTailObj_001232f4 *value);
void r2_leaf_001232fc_store_undefined4_0x1fe0(GenTailObj_001232fc *value, u32 value2);
u32 r2_leaf_0012b890_get_undefined4_0x10(GenObj_mech_lo_arg0_c77ae2 *value, s32 value2);
s32 r2_leaf_0012d990_get_ushort_0x4(GenObj_mech_lo_arg0_fc5cb8 *value, s32 value2);
s32 r2_leaf_0012dafc_get_short_0x4(GenObj_mech_lo_arg0_fc5cb8 *value, s32 value2);

extern u32 r2_tail_0012379c(void *p); /* 0x0012379c */
extern void r2_tail_00121ba4(void *p); /* 0x00121ba4 */
extern void r2_tail_00121b68(void *p, u32 v); /* 0x00121b68 */


typedef struct R2LeafOpObjA R2LeafOpObjA;
typedef struct R2LeafOpObjB R2LeafOpObjB;
typedef struct R2LeafOpObjC R2LeafOpObjC;
typedef struct R2LeafOpObjD R2LeafOpObjD;
typedef struct R2LeafOpObjE R2LeafOpObjE;
typedef struct R2LeafOpObjF R2LeafOpObjF;
typedef struct R2LeafOpObjG R2LeafOpObjG;
typedef struct R2LeafOpObjH R2LeafOpObjH;
typedef struct R2LeafOpObjI R2LeafOpObjI;
typedef struct R2LeafOpObjJ R2LeafOpObjJ;
typedef struct R2LeafOpObjK R2LeafOpObjK;
typedef struct R2LeafOpObjL R2LeafOpObjL;
typedef struct R2LeafOpObjM R2LeafOpObjM;
typedef struct R2LeafOpObjN R2LeafOpObjN;
typedef struct R2LeafOpObjO R2LeafOpObjO;
typedef struct R2LeafOpObjP R2LeafOpObjP;
typedef struct R2LeafOpObjQ R2LeafOpObjQ;
typedef struct R2LeafOpObjR R2LeafOpObjR;
typedef struct R2LeafOpObjS R2LeafOpObjS;
typedef struct R2LeafOpObjT R2LeafOpObjT;
typedef struct R2LeafOpObjU R2LeafOpObjU;
typedef struct R2LeafOpObjV R2LeafOpObjV;
typedef struct R2LeafOpObjW R2LeafOpObjW;
typedef struct R2LeafOpObjX R2LeafOpObjX;
typedef struct R2LeafOpObjY R2LeafOpObjY;
typedef struct R2LeafOpObjZ R2LeafOpObjZ;
typedef struct R2LeafOpObjAA R2LeafOpObjAA;
typedef struct R2LeafOpObjAB R2LeafOpObjAB;
typedef struct R2LeafOpObjAC R2LeafOpObjAC;
typedef struct R2LeafOpObjAD R2LeafOpObjAD;
typedef struct R2LeafOpObjAE R2LeafOpObjAE;
typedef struct R2LeafOpObjAF R2LeafOpObjAF;
typedef struct R2LeafOpObjAG R2LeafOpObjAG;
typedef struct R2LeafOpObjAH R2LeafOpObjAH;
typedef struct R2LeafOpObjAI R2LeafOpObjAI;
typedef struct R2LeafOpObjAJ R2LeafOpObjAJ;
typedef struct R2LeafOpObjAK R2LeafOpObjAK;
typedef struct R2LeafOpObjAL R2LeafOpObjAL;
typedef struct R2LeafOpObjAM R2LeafOpObjAM;
/* R2LeafOpObjA: guest object layout at 0xa3c14; 83 access sites */
typedef struct __attribute__((packed)) R2LeafOpObjA {
    union {
        struct __attribute__((packed)) {
        u8 l0_pad_0[0x4];
        GT_PTR32(R2LeafOpObjA) ptr_4; /* +0x4 */
        u32 u32_8; /* +0x8 */
        u32 u32_c; /* +0xc */
        u32 u32_10; /* +0x10 */
        s32 s32_14; /* +0x14 */
        u32 u32_18; /* +0x18 */
        u32 u32_1c; /* +0x1c */
        float float_20; /* +0x20 */
        u32 u32_24; /* +0x24 */
        u32 u32_28; /* +0x28 */
        u32 u32_2c; /* +0x2c */
        u32 u32_30; /* +0x30 */
        float float_34; /* +0x34 */
        u32 u32_38; /* +0x38 */
        u32 u32_3c; /* +0x3c */
        u32 u32_40; /* +0x40 */
        u32 u32_44; /* +0x44 */
        float float_48; /* +0x48 */
        u8 l0_pad_4c[0xc];
        u16 u16_58; /* +0x58 */
        u8 u8_5a; /* +0x5a */
        u8 u8_5b; /* +0x5b */
        u8 l0_pad_5c[0x4];
        u8 u8_60; /* +0x60 */
        u8 u8_61; /* +0x61 */
        u8 u8_62; /* +0x62 */
        u8 l0_pad_63[0x1];
        u32 u32_64; /* +0x64 */
        u32 u32_68; /* +0x68 */
        union __attribute__((packed)) {
            struct __attribute__((packed)) {
        u8 u8_6c; /* +0x6c */
        u8 u8_6d; /* +0x6d */
        u8 u8_6e; /* +0x6e */
        u8 u8_6f; /* +0x6f */
            };
            float float_6c; /* +0x6c */
            s32 s32_6c; /* +0x6c */
        };
        u8 u8_70; /* +0x70 */
        u8 u8_71; /* +0x71 */
        u8 l0_pad_72[0x17];
        u8 u8_89; /* +0x89 */
        u8 l0_pad_8a[0x6];
        u8 u8_90; /* +0x90 */
        u8 l0_pad_91[0x1];
        u8 u8_92; /* +0x92 */
        u8 u8_93; /* +0x93 */
        u8 u8_94; /* +0x94 */
        u8 u8_95; /* +0x95 */
        u8 u8_96; /* +0x96 */
        u8 u8_97; /* +0x97 */
        u32 u32_98; /* +0x98 */
        u8 u8_9c; /* +0x9c */
        u8 l0_pad_9d[0x17];
        u32 u32_b4; /* +0xb4 */
        u32 u32_b8; /* +0xb8 */
        u32 u32_bc; /* +0xbc */
        u8 l0_pad_c0[0xc];
        u32 u32_cc; /* +0xcc */
        u32 u32_d0; /* +0xd0 */
        u32 u32_d4; /* +0xd4 */
        u8 l0_pad_d8[0x4];
        u32 u32_dc; /* +0xdc */
        u8 l0_pad_e0[0x4];
        u32 u32_e4; /* +0xe4 */
        u8 l0_pad_e8[0x18];
        s32 s32_100; /* +0x100 */
        s32 s32_104; /* +0x104 */
        u8 l0_pad_108[0x24];
        s32 s32_12c; /* +0x12c */
        u8 l0_pad_130[0x20];
        float float_150; /* +0x150 */
        float float_154; /* +0x154 */
        u8 l0_pad_158[0x34];
        s32 s32_18c; /* +0x18c */
        u8 l0_pad_190[0x110];
        u8 u8_2a0; /* +0x2a0 */
        u8 u8_2a1; /* +0x2a1 */
        u8 l0_pad_2a2[0x16];
        u32 u32_2b8; /* +0x2b8 */
        u8 l0_pad_2bc[0x28];
        GT_PTR32(R2LeafOpObjO) ptr_2e4; /* +0x2e4 */
        u8 l0_pad_2e8[0x354];
        u32 u32_63c; /* +0x63c */
        u8 l0_pad_640[0x8c];
        u32 u32_6cc; /* +0x6cc */
        float float_6d0; /* +0x6d0 */
        u32 u32_6d4; /* +0x6d4 */
        };
        struct __attribute__((packed)) {
        u8 l1_pad_0[0x65];
        u8 u8_65; /* +0x65 */
        u8 l1_pad_66[0x33];
        u8 u8_99; /* +0x99 */
        u8 u8_9a; /* +0x9a */
        u8 u8_9b; /* +0x9b */
        };
    };
} R2LeafOpObjA;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafOpObjA, ptr_4) == 0x4, "R2LeafOpObjA.ptr_4 offset");
_Static_assert(offsetof(R2LeafOpObjA, u32_8) == 0x8, "R2LeafOpObjA.u32_8 offset");
_Static_assert(offsetof(R2LeafOpObjA, u32_c) == 0xc, "R2LeafOpObjA.u32_c offset");
_Static_assert(offsetof(R2LeafOpObjA, u32_10) == 0x10, "R2LeafOpObjA.u32_10 offset");
_Static_assert(offsetof(R2LeafOpObjA, s32_14) == 0x14, "R2LeafOpObjA.s32_14 offset");
_Static_assert(offsetof(R2LeafOpObjA, u32_18) == 0x18, "R2LeafOpObjA.u32_18 offset");
_Static_assert(offsetof(R2LeafOpObjA, u32_1c) == 0x1c, "R2LeafOpObjA.u32_1c offset");
_Static_assert(offsetof(R2LeafOpObjA, float_20) == 0x20, "R2LeafOpObjA.float_20 offset");
_Static_assert(offsetof(R2LeafOpObjA, u32_24) == 0x24, "R2LeafOpObjA.u32_24 offset");
_Static_assert(offsetof(R2LeafOpObjA, u32_28) == 0x28, "R2LeafOpObjA.u32_28 offset");
_Static_assert(offsetof(R2LeafOpObjA, u32_2c) == 0x2c, "R2LeafOpObjA.u32_2c offset");
_Static_assert(offsetof(R2LeafOpObjA, u32_30) == 0x30, "R2LeafOpObjA.u32_30 offset");
_Static_assert(offsetof(R2LeafOpObjA, float_34) == 0x34, "R2LeafOpObjA.float_34 offset");
_Static_assert(offsetof(R2LeafOpObjA, u32_38) == 0x38, "R2LeafOpObjA.u32_38 offset");
_Static_assert(offsetof(R2LeafOpObjA, u32_3c) == 0x3c, "R2LeafOpObjA.u32_3c offset");
_Static_assert(offsetof(R2LeafOpObjA, u32_40) == 0x40, "R2LeafOpObjA.u32_40 offset");
_Static_assert(offsetof(R2LeafOpObjA, u32_44) == 0x44, "R2LeafOpObjA.u32_44 offset");
_Static_assert(offsetof(R2LeafOpObjA, float_48) == 0x48, "R2LeafOpObjA.float_48 offset");
_Static_assert(offsetof(R2LeafOpObjA, u16_58) == 0x58, "R2LeafOpObjA.u16_58 offset");
_Static_assert(offsetof(R2LeafOpObjA, u8_5a) == 0x5a, "R2LeafOpObjA.u8_5a offset");
_Static_assert(offsetof(R2LeafOpObjA, u8_5b) == 0x5b, "R2LeafOpObjA.u8_5b offset");
_Static_assert(offsetof(R2LeafOpObjA, u8_60) == 0x60, "R2LeafOpObjA.u8_60 offset");
_Static_assert(offsetof(R2LeafOpObjA, u8_61) == 0x61, "R2LeafOpObjA.u8_61 offset");
_Static_assert(offsetof(R2LeafOpObjA, u8_62) == 0x62, "R2LeafOpObjA.u8_62 offset");
_Static_assert(offsetof(R2LeafOpObjA, u32_64) == 0x64, "R2LeafOpObjA.u32_64 offset");
_Static_assert(offsetof(R2LeafOpObjA, u8_65) == 0x65, "R2LeafOpObjA.u8_65 offset");
_Static_assert(offsetof(R2LeafOpObjA, u32_68) == 0x68, "R2LeafOpObjA.u32_68 offset");
_Static_assert(offsetof(R2LeafOpObjA, u8_6c) == 0x6c, "R2LeafOpObjA.u8_6c offset");
_Static_assert(offsetof(R2LeafOpObjA, u8_6d) == 0x6d, "R2LeafOpObjA.u8_6d offset");
_Static_assert(offsetof(R2LeafOpObjA, u8_6e) == 0x6e, "R2LeafOpObjA.u8_6e offset");
_Static_assert(offsetof(R2LeafOpObjA, u8_6f) == 0x6f, "R2LeafOpObjA.u8_6f offset");
_Static_assert(offsetof(R2LeafOpObjA, float_6c) == 0x6c, "R2LeafOpObjA.float_6c offset");
_Static_assert(offsetof(R2LeafOpObjA, s32_6c) == 0x6c, "R2LeafOpObjA.s32_6c offset");
_Static_assert(offsetof(R2LeafOpObjA, u8_70) == 0x70, "R2LeafOpObjA.u8_70 offset");
_Static_assert(offsetof(R2LeafOpObjA, u8_71) == 0x71, "R2LeafOpObjA.u8_71 offset");
_Static_assert(offsetof(R2LeafOpObjA, u8_89) == 0x89, "R2LeafOpObjA.u8_89 offset");
_Static_assert(offsetof(R2LeafOpObjA, u8_90) == 0x90, "R2LeafOpObjA.u8_90 offset");
_Static_assert(offsetof(R2LeafOpObjA, u8_92) == 0x92, "R2LeafOpObjA.u8_92 offset");
_Static_assert(offsetof(R2LeafOpObjA, u8_93) == 0x93, "R2LeafOpObjA.u8_93 offset");
_Static_assert(offsetof(R2LeafOpObjA, u8_94) == 0x94, "R2LeafOpObjA.u8_94 offset");
_Static_assert(offsetof(R2LeafOpObjA, u8_95) == 0x95, "R2LeafOpObjA.u8_95 offset");
_Static_assert(offsetof(R2LeafOpObjA, u8_96) == 0x96, "R2LeafOpObjA.u8_96 offset");
_Static_assert(offsetof(R2LeafOpObjA, u8_97) == 0x97, "R2LeafOpObjA.u8_97 offset");
_Static_assert(offsetof(R2LeafOpObjA, u32_98) == 0x98, "R2LeafOpObjA.u32_98 offset");
_Static_assert(offsetof(R2LeafOpObjA, u8_99) == 0x99, "R2LeafOpObjA.u8_99 offset");
_Static_assert(offsetof(R2LeafOpObjA, u8_9a) == 0x9a, "R2LeafOpObjA.u8_9a offset");
_Static_assert(offsetof(R2LeafOpObjA, u8_9b) == 0x9b, "R2LeafOpObjA.u8_9b offset");
_Static_assert(offsetof(R2LeafOpObjA, u8_9c) == 0x9c, "R2LeafOpObjA.u8_9c offset");
_Static_assert(offsetof(R2LeafOpObjA, u32_b4) == 0xb4, "R2LeafOpObjA.u32_b4 offset");
_Static_assert(offsetof(R2LeafOpObjA, u32_b8) == 0xb8, "R2LeafOpObjA.u32_b8 offset");
_Static_assert(offsetof(R2LeafOpObjA, u32_bc) == 0xbc, "R2LeafOpObjA.u32_bc offset");
_Static_assert(offsetof(R2LeafOpObjA, u32_cc) == 0xcc, "R2LeafOpObjA.u32_cc offset");
_Static_assert(offsetof(R2LeafOpObjA, u32_d0) == 0xd0, "R2LeafOpObjA.u32_d0 offset");
_Static_assert(offsetof(R2LeafOpObjA, u32_d4) == 0xd4, "R2LeafOpObjA.u32_d4 offset");
_Static_assert(offsetof(R2LeafOpObjA, u32_dc) == 0xdc, "R2LeafOpObjA.u32_dc offset");
_Static_assert(offsetof(R2LeafOpObjA, u32_e4) == 0xe4, "R2LeafOpObjA.u32_e4 offset");
_Static_assert(offsetof(R2LeafOpObjA, s32_100) == 0x100, "R2LeafOpObjA.s32_100 offset");
_Static_assert(offsetof(R2LeafOpObjA, s32_104) == 0x104, "R2LeafOpObjA.s32_104 offset");
_Static_assert(offsetof(R2LeafOpObjA, s32_12c) == 0x12c, "R2LeafOpObjA.s32_12c offset");
_Static_assert(offsetof(R2LeafOpObjA, float_150) == 0x150, "R2LeafOpObjA.float_150 offset");
_Static_assert(offsetof(R2LeafOpObjA, float_154) == 0x154, "R2LeafOpObjA.float_154 offset");
_Static_assert(offsetof(R2LeafOpObjA, s32_18c) == 0x18c, "R2LeafOpObjA.s32_18c offset");
_Static_assert(offsetof(R2LeafOpObjA, u8_2a0) == 0x2a0, "R2LeafOpObjA.u8_2a0 offset");
_Static_assert(offsetof(R2LeafOpObjA, u8_2a1) == 0x2a1, "R2LeafOpObjA.u8_2a1 offset");
_Static_assert(offsetof(R2LeafOpObjA, u32_2b8) == 0x2b8, "R2LeafOpObjA.u32_2b8 offset");
_Static_assert(offsetof(R2LeafOpObjA, ptr_2e4) == 0x2e4, "R2LeafOpObjA.ptr_2e4 offset");
_Static_assert(offsetof(R2LeafOpObjA, u32_63c) == 0x63c, "R2LeafOpObjA.u32_63c offset");
_Static_assert(offsetof(R2LeafOpObjA, u32_6cc) == 0x6cc, "R2LeafOpObjA.u32_6cc offset");
_Static_assert(offsetof(R2LeafOpObjA, float_6d0) == 0x6d0, "R2LeafOpObjA.float_6d0 offset");
_Static_assert(offsetof(R2LeafOpObjA, u32_6d4) == 0x6d4, "R2LeafOpObjA.u32_6d4 offset");
_Static_assert(sizeof(R2LeafOpObjA) == 0x6d8, "R2LeafOpObjA size");
#endif
/* R2LeafOpObjB: guest object layout at 0xa745c; 1 access sites */
typedef struct __attribute__((packed)) R2LeafOpObjB {
    u8 pad_0[0x3c8];
    u32 u32_3c8; /* +0x3c8 */
    u32 u32_3cc; /* +0x3cc */
    u32 u32_3d0; /* +0x3d0 */
    u32 u32_3d4; /* +0x3d4 */
    u32 u32_3d8; /* +0x3d8 */
    u32 u32_3dc; /* +0x3dc */
    u8 pad_3e0[0x8];
    u32 u32_3e8; /* +0x3e8 */
    u32 u32_3ec; /* +0x3ec */
    u8 pad_3f0[0x48];
    u8 u8_438; /* +0x438 */
    u8 u8_439; /* +0x439 */
    u8 u8_43a; /* +0x43a */
    u8 pad_43b[0x1];
    u8 u8_43c; /* +0x43c */
    u8 u8_43d; /* +0x43d */
    u8 pad_43e[0x1];
    u8 u8_43f; /* +0x43f */
} R2LeafOpObjB;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafOpObjB, u32_3c8) == 0x3c8, "R2LeafOpObjB.u32_3c8 offset");
_Static_assert(offsetof(R2LeafOpObjB, u32_3cc) == 0x3cc, "R2LeafOpObjB.u32_3cc offset");
_Static_assert(offsetof(R2LeafOpObjB, u32_3d0) == 0x3d0, "R2LeafOpObjB.u32_3d0 offset");
_Static_assert(offsetof(R2LeafOpObjB, u32_3d4) == 0x3d4, "R2LeafOpObjB.u32_3d4 offset");
_Static_assert(offsetof(R2LeafOpObjB, u32_3d8) == 0x3d8, "R2LeafOpObjB.u32_3d8 offset");
_Static_assert(offsetof(R2LeafOpObjB, u32_3dc) == 0x3dc, "R2LeafOpObjB.u32_3dc offset");
_Static_assert(offsetof(R2LeafOpObjB, u32_3e8) == 0x3e8, "R2LeafOpObjB.u32_3e8 offset");
_Static_assert(offsetof(R2LeafOpObjB, u32_3ec) == 0x3ec, "R2LeafOpObjB.u32_3ec offset");
_Static_assert(offsetof(R2LeafOpObjB, u8_438) == 0x438, "R2LeafOpObjB.u8_438 offset");
_Static_assert(offsetof(R2LeafOpObjB, u8_439) == 0x439, "R2LeafOpObjB.u8_439 offset");
_Static_assert(offsetof(R2LeafOpObjB, u8_43a) == 0x43a, "R2LeafOpObjB.u8_43a offset");
_Static_assert(offsetof(R2LeafOpObjB, u8_43c) == 0x43c, "R2LeafOpObjB.u8_43c offset");
_Static_assert(offsetof(R2LeafOpObjB, u8_43d) == 0x43d, "R2LeafOpObjB.u8_43d offset");
_Static_assert(offsetof(R2LeafOpObjB, u8_43f) == 0x43f, "R2LeafOpObjB.u8_43f offset");
_Static_assert(sizeof(R2LeafOpObjB) == 0x440, "R2LeafOpObjB size");
#endif
/* R2LeafOpObjC: guest object layout at 0xad6d4; 11 access sites */
typedef struct __attribute__((packed)) R2LeafOpObjC {
    u8 pad_0[0x4];
    GT_PTR32(R2LeafOpObjC) ptr_4; /* +0x4 */
    u8 pad_8[0x2c4];
    u32 arr_u32_2cc[1]; /* +0x2cc */
    u8 pad_2d0[0x10];
    u32 u32_2e0; /* +0x2e0 */
    u8 pad_2e4[0x14];
    u32 u32_2f8; /* +0x2f8 */
    u8 pad_2fc[0x28];
    u32 u32_324; /* +0x324 */
    u8 u8_328; /* +0x328 */
    u8 pad_329[0x1];
    u8 u8_32a; /* +0x32a */
} R2LeafOpObjC;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafOpObjC, ptr_4) == 0x4, "R2LeafOpObjC.ptr_4 offset");
_Static_assert(offsetof(R2LeafOpObjC, arr_u32_2cc) == 0x2cc, "R2LeafOpObjC.arr_u32_2cc offset");
_Static_assert(offsetof(R2LeafOpObjC, u32_2e0) == 0x2e0, "R2LeafOpObjC.u32_2e0 offset");
_Static_assert(offsetof(R2LeafOpObjC, u32_2f8) == 0x2f8, "R2LeafOpObjC.u32_2f8 offset");
_Static_assert(offsetof(R2LeafOpObjC, u32_324) == 0x324, "R2LeafOpObjC.u32_324 offset");
_Static_assert(offsetof(R2LeafOpObjC, u8_328) == 0x328, "R2LeafOpObjC.u8_328 offset");
_Static_assert(offsetof(R2LeafOpObjC, u8_32a) == 0x32a, "R2LeafOpObjC.u8_32a offset");
_Static_assert(sizeof(R2LeafOpObjC) == 0x32b, "R2LeafOpObjC size");
#endif
/* R2LeafOpObjD: guest object layout at 0xad9e8; 7 access sites */
typedef struct __attribute__((packed)) R2LeafOpObjD {
    u8 pad_0[0x4];
    u32 u32_4; /* +0x4 */
    u32 u32_8; /* +0x8 */
    u32 u32_c; /* +0xc */
    GT_PTR32(u32) ptr_10; /* +0x10 */
} R2LeafOpObjD;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafOpObjD, u32_4) == 0x4, "R2LeafOpObjD.u32_4 offset");
_Static_assert(offsetof(R2LeafOpObjD, u32_8) == 0x8, "R2LeafOpObjD.u32_8 offset");
_Static_assert(offsetof(R2LeafOpObjD, u32_c) == 0xc, "R2LeafOpObjD.u32_c offset");
_Static_assert(offsetof(R2LeafOpObjD, ptr_10) == 0x10, "R2LeafOpObjD.ptr_10 offset");
_Static_assert(sizeof(R2LeafOpObjD) == 0x14, "R2LeafOpObjD size");
#endif
/* R2LeafOpObjE: guest object layout at 0xb74b8; 4 access sites */
typedef struct __attribute__((packed)) R2LeafOpObjE {
    u8 pad_0[0x20];
    float float_20; /* +0x20 */
    float float_24; /* +0x24 */
    float float_28; /* +0x28 */
    u8 pad_2c[0x3c];
    u16 u16_68; /* +0x68 */
    u16 u16_6a; /* +0x6a */
    u8 pad_6c[0x12c];
    float float_198; /* +0x198 */
    float float_19c; /* +0x19c */
    float float_1a0; /* +0x1a0 */
    float float_1a4; /* +0x1a4 */
} R2LeafOpObjE;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafOpObjE, float_20) == 0x20, "R2LeafOpObjE.float_20 offset");
_Static_assert(offsetof(R2LeafOpObjE, float_24) == 0x24, "R2LeafOpObjE.float_24 offset");
_Static_assert(offsetof(R2LeafOpObjE, float_28) == 0x28, "R2LeafOpObjE.float_28 offset");
_Static_assert(offsetof(R2LeafOpObjE, u16_68) == 0x68, "R2LeafOpObjE.u16_68 offset");
_Static_assert(offsetof(R2LeafOpObjE, u16_6a) == 0x6a, "R2LeafOpObjE.u16_6a offset");
_Static_assert(offsetof(R2LeafOpObjE, float_198) == 0x198, "R2LeafOpObjE.float_198 offset");
_Static_assert(offsetof(R2LeafOpObjE, float_19c) == 0x19c, "R2LeafOpObjE.float_19c offset");
_Static_assert(offsetof(R2LeafOpObjE, float_1a0) == 0x1a0, "R2LeafOpObjE.float_1a0 offset");
_Static_assert(offsetof(R2LeafOpObjE, float_1a4) == 0x1a4, "R2LeafOpObjE.float_1a4 offset");
_Static_assert(sizeof(R2LeafOpObjE) == 0x1a8, "R2LeafOpObjE size");
#endif
/* R2LeafOpObjF: guest object layout at 0xb7b98; 21 access sites */
typedef struct __attribute__((packed)) R2LeafOpObjF {
    union {
        struct __attribute__((packed)) {
        u8 l0_pad_0[0x8];
        GT_PTR32(R2LeafOpObjF) ptr_8; /* +0x8 */
        u32 u32_c; /* +0xc */
        u32 u32_10; /* +0x10 */
        u32 u32_14; /* +0x14 */
        u8 l0_pad_18[0x4];
        u32 u32_1c; /* +0x1c */
        float float_20; /* +0x20 */
        GT_PTR32(R2LeafOpObjF) ptr_24; /* +0x24 */
        u8 l0_pad_28[0x4];
        u32 u32_2c; /* +0x2c */
        u8 l0_pad_30[0x14];
        u32 u32_44; /* +0x44 */
        u16 u16_48; /* +0x48 */
        u8 u8_4a; /* +0x4a */
        u8 u8_4b; /* +0x4b */
        u8 l0_pad_4c[0x4];
        u8 u8_50; /* +0x50 */
        u8 u8_51; /* +0x51 */
        u8 l0_pad_52[0x6];
        u32 u32_58; /* +0x58 */
        u32 u32_5c; /* +0x5c */
        u32 u32_60; /* +0x60 */
        u8 l0_pad_64[0xa];
        u8 u8_6e; /* +0x6e */
        u8 l0_pad_6f[0x29];
        u32 u32_98; /* +0x98 */
        u32 u32_9c; /* +0x9c */
        u8 u8_a0; /* +0xa0 */
        u8 u8_a1; /* +0xa1 */
        u8 l0_pad_a2[0x2];
        u8 u8_a4; /* +0xa4 */
        u8 l0_pad_a5[0xef];
        u8 u8_194; /* +0x194 */
        s32 s32_195; /* +0x195 */
        u8 l0_pad_199[0x14b];
        u32 u32_2e4; /* +0x2e4 */
        u8 l0_pad_2e8[0x1e98];
        u8 u8_2180; /* +0x2180 */
        };
        struct __attribute__((packed)) {
        u8 l1_pad_0[0x196];
        s32 s32_196; /* +0x196 */
        };
    };
} R2LeafOpObjF;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafOpObjF, ptr_8) == 0x8, "R2LeafOpObjF.ptr_8 offset");
_Static_assert(offsetof(R2LeafOpObjF, u32_c) == 0xc, "R2LeafOpObjF.u32_c offset");
_Static_assert(offsetof(R2LeafOpObjF, u32_10) == 0x10, "R2LeafOpObjF.u32_10 offset");
_Static_assert(offsetof(R2LeafOpObjF, u32_14) == 0x14, "R2LeafOpObjF.u32_14 offset");
_Static_assert(offsetof(R2LeafOpObjF, u32_1c) == 0x1c, "R2LeafOpObjF.u32_1c offset");
_Static_assert(offsetof(R2LeafOpObjF, float_20) == 0x20, "R2LeafOpObjF.float_20 offset");
_Static_assert(offsetof(R2LeafOpObjF, ptr_24) == 0x24, "R2LeafOpObjF.ptr_24 offset");
_Static_assert(offsetof(R2LeafOpObjF, u32_2c) == 0x2c, "R2LeafOpObjF.u32_2c offset");
_Static_assert(offsetof(R2LeafOpObjF, u32_44) == 0x44, "R2LeafOpObjF.u32_44 offset");
_Static_assert(offsetof(R2LeafOpObjF, u16_48) == 0x48, "R2LeafOpObjF.u16_48 offset");
_Static_assert(offsetof(R2LeafOpObjF, u8_4a) == 0x4a, "R2LeafOpObjF.u8_4a offset");
_Static_assert(offsetof(R2LeafOpObjF, u8_4b) == 0x4b, "R2LeafOpObjF.u8_4b offset");
_Static_assert(offsetof(R2LeafOpObjF, u8_50) == 0x50, "R2LeafOpObjF.u8_50 offset");
_Static_assert(offsetof(R2LeafOpObjF, u8_51) == 0x51, "R2LeafOpObjF.u8_51 offset");
_Static_assert(offsetof(R2LeafOpObjF, u32_58) == 0x58, "R2LeafOpObjF.u32_58 offset");
_Static_assert(offsetof(R2LeafOpObjF, u32_5c) == 0x5c, "R2LeafOpObjF.u32_5c offset");
_Static_assert(offsetof(R2LeafOpObjF, u32_60) == 0x60, "R2LeafOpObjF.u32_60 offset");
_Static_assert(offsetof(R2LeafOpObjF, u8_6e) == 0x6e, "R2LeafOpObjF.u8_6e offset");
_Static_assert(offsetof(R2LeafOpObjF, u32_98) == 0x98, "R2LeafOpObjF.u32_98 offset");
_Static_assert(offsetof(R2LeafOpObjF, u32_9c) == 0x9c, "R2LeafOpObjF.u32_9c offset");
_Static_assert(offsetof(R2LeafOpObjF, u8_a0) == 0xa0, "R2LeafOpObjF.u8_a0 offset");
_Static_assert(offsetof(R2LeafOpObjF, u8_a1) == 0xa1, "R2LeafOpObjF.u8_a1 offset");
_Static_assert(offsetof(R2LeafOpObjF, u8_a4) == 0xa4, "R2LeafOpObjF.u8_a4 offset");
_Static_assert(offsetof(R2LeafOpObjF, u8_194) == 0x194, "R2LeafOpObjF.u8_194 offset");
_Static_assert(offsetof(R2LeafOpObjF, s32_195) == 0x195, "R2LeafOpObjF.s32_195 offset");
_Static_assert(offsetof(R2LeafOpObjF, s32_196) == 0x196, "R2LeafOpObjF.s32_196 offset");
_Static_assert(offsetof(R2LeafOpObjF, u32_2e4) == 0x2e4, "R2LeafOpObjF.u32_2e4 offset");
_Static_assert(offsetof(R2LeafOpObjF, u8_2180) == 0x2180, "R2LeafOpObjF.u8_2180 offset");
_Static_assert(sizeof(R2LeafOpObjF) == 0x2181, "R2LeafOpObjF size");
#endif
/* R2LeafOpObjG: guest object layout at 0xb923c; 1 access sites */
typedef struct __attribute__((packed)) R2LeafOpObjG {
    u8 pad_0[0x1];
    s8 s8_1; /* +0x1 */
} R2LeafOpObjG;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafOpObjG, s8_1) == 0x1, "R2LeafOpObjG.s8_1 offset");
_Static_assert(sizeof(R2LeafOpObjG) == 0x2, "R2LeafOpObjG size");
#endif
/* R2LeafOpObjH: guest object layout at 0xc141c; 3 access sites */
typedef struct __attribute__((packed)) R2LeafOpObjH {
    u32 u32_0; /* +0x0 */
} R2LeafOpObjH;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafOpObjH, u32_0) == 0x0, "R2LeafOpObjH.u32_0 offset");
_Static_assert(sizeof(R2LeafOpObjH) == 0x4, "R2LeafOpObjH size");
#endif
/* R2LeafOpObjI: guest object layout at 0xcaa34; 4 access sites */
typedef struct __attribute__((packed)) R2LeafOpObjI {
    u8 pad_0[0x4a];
    s16 s16_4a; /* +0x4a */
    s16 s16_4c; /* +0x4c */
    s16 s16_4e; /* +0x4e */
    float float_50; /* +0x50 */
    float float_54; /* +0x54 */
    float float_58; /* +0x58 */
    u8 pad_5c[0x64];
    u32 u32_c0; /* +0xc0 */
    u32 u32_c4; /* +0xc4 */
    u8 pad_c8[0x20];
    u32 u32_e8; /* +0xe8 */
    u8 pad_ec[0x28];
    u32 u32_114; /* +0x114 */
    u32 u32_118; /* +0x118 */
    u32 u32_11c; /* +0x11c */
    u32 u32_120; /* +0x120 */
    u8 pad_124[0x4];
    u32 u32_128; /* +0x128 */
    u32 u32_12c; /* +0x12c */
    u32 u32_130; /* +0x130 */
    u32 u32_134; /* +0x134 */
    u32 u32_138; /* +0x138 */
    u32 u32_13c; /* +0x13c */
} R2LeafOpObjI;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafOpObjI, s16_4a) == 0x4a, "R2LeafOpObjI.s16_4a offset");
_Static_assert(offsetof(R2LeafOpObjI, s16_4c) == 0x4c, "R2LeafOpObjI.s16_4c offset");
_Static_assert(offsetof(R2LeafOpObjI, s16_4e) == 0x4e, "R2LeafOpObjI.s16_4e offset");
_Static_assert(offsetof(R2LeafOpObjI, float_50) == 0x50, "R2LeafOpObjI.float_50 offset");
_Static_assert(offsetof(R2LeafOpObjI, float_54) == 0x54, "R2LeafOpObjI.float_54 offset");
_Static_assert(offsetof(R2LeafOpObjI, float_58) == 0x58, "R2LeafOpObjI.float_58 offset");
_Static_assert(offsetof(R2LeafOpObjI, u32_c0) == 0xc0, "R2LeafOpObjI.u32_c0 offset");
_Static_assert(offsetof(R2LeafOpObjI, u32_c4) == 0xc4, "R2LeafOpObjI.u32_c4 offset");
_Static_assert(offsetof(R2LeafOpObjI, u32_e8) == 0xe8, "R2LeafOpObjI.u32_e8 offset");
_Static_assert(offsetof(R2LeafOpObjI, u32_114) == 0x114, "R2LeafOpObjI.u32_114 offset");
_Static_assert(offsetof(R2LeafOpObjI, u32_118) == 0x118, "R2LeafOpObjI.u32_118 offset");
_Static_assert(offsetof(R2LeafOpObjI, u32_11c) == 0x11c, "R2LeafOpObjI.u32_11c offset");
_Static_assert(offsetof(R2LeafOpObjI, u32_120) == 0x120, "R2LeafOpObjI.u32_120 offset");
_Static_assert(offsetof(R2LeafOpObjI, u32_128) == 0x128, "R2LeafOpObjI.u32_128 offset");
_Static_assert(offsetof(R2LeafOpObjI, u32_12c) == 0x12c, "R2LeafOpObjI.u32_12c offset");
_Static_assert(offsetof(R2LeafOpObjI, u32_130) == 0x130, "R2LeafOpObjI.u32_130 offset");
_Static_assert(offsetof(R2LeafOpObjI, u32_134) == 0x134, "R2LeafOpObjI.u32_134 offset");
_Static_assert(offsetof(R2LeafOpObjI, u32_138) == 0x138, "R2LeafOpObjI.u32_138 offset");
_Static_assert(offsetof(R2LeafOpObjI, u32_13c) == 0x13c, "R2LeafOpObjI.u32_13c offset");
_Static_assert(sizeof(R2LeafOpObjI) == 0x140, "R2LeafOpObjI size");
#endif
/* R2LeafOpObjJ: guest object layout at 0xcc580; 9 access sites */
typedef struct __attribute__((packed)) R2LeafOpObjJ {
    u32 arr_u32_0[1]; /* +0x0 */
    u8 pad_4[0x20];
    s8 s8_24; /* +0x24 */
    u8 u8_25; /* +0x25 */
    u8 u8_26; /* +0x26 */
    u8 u8_27; /* +0x27 */
    u8 pad_28[0x18];
    u32 u32_40; /* +0x40 */
    u32 u32_44; /* +0x44 */
    u8 pad_48[0x4];
    s32 s32_4c; /* +0x4c */
    u8 pad_50[0x24];
    u32 u32_74; /* +0x74 */
    u32 u32_78; /* +0x78 */
    u32 u32_7c; /* +0x7c */
    u8 pad_80[0x114];
    u32 u32_194; /* +0x194 */
    u8 u8_198; /* +0x198 */
    u8 u8_199; /* +0x199 */
} R2LeafOpObjJ;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafOpObjJ, arr_u32_0) == 0x0, "R2LeafOpObjJ.arr_u32_0 offset");
_Static_assert(offsetof(R2LeafOpObjJ, s8_24) == 0x24, "R2LeafOpObjJ.s8_24 offset");
_Static_assert(offsetof(R2LeafOpObjJ, u8_25) == 0x25, "R2LeafOpObjJ.u8_25 offset");
_Static_assert(offsetof(R2LeafOpObjJ, u8_26) == 0x26, "R2LeafOpObjJ.u8_26 offset");
_Static_assert(offsetof(R2LeafOpObjJ, u8_27) == 0x27, "R2LeafOpObjJ.u8_27 offset");
_Static_assert(offsetof(R2LeafOpObjJ, u32_40) == 0x40, "R2LeafOpObjJ.u32_40 offset");
_Static_assert(offsetof(R2LeafOpObjJ, u32_44) == 0x44, "R2LeafOpObjJ.u32_44 offset");
_Static_assert(offsetof(R2LeafOpObjJ, s32_4c) == 0x4c, "R2LeafOpObjJ.s32_4c offset");
_Static_assert(offsetof(R2LeafOpObjJ, u32_74) == 0x74, "R2LeafOpObjJ.u32_74 offset");
_Static_assert(offsetof(R2LeafOpObjJ, u32_78) == 0x78, "R2LeafOpObjJ.u32_78 offset");
_Static_assert(offsetof(R2LeafOpObjJ, u32_7c) == 0x7c, "R2LeafOpObjJ.u32_7c offset");
_Static_assert(offsetof(R2LeafOpObjJ, u32_194) == 0x194, "R2LeafOpObjJ.u32_194 offset");
_Static_assert(offsetof(R2LeafOpObjJ, u8_198) == 0x198, "R2LeafOpObjJ.u8_198 offset");
_Static_assert(offsetof(R2LeafOpObjJ, u8_199) == 0x199, "R2LeafOpObjJ.u8_199 offset");
_Static_assert(sizeof(R2LeafOpObjJ) == 0x19a, "R2LeafOpObjJ size");
#endif
/* R2LeafOpObjK: guest object layout at 0xd06b8; 1 access sites */
typedef struct __attribute__((packed)) R2LeafOpObjK {
    u8 pad_0[0x78];
    s8 s8_78; /* +0x78 */
} R2LeafOpObjK;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafOpObjK, s8_78) == 0x78, "R2LeafOpObjK.s8_78 offset");
_Static_assert(sizeof(R2LeafOpObjK) == 0x79, "R2LeafOpObjK size");
#endif
/* R2LeafOpObjL: guest object layout at 0xd3744; 3 access sites */
typedef struct __attribute__((packed)) R2LeafOpObjL {
    u8 pad_0[0x25];
    u8 u8_25; /* +0x25 */
    u8 pad_26[0x590];
    s8 s8_5b6; /* +0x5b6 */
    s8 s8_5b7; /* +0x5b7 */
    u8 u8_5b8; /* +0x5b8 */
    u8 pad_5b9[0x87];
    s32 s32_640; /* +0x640 */
} R2LeafOpObjL;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafOpObjL, u8_25) == 0x25, "R2LeafOpObjL.u8_25 offset");
_Static_assert(offsetof(R2LeafOpObjL, s8_5b6) == 0x5b6, "R2LeafOpObjL.s8_5b6 offset");
_Static_assert(offsetof(R2LeafOpObjL, s8_5b7) == 0x5b7, "R2LeafOpObjL.s8_5b7 offset");
_Static_assert(offsetof(R2LeafOpObjL, u8_5b8) == 0x5b8, "R2LeafOpObjL.u8_5b8 offset");
_Static_assert(offsetof(R2LeafOpObjL, s32_640) == 0x640, "R2LeafOpObjL.s32_640 offset");
_Static_assert(sizeof(R2LeafOpObjL) == 0x644, "R2LeafOpObjL size");
#endif
/* R2LeafOpObjM: guest object layout at 0xd40c0; 1 access sites */
typedef struct __attribute__((packed)) R2LeafOpObjM {
    u8 pad_0[0x710];
    u32 u32_710; /* +0x710 */
    u32 u32_714; /* +0x714 */
} R2LeafOpObjM;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafOpObjM, u32_710) == 0x710, "R2LeafOpObjM.u32_710 offset");
_Static_assert(offsetof(R2LeafOpObjM, u32_714) == 0x714, "R2LeafOpObjM.u32_714 offset");
_Static_assert(sizeof(R2LeafOpObjM) == 0x718, "R2LeafOpObjM size");
#endif
/* R2LeafOpObjN: guest object layout at 0xd5fac; 18 access sites */
typedef struct __attribute__((packed)) R2LeafOpObjN {
    u8 pad_0[0x4];
    s32 s32_4; /* +0x4 */
    u8 pad_8[0xc];
    float float_14; /* +0x14 */
    u8 pad_18[0x8];
    u64 u64_20; /* +0x20 */
    u8 pad_28[0x8];
    s8 s8_30; /* +0x30 */
    u8 pad_31[0x7];
    s32 s32_38; /* +0x38 */
    s32 s32_3c; /* +0x3c */
    s32 s32_40; /* +0x40 */
    s32 s32_44; /* +0x44 */
    GT_PTR32(R2LeafOpObjZ) ptr_48; /* +0x48 */
    s32 s32_4c; /* +0x4c */
    u8 pad_50[0x58];
    u32 u32_a8; /* +0xa8 */
    u32 u32_ac; /* +0xac */
    u8 pad_b0[0x10];
    s32 s32_c0; /* +0xc0 */
    u8 pad_c4[0x6c];
    GT_PTR32(R2LeafOpObjN) ptr_130; /* +0x130 */
    u8 pad_134[0x481];
    u8 u8_5b5; /* +0x5b5 */
} R2LeafOpObjN;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafOpObjN, s32_4) == 0x4, "R2LeafOpObjN.s32_4 offset");
_Static_assert(offsetof(R2LeafOpObjN, float_14) == 0x14, "R2LeafOpObjN.float_14 offset");
_Static_assert(offsetof(R2LeafOpObjN, u64_20) == 0x20, "R2LeafOpObjN.u64_20 offset");
_Static_assert(offsetof(R2LeafOpObjN, s8_30) == 0x30, "R2LeafOpObjN.s8_30 offset");
_Static_assert(offsetof(R2LeafOpObjN, s32_38) == 0x38, "R2LeafOpObjN.s32_38 offset");
_Static_assert(offsetof(R2LeafOpObjN, s32_3c) == 0x3c, "R2LeafOpObjN.s32_3c offset");
_Static_assert(offsetof(R2LeafOpObjN, s32_40) == 0x40, "R2LeafOpObjN.s32_40 offset");
_Static_assert(offsetof(R2LeafOpObjN, s32_44) == 0x44, "R2LeafOpObjN.s32_44 offset");
_Static_assert(offsetof(R2LeafOpObjN, ptr_48) == 0x48, "R2LeafOpObjN.ptr_48 offset");
_Static_assert(offsetof(R2LeafOpObjN, s32_4c) == 0x4c, "R2LeafOpObjN.s32_4c offset");
_Static_assert(offsetof(R2LeafOpObjN, u32_a8) == 0xa8, "R2LeafOpObjN.u32_a8 offset");
_Static_assert(offsetof(R2LeafOpObjN, u32_ac) == 0xac, "R2LeafOpObjN.u32_ac offset");
_Static_assert(offsetof(R2LeafOpObjN, s32_c0) == 0xc0, "R2LeafOpObjN.s32_c0 offset");
_Static_assert(offsetof(R2LeafOpObjN, ptr_130) == 0x130, "R2LeafOpObjN.ptr_130 offset");
_Static_assert(offsetof(R2LeafOpObjN, u8_5b5) == 0x5b5, "R2LeafOpObjN.u8_5b5 offset");
_Static_assert(sizeof(R2LeafOpObjN) == 0x5b6, "R2LeafOpObjN size");
#endif
/* R2LeafOpObjO: guest object layout at 0xe3ebc; 31 access sites */
typedef struct __attribute__((packed)) R2LeafOpObjO {
    union {
        struct __attribute__((packed)) {
        u8 l0_pad_0[0x1];
        u8 u8_1; /* +0x1 */
        u8 l0_pad_2[0x1];
        u8 u8_3; /* +0x3 */
        s32 s32_4; /* +0x4 */
        u32 u32_8; /* +0x8 */
        u32 u32_c; /* +0xc */
        u8 u8_10; /* +0x10 */
        s8 s8_11; /* +0x11 */
        u8 u8_12; /* +0x12 */
        u8 u8_13; /* +0x13 */
        u8 u8_14; /* +0x14 */
        s8 s8_15; /* +0x15 */
        u8 l0_pad_16[0x2];
        u32 u32_18; /* +0x18 */
        u32 u32_1c; /* +0x1c */
        u8 l0_pad_20[0x2];
        u8 u8_22; /* +0x22 */
        u8 l0_pad_23[0xd];
        u32 u32_30; /* +0x30 */
        u8 l0_pad_34[0x2];
        u8 u8_36; /* +0x36 */
        u8 l0_pad_37[0x1];
        u32 u32_38; /* +0x38 */
        s8 s8_3c; /* +0x3c */
        u8 u8_3d; /* +0x3d */
        u8 u8_3e; /* +0x3e */
        u8 l0_pad_3f[0x1bd];
        s32 s32_1fc; /* +0x1fc */
        u8 l0_pad_200[0xa2];
        u8 u8_2a2; /* +0x2a2 */
        u8 l0_pad_2a3[0x11];
        u8 u8_2b4; /* +0x2b4 */
        u8 l0_pad_2b5[0x2];
        u8 u8_2b7; /* +0x2b7 */
        s32 s32_2b8; /* +0x2b8 */
        u8 l0_pad_2bc[0x8];
        u32 u32_2c4; /* +0x2c4 */
        u8 l0_pad_2c8[0x8];
        u32 u32_2d0; /* +0x2d0 */
        s32 s32_2d4; /* +0x2d4 */
        u32 u32_2d8; /* +0x2d8 */
        u32 u32_2dc; /* +0x2dc */
        u32 u32_2e0; /* +0x2e0 */
        GT_PTR32(R2LeafOpObjO) ptr_2e4; /* +0x2e4 */
        };
        struct __attribute__((packed)) {
        u8 l1_pad_0[0x19];
        u8 u8_19; /* +0x19 */
        };
    };
} R2LeafOpObjO;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafOpObjO, u8_1) == 0x1, "R2LeafOpObjO.u8_1 offset");
_Static_assert(offsetof(R2LeafOpObjO, u8_3) == 0x3, "R2LeafOpObjO.u8_3 offset");
_Static_assert(offsetof(R2LeafOpObjO, s32_4) == 0x4, "R2LeafOpObjO.s32_4 offset");
_Static_assert(offsetof(R2LeafOpObjO, u32_8) == 0x8, "R2LeafOpObjO.u32_8 offset");
_Static_assert(offsetof(R2LeafOpObjO, u32_c) == 0xc, "R2LeafOpObjO.u32_c offset");
_Static_assert(offsetof(R2LeafOpObjO, u8_10) == 0x10, "R2LeafOpObjO.u8_10 offset");
_Static_assert(offsetof(R2LeafOpObjO, s8_11) == 0x11, "R2LeafOpObjO.s8_11 offset");
_Static_assert(offsetof(R2LeafOpObjO, u8_12) == 0x12, "R2LeafOpObjO.u8_12 offset");
_Static_assert(offsetof(R2LeafOpObjO, u8_13) == 0x13, "R2LeafOpObjO.u8_13 offset");
_Static_assert(offsetof(R2LeafOpObjO, u8_14) == 0x14, "R2LeafOpObjO.u8_14 offset");
_Static_assert(offsetof(R2LeafOpObjO, s8_15) == 0x15, "R2LeafOpObjO.s8_15 offset");
_Static_assert(offsetof(R2LeafOpObjO, u32_18) == 0x18, "R2LeafOpObjO.u32_18 offset");
_Static_assert(offsetof(R2LeafOpObjO, u8_19) == 0x19, "R2LeafOpObjO.u8_19 offset");
_Static_assert(offsetof(R2LeafOpObjO, u32_1c) == 0x1c, "R2LeafOpObjO.u32_1c offset");
_Static_assert(offsetof(R2LeafOpObjO, u8_22) == 0x22, "R2LeafOpObjO.u8_22 offset");
_Static_assert(offsetof(R2LeafOpObjO, u32_30) == 0x30, "R2LeafOpObjO.u32_30 offset");
_Static_assert(offsetof(R2LeafOpObjO, u8_36) == 0x36, "R2LeafOpObjO.u8_36 offset");
_Static_assert(offsetof(R2LeafOpObjO, u32_38) == 0x38, "R2LeafOpObjO.u32_38 offset");
_Static_assert(offsetof(R2LeafOpObjO, s8_3c) == 0x3c, "R2LeafOpObjO.s8_3c offset");
_Static_assert(offsetof(R2LeafOpObjO, u8_3d) == 0x3d, "R2LeafOpObjO.u8_3d offset");
_Static_assert(offsetof(R2LeafOpObjO, u8_3e) == 0x3e, "R2LeafOpObjO.u8_3e offset");
_Static_assert(offsetof(R2LeafOpObjO, s32_1fc) == 0x1fc, "R2LeafOpObjO.s32_1fc offset");
_Static_assert(offsetof(R2LeafOpObjO, u8_2a2) == 0x2a2, "R2LeafOpObjO.u8_2a2 offset");
_Static_assert(offsetof(R2LeafOpObjO, u8_2b4) == 0x2b4, "R2LeafOpObjO.u8_2b4 offset");
_Static_assert(offsetof(R2LeafOpObjO, u8_2b7) == 0x2b7, "R2LeafOpObjO.u8_2b7 offset");
_Static_assert(offsetof(R2LeafOpObjO, s32_2b8) == 0x2b8, "R2LeafOpObjO.s32_2b8 offset");
_Static_assert(offsetof(R2LeafOpObjO, u32_2c4) == 0x2c4, "R2LeafOpObjO.u32_2c4 offset");
_Static_assert(offsetof(R2LeafOpObjO, u32_2d0) == 0x2d0, "R2LeafOpObjO.u32_2d0 offset");
_Static_assert(offsetof(R2LeafOpObjO, s32_2d4) == 0x2d4, "R2LeafOpObjO.s32_2d4 offset");
_Static_assert(offsetof(R2LeafOpObjO, u32_2d8) == 0x2d8, "R2LeafOpObjO.u32_2d8 offset");
_Static_assert(offsetof(R2LeafOpObjO, u32_2dc) == 0x2dc, "R2LeafOpObjO.u32_2dc offset");
_Static_assert(offsetof(R2LeafOpObjO, u32_2e0) == 0x2e0, "R2LeafOpObjO.u32_2e0 offset");
_Static_assert(offsetof(R2LeafOpObjO, ptr_2e4) == 0x2e4, "R2LeafOpObjO.ptr_2e4 offset");
_Static_assert(sizeof(R2LeafOpObjO) == 0x2e8, "R2LeafOpObjO size");
#endif
/* R2LeafOpObjP: guest object layout at 0xe7300; 1 access sites */
typedef struct __attribute__((packed)) R2LeafOpObjP {
    u8 pad_0[0x530];
    s32 s32_530; /* +0x530 */
} R2LeafOpObjP;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafOpObjP, s32_530) == 0x530, "R2LeafOpObjP.s32_530 offset");
_Static_assert(sizeof(R2LeafOpObjP) == 0x534, "R2LeafOpObjP size");
#endif
/* R2LeafOpObjQ: guest object layout at 0xe8a38; 5 access sites */
typedef struct __attribute__((packed)) R2LeafOpObjQ {
    u8 pad_0[0x1a];
    s8 s8_1a; /* +0x1a */
    u8 pad_1b[0x101];
    GT_PTR32(R2LeafOpObjQ) ptr_11c; /* +0x11c */
    u8 pad_120[0x41c];
    s32 s32_53c; /* +0x53c */
    s32 s32_540; /* +0x540 */
    s32 s32_544; /* +0x544 */
} R2LeafOpObjQ;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafOpObjQ, s8_1a) == 0x1a, "R2LeafOpObjQ.s8_1a offset");
_Static_assert(offsetof(R2LeafOpObjQ, ptr_11c) == 0x11c, "R2LeafOpObjQ.ptr_11c offset");
_Static_assert(offsetof(R2LeafOpObjQ, s32_53c) == 0x53c, "R2LeafOpObjQ.s32_53c offset");
_Static_assert(offsetof(R2LeafOpObjQ, s32_540) == 0x540, "R2LeafOpObjQ.s32_540 offset");
_Static_assert(offsetof(R2LeafOpObjQ, s32_544) == 0x544, "R2LeafOpObjQ.s32_544 offset");
_Static_assert(sizeof(R2LeafOpObjQ) == 0x548, "R2LeafOpObjQ size");
#endif
/* R2LeafOpObjR: guest object layout at 0xe8b1c; 1 access sites */
typedef struct __attribute__((packed)) R2LeafOpObjR {
    u8 pad_0[0x11c];
    GT_PTR32(s16) ptr_11c; /* +0x11c */
} R2LeafOpObjR;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafOpObjR, ptr_11c) == 0x11c, "R2LeafOpObjR.ptr_11c offset");
_Static_assert(sizeof(R2LeafOpObjR) == 0x120, "R2LeafOpObjR size");
#endif
/* R2LeafOpObjS: guest object layout at 0xe8b1c; 1 access sites */
typedef struct __attribute__((packed)) R2LeafOpObjS {
    s16 s16_0; /* +0x0 */
} R2LeafOpObjS;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafOpObjS, s16_0) == 0x0, "R2LeafOpObjS.s16_0 offset");
_Static_assert(sizeof(R2LeafOpObjS) == 0x2, "R2LeafOpObjS size");
#endif
/* R2LeafOpObjT: guest object layout at 0xeb918; 2 access sites */
typedef struct __attribute__((packed)) R2LeafOpObjT {
    u8 pad_0[0xc4];
    s32 s32_c4; /* +0xc4 */
    u8 pad_c8[0x3];
    s8 s8_cb; /* +0xcb */
} R2LeafOpObjT;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafOpObjT, s32_c4) == 0xc4, "R2LeafOpObjT.s32_c4 offset");
_Static_assert(offsetof(R2LeafOpObjT, s8_cb) == 0xcb, "R2LeafOpObjT.s8_cb offset");
_Static_assert(sizeof(R2LeafOpObjT) == 0xcc, "R2LeafOpObjT size");
#endif
/* R2LeafOpObjU: guest object layout at 0xedb60; 1 access sites */
typedef struct __attribute__((packed)) R2LeafOpObjU {
    u8 pad_0[0x9c8];
    s32 s32_9c8; /* +0x9c8 */
    s32 s32_9cc; /* +0x9cc */
} R2LeafOpObjU;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafOpObjU, s32_9c8) == 0x9c8, "R2LeafOpObjU.s32_9c8 offset");
_Static_assert(offsetof(R2LeafOpObjU, s32_9cc) == 0x9cc, "R2LeafOpObjU.s32_9cc offset");
_Static_assert(sizeof(R2LeafOpObjU) == 0x9d0, "R2LeafOpObjU size");
#endif
/* R2LeafOpObjV: guest object layout at 0xf3528; 1 access sites */
typedef struct __attribute__((packed)) R2LeafOpObjV {
    u8 pad_0[0xfc];
    u8 u8_fc; /* +0xfc */
    s8 s8_fd; /* +0xfd */
} R2LeafOpObjV;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafOpObjV, u8_fc) == 0xfc, "R2LeafOpObjV.u8_fc offset");
_Static_assert(offsetof(R2LeafOpObjV, s8_fd) == 0xfd, "R2LeafOpObjV.s8_fd offset");
_Static_assert(sizeof(R2LeafOpObjV) == 0xfe, "R2LeafOpObjV size");
#endif
/* R2LeafOpObjW: guest object layout at 0xf48e4; 9 access sites */
typedef struct __attribute__((packed)) R2LeafOpObjW {
    u8 pad_0[0x4];
    u32 arr_u32_4[1]; /* +0x4 */
    u8 u8_8; /* +0x8 */
    u8 u8_9; /* +0x9 */
    u8 u8_a; /* +0xa */
    u8 pad_b[0x19];
    s8 arr_s8_24[1]; /* +0x24 */
} R2LeafOpObjW;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafOpObjW, arr_u32_4) == 0x4, "R2LeafOpObjW.arr_u32_4 offset");
_Static_assert(offsetof(R2LeafOpObjW, u8_8) == 0x8, "R2LeafOpObjW.u8_8 offset");
_Static_assert(offsetof(R2LeafOpObjW, u8_9) == 0x9, "R2LeafOpObjW.u8_9 offset");
_Static_assert(offsetof(R2LeafOpObjW, u8_a) == 0xa, "R2LeafOpObjW.u8_a offset");
_Static_assert(offsetof(R2LeafOpObjW, arr_s8_24) == 0x24, "R2LeafOpObjW.arr_s8_24 offset");
_Static_assert(sizeof(R2LeafOpObjW) == 0x25, "R2LeafOpObjW size");
#endif
/* R2LeafOpObjX: guest object layout at 0xf4a84; 2 access sites */
typedef struct __attribute__((packed)) R2LeafOpObjX {
    u8 pad_0[0x24];
    u8 arr_u8_24[1]; /* +0x24 */
} R2LeafOpObjX;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafOpObjX, arr_u8_24) == 0x24, "R2LeafOpObjX.arr_u8_24 offset");
_Static_assert(sizeof(R2LeafOpObjX) == 0x25, "R2LeafOpObjX size");
#endif
/* R2LeafOpObjY: guest object layout at 0xfc148; 17 access sites */
typedef struct __attribute__((packed)) R2LeafOpObjY {
    u8 pad_0[0x4];
    u32 u32_4; /* +0x4 */
    s32 s32_8; /* +0x8 */
    u32 u32_c; /* +0xc */
    u32 u32_10; /* +0x10 */
    u32 u32_14; /* +0x14 */
    u32 u32_18; /* +0x18 */
    u32 u32_1c; /* +0x1c */
    u32 u32_20; /* +0x20 */
    u32 u32_24; /* +0x24 */
    u32 u32_28; /* +0x28 */
    u8 u8_2c; /* +0x2c */
    u8 pad_2d[0x3];
    u32 u32_30; /* +0x30 */
    u32 u32_34; /* +0x34 */
    u32 u32_38; /* +0x38 */
    s32 s32_3c; /* +0x3c */
    s32 s32_40; /* +0x40 */
    s32 s32_44; /* +0x44 */
    s32 s32_48; /* +0x48 */
    s32 s32_4c; /* +0x4c */
    s32 s32_50; /* +0x50 */
    s32 s32_54; /* +0x54 */
    s32 s32_58; /* +0x58 */
    u8 pad_5c[0x8];
    s32 s32_64; /* +0x64 */
    s32 s32_68; /* +0x68 */
    s32 s32_6c; /* +0x6c */
    s32 s32_70; /* +0x70 */
    u8 pad_74[0x70];
    u32 u32_e4; /* +0xe4 */
    u32 u32_e8; /* +0xe8 */
    u32 u32_ec; /* +0xec */
    u8 pad_f0[0x65];
    u8 u8_155; /* +0x155 */
    u8 pad_156[0x22];
    u8 u8_178; /* +0x178 */
    u8 u8_179; /* +0x179 */
    u8 u8_17a; /* +0x17a */
    u8 pad_17b[0x85];
    u32 u32_200; /* +0x200 */
    u32 u32_204; /* +0x204 */
    u8 pad_208[0x20c];
    u32 u32_414; /* +0x414 */
    u32 u32_418; /* +0x418 */
    u32 u32_41c; /* +0x41c */
    u32 u32_420; /* +0x420 */
    u8 pad_424[0x78];
    u32 u32_49c; /* +0x49c */
    u32 u32_4a0; /* +0x4a0 */
    u32 u32_4a4; /* +0x4a4 */
} R2LeafOpObjY;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafOpObjY, u32_4) == 0x4, "R2LeafOpObjY.u32_4 offset");
_Static_assert(offsetof(R2LeafOpObjY, s32_8) == 0x8, "R2LeafOpObjY.s32_8 offset");
_Static_assert(offsetof(R2LeafOpObjY, u32_c) == 0xc, "R2LeafOpObjY.u32_c offset");
_Static_assert(offsetof(R2LeafOpObjY, u32_10) == 0x10, "R2LeafOpObjY.u32_10 offset");
_Static_assert(offsetof(R2LeafOpObjY, u32_14) == 0x14, "R2LeafOpObjY.u32_14 offset");
_Static_assert(offsetof(R2LeafOpObjY, u32_18) == 0x18, "R2LeafOpObjY.u32_18 offset");
_Static_assert(offsetof(R2LeafOpObjY, u32_1c) == 0x1c, "R2LeafOpObjY.u32_1c offset");
_Static_assert(offsetof(R2LeafOpObjY, u32_20) == 0x20, "R2LeafOpObjY.u32_20 offset");
_Static_assert(offsetof(R2LeafOpObjY, u32_24) == 0x24, "R2LeafOpObjY.u32_24 offset");
_Static_assert(offsetof(R2LeafOpObjY, u32_28) == 0x28, "R2LeafOpObjY.u32_28 offset");
_Static_assert(offsetof(R2LeafOpObjY, u8_2c) == 0x2c, "R2LeafOpObjY.u8_2c offset");
_Static_assert(offsetof(R2LeafOpObjY, u32_30) == 0x30, "R2LeafOpObjY.u32_30 offset");
_Static_assert(offsetof(R2LeafOpObjY, u32_34) == 0x34, "R2LeafOpObjY.u32_34 offset");
_Static_assert(offsetof(R2LeafOpObjY, u32_38) == 0x38, "R2LeafOpObjY.u32_38 offset");
_Static_assert(offsetof(R2LeafOpObjY, s32_3c) == 0x3c, "R2LeafOpObjY.s32_3c offset");
_Static_assert(offsetof(R2LeafOpObjY, s32_40) == 0x40, "R2LeafOpObjY.s32_40 offset");
_Static_assert(offsetof(R2LeafOpObjY, s32_44) == 0x44, "R2LeafOpObjY.s32_44 offset");
_Static_assert(offsetof(R2LeafOpObjY, s32_48) == 0x48, "R2LeafOpObjY.s32_48 offset");
_Static_assert(offsetof(R2LeafOpObjY, s32_4c) == 0x4c, "R2LeafOpObjY.s32_4c offset");
_Static_assert(offsetof(R2LeafOpObjY, s32_50) == 0x50, "R2LeafOpObjY.s32_50 offset");
_Static_assert(offsetof(R2LeafOpObjY, s32_54) == 0x54, "R2LeafOpObjY.s32_54 offset");
_Static_assert(offsetof(R2LeafOpObjY, s32_58) == 0x58, "R2LeafOpObjY.s32_58 offset");
_Static_assert(offsetof(R2LeafOpObjY, s32_64) == 0x64, "R2LeafOpObjY.s32_64 offset");
_Static_assert(offsetof(R2LeafOpObjY, s32_68) == 0x68, "R2LeafOpObjY.s32_68 offset");
_Static_assert(offsetof(R2LeafOpObjY, s32_6c) == 0x6c, "R2LeafOpObjY.s32_6c offset");
_Static_assert(offsetof(R2LeafOpObjY, s32_70) == 0x70, "R2LeafOpObjY.s32_70 offset");
_Static_assert(offsetof(R2LeafOpObjY, u32_e4) == 0xe4, "R2LeafOpObjY.u32_e4 offset");
_Static_assert(offsetof(R2LeafOpObjY, u32_e8) == 0xe8, "R2LeafOpObjY.u32_e8 offset");
_Static_assert(offsetof(R2LeafOpObjY, u32_ec) == 0xec, "R2LeafOpObjY.u32_ec offset");
_Static_assert(offsetof(R2LeafOpObjY, u8_155) == 0x155, "R2LeafOpObjY.u8_155 offset");
_Static_assert(offsetof(R2LeafOpObjY, u8_178) == 0x178, "R2LeafOpObjY.u8_178 offset");
_Static_assert(offsetof(R2LeafOpObjY, u8_179) == 0x179, "R2LeafOpObjY.u8_179 offset");
_Static_assert(offsetof(R2LeafOpObjY, u8_17a) == 0x17a, "R2LeafOpObjY.u8_17a offset");
_Static_assert(offsetof(R2LeafOpObjY, u32_200) == 0x200, "R2LeafOpObjY.u32_200 offset");
_Static_assert(offsetof(R2LeafOpObjY, u32_204) == 0x204, "R2LeafOpObjY.u32_204 offset");
_Static_assert(offsetof(R2LeafOpObjY, u32_414) == 0x414, "R2LeafOpObjY.u32_414 offset");
_Static_assert(offsetof(R2LeafOpObjY, u32_418) == 0x418, "R2LeafOpObjY.u32_418 offset");
_Static_assert(offsetof(R2LeafOpObjY, u32_41c) == 0x41c, "R2LeafOpObjY.u32_41c offset");
_Static_assert(offsetof(R2LeafOpObjY, u32_420) == 0x420, "R2LeafOpObjY.u32_420 offset");
_Static_assert(offsetof(R2LeafOpObjY, u32_49c) == 0x49c, "R2LeafOpObjY.u32_49c offset");
_Static_assert(offsetof(R2LeafOpObjY, u32_4a0) == 0x4a0, "R2LeafOpObjY.u32_4a0 offset");
_Static_assert(offsetof(R2LeafOpObjY, u32_4a4) == 0x4a4, "R2LeafOpObjY.u32_4a4 offset");
_Static_assert(sizeof(R2LeafOpObjY) == 0x4a8, "R2LeafOpObjY size");
#endif
/* R2LeafOpObjZ: guest object layout at 0xfcde8; 2 access sites */
typedef struct __attribute__((packed)) R2LeafOpObjZ {
    u32 u32_0; /* +0x0 */
    u8 tail_pad[0x4];
} R2LeafOpObjZ;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafOpObjZ, u32_0) == 0x0, "R2LeafOpObjZ.u32_0 offset");
_Static_assert(sizeof(R2LeafOpObjZ) == 0x8, "R2LeafOpObjZ size");
#endif
/* R2LeafOpObjAA: guest object layout at 0xff350; 7 access sites */
typedef struct __attribute__((packed)) R2LeafOpObjAA {
    u8 pad_0[0x4];
    float float_4; /* +0x4 */
    s32 s32_8; /* +0x8 */
    s32 s32_c; /* +0xc */
    float float_10; /* +0x10 */
    float float_14; /* +0x14 */
    float float_18; /* +0x18 */
    u8 pad_1c[0x8];
    GT_PTR32(R2LeafOpObjAA) ptr_24; /* +0x24 */
    u8 pad_28[0x8];
    u16 u16_30; /* +0x30 */
    u16 u16_32; /* +0x32 */
    u8 pad_34[0x4];
    u16 u16_38; /* +0x38 */
    u8 pad_3a[0x1e];
    GT_PTR32(R2LeafOpObjZ) ptr_58; /* +0x58 */
} R2LeafOpObjAA;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafOpObjAA, float_4) == 0x4, "R2LeafOpObjAA.float_4 offset");
_Static_assert(offsetof(R2LeafOpObjAA, s32_8) == 0x8, "R2LeafOpObjAA.s32_8 offset");
_Static_assert(offsetof(R2LeafOpObjAA, s32_c) == 0xc, "R2LeafOpObjAA.s32_c offset");
_Static_assert(offsetof(R2LeafOpObjAA, float_10) == 0x10, "R2LeafOpObjAA.float_10 offset");
_Static_assert(offsetof(R2LeafOpObjAA, float_14) == 0x14, "R2LeafOpObjAA.float_14 offset");
_Static_assert(offsetof(R2LeafOpObjAA, float_18) == 0x18, "R2LeafOpObjAA.float_18 offset");
_Static_assert(offsetof(R2LeafOpObjAA, ptr_24) == 0x24, "R2LeafOpObjAA.ptr_24 offset");
_Static_assert(offsetof(R2LeafOpObjAA, u16_30) == 0x30, "R2LeafOpObjAA.u16_30 offset");
_Static_assert(offsetof(R2LeafOpObjAA, u16_32) == 0x32, "R2LeafOpObjAA.u16_32 offset");
_Static_assert(offsetof(R2LeafOpObjAA, u16_38) == 0x38, "R2LeafOpObjAA.u16_38 offset");
_Static_assert(offsetof(R2LeafOpObjAA, ptr_58) == 0x58, "R2LeafOpObjAA.ptr_58 offset");
_Static_assert(sizeof(R2LeafOpObjAA) == 0x5c, "R2LeafOpObjAA size");
#endif
/* R2LeafOpObjAB: guest object layout at 0x1059a0; 1 access sites */
typedef struct __attribute__((packed)) R2LeafOpObjAB {
    u8 pad_0[0x10];
    GT_PTR32(u16) ptr_u16p_10; /* +0x10 */
} R2LeafOpObjAB;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafOpObjAB, ptr_u16p_10) == 0x10, "R2LeafOpObjAB.ptr_u16p_10 offset");
_Static_assert(sizeof(R2LeafOpObjAB) == 0x14, "R2LeafOpObjAB size");
#endif
/* R2LeafOpObjAC: guest object layout at 0x113888; 13 access sites */
typedef struct __attribute__((packed)) R2LeafOpObjAC {
    u8 pad_0[0x8];
    u32 arr_u32_8[1]; /* +0x8 */
    GT_PTR32(R2LeafOpObjAC) ptr_c; /* +0xc */
    u8 pad_10[0x8];
    u8 u8_18; /* +0x18 */
    u8 u8_19; /* +0x19 */
    u8 pad_1a[0x1fa6];
    u32 u32_1fc0; /* +0x1fc0 */
    u8 pad_1fc4[0x3];
    u8 u8_1fc7; /* +0x1fc7 */
    u8 pad_1fc8[0x84];
    u8 u8_204c; /* +0x204c */
    u8 pad_204d[0xb9];
    u8 u8_2106; /* +0x2106 */
} R2LeafOpObjAC;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafOpObjAC, arr_u32_8) == 0x8, "R2LeafOpObjAC.arr_u32_8 offset");
_Static_assert(offsetof(R2LeafOpObjAC, ptr_c) == 0xc, "R2LeafOpObjAC.ptr_c offset");
_Static_assert(offsetof(R2LeafOpObjAC, u8_18) == 0x18, "R2LeafOpObjAC.u8_18 offset");
_Static_assert(offsetof(R2LeafOpObjAC, u8_19) == 0x19, "R2LeafOpObjAC.u8_19 offset");
_Static_assert(offsetof(R2LeafOpObjAC, u32_1fc0) == 0x1fc0, "R2LeafOpObjAC.u32_1fc0 offset");
_Static_assert(offsetof(R2LeafOpObjAC, u8_1fc7) == 0x1fc7, "R2LeafOpObjAC.u8_1fc7 offset");
_Static_assert(offsetof(R2LeafOpObjAC, u8_204c) == 0x204c, "R2LeafOpObjAC.u8_204c offset");
_Static_assert(offsetof(R2LeafOpObjAC, u8_2106) == 0x2106, "R2LeafOpObjAC.u8_2106 offset");
_Static_assert(sizeof(R2LeafOpObjAC) == 0x2107, "R2LeafOpObjAC size");
#endif
/* R2LeafOpObjAD: guest object layout at 0x1233b4; 3 access sites */
typedef struct __attribute__((packed)) R2LeafOpObjAD {
    u8 pad_0[0x1f70];
    u32 arr_u32_1f70[1]; /* +0x1f70 */
    u8 pad_1f74[0x48];
    s8 s8_1fbc; /* +0x1fbc */
    s8 s8_1fbd; /* +0x1fbd */
} R2LeafOpObjAD;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafOpObjAD, arr_u32_1f70) == 0x1f70, "R2LeafOpObjAD.arr_u32_1f70 offset");
_Static_assert(offsetof(R2LeafOpObjAD, s8_1fbc) == 0x1fbc, "R2LeafOpObjAD.s8_1fbc offset");
_Static_assert(offsetof(R2LeafOpObjAD, s8_1fbd) == 0x1fbd, "R2LeafOpObjAD.s8_1fbd offset");
_Static_assert(sizeof(R2LeafOpObjAD) == 0x1fbe, "R2LeafOpObjAD size");
#endif
/* R2LeafOpObjAE: guest object layout at 0x126b4c; 12 access sites */
typedef struct __attribute__((packed)) R2LeafOpObjAE {
    u8 pad_0[0x1];
    u8 u8_1; /* +0x1 */
    u8 u8_2; /* +0x2 */
    u8 u8_3; /* +0x3 */
    u8 u8_4; /* +0x4 */
    u8 u8_5; /* +0x5 */
    u8 u8_6; /* +0x6 */
    u8 u8_7; /* +0x7 */
    u8 u8_8; /* +0x8 */
    u8 u8_9; /* +0x9 */
    u8 u8_a; /* +0xa */
    u8 u8_b; /* +0xb */
    u8 u8_c; /* +0xc */
    u8 u8_d; /* +0xd */
    u8 u8_e; /* +0xe */
    u8 u8_f; /* +0xf */
    u8 u8_10; /* +0x10 */
    u8 u8_11; /* +0x11 */
    u8 u8_12; /* +0x12 */
    u8 u8_13; /* +0x13 */
    u8 u8_14; /* +0x14 */
    u8 u8_15; /* +0x15 */
    u8 u8_16; /* +0x16 */
    u8 u8_17; /* +0x17 */
    u8 u8_18; /* +0x18 */
    u8 u8_19; /* +0x19 */
    u8 u8_1a; /* +0x1a */
    u8 u8_1b; /* +0x1b */
    u8 u8_1c; /* +0x1c */
    u8 u8_1d; /* +0x1d */
    u8 u8_1e; /* +0x1e */
    u8 u8_1f; /* +0x1f */
    u8 u8_20; /* +0x20 */
    u8 u8_21; /* +0x21 */
    u8 u8_22; /* +0x22 */
    u8 u8_23; /* +0x23 */
    u8 u8_24; /* +0x24 */
    u8 pad_25[0x98];
    u8 u8_bd; /* +0xbd */
    u8 u8_be; /* +0xbe */
    u8 u8_bf; /* +0xbf */
    u8 u8_c0; /* +0xc0 */
    u8 u8_c1; /* +0xc1 */
    u8 u8_c2; /* +0xc2 */
    u8 u8_c3; /* +0xc3 */
    u8 u8_c4; /* +0xc4 */
    u8 u8_c5; /* +0xc5 */
    u8 u8_c6; /* +0xc6 */
    u8 u8_c7; /* +0xc7 */
    u8 u8_c8; /* +0xc8 */
    u8 u8_c9; /* +0xc9 */
    u8 u8_ca; /* +0xca */
    u8 u8_cb; /* +0xcb */
    u8 u8_cc; /* +0xcc */
    u8 u8_cd; /* +0xcd */
    u8 u8_ce; /* +0xce */
    u8 u8_cf; /* +0xcf */
    u8 u8_d0; /* +0xd0 */
    u8 u8_d1; /* +0xd1 */
    u8 u8_d2; /* +0xd2 */
    u8 u8_d3; /* +0xd3 */
    u8 u8_d4; /* +0xd4 */
    u8 u8_d5; /* +0xd5 */
    u8 u8_d6; /* +0xd6 */
    u8 u8_d7; /* +0xd7 */
    u16 u16_d8; /* +0xd8 */
    u16 u16_da; /* +0xda */
    u16 u16_dc; /* +0xdc */
    u16 u16_de; /* +0xde */
    u16 u16_e0; /* +0xe0 */
    u16 u16_e2; /* +0xe2 */
    u16 u16_e4; /* +0xe4 */
    u16 u16_e6; /* +0xe6 */
    u16 u16_e8; /* +0xe8 */
    u16 u16_ea; /* +0xea */
    u16 u16_ec; /* +0xec */
    u16 u16_ee; /* +0xee */
    u16 u16_f0; /* +0xf0 */
    u16 u16_f2; /* +0xf2 */
    u16 u16_f4; /* +0xf4 */
    u16 u16_f6; /* +0xf6 */
    u16 u16_f8; /* +0xf8 */
    u16 u16_fa; /* +0xfa */
    u16 u16_fc; /* +0xfc */
    u16 u16_fe; /* +0xfe */
    u16 u16_100; /* +0x100 */
    u16 u16_102; /* +0x102 */
    u16 u16_104; /* +0x104 */
    u16 u16_106; /* +0x106 */
    u16 u16_108; /* +0x108 */
    u16 u16_10a; /* +0x10a */
    u16 u16_10c; /* +0x10c */
    u8 pad_10e[0x2];
    u8 u8_110; /* +0x110 */
    u8 u8_111; /* +0x111 */
    u8 pad_112[0x1];
    u8 u8_113; /* +0x113 */
    u8 pad_114[0x2];
    u8 u8_116; /* +0x116 */
    u8 u8_117; /* +0x117 */
    u8 u8_118; /* +0x118 */
    u8 u8_119; /* +0x119 */
    u8 u8_11a; /* +0x11a */
    u8 u8_11b; /* +0x11b */
    u8 pad_11c[0x4];
    u16 u16_120; /* +0x120 */
    u8 pad_122[0x9];
    u8 u8_12b; /* +0x12b */
    u8 u8_12c; /* +0x12c */
    u8 u8_12d; /* +0x12d */
    u8 u8_12e; /* +0x12e */
    u8 u8_12f; /* +0x12f */
    u8 u8_130; /* +0x130 */
    u8 pad_131[0x17];
    u8 u8_148; /* +0x148 */
    u8 u8_149; /* +0x149 */
    u8 u8_14a; /* +0x14a */
    u8 u8_14b; /* +0x14b */
    u8 u8_14c; /* +0x14c */
    u8 u8_14d; /* +0x14d */
    u8 pad_14e[0x5];
    u8 u8_153; /* +0x153 */
    u8 u8_154; /* +0x154 */
    u8 pad_155[0xb];
    u8 u8_160; /* +0x160 */
    u8 pad_161[0x7];
    u8 u8_168; /* +0x168 */
    u8 u8_169; /* +0x169 */
    u8 u8_16a; /* +0x16a */
    u8 u8_16b; /* +0x16b */
    u8 u8_16c; /* +0x16c */
    u8 u8_16d; /* +0x16d */
    u8 u8_16e; /* +0x16e */
    u8 u8_16f; /* +0x16f */
} R2LeafOpObjAE;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafOpObjAE, u8_1) == 0x1, "R2LeafOpObjAE.u8_1 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_2) == 0x2, "R2LeafOpObjAE.u8_2 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_3) == 0x3, "R2LeafOpObjAE.u8_3 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_4) == 0x4, "R2LeafOpObjAE.u8_4 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_5) == 0x5, "R2LeafOpObjAE.u8_5 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_6) == 0x6, "R2LeafOpObjAE.u8_6 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_7) == 0x7, "R2LeafOpObjAE.u8_7 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_8) == 0x8, "R2LeafOpObjAE.u8_8 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_9) == 0x9, "R2LeafOpObjAE.u8_9 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_a) == 0xa, "R2LeafOpObjAE.u8_a offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_b) == 0xb, "R2LeafOpObjAE.u8_b offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_c) == 0xc, "R2LeafOpObjAE.u8_c offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_d) == 0xd, "R2LeafOpObjAE.u8_d offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_e) == 0xe, "R2LeafOpObjAE.u8_e offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_f) == 0xf, "R2LeafOpObjAE.u8_f offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_10) == 0x10, "R2LeafOpObjAE.u8_10 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_11) == 0x11, "R2LeafOpObjAE.u8_11 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_12) == 0x12, "R2LeafOpObjAE.u8_12 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_13) == 0x13, "R2LeafOpObjAE.u8_13 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_14) == 0x14, "R2LeafOpObjAE.u8_14 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_15) == 0x15, "R2LeafOpObjAE.u8_15 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_16) == 0x16, "R2LeafOpObjAE.u8_16 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_17) == 0x17, "R2LeafOpObjAE.u8_17 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_18) == 0x18, "R2LeafOpObjAE.u8_18 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_19) == 0x19, "R2LeafOpObjAE.u8_19 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_1a) == 0x1a, "R2LeafOpObjAE.u8_1a offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_1b) == 0x1b, "R2LeafOpObjAE.u8_1b offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_1c) == 0x1c, "R2LeafOpObjAE.u8_1c offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_1d) == 0x1d, "R2LeafOpObjAE.u8_1d offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_1e) == 0x1e, "R2LeafOpObjAE.u8_1e offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_1f) == 0x1f, "R2LeafOpObjAE.u8_1f offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_20) == 0x20, "R2LeafOpObjAE.u8_20 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_21) == 0x21, "R2LeafOpObjAE.u8_21 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_22) == 0x22, "R2LeafOpObjAE.u8_22 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_23) == 0x23, "R2LeafOpObjAE.u8_23 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_24) == 0x24, "R2LeafOpObjAE.u8_24 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_bd) == 0xbd, "R2LeafOpObjAE.u8_bd offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_be) == 0xbe, "R2LeafOpObjAE.u8_be offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_bf) == 0xbf, "R2LeafOpObjAE.u8_bf offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_c0) == 0xc0, "R2LeafOpObjAE.u8_c0 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_c1) == 0xc1, "R2LeafOpObjAE.u8_c1 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_c2) == 0xc2, "R2LeafOpObjAE.u8_c2 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_c3) == 0xc3, "R2LeafOpObjAE.u8_c3 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_c4) == 0xc4, "R2LeafOpObjAE.u8_c4 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_c5) == 0xc5, "R2LeafOpObjAE.u8_c5 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_c6) == 0xc6, "R2LeafOpObjAE.u8_c6 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_c7) == 0xc7, "R2LeafOpObjAE.u8_c7 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_c8) == 0xc8, "R2LeafOpObjAE.u8_c8 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_c9) == 0xc9, "R2LeafOpObjAE.u8_c9 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_ca) == 0xca, "R2LeafOpObjAE.u8_ca offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_cb) == 0xcb, "R2LeafOpObjAE.u8_cb offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_cc) == 0xcc, "R2LeafOpObjAE.u8_cc offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_cd) == 0xcd, "R2LeafOpObjAE.u8_cd offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_ce) == 0xce, "R2LeafOpObjAE.u8_ce offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_cf) == 0xcf, "R2LeafOpObjAE.u8_cf offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_d0) == 0xd0, "R2LeafOpObjAE.u8_d0 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_d1) == 0xd1, "R2LeafOpObjAE.u8_d1 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_d2) == 0xd2, "R2LeafOpObjAE.u8_d2 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_d3) == 0xd3, "R2LeafOpObjAE.u8_d3 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_d4) == 0xd4, "R2LeafOpObjAE.u8_d4 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_d5) == 0xd5, "R2LeafOpObjAE.u8_d5 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_d6) == 0xd6, "R2LeafOpObjAE.u8_d6 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_d7) == 0xd7, "R2LeafOpObjAE.u8_d7 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u16_d8) == 0xd8, "R2LeafOpObjAE.u16_d8 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u16_da) == 0xda, "R2LeafOpObjAE.u16_da offset");
_Static_assert(offsetof(R2LeafOpObjAE, u16_dc) == 0xdc, "R2LeafOpObjAE.u16_dc offset");
_Static_assert(offsetof(R2LeafOpObjAE, u16_de) == 0xde, "R2LeafOpObjAE.u16_de offset");
_Static_assert(offsetof(R2LeafOpObjAE, u16_e0) == 0xe0, "R2LeafOpObjAE.u16_e0 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u16_e2) == 0xe2, "R2LeafOpObjAE.u16_e2 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u16_e4) == 0xe4, "R2LeafOpObjAE.u16_e4 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u16_e6) == 0xe6, "R2LeafOpObjAE.u16_e6 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u16_e8) == 0xe8, "R2LeafOpObjAE.u16_e8 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u16_ea) == 0xea, "R2LeafOpObjAE.u16_ea offset");
_Static_assert(offsetof(R2LeafOpObjAE, u16_ec) == 0xec, "R2LeafOpObjAE.u16_ec offset");
_Static_assert(offsetof(R2LeafOpObjAE, u16_ee) == 0xee, "R2LeafOpObjAE.u16_ee offset");
_Static_assert(offsetof(R2LeafOpObjAE, u16_f0) == 0xf0, "R2LeafOpObjAE.u16_f0 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u16_f2) == 0xf2, "R2LeafOpObjAE.u16_f2 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u16_f4) == 0xf4, "R2LeafOpObjAE.u16_f4 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u16_f6) == 0xf6, "R2LeafOpObjAE.u16_f6 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u16_f8) == 0xf8, "R2LeafOpObjAE.u16_f8 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u16_fa) == 0xfa, "R2LeafOpObjAE.u16_fa offset");
_Static_assert(offsetof(R2LeafOpObjAE, u16_fc) == 0xfc, "R2LeafOpObjAE.u16_fc offset");
_Static_assert(offsetof(R2LeafOpObjAE, u16_fe) == 0xfe, "R2LeafOpObjAE.u16_fe offset");
_Static_assert(offsetof(R2LeafOpObjAE, u16_100) == 0x100, "R2LeafOpObjAE.u16_100 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u16_102) == 0x102, "R2LeafOpObjAE.u16_102 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u16_104) == 0x104, "R2LeafOpObjAE.u16_104 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u16_106) == 0x106, "R2LeafOpObjAE.u16_106 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u16_108) == 0x108, "R2LeafOpObjAE.u16_108 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u16_10a) == 0x10a, "R2LeafOpObjAE.u16_10a offset");
_Static_assert(offsetof(R2LeafOpObjAE, u16_10c) == 0x10c, "R2LeafOpObjAE.u16_10c offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_110) == 0x110, "R2LeafOpObjAE.u8_110 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_111) == 0x111, "R2LeafOpObjAE.u8_111 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_113) == 0x113, "R2LeafOpObjAE.u8_113 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_116) == 0x116, "R2LeafOpObjAE.u8_116 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_117) == 0x117, "R2LeafOpObjAE.u8_117 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_118) == 0x118, "R2LeafOpObjAE.u8_118 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_119) == 0x119, "R2LeafOpObjAE.u8_119 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_11a) == 0x11a, "R2LeafOpObjAE.u8_11a offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_11b) == 0x11b, "R2LeafOpObjAE.u8_11b offset");
_Static_assert(offsetof(R2LeafOpObjAE, u16_120) == 0x120, "R2LeafOpObjAE.u16_120 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_12b) == 0x12b, "R2LeafOpObjAE.u8_12b offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_12c) == 0x12c, "R2LeafOpObjAE.u8_12c offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_12d) == 0x12d, "R2LeafOpObjAE.u8_12d offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_12e) == 0x12e, "R2LeafOpObjAE.u8_12e offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_12f) == 0x12f, "R2LeafOpObjAE.u8_12f offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_130) == 0x130, "R2LeafOpObjAE.u8_130 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_148) == 0x148, "R2LeafOpObjAE.u8_148 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_149) == 0x149, "R2LeafOpObjAE.u8_149 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_14a) == 0x14a, "R2LeafOpObjAE.u8_14a offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_14b) == 0x14b, "R2LeafOpObjAE.u8_14b offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_14c) == 0x14c, "R2LeafOpObjAE.u8_14c offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_14d) == 0x14d, "R2LeafOpObjAE.u8_14d offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_153) == 0x153, "R2LeafOpObjAE.u8_153 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_154) == 0x154, "R2LeafOpObjAE.u8_154 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_160) == 0x160, "R2LeafOpObjAE.u8_160 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_168) == 0x168, "R2LeafOpObjAE.u8_168 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_169) == 0x169, "R2LeafOpObjAE.u8_169 offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_16a) == 0x16a, "R2LeafOpObjAE.u8_16a offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_16b) == 0x16b, "R2LeafOpObjAE.u8_16b offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_16c) == 0x16c, "R2LeafOpObjAE.u8_16c offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_16d) == 0x16d, "R2LeafOpObjAE.u8_16d offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_16e) == 0x16e, "R2LeafOpObjAE.u8_16e offset");
_Static_assert(offsetof(R2LeafOpObjAE, u8_16f) == 0x16f, "R2LeafOpObjAE.u8_16f offset");
_Static_assert(sizeof(R2LeafOpObjAE) == 0x170, "R2LeafOpObjAE size");
#endif
/* R2LeafOpObjAF: guest object layout at 0x127778; 5 access sites */
typedef struct __attribute__((packed)) R2LeafOpObjAF {
    u8 pad_0[0x3];
    u8 u8_3; /* +0x3 */
    u8 u8_4; /* +0x4 */
    u8 u8_5; /* +0x5 */
    u8 pad_6[0x2];
    s32 s32_8; /* +0x8 */
    s32 s32_c; /* +0xc */
    s32 s32_10; /* +0x10 */
    u8 pad_14[0x14];
    u8 u8_28; /* +0x28 */
    u8 pad_29[0x157];
    u8 u8_180; /* +0x180 */
    u8 u8_181; /* +0x181 */
    u8 u8_182; /* +0x182 */
    u8 pad_183[0x1];
    u8 u8_184; /* +0x184 */
    u8 u8_185; /* +0x185 */
    u8 u8_186; /* +0x186 */
    u8 u8_187; /* +0x187 */
    u8 u8_188; /* +0x188 */
    u8 u8_189; /* +0x189 */
    u8 u8_18a; /* +0x18a */
    u8 u8_18b; /* +0x18b */
    u8 u8_18c; /* +0x18c */
    u8 u8_18d; /* +0x18d */
    u8 u8_18e; /* +0x18e */
    u8 u8_18f; /* +0x18f */
    u8 u8_190; /* +0x190 */
    u8 u8_191; /* +0x191 */
    u8 u8_192; /* +0x192 */
    u8 u8_193; /* +0x193 */
    u8 u8_194; /* +0x194 */
    u8 u8_195; /* +0x195 */
    u8 u8_196; /* +0x196 */
    u8 u8_197; /* +0x197 */
    u8 u8_198; /* +0x198 */
    u8 u8_199; /* +0x199 */
    u8 u8_19a; /* +0x19a */
    u8 u8_19b; /* +0x19b */
    u8 u8_19c; /* +0x19c */
    u8 u8_19d; /* +0x19d */
    u8 u8_19e; /* +0x19e */
    u8 u8_19f; /* +0x19f */
    u8 u8_1a0; /* +0x1a0 */
    u8 u8_1a1; /* +0x1a1 */
    u8 u8_1a2; /* +0x1a2 */
    u8 u8_1a3; /* +0x1a3 */
    u8 u8_1a4; /* +0x1a4 */
    u8 u8_1a5; /* +0x1a5 */
    u8 u8_1a6; /* +0x1a6 */
    u8 u8_1a7; /* +0x1a7 */
    u8 pad_1a8[0xb8];
    s32 s32_260; /* +0x260 */
} R2LeafOpObjAF;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafOpObjAF, u8_3) == 0x3, "R2LeafOpObjAF.u8_3 offset");
_Static_assert(offsetof(R2LeafOpObjAF, u8_4) == 0x4, "R2LeafOpObjAF.u8_4 offset");
_Static_assert(offsetof(R2LeafOpObjAF, u8_5) == 0x5, "R2LeafOpObjAF.u8_5 offset");
_Static_assert(offsetof(R2LeafOpObjAF, s32_8) == 0x8, "R2LeafOpObjAF.s32_8 offset");
_Static_assert(offsetof(R2LeafOpObjAF, s32_c) == 0xc, "R2LeafOpObjAF.s32_c offset");
_Static_assert(offsetof(R2LeafOpObjAF, s32_10) == 0x10, "R2LeafOpObjAF.s32_10 offset");
_Static_assert(offsetof(R2LeafOpObjAF, u8_28) == 0x28, "R2LeafOpObjAF.u8_28 offset");
_Static_assert(offsetof(R2LeafOpObjAF, u8_180) == 0x180, "R2LeafOpObjAF.u8_180 offset");
_Static_assert(offsetof(R2LeafOpObjAF, u8_181) == 0x181, "R2LeafOpObjAF.u8_181 offset");
_Static_assert(offsetof(R2LeafOpObjAF, u8_182) == 0x182, "R2LeafOpObjAF.u8_182 offset");
_Static_assert(offsetof(R2LeafOpObjAF, u8_184) == 0x184, "R2LeafOpObjAF.u8_184 offset");
_Static_assert(offsetof(R2LeafOpObjAF, u8_185) == 0x185, "R2LeafOpObjAF.u8_185 offset");
_Static_assert(offsetof(R2LeafOpObjAF, u8_186) == 0x186, "R2LeafOpObjAF.u8_186 offset");
_Static_assert(offsetof(R2LeafOpObjAF, u8_187) == 0x187, "R2LeafOpObjAF.u8_187 offset");
_Static_assert(offsetof(R2LeafOpObjAF, u8_188) == 0x188, "R2LeafOpObjAF.u8_188 offset");
_Static_assert(offsetof(R2LeafOpObjAF, u8_189) == 0x189, "R2LeafOpObjAF.u8_189 offset");
_Static_assert(offsetof(R2LeafOpObjAF, u8_18a) == 0x18a, "R2LeafOpObjAF.u8_18a offset");
_Static_assert(offsetof(R2LeafOpObjAF, u8_18b) == 0x18b, "R2LeafOpObjAF.u8_18b offset");
_Static_assert(offsetof(R2LeafOpObjAF, u8_18c) == 0x18c, "R2LeafOpObjAF.u8_18c offset");
_Static_assert(offsetof(R2LeafOpObjAF, u8_18d) == 0x18d, "R2LeafOpObjAF.u8_18d offset");
_Static_assert(offsetof(R2LeafOpObjAF, u8_18e) == 0x18e, "R2LeafOpObjAF.u8_18e offset");
_Static_assert(offsetof(R2LeafOpObjAF, u8_18f) == 0x18f, "R2LeafOpObjAF.u8_18f offset");
_Static_assert(offsetof(R2LeafOpObjAF, u8_190) == 0x190, "R2LeafOpObjAF.u8_190 offset");
_Static_assert(offsetof(R2LeafOpObjAF, u8_191) == 0x191, "R2LeafOpObjAF.u8_191 offset");
_Static_assert(offsetof(R2LeafOpObjAF, u8_192) == 0x192, "R2LeafOpObjAF.u8_192 offset");
_Static_assert(offsetof(R2LeafOpObjAF, u8_193) == 0x193, "R2LeafOpObjAF.u8_193 offset");
_Static_assert(offsetof(R2LeafOpObjAF, u8_194) == 0x194, "R2LeafOpObjAF.u8_194 offset");
_Static_assert(offsetof(R2LeafOpObjAF, u8_195) == 0x195, "R2LeafOpObjAF.u8_195 offset");
_Static_assert(offsetof(R2LeafOpObjAF, u8_196) == 0x196, "R2LeafOpObjAF.u8_196 offset");
_Static_assert(offsetof(R2LeafOpObjAF, u8_197) == 0x197, "R2LeafOpObjAF.u8_197 offset");
_Static_assert(offsetof(R2LeafOpObjAF, u8_198) == 0x198, "R2LeafOpObjAF.u8_198 offset");
_Static_assert(offsetof(R2LeafOpObjAF, u8_199) == 0x199, "R2LeafOpObjAF.u8_199 offset");
_Static_assert(offsetof(R2LeafOpObjAF, u8_19a) == 0x19a, "R2LeafOpObjAF.u8_19a offset");
_Static_assert(offsetof(R2LeafOpObjAF, u8_19b) == 0x19b, "R2LeafOpObjAF.u8_19b offset");
_Static_assert(offsetof(R2LeafOpObjAF, u8_19c) == 0x19c, "R2LeafOpObjAF.u8_19c offset");
_Static_assert(offsetof(R2LeafOpObjAF, u8_19d) == 0x19d, "R2LeafOpObjAF.u8_19d offset");
_Static_assert(offsetof(R2LeafOpObjAF, u8_19e) == 0x19e, "R2LeafOpObjAF.u8_19e offset");
_Static_assert(offsetof(R2LeafOpObjAF, u8_19f) == 0x19f, "R2LeafOpObjAF.u8_19f offset");
_Static_assert(offsetof(R2LeafOpObjAF, u8_1a0) == 0x1a0, "R2LeafOpObjAF.u8_1a0 offset");
_Static_assert(offsetof(R2LeafOpObjAF, u8_1a1) == 0x1a1, "R2LeafOpObjAF.u8_1a1 offset");
_Static_assert(offsetof(R2LeafOpObjAF, u8_1a2) == 0x1a2, "R2LeafOpObjAF.u8_1a2 offset");
_Static_assert(offsetof(R2LeafOpObjAF, u8_1a3) == 0x1a3, "R2LeafOpObjAF.u8_1a3 offset");
_Static_assert(offsetof(R2LeafOpObjAF, u8_1a4) == 0x1a4, "R2LeafOpObjAF.u8_1a4 offset");
_Static_assert(offsetof(R2LeafOpObjAF, u8_1a5) == 0x1a5, "R2LeafOpObjAF.u8_1a5 offset");
_Static_assert(offsetof(R2LeafOpObjAF, u8_1a6) == 0x1a6, "R2LeafOpObjAF.u8_1a6 offset");
_Static_assert(offsetof(R2LeafOpObjAF, u8_1a7) == 0x1a7, "R2LeafOpObjAF.u8_1a7 offset");
_Static_assert(offsetof(R2LeafOpObjAF, s32_260) == 0x260, "R2LeafOpObjAF.s32_260 offset");
_Static_assert(sizeof(R2LeafOpObjAF) == 0x264, "R2LeafOpObjAF size");
#endif
/* R2LeafOpObjAG: guest object layout at 0x127b04; 2 access sites */
typedef struct __attribute__((packed)) R2LeafOpObjAG {
    u8 pad_0[0x98];
    u32 u32_98; /* +0x98 */
    u8 pad_9c[0x1c4];
    GT_PTR32(R2LeafOpObjAG) ptr_260; /* +0x260 */
} R2LeafOpObjAG;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafOpObjAG, u32_98) == 0x98, "R2LeafOpObjAG.u32_98 offset");
_Static_assert(offsetof(R2LeafOpObjAG, ptr_260) == 0x260, "R2LeafOpObjAG.ptr_260 offset");
_Static_assert(sizeof(R2LeafOpObjAG) == 0x264, "R2LeafOpObjAG size");
#endif
/* R2LeafOpObjAH: guest object layout at 0x128b48; 2 access sites */
typedef struct __attribute__((packed)) R2LeafOpObjAH {
    u8 pad_0[0x12];
    u16 u16_12; /* +0x12 */
    u16 u16_14; /* +0x14 */
    u16 u16_16; /* +0x16 */
    u16 u16_18; /* +0x18 */
    u8 pad_1a[0x8];
    u16 u16_22; /* +0x22 */
    u16 u16_24; /* +0x24 */
    u16 u16_26; /* +0x26 */
    u16 u16_28; /* +0x28 */
    u16 u16_2a; /* +0x2a */
    u16 u16_2c; /* +0x2c */
    u16 u16_2e; /* +0x2e */
    u16 u16_30; /* +0x30 */
    u16 u16_32; /* +0x32 */
    u16 u16_34; /* +0x34 */
    u16 u16_36; /* +0x36 */
    u16 u16_38; /* +0x38 */
    u16 u16_3a; /* +0x3a */
    u16 u16_3c; /* +0x3c */
    u16 u16_3e; /* +0x3e */
    u16 u16_40; /* +0x40 */
    u16 u16_42; /* +0x42 */
    u16 u16_44; /* +0x44 */
    u16 u16_46; /* +0x46 */
    u16 u16_48; /* +0x48 */
    u16 u16_4a; /* +0x4a */
    u16 u16_4c; /* +0x4c */
    u16 u16_4e; /* +0x4e */
    u16 u16_50; /* +0x50 */
    u16 u16_52; /* +0x52 */
    u8 pad_54[0x2];
    u8 u8_56; /* +0x56 */
    u8 u8_57; /* +0x57 */
    u8 u8_58; /* +0x58 */
    u8 u8_59; /* +0x59 */
    u8 u8_5a; /* +0x5a */
    u8 u8_5b; /* +0x5b */
    u8 u8_5c; /* +0x5c */
    u8 u8_5d; /* +0x5d */
    u8 u8_5e; /* +0x5e */
    u8 u8_5f; /* +0x5f */
    u8 u8_60; /* +0x60 */
    u8 u8_61; /* +0x61 */
    u8 u8_62; /* +0x62 */
    u8 u8_63; /* +0x63 */
    u8 u8_64; /* +0x64 */
    u8 u8_65; /* +0x65 */
    u8 u8_66; /* +0x66 */
    u8 u8_67; /* +0x67 */
    u8 u8_68; /* +0x68 */
    u8 u8_69; /* +0x69 */
    u8 u8_6a; /* +0x6a */
    u8 u8_6b; /* +0x6b */
    u8 u8_6c; /* +0x6c */
    u8 u8_6d; /* +0x6d */
    u8 u8_6e; /* +0x6e */
    u8 u8_6f; /* +0x6f */
    u8 u8_70; /* +0x70 */
    u8 u8_71; /* +0x71 */
    u8 u8_72; /* +0x72 */
    u8 u8_73; /* +0x73 */
    u8 u8_74; /* +0x74 */
} R2LeafOpObjAH;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafOpObjAH, u16_12) == 0x12, "R2LeafOpObjAH.u16_12 offset");
_Static_assert(offsetof(R2LeafOpObjAH, u16_14) == 0x14, "R2LeafOpObjAH.u16_14 offset");
_Static_assert(offsetof(R2LeafOpObjAH, u16_16) == 0x16, "R2LeafOpObjAH.u16_16 offset");
_Static_assert(offsetof(R2LeafOpObjAH, u16_18) == 0x18, "R2LeafOpObjAH.u16_18 offset");
_Static_assert(offsetof(R2LeafOpObjAH, u16_22) == 0x22, "R2LeafOpObjAH.u16_22 offset");
_Static_assert(offsetof(R2LeafOpObjAH, u16_24) == 0x24, "R2LeafOpObjAH.u16_24 offset");
_Static_assert(offsetof(R2LeafOpObjAH, u16_26) == 0x26, "R2LeafOpObjAH.u16_26 offset");
_Static_assert(offsetof(R2LeafOpObjAH, u16_28) == 0x28, "R2LeafOpObjAH.u16_28 offset");
_Static_assert(offsetof(R2LeafOpObjAH, u16_2a) == 0x2a, "R2LeafOpObjAH.u16_2a offset");
_Static_assert(offsetof(R2LeafOpObjAH, u16_2c) == 0x2c, "R2LeafOpObjAH.u16_2c offset");
_Static_assert(offsetof(R2LeafOpObjAH, u16_2e) == 0x2e, "R2LeafOpObjAH.u16_2e offset");
_Static_assert(offsetof(R2LeafOpObjAH, u16_30) == 0x30, "R2LeafOpObjAH.u16_30 offset");
_Static_assert(offsetof(R2LeafOpObjAH, u16_32) == 0x32, "R2LeafOpObjAH.u16_32 offset");
_Static_assert(offsetof(R2LeafOpObjAH, u16_34) == 0x34, "R2LeafOpObjAH.u16_34 offset");
_Static_assert(offsetof(R2LeafOpObjAH, u16_36) == 0x36, "R2LeafOpObjAH.u16_36 offset");
_Static_assert(offsetof(R2LeafOpObjAH, u16_38) == 0x38, "R2LeafOpObjAH.u16_38 offset");
_Static_assert(offsetof(R2LeafOpObjAH, u16_3a) == 0x3a, "R2LeafOpObjAH.u16_3a offset");
_Static_assert(offsetof(R2LeafOpObjAH, u16_3c) == 0x3c, "R2LeafOpObjAH.u16_3c offset");
_Static_assert(offsetof(R2LeafOpObjAH, u16_3e) == 0x3e, "R2LeafOpObjAH.u16_3e offset");
_Static_assert(offsetof(R2LeafOpObjAH, u16_40) == 0x40, "R2LeafOpObjAH.u16_40 offset");
_Static_assert(offsetof(R2LeafOpObjAH, u16_42) == 0x42, "R2LeafOpObjAH.u16_42 offset");
_Static_assert(offsetof(R2LeafOpObjAH, u16_44) == 0x44, "R2LeafOpObjAH.u16_44 offset");
_Static_assert(offsetof(R2LeafOpObjAH, u16_46) == 0x46, "R2LeafOpObjAH.u16_46 offset");
_Static_assert(offsetof(R2LeafOpObjAH, u16_48) == 0x48, "R2LeafOpObjAH.u16_48 offset");
_Static_assert(offsetof(R2LeafOpObjAH, u16_4a) == 0x4a, "R2LeafOpObjAH.u16_4a offset");
_Static_assert(offsetof(R2LeafOpObjAH, u16_4c) == 0x4c, "R2LeafOpObjAH.u16_4c offset");
_Static_assert(offsetof(R2LeafOpObjAH, u16_4e) == 0x4e, "R2LeafOpObjAH.u16_4e offset");
_Static_assert(offsetof(R2LeafOpObjAH, u16_50) == 0x50, "R2LeafOpObjAH.u16_50 offset");
_Static_assert(offsetof(R2LeafOpObjAH, u16_52) == 0x52, "R2LeafOpObjAH.u16_52 offset");
_Static_assert(offsetof(R2LeafOpObjAH, u8_56) == 0x56, "R2LeafOpObjAH.u8_56 offset");
_Static_assert(offsetof(R2LeafOpObjAH, u8_57) == 0x57, "R2LeafOpObjAH.u8_57 offset");
_Static_assert(offsetof(R2LeafOpObjAH, u8_58) == 0x58, "R2LeafOpObjAH.u8_58 offset");
_Static_assert(offsetof(R2LeafOpObjAH, u8_59) == 0x59, "R2LeafOpObjAH.u8_59 offset");
_Static_assert(offsetof(R2LeafOpObjAH, u8_5a) == 0x5a, "R2LeafOpObjAH.u8_5a offset");
_Static_assert(offsetof(R2LeafOpObjAH, u8_5b) == 0x5b, "R2LeafOpObjAH.u8_5b offset");
_Static_assert(offsetof(R2LeafOpObjAH, u8_5c) == 0x5c, "R2LeafOpObjAH.u8_5c offset");
_Static_assert(offsetof(R2LeafOpObjAH, u8_5d) == 0x5d, "R2LeafOpObjAH.u8_5d offset");
_Static_assert(offsetof(R2LeafOpObjAH, u8_5e) == 0x5e, "R2LeafOpObjAH.u8_5e offset");
_Static_assert(offsetof(R2LeafOpObjAH, u8_5f) == 0x5f, "R2LeafOpObjAH.u8_5f offset");
_Static_assert(offsetof(R2LeafOpObjAH, u8_60) == 0x60, "R2LeafOpObjAH.u8_60 offset");
_Static_assert(offsetof(R2LeafOpObjAH, u8_61) == 0x61, "R2LeafOpObjAH.u8_61 offset");
_Static_assert(offsetof(R2LeafOpObjAH, u8_62) == 0x62, "R2LeafOpObjAH.u8_62 offset");
_Static_assert(offsetof(R2LeafOpObjAH, u8_63) == 0x63, "R2LeafOpObjAH.u8_63 offset");
_Static_assert(offsetof(R2LeafOpObjAH, u8_64) == 0x64, "R2LeafOpObjAH.u8_64 offset");
_Static_assert(offsetof(R2LeafOpObjAH, u8_65) == 0x65, "R2LeafOpObjAH.u8_65 offset");
_Static_assert(offsetof(R2LeafOpObjAH, u8_66) == 0x66, "R2LeafOpObjAH.u8_66 offset");
_Static_assert(offsetof(R2LeafOpObjAH, u8_67) == 0x67, "R2LeafOpObjAH.u8_67 offset");
_Static_assert(offsetof(R2LeafOpObjAH, u8_68) == 0x68, "R2LeafOpObjAH.u8_68 offset");
_Static_assert(offsetof(R2LeafOpObjAH, u8_69) == 0x69, "R2LeafOpObjAH.u8_69 offset");
_Static_assert(offsetof(R2LeafOpObjAH, u8_6a) == 0x6a, "R2LeafOpObjAH.u8_6a offset");
_Static_assert(offsetof(R2LeafOpObjAH, u8_6b) == 0x6b, "R2LeafOpObjAH.u8_6b offset");
_Static_assert(offsetof(R2LeafOpObjAH, u8_6c) == 0x6c, "R2LeafOpObjAH.u8_6c offset");
_Static_assert(offsetof(R2LeafOpObjAH, u8_6d) == 0x6d, "R2LeafOpObjAH.u8_6d offset");
_Static_assert(offsetof(R2LeafOpObjAH, u8_6e) == 0x6e, "R2LeafOpObjAH.u8_6e offset");
_Static_assert(offsetof(R2LeafOpObjAH, u8_6f) == 0x6f, "R2LeafOpObjAH.u8_6f offset");
_Static_assert(offsetof(R2LeafOpObjAH, u8_70) == 0x70, "R2LeafOpObjAH.u8_70 offset");
_Static_assert(offsetof(R2LeafOpObjAH, u8_71) == 0x71, "R2LeafOpObjAH.u8_71 offset");
_Static_assert(offsetof(R2LeafOpObjAH, u8_72) == 0x72, "R2LeafOpObjAH.u8_72 offset");
_Static_assert(offsetof(R2LeafOpObjAH, u8_73) == 0x73, "R2LeafOpObjAH.u8_73 offset");
_Static_assert(offsetof(R2LeafOpObjAH, u8_74) == 0x74, "R2LeafOpObjAH.u8_74 offset");
_Static_assert(sizeof(R2LeafOpObjAH) == 0x75, "R2LeafOpObjAH size");
#endif
/* R2LeafOpObjAI: guest object layout at 0x1291c0; 2 access sites */
typedef struct __attribute__((packed)) R2LeafOpObjAI {
    u8 pad_0[0x4];
    u16 u16_4; /* +0x4 */
    u16 u16_6; /* +0x6 */
    u8 pad_8[0x1];
    u8 u8_9; /* +0x9 */
    s8 s8_a; /* +0xa */
    u8 pad_b[0x5];
    s8 s8_10; /* +0x10 */
    s8 s8_11; /* +0x11 */
} R2LeafOpObjAI;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafOpObjAI, u16_4) == 0x4, "R2LeafOpObjAI.u16_4 offset");
_Static_assert(offsetof(R2LeafOpObjAI, u16_6) == 0x6, "R2LeafOpObjAI.u16_6 offset");
_Static_assert(offsetof(R2LeafOpObjAI, u8_9) == 0x9, "R2LeafOpObjAI.u8_9 offset");
_Static_assert(offsetof(R2LeafOpObjAI, s8_a) == 0xa, "R2LeafOpObjAI.s8_a offset");
_Static_assert(offsetof(R2LeafOpObjAI, s8_10) == 0x10, "R2LeafOpObjAI.s8_10 offset");
_Static_assert(offsetof(R2LeafOpObjAI, s8_11) == 0x11, "R2LeafOpObjAI.s8_11 offset");
_Static_assert(sizeof(R2LeafOpObjAI) == 0x12, "R2LeafOpObjAI size");
#endif
/* R2LeafOpObjAJ: guest object layout at 0x12b868; 1 access sites */
typedef struct __attribute__((packed)) R2LeafOpObjAJ {
    u8 pad_0[0x10];
    GT_PTR32(u32) ptr_u32p_10; /* +0x10 */
} R2LeafOpObjAJ;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafOpObjAJ, ptr_u32p_10) == 0x10, "R2LeafOpObjAJ.ptr_u32p_10 offset");
_Static_assert(sizeof(R2LeafOpObjAJ) == 0x14, "R2LeafOpObjAJ size");
#endif
/* R2LeafOpObjAK: guest object layout at 0x12b878; 1 access sites */
typedef struct __attribute__((packed)) R2LeafOpObjAK {
    u8 pad_0[0x10];
    GT_PTR32(R2LeafOpObjAL) ptr_10; /* +0x10 */
} R2LeafOpObjAK;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafOpObjAK, ptr_10) == 0x10, "R2LeafOpObjAK.ptr_10 offset");
_Static_assert(sizeof(R2LeafOpObjAK) == 0x14, "R2LeafOpObjAK size");
#endif
/* R2LeafOpObjAL: guest object layout at 0x12b878; 1 access sites */
typedef struct __attribute__((packed)) R2LeafOpObjAL {
    u8 pad_0[0x8];
    u64 u64_8; /* +0x8 */
} R2LeafOpObjAL;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafOpObjAL, u64_8) == 0x8, "R2LeafOpObjAL.u64_8 offset");
_Static_assert(sizeof(R2LeafOpObjAL) == 0x10, "R2LeafOpObjAL size");
#endif
/* R2LeafOpObjAM: guest object layout at 0x12d970; 1 access sites */
typedef struct __attribute__((packed)) R2LeafOpObjAM {
    u8 pad_0[0x10];
    u64 u64_10; /* +0x10 */
} R2LeafOpObjAM;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafOpObjAM, u64_10) == 0x10, "R2LeafOpObjAM.u64_10 offset");
_Static_assert(sizeof(R2LeafOpObjAM) == 0x18, "R2LeafOpObjAM size");
#endif

void r2_leaf_000a3c14_store_undefined4_0x10(R2LeafOpObjA *self, u32 value, u32 value_b);
void r2_leaf_000a3c6c_store_undefined4_0x30(R2LeafOpObjA *self, u32 value, u32 value_b);
void r2_leaf_000a745c_store_undefined4_0x3c8(R2LeafOpObjB *self);
s32 r2_leaf_000ab28c_get_int_0x10(R2LeafOpObjA *self, s32 value);
u32 r2_leaf_000ad6a4_op(s32 value);
u32 r2_leaf_000ad6d4_get_undefined4_0x4(R2LeafOpObjC *self);
u32 r2_leaf_000ad8c0_get_undefined4_0x2cc(R2LeafOpObjC *self, u32 value);
u32 r2_leaf_000ad99c_get_undefined4_0x4(R2LeafOpObjC *self);
s32 r2_leaf_000ad9e8_get_int_0x4(R2LeafOpObjD *self);
u32 r2_leaf_000ad9f4_get_undefined1_0x4(R2LeafOpObjC *self);
u32 r2_leaf_000ada0c_get_undefined4_0x4(R2LeafOpObjC *self);
u32 r2_leaf_000ada18_get_undefined1_0x4(R2LeafOpObjC *self);
u32 r2_leaf_000b0390_const(void);
void r2_leaf_000b1534_store_undefined4_0x28(R2LeafOpObjA *self, R2LeafOpObjA *other);
s32 r2_leaf_000b1d38_get_float_0x44(R2LeafOpObjA *self, R2LeafOpObjA *other);
u32 r2_leaf_000b1da4_get_int_0x18c(R2LeafOpObjA *self);
float r2_leaf_000b74b8_op(float value, s32 value_b, R2LeafOpObjE *self, s32 value_c);
float r2_leaf_000b75c4_op(float value, float value_b, R2LeafOpObjE *self);
float r2_leaf_000b763c_op(float value, float value_b, R2LeafOpObjE *self);
float r2_leaf_000b7704_op(float value, R2LeafOpObjE *self);
s32 r2_leaf_000b7b98_get_byte_0x24(R2LeafOpObjF *self);
float r2_leaf_000b923c_op(float value, R2LeafOpObjG *self);
void r2_leaf_000bf7c0_store_int_0x24(R2LeafOpObjF *self);
float r2_leaf_000bf808_get_int_0x8(R2LeafOpObjF *self, R2LeafOpObjF *other);
u32 r2_leaf_000c09fc_get_undefined1_0x24(R2LeafOpObjF *self);
float r2_leaf_000c0a30_const(void);
void r2_leaf_000c0ba4_store_undefined1_0x24(R2LeafOpObjF *self, u32 value_word);
s32 r2_leaf_000c10c4_get_int_0x4(R2LeafOpObjD *self, s32 value);
u32 r2_leaf_000c141c_get_int_0x10(R2LeafOpObjD *self, s32 value);
u32 r2_leaf_000c144c_get_int_0x10(R2LeafOpObjD *self, s32 value);
s32 r2_leaf_000c1494_get_int_0x10(R2LeafOpObjD *self, s32 value);
void r2_leaf_000c734c_store_undefined4_0x30(R2LeafOpObjA *self, u32 value);
void r2_leaf_000c744c_store_undefined4_0xc(R2LeafOpObjA *self, u32 value);
u32 r2_leaf_000ca544_get_int_0x4(R2LeafOpObjA *self);
void r2_leaf_000caa34_store_undefined4_0xe8(R2LeafOpObjI *self);
void r2_leaf_000caa60_store_undefined4_0xc4(R2LeafOpObjI *self);
void r2_leaf_000caf38_store_undefined4_0x98(R2LeafOpObjA *self, u32 value);
float r2_leaf_000caf88_get_float_0xd0(R2LeafOpObjA *self);
float r2_leaf_000cafe8_get_int_0x12c(R2LeafOpObjA *self);
void r2_leaf_000cb0e0_store_undefined4_0x98(R2LeafOpObjA *self);
void r2_leaf_000cb0ec_store_undefined4_0xd4(R2LeafOpObjA *self);
s32 r2_leaf_000cb2cc_param(u32 value, s32 value_b, s32 value_c);
void r2_leaf_000cb2e0_op(float value, R2LeafOpObjA *self);
float r2_leaf_000cb414_op(float value, R2LeafOpObjA *self);
float r2_leaf_000cb4ac_op(float value, R2LeafOpObjA *self);
float r2_leaf_000cb4f8_op(float value, R2LeafOpObjA *self);
float r2_leaf_000cb8b0_get_int_0xc0(R2LeafOpObjI *self);
void r2_leaf_000cc580_op(float value, R2LeafOpObjJ *self, s32 value_b);
u32 r2_leaf_000cc6a4_const(void);
void r2_leaf_000cc8b8_store_undefined1_0x25(R2LeafOpObjJ *self, u32 value_word);
void r2_leaf_000cc8e0_store_undefined1_0x25(R2LeafOpObjJ *self, u32 value, u32 value_b_word);
void r2_leaf_000cc918_store_undefined1_0x26(R2LeafOpObjJ *self);
void r2_leaf_000cc924_store_undefined4_0x40(R2LeafOpObjJ *self, u32 value);
s32 r2_leaf_000cc974_op(u32 value, s32 value_b, s32 value_c);
u32 r2_leaf_000cc9cc_get_char_0x27(R2LeafOpObjJ *self);
u32 r2_leaf_000cc9e8_get_int_0x78(R2LeafOpObjJ *self);
u32 r2_leaf_000ccab4_store_int_0x4c(R2LeafOpObjJ *self);
void r2_leaf_000ccad8_store_char_0x24(R2LeafOpObjJ *self);
s32 r2_leaf_000ce01c_get_uint_0x4(R2LeafOpObjD *self);
u32 r2_leaf_000ce090_const(void);
u32 r2_leaf_000cea74_op(u32 value, s32 value_b);
u32 r2_leaf_000ceab0_op(u32 value, s32 value_b);
s32 r2_leaf_000d06b8_get_char_0x78(R2LeafOpObjK *self);
u32 r2_leaf_000d0800_const(void);
u32 r2_leaf_000d298c_const(void);
u32 r2_leaf_000d3744_store_int_0x640(R2LeafOpObjL *self, u32 value_word);
u32 r2_leaf_000d376c_store_int_0x640(R2LeafOpObjL *self, u32 value_word);
void r2_leaf_000d38d8_store_byte_0x5b8(R2LeafOpObjL *self, u32 value_word);
void r2_leaf_000d40c0_store_undefined4_0x710(R2LeafOpObjM *self);
s32 r2_leaf_000d5b9c_get_int_0xc0(R2LeafOpObjI *self, s32 value);
u64 r2_leaf_000d5c24_op(u32 unused, u32 unused2, u32 low, u32 high);
u32 r2_leaf_000d5fac_get_undefined1_0x5b5(R2LeafOpObjN *self);
s32 r2_leaf_000d60bc_get_char_0x30(R2LeafOpObjN *self);
void r2_leaf_000d614c_store_undefined4_0xa8(R2LeafOpObjN *self);
u64 r2_leaf_000d64b8_get_undefined8_0x130(R2LeafOpObjN *self);
s32 r2_leaf_000d6788_get_int_0xc0(R2LeafOpObjN *self, s32 value);
s32 r2_leaf_000d67f0_get_int_0xc0(R2LeafOpObjN *self, s32 value);
s32 r2_leaf_000d6ac4_get_int_0x130(R2LeafOpObjN *self);
s32 r2_leaf_000d6adc_get_int_0x130(R2LeafOpObjN *self);
void r2_leaf_000d6d14_store_int_0x40(R2LeafOpObjN *self, u32 value);
void r2_leaf_000d6d54_store_int_0x4c(R2LeafOpObjN *self, u32 value);
s32 r2_leaf_000db13c_get_int_0xc0(R2LeafOpObjN *self, s32 value);
void r2_leaf_000e30b0_store_undefined4_0xc(R2LeafOpObjD *self, u32 value, u32 value_b, u32 value_c);
s32 r2_leaf_000e37b4_get_int_0x14(R2LeafOpObjA *self);
void r2_leaf_000e3e94_store_undefined4_0x28(R2LeafOpObjA *self, u32 value, u32 value_b);
s32 r2_leaf_000e3ea0_get_int_0x24(R2LeafOpObjA *self);
void r2_leaf_000e3ebc_store_undefined4_0x2b8(R2LeafOpObjA *self, u32 value);
void r2_leaf_000e3edc_store_undefined1_0x2a1(R2LeafOpObjA *self, u32 value_word, u32 value_b_word);
void r2_leaf_000e3f1c_store_int_0x2c4(R2LeafOpObjO *self);
void r2_leaf_000e3f48_store_int_0x1c(R2LeafOpObjO *self, u32 value_word);
u32 r2_leaf_000e3f6c_get_int_0x4(R2LeafOpObjO *self);
void r2_leaf_000e3f94_store_undefined4_0x2c(R2LeafOpObjF *self, u32 value, u32 value_b, u32 value_c);
void r2_leaf_000e42ac_store_undefined1_0x12(R2LeafOpObjO *self);
u32 r2_leaf_000e445c_get_undefined4_0x2e0(R2LeafOpObjO *self);
u32 r2_leaf_000e4474_get_char_0x2b4(R2LeafOpObjO *self);
void r2_leaf_000e44b8_store_int_0x2e4(R2LeafOpObjO *self, u32 value, u32 value_b, u32 value_c);
u32 r2_leaf_000e45c4_get_undefined4_0x8(R2LeafOpObjO *self);
s32 r2_leaf_000e45e8_get_char_0x2b7(R2LeafOpObjO *self);
void r2_leaf_000e462c_store_int_0x2e4(R2LeafOpObjO *self, u32 value_word);
u32 r2_leaf_000e48c4_get_byte_0x2b4(R2LeafOpObjO *self, u32 value, u32 value_b, s32 value_c);
void r2_leaf_000e49a4_store_int_0x2e4(R2LeafOpObjO *self);
void r2_leaf_000e49e4_store_char_0x13(R2LeafOpObjO *self);
void r2_leaf_000e4a24_store_undefined4_0x2e0(R2LeafOpObjO *self, u32 value);
void r2_leaf_000e4a44_store_int_0x1c(R2LeafOpObjO *self, s32 value);
s32 r2_leaf_000e7300_get_int_0x530(R2LeafOpObjP *self);
s32 r2_leaf_000e8a38_get_int_0x11c(R2LeafOpObjQ *self);
s32 r2_leaf_000e8a80_get_int_0x53c(R2LeafOpObjQ *self);
void r2_leaf_000e8aa4_store_int_0x53c(R2LeafOpObjQ *self);
s32 r2_leaf_000e8b1c_get_int_0x11c(R2LeafOpObjR *self, s32 value);
s32 r2_leaf_000e9374_store_int_0x540(R2LeafOpObjQ *self, u32 value_word);
s32 r2_leaf_000eae98_get_int_0x4(R2LeafOpObjO *self, s32 value);
s32 r2_leaf_000eb918_get_char_0xcb(R2LeafOpObjT *self);
s32 r2_leaf_000eb924_get_int_0xc4(R2LeafOpObjT *self);
s32 r2_leaf_000ed0bc_op(s32 value, s32 value_b);
void r2_leaf_000edb60_store_int_0x9c8(R2LeafOpObjU *self, s32 value);
void r2_leaf_000ee7f8_store_int_0x8(R2LeafOpObjF *self, s32 value);
void r2_leaf_000f3528_store_char_0xfd(R2LeafOpObjV *self, s32 value);
float r2_leaf_000f37ac_param(float value, float value_b);
float r2_leaf_000f3878_param(float value, float value_b);
void r2_leaf_000f48e4_store_char_0xa(R2LeafOpObjW *self, u32 value_word);
void r2_leaf_000f48fc_store_char_0xa(R2LeafOpObjW *self, u32 value_word);
void r2_leaf_000f4924_store_undefined1_0x9(R2LeafOpObjW *self);
u32 r2_leaf_000f49fc_get_undefined4_0x4(R2LeafOpObjW *self, s32 value, u32 offset);
s32 r2_leaf_000f4a14_get_char_0x24(R2LeafOpObjW *self, u32 offset);
void r2_leaf_000f4a84_store_undefined1_0x24(R2LeafOpObjX *self, u32 offset, u32 value_word);
u32 r2_leaf_000f4a9c_op(void);
void r2_leaf_000f7560_store_int_0x8(R2LeafOpObjO *self, s32 value);
void r2_leaf_000f7578_store_int_0x4(R2LeafOpObjO *self, s32 value);
u32 r2_leaf_000fa2a4_get_undefined1_0x8(R2LeafOpObjW *self);
u32 r2_leaf_000fa2ac_get_undefined1_0xa(R2LeafOpObjW *self);
float r2_leaf_000fc10c_op(float value, float value_b, float value_c, float value_d);
void r2_leaf_000fc148_store_undefined4_0x41c(R2LeafOpObjY *self);
void r2_leaf_000fc350_store_float_0x41c(R2LeafOpObjY *self);
u32 r2_leaf_000fcde8_get_int_0x44(R2LeafOpObjN *self, s32 value);
void r2_leaf_000fcf7c_store_int_0x4(R2LeafOpObjN *self, s32 value);
float r2_leaf_000fd03c_param(float value, R2LeafOpObjN *self);
float r2_leaf_000fd0a0_param(float value, float value_b, R2LeafOpObjN *self, u32 value_c_word);
u32 r2_leaf_000ff350_get_ushort_0x38(R2LeafOpObjAA *self, s32 value);
float r2_leaf_000ff504_param(float value, R2LeafOpObjAA *self);
float r2_leaf_000ff568_param(float value, float value_b, R2LeafOpObjAA *self, u32 value_c_word);
s32 r2_leaf_00103aa0_get_float_0x18(R2LeafOpObjAA *self);
void r2_leaf_00104098_store_int_0x68(R2LeafOpObjY *self, s32 value);
u32 r2_leaf_001059a0_op(R2LeafOpObjAB *self);
s32 r2_leaf_00105a28_get_int_0x10(R2LeafOpObjF *self);
s32 r2_leaf_00111d8c_get_int_0x10(R2LeafOpObjF *self);
u32 r2_leaf_00111d9c_get_int_0x10(R2LeafOpObjF *self);
void r2_leaf_00112a3c_store_undefined4_0x10(R2LeafOpObjF *self);
u32 r2_leaf_00113888_get_undefined1_0x18(R2LeafOpObjAC *self);
u32 r2_leaf_00113898_get_undefined1_0x19(R2LeafOpObjAC *self);
void r2_leaf_001138a0_store_undefined1_0xc(R2LeafOpObjAC *self);
u32 r2_leaf_00113940_get_undefined4_0x8(R2LeafOpObjAC *self, s32 value);
u32 r2_leaf_00113a98_get_undefined4_0xc(R2LeafOpObjAC *self);
void r2_leaf_00113ab0_store_undefined1_0xc(R2LeafOpObjAC *self);
void r2_leaf_00113acc_store_undefined1_0xc(R2LeafOpObjAC *self, u32 value_word);
u32 r2_leaf_00113af0_get_undefined1_0xc(R2LeafOpObjAC *self);
void r2_leaf_00113f54_store_int_0x10(R2LeafOpObjF *self, s32 value);
void r2_leaf_001166a0_op(float value, float value_b, R2LeafOpObjY *self);
void r2_leaf_001166bc_store_undefined4_0x204(R2LeafOpObjY *self);
void r2_leaf_001167cc_op(float value, float value_b, R2LeafOpObjY *self);
void r2_leaf_00116854_store_float_0x200(R2LeafOpObjY *self, s32 value);
void r2_leaf_0011687c_op(float value, R2LeafOpObjY *self);
void r2_leaf_00116884_op(float value, float value_b, float value_c, R2LeafOpObjY *self);
void r2_leaf_0011c20c_store_undefined1_0x10(R2LeafOpObjO *self);
float r2_leaf_0011c2a0_param(float value, float value_b, float value_c, float value_d);
void r2_leaf_0011d1a0_store_undefined4_0xc(R2LeafOpObjY *self);
void r2_leaf_0011d25c_store_undefined4_0xc(R2LeafOpObjY *self);
void r2_leaf_00121bcc_store_uint_0x38(R2LeafOpObjY *self, u32 value);
void r2_leaf_00121c7c_store_uint_0x10(R2LeafOpObjY *self, u32 value);
u32 r2_leaf_001233b4_get_char_0x1fbc(R2LeafOpObjAD *self);
u32 r2_leaf_0012378c_get_undefined4_0x1f70(R2LeafOpObjAD *self, s32 value);
u32 r2_leaf_001237a4_get_undefined4_0x1f70(R2LeafOpObjAD *self, s32 value);
s32 r2_leaf_00123e44_op(s32 value);
void r2_leaf_00126b4c_store_undefined1_0x6(R2LeafOpObjAE *self, u32 value_word);
u32 r2_leaf_00127240_op(u32 value);
s32 r2_leaf_00127778_store_char_0x4(R2LeafOpObjAF *self, s32 value);
void r2_leaf_001277d0_store_byte_0x4(R2LeafOpObjAF *self);
s32 r2_leaf_00127968_get_int_0x260(R2LeafOpObjAF *self);
u32 r2_leaf_00127b04_get_undefined4_0x260(R2LeafOpObjAG *self);
s32 r2_leaf_00128778_get_int_0x4(R2LeafOpObjY *self, s32 value);
s32 r2_leaf_00128790_get_int_0x8(R2LeafOpObjY *self, s32 value);
void r2_leaf_001289f0_op(u32 value, R2LeafOpObjY *self, R2LeafOpObjAF *other);
void r2_leaf_00128a0c_store_undefined1_0x155(R2LeafOpObjY *self, R2LeafOpObjAF *other, R2LeafOpObjAE *third);
void r2_leaf_00128b48_op(u32 value, R2LeafOpObjAE *self, R2LeafOpObjAH *other);
void r2_leaf_00128dd4_store_undefined1_0x148(R2LeafOpObjAE *self, R2LeafOpObjAE *other, R2LeafOpObjAE *third);
void r2_leaf_001291c0_op(u32 value, R2LeafOpObjAE *self, R2LeafOpObjAI *other);
void r2_leaf_0012932c_store_undefined1_0x12b(R2LeafOpObjAE *self, R2LeafOpObjAE *other, R2LeafOpObjAI *third);
void r2_leaf_00129700_store_undefined1_0x153(R2LeafOpObjAE *self, R2LeafOpObjAE *other);
void r2_leaf_0012a424_op(u32 value, R2LeafOpObjAH *self, R2LeafOpObjAA *other);
s32 r2_leaf_0012b848_get_int_0x8(R2LeafOpObjAA *self, u32 value, s32 value_b, s32 value_c);
u32 r2_leaf_0012b868_op(R2LeafOpObjAJ *self);
u64 r2_leaf_0012b878_get_undefined8_0x10(R2LeafOpObjAK *self, s32 value);
u32 r2_leaf_0012d6d0_get_undefined2_0x4(R2LeafOpObjA *self);
u32 r2_leaf_0012d6dc_get_undefined1_0x4(R2LeafOpObjA *self);
u32 r2_leaf_0012d6f4_get_undefined1_0x4(R2LeafOpObjA *self);
u32 r2_leaf_0012d70c_get_undefined1_0x4(R2LeafOpObjA *self);
u32 r2_leaf_0012d718_get_undefined1_0x4(R2LeafOpObjA *self);
u32 r2_leaf_0012d724_get_undefined1_0x4(R2LeafOpObjA *self);
u32 r2_leaf_0012d730_get_undefined1_0x4(R2LeafOpObjA *self);
u32 r2_leaf_0012d73c_get_undefined1_0x4(R2LeafOpObjA *self);
u32 r2_leaf_0012d748_get_undefined1_0x4(R2LeafOpObjA *self);
u32 r2_leaf_0012d754_get_undefined1_0x4(R2LeafOpObjA *self);
u32 r2_leaf_0012d760_get_undefined1_0x4(R2LeafOpObjA *self);
u32 r2_leaf_0012d76c_get_undefined1_0x4(R2LeafOpObjA *self);
u32 r2_leaf_0012d778_get_undefined1_0x4(R2LeafOpObjA *self);
u32 r2_leaf_0012d784_get_undefined1_0x4(R2LeafOpObjA *self);
u32 r2_leaf_0012d790_get_undefined1_0x4(R2LeafOpObjA *self);
u32 r2_leaf_0012d79c_get_undefined1_0x4(R2LeafOpObjA *self);
u32 r2_leaf_0012d7a8_get_undefined1_0x4(R2LeafOpObjA *self);
u32 r2_leaf_0012d7cc_get_undefined1_0x4(R2LeafOpObjA *self);
u32 r2_leaf_0012d820_get_undefined1_0x4(R2LeafOpObjA *self);
u32 r2_leaf_0012d82c_get_undefined1_0x4(R2LeafOpObjA *self);
u32 r2_leaf_0012d838_get_undefined1_0x4(R2LeafOpObjA *self);
u32 r2_leaf_0012d844_get_undefined1_0x4(R2LeafOpObjA *self);
u32 r2_leaf_0012d850_get_undefined1_0x4(R2LeafOpObjA *self);
u32 r2_leaf_0012d85c_get_undefined1_0x4(R2LeafOpObjA *self);
u32 r2_leaf_0012d8b8_get_undefined1_0x4(R2LeafOpObjA *self);
s32 r2_leaf_0012d8c4_get_byte_0x4(R2LeafOpObjA *self);
u64 r2_leaf_0012d900_get_undefined8_0x4(R2LeafOpObjA *self);
u64 r2_leaf_0012d970_get_undefined8_0x10(R2LeafOpObjAM *self);
u32 r2_leaf_0012e4b4_get_int_0x8(R2LeafOpObjA *self);
u32 r2_leaf_0012e4dc_store_undefined1_0x154(R2LeafOpObjAE *self);
s32 r2_leaf_0012e4ec_param(u32 value, s32 value_b, s32 value_c, s32 value_d);
s32 r2_leaf_0012e4f8_param(u32 value, s32 value_b, s32 value_c, s32 value_d, s32 value_e);
u32 r2_leaf_0012e570_get_int_0x100(R2LeafOpObjA *self);
#endif
