/* GT PSP EBOOT leaf operations with pointer arguments/returns (Range 2). */
#ifndef R2_LEAF_PTR_H
#define R2_LEAF_PTR_H

typedef struct R2LeafpSelector_000b2600 R2LeafpSelector_000b2600;
typedef struct R2LeafpSource_000f53ec R2LeafpSource_000f53ec;
typedef struct R2LeafpOut_000f53ec R2LeafpOut_000f53ec;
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
typedef struct GenObj_mech_lp_arg1_5f0cc0 GenObj_mech_lp_arg1_5f0cc0;
typedef struct GenObj_mech_lp_000b2600_tmp2 GenObj_mech_lp_000b2600_tmp2;
typedef struct GenObj_mech_lp_arg2_92df55 GenObj_mech_lp_arg2_92df55;
typedef struct GenObj_mech_lp_arg1_c20c3c GenObj_mech_lp_arg1_c20c3c;
typedef struct GenObj_mech_lp_arg0_ae87f1 GenObj_mech_lp_arg0_ae87f1;
typedef struct GenObj_mech_lp_arg0_717309 GenObj_mech_lp_arg0_717309;
typedef struct GenObj_mech_lp_GenObjNest_000d1018_1 GenObj_mech_lp_GenObjNest_000d1018_1;
typedef struct GenObj_mech_lp_arg0_ac7123 GenObj_mech_lp_arg0_ac7123;
typedef struct GenObj_mech_lp_000e08b0_tmp2 GenObj_mech_lp_000e08b0_tmp2;
typedef struct GenObj_mech_lp_arg1_cd63f9 GenObj_mech_lp_arg1_cd63f9;
typedef struct GenObj_mech_lp_arg0_b34e4a GenObj_mech_lp_arg0_b34e4a;
typedef struct GenObj_mech_lp_000e08e8_tmp GenObj_mech_lp_000e08e8_tmp;
typedef struct GenObj_mech_lp_arg0_3f5669 GenObj_mech_lp_arg0_3f5669;
typedef struct GenObj_mech_lp_arg2_c70445 GenObj_mech_lp_arg2_c70445;
typedef struct GenObj_mech_lp_GenObjNest_000e3fa4_1 GenObj_mech_lp_GenObjNest_000e3fa4_1;
typedef struct GenObj_mech_lp_arg0_344a52 GenObj_mech_lp_arg0_344a52;
typedef struct GenObj_mech_lp_000eed38_ptr GenObj_mech_lp_000eed38_ptr;
typedef struct GenObj_mech_lp_arg0_5d017e GenObj_mech_lp_arg0_5d017e;
typedef struct GenObj_mech_lp_arg1_71354f GenObj_mech_lp_arg1_71354f;
typedef struct GenObj_mech_lp_000ef084_tmp2 GenObj_mech_lp_000ef084_tmp2;
typedef struct GenObj_mech_lp_arg0_e4c905 GenObj_mech_lp_arg0_e4c905;
typedef struct GenObj_mech_lp_000ef2a4_fval GenObj_mech_lp_000ef2a4_fval;
typedef struct GenObj_mech_lp_arg2_c76783 GenObj_mech_lp_arg2_c76783;
typedef struct GenObj_mech_lp_arg3_49bf41 GenObj_mech_lp_arg3_49bf41;
typedef struct GenObj_mech_lp_arg6_1180e7 GenObj_mech_lp_arg6_1180e7;
typedef struct GenObj_mech_lp_arg4_b293d0 GenObj_mech_lp_arg4_b293d0;
typedef struct GenObj_mech_lp_000ef484_ptr2 GenObj_mech_lp_000ef484_ptr2;
typedef struct GenObj_mech_lp_000ef484_ptr3 GenObj_mech_lp_000ef484_ptr3;
typedef struct GenObj_mech_lp_arg0_06ecca GenObj_mech_lp_arg0_06ecca;
typedef struct GenObj_mech_lp_arg2_6921dc GenObj_mech_lp_arg2_6921dc;
typedef struct GenObj_mech_lp_GenObjNest_000f1c54_1 GenObj_mech_lp_GenObjNest_000f1c54_1;
typedef struct GenObj_mech_lp_GenObjNest_000f1c54_2 GenObj_mech_lp_GenObjNest_000f1c54_2;
typedef struct GenObj_mech_lp_arg1_37dc66 GenObj_mech_lp_arg1_37dc66;
typedef struct GenObj_mech_lp_000f2f04_ptr GenObj_mech_lp_000f2f04_ptr;
typedef struct GenObj_mech_lp_arg2_b293d0 GenObj_mech_lp_arg2_b293d0;
typedef struct GenObj_mech_lp_arg0_2ed06d GenObj_mech_lp_arg0_2ed06d;
typedef struct GenObj_mech_lp_000f49ac_ptr2 GenObj_mech_lp_000f49ac_ptr2;
typedef struct GenObj_mech_lp_000f72d0_fval GenObj_mech_lp_000f72d0_fval;
typedef struct GenObj_mech_lp_arg1_0e669a GenObj_mech_lp_arg1_0e669a;
typedef struct GenObj_mech_lp_arg0_849a85 GenObj_mech_lp_arg0_849a85;
typedef struct GenObj_mech_lp_arg0_60d208 GenObj_mech_lp_arg0_60d208;
typedef struct GenObj_mech_lp_000fa518_tmp GenObj_mech_lp_000fa518_tmp;
typedef struct GenObj_mech_lp_arg0_db137f GenObj_mech_lp_arg0_db137f;
typedef struct GenObj_mech_lp_arg1_c76783 GenObj_mech_lp_arg1_c76783;
typedef struct GenObj_mech_lp_arg0_c77ae2 GenObj_mech_lp_arg0_c77ae2;
typedef struct GenObj_mech_lp_00105a38_ptr2 GenObj_mech_lp_00105a38_ptr2;
typedef struct GenObj_mech_lp_arg0_e8bfee GenObj_mech_lp_arg0_e8bfee;
typedef struct GenObj_mech_lp_GenObjNest_00107014_1 GenObj_mech_lp_GenObjNest_00107014_1;
typedef struct GenObj_mech_lp_arg0_9eba0d GenObj_mech_lp_arg0_9eba0d;
typedef struct GenObj_mech_lp_arg0_3ee394 GenObj_mech_lp_arg0_3ee394;
typedef struct GenObj_mech_lp_0010d290_tmp GenObj_mech_lp_0010d290_tmp;
typedef struct GenObj_mech_lp_arg1_98d1b0 GenObj_mech_lp_arg1_98d1b0;
typedef struct GenObj_mech_lp_00113c2c_ptr GenObj_mech_lp_00113c2c_ptr;
typedef struct GenObj_mech_lp_arg2_fc0134 GenObj_mech_lp_arg2_fc0134;
typedef struct GenObj_mech_lp_00114c84_tmp2 GenObj_mech_lp_00114c84_tmp2;
typedef struct GenObj_mech_lp_GenObjNest_00114c84_1 GenObj_mech_lp_GenObjNest_00114c84_1;
typedef struct GenObj_mech_lp_arg0_5e4e02 GenObj_mech_lp_arg0_5e4e02;
typedef struct GenObj_mech_lp_arg0_f73777 GenObj_mech_lp_arg0_f73777;
typedef struct GenObj_mech_lp_0012e2cc_ptr GenObj_mech_lp_0012e2cc_ptr;
typedef struct GenObj_mech_lp_arg1_b293d0 GenObj_mech_lp_arg1_b293d0;
typedef struct GenFrame_000ccf98 GenFrame_000ccf98;
struct __attribute__((may_alias)) GenFrame_000ccf98 {
    float f_c;
};
_Static_assert(offsetof(GenFrame_000ccf98, f_c) == 0x0, "GenFrame_000ccf98.f_c");
struct __attribute__((may_alias)) GenObj_mech_lp_arg1_5f0cc0 {
    union __attribute__((packed)) {
        u16 f_0;
        struct { u8 pad_alias_1_f_1[1]; u8 f_1; } __attribute__((packed));
    };
};
_Static_assert(offsetof(GenObj_mech_lp_arg1_5f0cc0, f_0) == 0x0, "GenObj_mech_lp_arg1_5f0cc0.f_0");
_Static_assert(offsetof(GenObj_mech_lp_arg1_5f0cc0, f_1) == 0x1, "GenObj_mech_lp_arg1_5f0cc0.f_1");
struct __attribute__((may_alias)) GenObj_mech_lp_000b2600_tmp2 {
    u8 pad_0[64];
    s32 f_40;
};
_Static_assert(offsetof(GenObj_mech_lp_000b2600_tmp2, f_40) == 0x40, "GenObj_mech_lp_000b2600_tmp2.f_40");
struct __attribute__((may_alias)) GenObj_mech_lp_arg2_92df55 {
    s32 f_0;
    float f_4;
};
_Static_assert(offsetof(GenObj_mech_lp_arg2_92df55, f_0) == 0x0, "GenObj_mech_lp_arg2_92df55.f_0");
_Static_assert(offsetof(GenObj_mech_lp_arg2_92df55, f_4) == 0x4, "GenObj_mech_lp_arg2_92df55.f_4");
struct __attribute__((may_alias)) GenObj_mech_lp_arg1_c20c3c {
    union __attribute__((packed)) {
        s32 f_0;
        u32 f_0_u32;
    };
    float f_4;
};
_Static_assert(offsetof(GenObj_mech_lp_arg1_c20c3c, f_0) == 0x0, "GenObj_mech_lp_arg1_c20c3c.f_0");
_Static_assert(offsetof(GenObj_mech_lp_arg1_c20c3c, f_4) == 0x4, "GenObj_mech_lp_arg1_c20c3c.f_4");
struct __attribute__((may_alias)) GenObj_mech_lp_arg0_ae87f1 {
    u8 pad_0[572];
    u32 f_23c;
    u8 pad_240[8];
    u32 f_248;
};
_Static_assert(offsetof(GenObj_mech_lp_arg0_ae87f1, f_23c) == 0x23c, "GenObj_mech_lp_arg0_ae87f1.f_23c");
_Static_assert(offsetof(GenObj_mech_lp_arg0_ae87f1, f_248) == 0x248, "GenObj_mech_lp_arg0_ae87f1.f_248");
struct __attribute__((may_alias)) GenObj_mech_lp_arg0_717309 {
    GT_PTR32(GenObj_mech_lp_GenObjNest_000d1018_1) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lp_arg0_717309, f_0) == 0x0, "GenObj_mech_lp_arg0_717309.f_0");
#endif
struct __attribute__((may_alias)) GenObj_mech_lp_GenObjNest_000d1018_1 {
    u32 f_0;
};
_Static_assert(offsetof(GenObj_mech_lp_GenObjNest_000d1018_1, f_0) == 0x0, "GenObj_mech_lp_GenObjNest_000d1018_1.f_0");
struct __attribute__((may_alias)) GenObj_mech_lp_arg0_ac7123 {
    GT_PTR32(GenObj_mech_lp_000e08b0_tmp2) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lp_arg0_ac7123, f_0) == 0x0, "GenObj_mech_lp_arg0_ac7123.f_0");
#endif
struct __attribute__((may_alias)) GenObj_mech_lp_000e08b0_tmp2 {
    u8 pad_0[1280];
    u32 f_500;
    u32 f_504;
    u8 pad_508[36];
    s8 f_52c;
};
_Static_assert(offsetof(GenObj_mech_lp_000e08b0_tmp2, f_500) == 0x500, "GenObj_mech_lp_000e08b0_tmp2.f_500");
_Static_assert(offsetof(GenObj_mech_lp_000e08b0_tmp2, f_504) == 0x504, "GenObj_mech_lp_000e08b0_tmp2.f_504");
_Static_assert(offsetof(GenObj_mech_lp_000e08b0_tmp2, f_52c) == 0x52c, "GenObj_mech_lp_000e08b0_tmp2.f_52c");
struct __attribute__((may_alias)) GenObj_mech_lp_arg1_cd63f9 {
    u32 f_0;
    u32 f_4;
};
_Static_assert(offsetof(GenObj_mech_lp_arg1_cd63f9, f_0) == 0x0, "GenObj_mech_lp_arg1_cd63f9.f_0");
_Static_assert(offsetof(GenObj_mech_lp_arg1_cd63f9, f_4) == 0x4, "GenObj_mech_lp_arg1_cd63f9.f_4");
struct __attribute__((may_alias)) GenObj_mech_lp_arg0_b34e4a {
    GT_PTR32(GenObj_mech_lp_000e08e8_tmp) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lp_arg0_b34e4a, f_0) == 0x0, "GenObj_mech_lp_arg0_b34e4a.f_0");
#endif
struct __attribute__((may_alias)) GenObj_mech_lp_000e08e8_tmp {
    u8 pad_0[512];
    s32 f_200;
    u8 pad_204[4];
    union {
        struct { u32 f_208; u32 f_20c; };
        u64 f_208_u64;
    };
};
_Static_assert(offsetof(GenObj_mech_lp_000e08e8_tmp, f_200) == 0x200, "GenObj_mech_lp_000e08e8_tmp.f_200");
_Static_assert(offsetof(GenObj_mech_lp_000e08e8_tmp, f_208) == 0x208, "GenObj_mech_lp_000e08e8_tmp.f_208");
_Static_assert(offsetof(GenObj_mech_lp_000e08e8_tmp, f_20c) == 0x20c, "GenObj_mech_lp_000e08e8_tmp.f_20c");
struct __attribute__((may_alias)) GenObj_mech_lp_arg0_3f5669 {
    u8 pad_0[740];
    GT_PTR32(GenObj_mech_lp_GenObjNest_000e3fa4_1) f_2e4;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lp_arg0_3f5669, f_2e4) == 0x2e4, "GenObj_mech_lp_arg0_3f5669.f_2e4");
#endif
struct __attribute__((may_alias)) GenObj_mech_lp_arg2_c70445 {
    u8 pad_0[4];
    float f_4;
};
_Static_assert(offsetof(GenObj_mech_lp_arg2_c70445, f_4) == 0x4, "GenObj_mech_lp_arg2_c70445.f_4");
struct __attribute__((may_alias)) GenObj_mech_lp_GenObjNest_000e3fa4_1 {
    u8 pad_0[44];
    union __attribute__((packed)) {
        float f_2c;
        u32 f_2c_u32;
    };
};
_Static_assert(offsetof(GenObj_mech_lp_GenObjNest_000e3fa4_1, f_2c) == 0x2c, "GenObj_mech_lp_GenObjNest_000e3fa4_1.f_2c");
struct __attribute__((may_alias)) GenObj_mech_lp_arg0_344a52 {
    u8 pad_0[4];
    union __attribute__((packed)) {
        u32 f_4;
        GT_PTR32(void) f_4_ptr;
    };
    s16 f_8;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lp_arg0_344a52, f_4) == 0x4, "GenObj_mech_lp_arg0_344a52.f_4");
_Static_assert(offsetof(GenObj_mech_lp_arg0_344a52, f_8) == 0x8, "GenObj_mech_lp_arg0_344a52.f_8");
#endif
struct __attribute__((may_alias)) GenObj_mech_lp_000eed38_ptr {
    s32 f_0;
    u8 pad_4[8];
    float f_c;
    float f_10;
};
_Static_assert(offsetof(GenObj_mech_lp_000eed38_ptr, f_0) == 0x0, "GenObj_mech_lp_000eed38_ptr.f_0");
_Static_assert(offsetof(GenObj_mech_lp_000eed38_ptr, f_c) == 0xc, "GenObj_mech_lp_000eed38_ptr.f_c");
_Static_assert(offsetof(GenObj_mech_lp_000eed38_ptr, f_10) == 0x10, "GenObj_mech_lp_000eed38_ptr.f_10");
struct __attribute__((may_alias)) GenObj_mech_lp_arg0_5d017e {
    u8 pad_0[4];
    union __attribute__((packed)) {
        u32 f_4;
        GT_PTR32(void) f_4_ptr;
    };
    u8 pad_8[48];
    u8 f_38;
    u8 pad_39[19];
    float f_4c;
    u8 pad_50[332];
    float f_19c;
    u8 pad_1a0[20];
    float f_1b4;
    float f_1b8;
    float f_1bc;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lp_arg0_5d017e, f_4) == 0x4, "GenObj_mech_lp_arg0_5d017e.f_4");
_Static_assert(offsetof(GenObj_mech_lp_arg0_5d017e, f_38) == 0x38, "GenObj_mech_lp_arg0_5d017e.f_38");
_Static_assert(offsetof(GenObj_mech_lp_arg0_5d017e, f_4c) == 0x4c, "GenObj_mech_lp_arg0_5d017e.f_4c");
_Static_assert(offsetof(GenObj_mech_lp_arg0_5d017e, f_19c) == 0x19c, "GenObj_mech_lp_arg0_5d017e.f_19c");
_Static_assert(offsetof(GenObj_mech_lp_arg0_5d017e, f_1b4) == 0x1b4, "GenObj_mech_lp_arg0_5d017e.f_1b4");
_Static_assert(offsetof(GenObj_mech_lp_arg0_5d017e, f_1b8) == 0x1b8, "GenObj_mech_lp_arg0_5d017e.f_1b8");
_Static_assert(offsetof(GenObj_mech_lp_arg0_5d017e, f_1bc) == 0x1bc, "GenObj_mech_lp_arg0_5d017e.f_1bc");
#endif
struct __attribute__((may_alias)) GenObj_mech_lp_arg1_71354f {
    u8 pad_0[8];
    float f_8;
    union __attribute__((packed)) {
        s32 f_c;
        u32 f_c_u32;
    };
};
_Static_assert(offsetof(GenObj_mech_lp_arg1_71354f, f_8) == 0x8, "GenObj_mech_lp_arg1_71354f.f_8");
_Static_assert(offsetof(GenObj_mech_lp_arg1_71354f, f_c) == 0xc, "GenObj_mech_lp_arg1_71354f.f_c");
struct __attribute__((may_alias)) GenObj_mech_lp_000ef084_tmp2 {
    u8 pad_0[3];
    u8 f_3;
    u32 f_4;
    u8 pad_8[4];
    float f_c;
    float f_10;
};
_Static_assert(offsetof(GenObj_mech_lp_000ef084_tmp2, f_3) == 0x3, "GenObj_mech_lp_000ef084_tmp2.f_3");
_Static_assert(offsetof(GenObj_mech_lp_000ef084_tmp2, f_4) == 0x4, "GenObj_mech_lp_000ef084_tmp2.f_4");
_Static_assert(offsetof(GenObj_mech_lp_000ef084_tmp2, f_c) == 0xc, "GenObj_mech_lp_000ef084_tmp2.f_c");
_Static_assert(offsetof(GenObj_mech_lp_000ef084_tmp2, f_10) == 0x10, "GenObj_mech_lp_000ef084_tmp2.f_10");
struct __attribute__((may_alias)) GenObj_mech_lp_arg0_e4c905 {
    u8 pad_0[428];
    union __attribute__((packed)) {
        u32 f_1ac;
        GT_PTR32(void) f_1ac_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lp_arg0_e4c905, f_1ac) == 0x1ac, "GenObj_mech_lp_arg0_e4c905.f_1ac");
#endif
struct __attribute__((may_alias)) GenObj_mech_lp_000ef2a4_fval {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
_Static_assert(offsetof(GenObj_mech_lp_000ef2a4_fval, f_0) == 0x0, "GenObj_mech_lp_000ef2a4_fval.f_0");
_Static_assert(offsetof(GenObj_mech_lp_000ef2a4_fval, f_4) == 0x4, "GenObj_mech_lp_000ef2a4_fval.f_4");
_Static_assert(offsetof(GenObj_mech_lp_000ef2a4_fval, f_8) == 0x8, "GenObj_mech_lp_000ef2a4_fval.f_8");
_Static_assert(offsetof(GenObj_mech_lp_000ef2a4_fval, f_c) == 0xc, "GenObj_mech_lp_000ef2a4_fval.f_c");
struct __attribute__((may_alias)) GenObj_mech_lp_arg2_c76783 {
    float f_0;
    float f_4;
    float f_8;
};
_Static_assert(offsetof(GenObj_mech_lp_arg2_c76783, f_0) == 0x0, "GenObj_mech_lp_arg2_c76783.f_0");
_Static_assert(offsetof(GenObj_mech_lp_arg2_c76783, f_4) == 0x4, "GenObj_mech_lp_arg2_c76783.f_4");
_Static_assert(offsetof(GenObj_mech_lp_arg2_c76783, f_8) == 0x8, "GenObj_mech_lp_arg2_c76783.f_8");
struct __attribute__((may_alias)) GenObj_mech_lp_arg3_49bf41 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
    float f_10;
    float f_14;
    float f_18;
    float f_1c;
    float f_20;
};
_Static_assert(offsetof(GenObj_mech_lp_arg3_49bf41, f_0) == 0x0, "GenObj_mech_lp_arg3_49bf41.f_0");
_Static_assert(offsetof(GenObj_mech_lp_arg3_49bf41, f_4) == 0x4, "GenObj_mech_lp_arg3_49bf41.f_4");
_Static_assert(offsetof(GenObj_mech_lp_arg3_49bf41, f_8) == 0x8, "GenObj_mech_lp_arg3_49bf41.f_8");
_Static_assert(offsetof(GenObj_mech_lp_arg3_49bf41, f_c) == 0xc, "GenObj_mech_lp_arg3_49bf41.f_c");
_Static_assert(offsetof(GenObj_mech_lp_arg3_49bf41, f_10) == 0x10, "GenObj_mech_lp_arg3_49bf41.f_10");
_Static_assert(offsetof(GenObj_mech_lp_arg3_49bf41, f_14) == 0x14, "GenObj_mech_lp_arg3_49bf41.f_14");
_Static_assert(offsetof(GenObj_mech_lp_arg3_49bf41, f_18) == 0x18, "GenObj_mech_lp_arg3_49bf41.f_18");
_Static_assert(offsetof(GenObj_mech_lp_arg3_49bf41, f_1c) == 0x1c, "GenObj_mech_lp_arg3_49bf41.f_1c");
_Static_assert(offsetof(GenObj_mech_lp_arg3_49bf41, f_20) == 0x20, "GenObj_mech_lp_arg3_49bf41.f_20");
struct __attribute__((may_alias)) GenObj_mech_lp_arg6_1180e7 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
};
_Static_assert(offsetof(GenObj_mech_lp_arg6_1180e7, f_0) == 0x0, "GenObj_mech_lp_arg6_1180e7.f_0");
_Static_assert(offsetof(GenObj_mech_lp_arg6_1180e7, f_4) == 0x4, "GenObj_mech_lp_arg6_1180e7.f_4");
_Static_assert(offsetof(GenObj_mech_lp_arg6_1180e7, f_8) == 0x8, "GenObj_mech_lp_arg6_1180e7.f_8");
_Static_assert(offsetof(GenObj_mech_lp_arg6_1180e7, f_c) == 0xc, "GenObj_mech_lp_arg6_1180e7.f_c");
_Static_assert(offsetof(GenObj_mech_lp_arg6_1180e7, f_10) == 0x10, "GenObj_mech_lp_arg6_1180e7.f_10");
struct __attribute__((may_alias)) GenObj_mech_lp_arg4_b293d0 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
};
_Static_assert(offsetof(GenObj_mech_lp_arg4_b293d0, f_0) == 0x0, "GenObj_mech_lp_arg4_b293d0.f_0");
_Static_assert(offsetof(GenObj_mech_lp_arg4_b293d0, f_4) == 0x4, "GenObj_mech_lp_arg4_b293d0.f_4");
_Static_assert(offsetof(GenObj_mech_lp_arg4_b293d0, f_8) == 0x8, "GenObj_mech_lp_arg4_b293d0.f_8");
_Static_assert(offsetof(GenObj_mech_lp_arg4_b293d0, f_c) == 0xc, "GenObj_mech_lp_arg4_b293d0.f_c");
struct __attribute__((may_alias)) GenObj_mech_lp_000ef484_ptr2 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
};
_Static_assert(offsetof(GenObj_mech_lp_000ef484_ptr2, f_0) == 0x0, "GenObj_mech_lp_000ef484_ptr2.f_0");
_Static_assert(offsetof(GenObj_mech_lp_000ef484_ptr2, f_4) == 0x4, "GenObj_mech_lp_000ef484_ptr2.f_4");
_Static_assert(offsetof(GenObj_mech_lp_000ef484_ptr2, f_8) == 0x8, "GenObj_mech_lp_000ef484_ptr2.f_8");
struct __attribute__((may_alias)) GenObj_mech_lp_000ef484_ptr3 {
    u32 f_0;
    u32 f_4;
};
_Static_assert(offsetof(GenObj_mech_lp_000ef484_ptr3, f_0) == 0x0, "GenObj_mech_lp_000ef484_ptr3.f_0");
_Static_assert(offsetof(GenObj_mech_lp_000ef484_ptr3, f_4) == 0x4, "GenObj_mech_lp_000ef484_ptr3.f_4");
struct __attribute__((may_alias)) GenObj_mech_lp_arg0_06ecca {
    u8 pad_0[420];
    union __attribute__((packed)) {
        u32 f_1a4;
        GT_PTR32(void) f_1a4_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lp_arg0_06ecca, f_1a4) == 0x1a4, "GenObj_mech_lp_arg0_06ecca.f_1a4");
#endif
struct __attribute__((may_alias)) GenObj_mech_lp_arg2_6921dc {
    u8 pad_0[260];
    GT_PTR32(GenObj_mech_lp_GenObjNest_000f1c54_1) f_104;
    GT_PTR32(GenObj_mech_lp_GenObjNest_000f1c54_2) f_108;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lp_arg2_6921dc, f_104) == 0x104, "GenObj_mech_lp_arg2_6921dc.f_104");
_Static_assert(offsetof(GenObj_mech_lp_arg2_6921dc, f_108) == 0x108, "GenObj_mech_lp_arg2_6921dc.f_108");
#endif
struct __attribute__((may_alias)) GenObj_mech_lp_GenObjNest_000f1c54_1 {
    u8 pad_0[264];
    union __attribute__((packed)) {
        GT_PTR32(GenObj_mech_lp_GenObjNest_000f1c54_2) f_108;
        u32 f_108_u32;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lp_GenObjNest_000f1c54_1, f_108) == 0x108, "GenObj_mech_lp_GenObjNest_000f1c54_1.f_108");
#endif
struct __attribute__((may_alias)) GenObj_mech_lp_GenObjNest_000f1c54_2 {
    u8 pad_0[260];
    union __attribute__((packed)) {
        GT_PTR32(GenObj_mech_lp_GenObjNest_000f1c54_1) f_104;
        u32 f_104_u32;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lp_GenObjNest_000f1c54_2, f_104) == 0x104, "GenObj_mech_lp_GenObjNest_000f1c54_2.f_104");
#endif
struct __attribute__((may_alias)) GenObj_mech_lp_arg1_37dc66 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
    u8 pad_10[236];
    u8 f_fc;
    union __attribute__((packed)) {
        s8 f_fd;
        u8 f_fd_u8;
    };
};
_Static_assert(offsetof(GenObj_mech_lp_arg1_37dc66, f_0) == 0x0, "GenObj_mech_lp_arg1_37dc66.f_0");
_Static_assert(offsetof(GenObj_mech_lp_arg1_37dc66, f_4) == 0x4, "GenObj_mech_lp_arg1_37dc66.f_4");
_Static_assert(offsetof(GenObj_mech_lp_arg1_37dc66, f_8) == 0x8, "GenObj_mech_lp_arg1_37dc66.f_8");
_Static_assert(offsetof(GenObj_mech_lp_arg1_37dc66, f_c) == 0xc, "GenObj_mech_lp_arg1_37dc66.f_c");
_Static_assert(offsetof(GenObj_mech_lp_arg1_37dc66, f_fc) == 0xfc, "GenObj_mech_lp_arg1_37dc66.f_fc");
_Static_assert(offsetof(GenObj_mech_lp_arg1_37dc66, f_fd) == 0xfd, "GenObj_mech_lp_arg1_37dc66.f_fd");
struct __attribute__((may_alias)) GenObj_mech_lp_000f2f04_ptr {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u16 f_10;
    u16 f_12;
};
_Static_assert(offsetof(GenObj_mech_lp_000f2f04_ptr, f_0) == 0x0, "GenObj_mech_lp_000f2f04_ptr.f_0");
_Static_assert(offsetof(GenObj_mech_lp_000f2f04_ptr, f_4) == 0x4, "GenObj_mech_lp_000f2f04_ptr.f_4");
_Static_assert(offsetof(GenObj_mech_lp_000f2f04_ptr, f_8) == 0x8, "GenObj_mech_lp_000f2f04_ptr.f_8");
_Static_assert(offsetof(GenObj_mech_lp_000f2f04_ptr, f_c) == 0xc, "GenObj_mech_lp_000f2f04_ptr.f_c");
_Static_assert(offsetof(GenObj_mech_lp_000f2f04_ptr, f_10) == 0x10, "GenObj_mech_lp_000f2f04_ptr.f_10");
_Static_assert(offsetof(GenObj_mech_lp_000f2f04_ptr, f_12) == 0x12, "GenObj_mech_lp_000f2f04_ptr.f_12");
struct __attribute__((may_alias)) GenObj_mech_lp_arg2_b293d0 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
};
_Static_assert(offsetof(GenObj_mech_lp_arg2_b293d0, f_0) == 0x0, "GenObj_mech_lp_arg2_b293d0.f_0");
_Static_assert(offsetof(GenObj_mech_lp_arg2_b293d0, f_4) == 0x4, "GenObj_mech_lp_arg2_b293d0.f_4");
_Static_assert(offsetof(GenObj_mech_lp_arg2_b293d0, f_8) == 0x8, "GenObj_mech_lp_arg2_b293d0.f_8");
_Static_assert(offsetof(GenObj_mech_lp_arg2_b293d0, f_c) == 0xc, "GenObj_mech_lp_arg2_b293d0.f_c");
struct __attribute__((may_alias)) GenObj_mech_lp_arg0_2ed06d {
    u8 pad_0[44];
    u32 f_2c;
};
_Static_assert(offsetof(GenObj_mech_lp_arg0_2ed06d, f_2c) == 0x2c, "GenObj_mech_lp_arg0_2ed06d.f_2c");
struct __attribute__((may_alias)) GenObj_mech_lp_000f49ac_ptr2 {
    u8 pad_0[36];
    u8 f_24;
    u8 pad_25[3];
    u8 f_28;
};
_Static_assert(offsetof(GenObj_mech_lp_000f49ac_ptr2, f_24) == 0x24, "GenObj_mech_lp_000f49ac_ptr2.f_24");
_Static_assert(offsetof(GenObj_mech_lp_000f49ac_ptr2, f_28) == 0x28, "GenObj_mech_lp_000f49ac_ptr2.f_28");
struct __attribute__((may_alias)) GenObj_mech_lp_000f72d0_fval {
    float f_0;
    u8 pad_4[8];
    float f_c;
};
_Static_assert(offsetof(GenObj_mech_lp_000f72d0_fval, f_0) == 0x0, "GenObj_mech_lp_000f72d0_fval.f_0");
_Static_assert(offsetof(GenObj_mech_lp_000f72d0_fval, f_c) == 0xc, "GenObj_mech_lp_000f72d0_fval.f_c");
struct __attribute__((may_alias)) GenObj_mech_lp_arg1_0e669a {
    float f_0;
    float f_4;
};
_Static_assert(offsetof(GenObj_mech_lp_arg1_0e669a, f_0) == 0x0, "GenObj_mech_lp_arg1_0e669a.f_0");
_Static_assert(offsetof(GenObj_mech_lp_arg1_0e669a, f_4) == 0x4, "GenObj_mech_lp_arg1_0e669a.f_4");
struct __attribute__((may_alias)) GenObj_mech_lp_arg0_849a85 {
    float f_0;
    float f_4;
    u8 pad_8[4];
    float f_c;
};
_Static_assert(offsetof(GenObj_mech_lp_arg0_849a85, f_0) == 0x0, "GenObj_mech_lp_arg0_849a85.f_0");
_Static_assert(offsetof(GenObj_mech_lp_arg0_849a85, f_4) == 0x4, "GenObj_mech_lp_arg0_849a85.f_4");
_Static_assert(offsetof(GenObj_mech_lp_arg0_849a85, f_c) == 0xc, "GenObj_mech_lp_arg0_849a85.f_c");
struct __attribute__((may_alias)) GenObj_mech_lp_arg0_60d208 {
    GT_PTR32(GenObj_mech_lp_000fa518_tmp) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lp_arg0_60d208, f_0) == 0x0, "GenObj_mech_lp_arg0_60d208.f_0");
#endif
struct __attribute__((may_alias)) GenObj_mech_lp_000fa518_tmp {
    u8 pad_0[32];
    s32 f_20;
};
_Static_assert(offsetof(GenObj_mech_lp_000fa518_tmp, f_20) == 0x20, "GenObj_mech_lp_000fa518_tmp.f_20");
struct __attribute__((may_alias)) GenObj_mech_lp_arg0_db137f {
    u8 pad_0[2];
    u16 f_2;
    u8 pad_4[8];
    union __attribute__((packed)) {
        u32 f_c;
        GT_PTR32(void) f_c_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lp_arg0_db137f, f_2) == 0x2, "GenObj_mech_lp_arg0_db137f.f_2");
_Static_assert(offsetof(GenObj_mech_lp_arg0_db137f, f_c) == 0xc, "GenObj_mech_lp_arg0_db137f.f_c");
#endif
struct __attribute__((may_alias)) GenObj_mech_lp_arg1_c76783 {
    float f_0;
    float f_4;
    float f_8;
};
_Static_assert(offsetof(GenObj_mech_lp_arg1_c76783, f_0) == 0x0, "GenObj_mech_lp_arg1_c76783.f_0");
_Static_assert(offsetof(GenObj_mech_lp_arg1_c76783, f_4) == 0x4, "GenObj_mech_lp_arg1_c76783.f_4");
_Static_assert(offsetof(GenObj_mech_lp_arg1_c76783, f_8) == 0x8, "GenObj_mech_lp_arg1_c76783.f_8");
struct __attribute__((may_alias)) GenObj_mech_lp_arg0_c77ae2 {
    u8 pad_0[16];
    union __attribute__((packed)) {
        u32 f_10;
        GT_PTR32(void) f_10_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lp_arg0_c77ae2, f_10) == 0x10, "GenObj_mech_lp_arg0_c77ae2.f_10");
#endif
struct __attribute__((may_alias)) GenObj_mech_lp_00105a38_ptr2 {
    GT_PTR32(void) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lp_00105a38_ptr2, f_0) == 0x0, "GenObj_mech_lp_00105a38_ptr2.f_0");
#endif
struct __attribute__((may_alias)) GenObj_mech_lp_arg0_e8bfee {
    GT_PTR32(GenObj_mech_lp_GenObjNest_00107014_1) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lp_arg0_e8bfee, f_0) == 0x0, "GenObj_mech_lp_arg0_e8bfee.f_0");
#endif
struct __attribute__((may_alias)) GenObj_mech_lp_GenObjNest_00107014_1 {
    u32 f_0;
};
_Static_assert(offsetof(GenObj_mech_lp_GenObjNest_00107014_1, f_0) == 0x0, "GenObj_mech_lp_GenObjNest_00107014_1.f_0");
struct __attribute__((may_alias)) GenObj_mech_lp_arg0_9eba0d {
    GT_PTR32(void) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lp_arg0_9eba0d, f_0) == 0x0, "GenObj_mech_lp_arg0_9eba0d.f_0");
#endif
struct __attribute__((may_alias)) GenObj_mech_lp_arg0_3ee394 {
    GT_PTR32(GenObj_mech_lp_0010d290_tmp) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lp_arg0_3ee394, f_0) == 0x0, "GenObj_mech_lp_arg0_3ee394.f_0");
#endif
struct __attribute__((may_alias)) GenObj_mech_lp_0010d290_tmp {
    u8 pad_0[44];
    s8 f_2c;
    u8 pad_2d[231];
    float f_114;
    float f_118;
};
_Static_assert(offsetof(GenObj_mech_lp_0010d290_tmp, f_2c) == 0x2c, "GenObj_mech_lp_0010d290_tmp.f_2c");
_Static_assert(offsetof(GenObj_mech_lp_0010d290_tmp, f_114) == 0x114, "GenObj_mech_lp_0010d290_tmp.f_114");
_Static_assert(offsetof(GenObj_mech_lp_0010d290_tmp, f_118) == 0x118, "GenObj_mech_lp_0010d290_tmp.f_118");
struct __attribute__((may_alias)) GenObj_mech_lp_arg1_98d1b0 {
    GT_PTR32(GenObj_mech_lp_00113c2c_ptr) f_0;
    u32 f_4;
    u32 f_8;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lp_arg1_98d1b0, f_0) == 0x0, "GenObj_mech_lp_arg1_98d1b0.f_0");
_Static_assert(offsetof(GenObj_mech_lp_arg1_98d1b0, f_4) == 0x4, "GenObj_mech_lp_arg1_98d1b0.f_4");
_Static_assert(offsetof(GenObj_mech_lp_arg1_98d1b0, f_8) == 0x8, "GenObj_mech_lp_arg1_98d1b0.f_8");
#endif
struct __attribute__((may_alias)) GenObj_mech_lp_00113c2c_ptr {
    s32 f_0;
    s32 f_4;
};
_Static_assert(offsetof(GenObj_mech_lp_00113c2c_ptr, f_0) == 0x0, "GenObj_mech_lp_00113c2c_ptr.f_0");
_Static_assert(offsetof(GenObj_mech_lp_00113c2c_ptr, f_4) == 0x4, "GenObj_mech_lp_00113c2c_ptr.f_4");
struct __attribute__((may_alias)) GenObj_mech_lp_arg2_fc0134 {
    u8 pad_0[32];
    s32 f_20;
    GT_PTR32(GenObj_mech_lp_00114c84_tmp2) f_24;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lp_arg2_fc0134, f_20) == 0x20, "GenObj_mech_lp_arg2_fc0134.f_20");
_Static_assert(offsetof(GenObj_mech_lp_arg2_fc0134, f_24) == 0x24, "GenObj_mech_lp_arg2_fc0134.f_24");
#endif
struct __attribute__((may_alias)) GenObj_mech_lp_00114c84_tmp2 {
    u8 pad_0[4];
    union __attribute__((packed)) {
        float f_4;
        u32 f_4_u32;
    };
    float f_8;
    u8 pad_c[116];
    float f_80;
};
_Static_assert(offsetof(GenObj_mech_lp_00114c84_tmp2, f_4) == 0x4, "GenObj_mech_lp_00114c84_tmp2.f_4");
_Static_assert(offsetof(GenObj_mech_lp_00114c84_tmp2, f_8) == 0x8, "GenObj_mech_lp_00114c84_tmp2.f_8");
_Static_assert(offsetof(GenObj_mech_lp_00114c84_tmp2, f_80) == 0x80, "GenObj_mech_lp_00114c84_tmp2.f_80");
struct __attribute__((may_alias)) GenObj_mech_lp_GenObjNest_00114c84_1 {
    u8 pad_0[4];
    float f_4;
};
_Static_assert(offsetof(GenObj_mech_lp_GenObjNest_00114c84_1, f_4) == 0x4, "GenObj_mech_lp_GenObjNest_00114c84_1.f_4");
struct __attribute__((may_alias)) GenObj_mech_lp_arg0_5e4e02 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lp_arg0_5e4e02, f_0) == 0x0, "GenObj_mech_lp_arg0_5e4e02.f_0");
_Static_assert(offsetof(GenObj_mech_lp_arg0_5e4e02, f_4) == 0x4, "GenObj_mech_lp_arg0_5e4e02.f_4");
#endif
struct __attribute__((may_alias)) GenObj_mech_lp_arg0_f73777 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u8 f_10;
    u8 pad_11[7];
    u32 f_18;
    u32 f_1c;
    u32 f_20;
    u32 f_24;
    u32 f_28;
    u32 f_2c;
    u32 f_30;
    u32 f_34;
    u32 f_38;
    u32 f_3c;
    u32 f_40;
    u32 f_44;
    u32 f_48;
    u32 f_4c;
    u32 f_50;
    u32 f_54;
    u32 f_58;
    u32 f_5c;
    u32 f_60;
    u32 f_64;
    u32 f_68;
    u32 f_6c;
    u32 f_70;
    u32 f_74;
    u32 f_78;
    u32 f_7c;
    u32 f_80;
    u32 f_84;
    u32 f_88;
    u32 f_8c;
    u32 f_90;
    u32 f_94;
    u32 f_98;
    u32 f_9c;
    u32 f_a0;
    u32 f_a4;
    u32 f_a8;
    u32 f_ac;
    u32 f_b0;
    u32 f_b4;
    u32 f_b8;
    u32 f_bc;
    u32 f_c0;
    u32 f_c4;
    u32 f_c8;
    u32 f_cc;
    u32 f_d0;
    u32 f_d4;
    u32 f_d8;
    u32 f_dc;
    u32 f_e0;
    u32 f_e4;
    u32 f_e8;
    u32 f_ec;
    u32 f_f0;
    u32 f_f4;
    u32 f_f8;
    u32 f_fc;
    u32 f_100;
    u32 f_104;
    u8 pad_108[78];
    u16 f_156;
    u16 f_158;
    u16 f_15a;
    u8 f_15c;
    u8 f_15d;
    u8 f_15e;
    u8 f_15f;
    u8 f_160;
    u8 f_161;
    u8 f_162;
    u8 f_163;
    u16 f_164;
    u16 f_166;
};
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_0) == 0x0, "GenObj_mech_lp_arg0_f73777.f_0");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_4) == 0x4, "GenObj_mech_lp_arg0_f73777.f_4");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_8) == 0x8, "GenObj_mech_lp_arg0_f73777.f_8");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_c) == 0xc, "GenObj_mech_lp_arg0_f73777.f_c");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_10) == 0x10, "GenObj_mech_lp_arg0_f73777.f_10");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_18) == 0x18, "GenObj_mech_lp_arg0_f73777.f_18");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_1c) == 0x1c, "GenObj_mech_lp_arg0_f73777.f_1c");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_20) == 0x20, "GenObj_mech_lp_arg0_f73777.f_20");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_24) == 0x24, "GenObj_mech_lp_arg0_f73777.f_24");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_28) == 0x28, "GenObj_mech_lp_arg0_f73777.f_28");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_2c) == 0x2c, "GenObj_mech_lp_arg0_f73777.f_2c");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_30) == 0x30, "GenObj_mech_lp_arg0_f73777.f_30");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_34) == 0x34, "GenObj_mech_lp_arg0_f73777.f_34");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_38) == 0x38, "GenObj_mech_lp_arg0_f73777.f_38");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_3c) == 0x3c, "GenObj_mech_lp_arg0_f73777.f_3c");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_40) == 0x40, "GenObj_mech_lp_arg0_f73777.f_40");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_44) == 0x44, "GenObj_mech_lp_arg0_f73777.f_44");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_48) == 0x48, "GenObj_mech_lp_arg0_f73777.f_48");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_4c) == 0x4c, "GenObj_mech_lp_arg0_f73777.f_4c");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_50) == 0x50, "GenObj_mech_lp_arg0_f73777.f_50");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_54) == 0x54, "GenObj_mech_lp_arg0_f73777.f_54");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_58) == 0x58, "GenObj_mech_lp_arg0_f73777.f_58");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_5c) == 0x5c, "GenObj_mech_lp_arg0_f73777.f_5c");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_60) == 0x60, "GenObj_mech_lp_arg0_f73777.f_60");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_64) == 0x64, "GenObj_mech_lp_arg0_f73777.f_64");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_68) == 0x68, "GenObj_mech_lp_arg0_f73777.f_68");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_6c) == 0x6c, "GenObj_mech_lp_arg0_f73777.f_6c");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_70) == 0x70, "GenObj_mech_lp_arg0_f73777.f_70");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_74) == 0x74, "GenObj_mech_lp_arg0_f73777.f_74");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_78) == 0x78, "GenObj_mech_lp_arg0_f73777.f_78");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_7c) == 0x7c, "GenObj_mech_lp_arg0_f73777.f_7c");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_80) == 0x80, "GenObj_mech_lp_arg0_f73777.f_80");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_84) == 0x84, "GenObj_mech_lp_arg0_f73777.f_84");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_88) == 0x88, "GenObj_mech_lp_arg0_f73777.f_88");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_8c) == 0x8c, "GenObj_mech_lp_arg0_f73777.f_8c");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_90) == 0x90, "GenObj_mech_lp_arg0_f73777.f_90");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_94) == 0x94, "GenObj_mech_lp_arg0_f73777.f_94");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_98) == 0x98, "GenObj_mech_lp_arg0_f73777.f_98");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_9c) == 0x9c, "GenObj_mech_lp_arg0_f73777.f_9c");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_a0) == 0xa0, "GenObj_mech_lp_arg0_f73777.f_a0");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_a4) == 0xa4, "GenObj_mech_lp_arg0_f73777.f_a4");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_a8) == 0xa8, "GenObj_mech_lp_arg0_f73777.f_a8");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_ac) == 0xac, "GenObj_mech_lp_arg0_f73777.f_ac");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_b0) == 0xb0, "GenObj_mech_lp_arg0_f73777.f_b0");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_b4) == 0xb4, "GenObj_mech_lp_arg0_f73777.f_b4");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_b8) == 0xb8, "GenObj_mech_lp_arg0_f73777.f_b8");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_bc) == 0xbc, "GenObj_mech_lp_arg0_f73777.f_bc");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_c0) == 0xc0, "GenObj_mech_lp_arg0_f73777.f_c0");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_c4) == 0xc4, "GenObj_mech_lp_arg0_f73777.f_c4");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_c8) == 0xc8, "GenObj_mech_lp_arg0_f73777.f_c8");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_cc) == 0xcc, "GenObj_mech_lp_arg0_f73777.f_cc");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_d0) == 0xd0, "GenObj_mech_lp_arg0_f73777.f_d0");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_d4) == 0xd4, "GenObj_mech_lp_arg0_f73777.f_d4");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_d8) == 0xd8, "GenObj_mech_lp_arg0_f73777.f_d8");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_dc) == 0xdc, "GenObj_mech_lp_arg0_f73777.f_dc");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_e0) == 0xe0, "GenObj_mech_lp_arg0_f73777.f_e0");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_e4) == 0xe4, "GenObj_mech_lp_arg0_f73777.f_e4");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_e8) == 0xe8, "GenObj_mech_lp_arg0_f73777.f_e8");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_ec) == 0xec, "GenObj_mech_lp_arg0_f73777.f_ec");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_f0) == 0xf0, "GenObj_mech_lp_arg0_f73777.f_f0");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_f4) == 0xf4, "GenObj_mech_lp_arg0_f73777.f_f4");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_f8) == 0xf8, "GenObj_mech_lp_arg0_f73777.f_f8");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_fc) == 0xfc, "GenObj_mech_lp_arg0_f73777.f_fc");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_100) == 0x100, "GenObj_mech_lp_arg0_f73777.f_100");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_104) == 0x104, "GenObj_mech_lp_arg0_f73777.f_104");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_156) == 0x156, "GenObj_mech_lp_arg0_f73777.f_156");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_158) == 0x158, "GenObj_mech_lp_arg0_f73777.f_158");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_15a) == 0x15a, "GenObj_mech_lp_arg0_f73777.f_15a");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_15c) == 0x15c, "GenObj_mech_lp_arg0_f73777.f_15c");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_15d) == 0x15d, "GenObj_mech_lp_arg0_f73777.f_15d");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_15e) == 0x15e, "GenObj_mech_lp_arg0_f73777.f_15e");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_15f) == 0x15f, "GenObj_mech_lp_arg0_f73777.f_15f");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_160) == 0x160, "GenObj_mech_lp_arg0_f73777.f_160");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_161) == 0x161, "GenObj_mech_lp_arg0_f73777.f_161");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_162) == 0x162, "GenObj_mech_lp_arg0_f73777.f_162");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_163) == 0x163, "GenObj_mech_lp_arg0_f73777.f_163");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_164) == 0x164, "GenObj_mech_lp_arg0_f73777.f_164");
_Static_assert(offsetof(GenObj_mech_lp_arg0_f73777, f_166) == 0x166, "GenObj_mech_lp_arg0_f73777.f_166");
struct __attribute__((may_alias)) GenObj_mech_lp_0012e2cc_ptr {
    u8 pad_0[360];
    u8 f_168;
};
_Static_assert(offsetof(GenObj_mech_lp_0012e2cc_ptr, f_168) == 0x168, "GenObj_mech_lp_0012e2cc_ptr.f_168");
struct __attribute__((may_alias)) GenObj_mech_lp_arg1_b293d0 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
};
_Static_assert(offsetof(GenObj_mech_lp_arg1_b293d0, f_0) == 0x0, "GenObj_mech_lp_arg1_b293d0.f_0");
_Static_assert(offsetof(GenObj_mech_lp_arg1_b293d0, f_4) == 0x4, "GenObj_mech_lp_arg1_b293d0.f_4");
_Static_assert(offsetof(GenObj_mech_lp_arg1_b293d0, f_8) == 0x8, "GenObj_mech_lp_arg1_b293d0.f_8");
_Static_assert(offsetof(GenObj_mech_lp_arg1_b293d0, f_c) == 0xc, "GenObj_mech_lp_arg1_b293d0.f_c");
extern s32 r2_arrs32_004d920c[];
extern s32 r2_arrs32_004d9248[];
extern s32 r2_arrs32_004d9258[];
extern u32 r2_arru32_004d920c[];
extern u8 r2_arru8_004df034[];

typedef struct R2LeafPObjA R2LeafPObjA;
typedef struct R2LeafPObjB R2LeafPObjB;
typedef struct R2LeafPObjC R2LeafPObjC;
typedef struct R2LeafPObjD R2LeafPObjD;
typedef struct R2LeafPObjE R2LeafPObjE;
typedef struct R2LeafPObjF R2LeafPObjF;
typedef struct R2LeafPObjG R2LeafPObjG;
typedef struct R2LeafPObjH R2LeafPObjH;
typedef struct R2LeafPObjI R2LeafPObjI;
typedef struct R2LeafPObjJ R2LeafPObjJ;
typedef struct R2LeafPObjK R2LeafPObjK;
typedef struct R2LeafPObjL R2LeafPObjL;
typedef struct R2LeafPObjM R2LeafPObjM;
typedef struct R2LeafPObjN R2LeafPObjN;
typedef struct R2LeafPObjO R2LeafPObjO;
typedef struct R2LeafPObjP R2LeafPObjP;
typedef struct R2LeafPObjQ R2LeafPObjQ;
typedef struct R2LeafPObjR R2LeafPObjR;
typedef struct R2LeafPObjS R2LeafPObjS;
typedef struct R2LeafPObjT R2LeafPObjT;
typedef struct R2LeafPObjU R2LeafPObjU;
typedef struct R2LeafPObjV R2LeafPObjV;
typedef struct R2LeafPObjW R2LeafPObjW;
typedef struct R2LeafPObjX R2LeafPObjX;

#define CONCAT44(hi, lo) (((u64)(hi) << 32) | (u32)(lo))
static __inline__ __attribute__((unused)) u64 r2_concat44(u32 hi, u32 lo) { return ((u64)hi << 32) | lo; }

typedef struct R2LeafObj {
    u8 bytes[0x4000];
} R2LeafObj;
_Static_assert(sizeof(R2LeafObj) == 0x4000, "R2LeafObj size");

/* (int, float) step pair (0x000ccf98). */
typedef struct R2StepPair {
    s32 steps_0;
    float fraction_4;
} R2StepPair;
_Static_assert(offsetof(R2StepPair, steps_0) == 0, "R2StepPair steps_0");
_Static_assert(offsetof(R2StepPair, fraction_4) == 4, "R2StepPair fraction_4");
static __inline__ __attribute__((unused)) u32 r2_f32_bits(float f) { u32 u; __builtin_memcpy(&u, &f, 4); return u; }

extern u8 r2_data_00485e64[]; /* 0x00485e64 */
extern u8 r2_data_0048646c[]; /* 0x0048646c */
extern u8 r2_data_00486b0c[]; /* 0x00486b0c */
extern u8 r2_data_00486e9c[]; /* 0x00486e9c */
extern u8 r2_data_004d9114[]; /* 0x004d9114 */
extern u8 r2_data_004d920c[]; /* 0x004d920c */
extern u8 r2_data_004d9248[]; /* 0x004d9248 */
extern u8 r2_data_004d9258[]; /* 0x004d9258 */
extern u8 r2_data_004d981c[]; /* 0x004d981c */
extern u8 r2_data_004d9d9c[]; /* 0x004d9d9c */
extern u8 r2_data_004d9da4[]; /* 0x004d9da4 */
extern u8 r2_data_004df034[]; /* 0x004df034 */
extern u8 r2_data_004e2e10[]; /* 0x004e2e10 */
extern u8 r2_data_004ee064[]; /* 0x004ee064 */
extern u8 r2_data_004ee948[]; /* 0x004ee948 */

u8 *r2_leafp_000b0384_op(void);
float * r2_leafp_000b1e68_param(float *param_1, float *param_2);
GenObj_mech_lp_000b2600_tmp2 *r2_leafp_000b2600_op(GenObj_mech_lp_000b2600_tmp2 *base, R2LeafpSelector_000b2600 *selector);
s32 r2_leafp_000b2698_op(s32 value, GenObj_mech_lp_arg1_5f0cc0 *object2);
void r2_leafp_000c7414_op(u32 value, s32 value2, u32 value3);
u32 r2_leafp_000c7430_op(u32 value, s32 value2);
void r2_leafp_000caa7c_store_float_0x14(R2LeafObj *p_param_1, u8 *param_2);
u64 r2_leafp_000ccf98_op(float fvalue, GenObj_mech_lp_arg1_c20c3c *object2, GenObj_mech_lp_arg2_92df55 *object3);
void r2_leafp_000ce674_op(GenObj_mech_lp_arg0_ae87f1 *value, u32 *object2);
u32 r2_leafp_000ceaec_op(u32 value, s32 value2);
u32 r2_leafp_000ceb10_op(u32 value, s32 value2);
u32 r2_leafp_000d1018_op(GenObj_mech_lp_arg0_717309 *object);
u32 r2_leafp_000e08b0_op(GenObj_mech_lp_arg0_ac7123 *object, GenObj_mech_lp_arg1_cd63f9 *object2);
u64 r2_leafp_000e08e8_op(GenObj_mech_lp_arg0_b34e4a *object);
void r2_leafp_000e3fa4_store_int_0x2e4(GenObj_mech_lp_arg0_3f5669 *value, u32 *object2, GenObj_mech_lp_arg2_c70445 *value3);
void r2_leafp_000ed098_op(s32 *object, s32 value2, s32 value3);
s32 r2_leafp_000eed38_get_short_0x8(GenObj_mech_lp_arg0_344a52 *value);
u32 r2_leafp_000ef084_get_int_0x4(GenObj_mech_lp_arg0_5d017e *value, GenObj_mech_lp_arg1_71354f *value2);
void r2_leafp_000ef2a4_op(GenObj_mech_lp_arg0_e4c905 *value, GenObj_mech_lp_arg2_c76783 *object2, GenObj_mech_lp_arg2_c76783 *object3);
s32 r2_leafp_000ef484_get_undefined4_0x1a4(GenObj_mech_lp_arg0_06ecca *value, u32 value2, s32 value3, GenObj_mech_lp_arg3_49bf41 *object4, GenObj_mech_lp_arg4_b293d0 *object5, GenObj_mech_lp_arg6_1180e7 *object6, GenObj_mech_lp_arg6_1180e7 *object7, u8 *value8);
void r2_leafp_000f1c54_op(u32 value, GT_PTR32(void) *object2, GenObj_mech_lp_arg2_6921dc *value3);
void r2_leafp_000f2f04_op(float fvalue, GenObj_mech_lp_arg1_37dc66 *value2, GenObj_mech_lp_arg2_b293d0 *object3, u32 value4_word);
void r2_leafp_000f49ac_op(GenObj_mech_lp_arg0_2ed06d *object);
R2LeafpOut_000f53ec *r2_leafp_000f53ec_get_undefined4_0x24(R2LeafpSource_000f53ec *src, R2LeafpOut_000f53ec *out);
void r2_leafp_000f7274_op(float param_1, float *param_2, float *param_3, float *param_4, s32 param_5);
u32 r2_leafp_000f72d0_op(GenObj_mech_lp_arg0_849a85 *value, GenObj_mech_lp_arg1_0e669a *value2, s32 value3);
void r2_leafp_000f7338_op(float param_1, float *param_2, float *param_3, float *param_4, s32 param_5);
GenObj_mech_lp_000fa518_tmp *r2_leafp_000fa518_op(GenObj_mech_lp_arg0_60d208 *object);
float r2_leafp_00104dd0_get_ushort_0x2(GenObj_mech_lp_arg0_db137f *value, GenObj_mech_lp_arg1_c76783 *object2);
u32 r2_leafp_001059fc_op(GenObj_mech_lp_arg0_c77ae2 *value, u32 value2);
u16 *r2_leafp_00105a38_op(GenObj_mech_lp_arg0_c77ae2 *value);
u32 r2_leafp_00107014_op(GenObj_mech_lp_arg0_e8bfee *object, u32 value2);
void r2_leafp_00107030_op(GenObj_mech_lp_arg0_9eba0d *object, u32 value2, u32 value3_word);
float r2_leafp_0010d290_op(GenObj_mech_lp_arg0_3ee394 *object);
s32 r2_leafp_00113c2c_op(u32 value, GenObj_mech_lp_arg1_98d1b0 *object2, s32 value3, s32 value4);
void *r2_leafp_00114c84_op(float fvalue, u32 value2, GenObj_mech_lp_arg2_fc0134 *value3);
s32 *r2_leafp_0012614c_op(GenObj_mech_lp_arg0_5e4e02 *object, s32 value2);
u16 *r2_leafp_001261a0_op(GenObj_mech_lp_arg0_5e4e02 *object, u32 value2);
u32 r2_leafp_0012e2cc_store_undefined1_0x4(GenObj_mech_lp_arg0_f73777 *object);
u32 *r2_leafp_0012e450_param(u32 *object, GenObj_mech_lp_arg1_b293d0 *object2);

static __inline__ __attribute__((unused)) float r2_bits_f32(u32 v) { float f; __builtin_memcpy(&f, &v, 4); return f; }
typedef struct R2LeafPObjA R2LeafPObjA;
typedef struct R2LeafPObjB R2LeafPObjB;
typedef struct R2LeafPObjC R2LeafPObjC;
typedef struct R2LeafPObjD R2LeafPObjD;
typedef struct R2LeafPObjE R2LeafPObjE;
typedef struct R2LeafPObjF R2LeafPObjF;
typedef struct R2LeafPObjG R2LeafPObjG;
typedef struct R2LeafPObjH R2LeafPObjH;
typedef struct R2LeafPObjI R2LeafPObjI;
typedef struct R2LeafPObjJ R2LeafPObjJ;
typedef struct R2LeafPObjK R2LeafPObjK;
typedef struct R2LeafPObjL R2LeafPObjL;
typedef struct R2LeafPObjM R2LeafPObjM;
typedef struct R2LeafPObjN R2LeafPObjN;
typedef struct R2LeafPObjO R2LeafPObjO;
typedef struct R2LeafPObjP R2LeafPObjP;
typedef struct R2LeafPObjQ R2LeafPObjQ;
typedef struct R2LeafPObjR R2LeafPObjR;
typedef struct R2LeafPObjS R2LeafPObjS;
typedef struct R2LeafPObjT R2LeafPObjT;
typedef struct R2LeafPObjU R2LeafPObjU;
typedef struct R2LeafPObjV R2LeafPObjV;
typedef struct R2LeafPObjW R2LeafPObjW;
typedef struct R2LeafPObjX R2LeafPObjX;
/* R2LeafPObjA: guest object layout at 0xb1d6c; 6 access sites */
typedef struct __attribute__((packed)) R2LeafPObjA {
    u16 u16_0; /* +0x0 */
    u16 u16_2; /* +0x2 */
    u16 u16_4; /* +0x4 */
    u16 u16_6; /* +0x6 */
} R2LeafPObjA;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafPObjA, u16_0) == 0x0, "R2LeafPObjA.u16_0 offset");
_Static_assert(offsetof(R2LeafPObjA, u16_2) == 0x2, "R2LeafPObjA.u16_2 offset");
_Static_assert(offsetof(R2LeafPObjA, u16_4) == 0x4, "R2LeafPObjA.u16_4 offset");
_Static_assert(offsetof(R2LeafPObjA, u16_6) == 0x6, "R2LeafPObjA.u16_6 offset");
_Static_assert(sizeof(R2LeafPObjA) == 0x8, "R2LeafPObjA size");
#endif
/* R2LeafPObjB: guest object layout at 0xb2758; 49 access sites */
typedef struct __attribute__((packed)) R2LeafPObjB {
    u32 u32_0; /* +0x0 */
    u32 u32_4; /* +0x4 */
    u32 u32_8; /* +0x8 */
    u32 u32_c; /* +0xc */
    u32 u32_10; /* +0x10 */
    u32 u32_14; /* +0x14 */
    u32 u32_18; /* +0x18 */
    u32 u32_1c; /* +0x1c */
    u32 u32_20; /* +0x20 */
    u32 u32_24; /* +0x24 */
    u32 u32_28; /* +0x28 */
    u32 u32_2c; /* +0x2c */
    union __attribute__((packed)) {
        u32 arr_30[0x14]; /* +0x30 */
        struct __attribute__((packed)) {
    u32 u32_30; /* +0x30 */
    u8 pad_34[0xc];
    float float_40; /* +0x40 */
    float float_44; /* +0x44 */
    float float_48; /* +0x48 */
    u8 pad_4c[0x4];
    float float_50; /* +0x50 */
    float float_54; /* +0x54 */
    float float_58; /* +0x58 */
    u8 pad_5c[0x4];
    float float_60; /* +0x60 */
    float float_64; /* +0x64 */
    float float_68; /* +0x68 */
    u8 pad_6c[0x4];
    float float_70; /* +0x70 */
    float float_74; /* +0x74 */
    float float_78; /* +0x78 */
    u8 pad_7c[0x4];
        };
    };
    u8 pad_80[0x18];
    float float_98; /* +0x98 */
    float float_9c; /* +0x9c */
    float float_a0; /* +0xa0 */
    u8 pad_a4[0x58];
    u8 u8_fc; /* +0xfc */
    u8 u8_fd; /* +0xfd */
    u8 pad_fe[0x2];
    u32 u32_100; /* +0x100 */
    u8 pad_104[0xc];
    float float_110; /* +0x110 */
    float float_114; /* +0x114 */
    float float_118; /* +0x118 */
    float float_11c; /* +0x11c */
    u8 pad_120[0x10];
    float float_130; /* +0x130 */
} R2LeafPObjB;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafPObjB, u32_0) == 0x0, "R2LeafPObjB.u32_0 offset");
_Static_assert(offsetof(R2LeafPObjB, u32_4) == 0x4, "R2LeafPObjB.u32_4 offset");
_Static_assert(offsetof(R2LeafPObjB, u32_8) == 0x8, "R2LeafPObjB.u32_8 offset");
_Static_assert(offsetof(R2LeafPObjB, u32_c) == 0xc, "R2LeafPObjB.u32_c offset");
_Static_assert(offsetof(R2LeafPObjB, u32_10) == 0x10, "R2LeafPObjB.u32_10 offset");
_Static_assert(offsetof(R2LeafPObjB, u32_14) == 0x14, "R2LeafPObjB.u32_14 offset");
_Static_assert(offsetof(R2LeafPObjB, u32_18) == 0x18, "R2LeafPObjB.u32_18 offset");
_Static_assert(offsetof(R2LeafPObjB, u32_1c) == 0x1c, "R2LeafPObjB.u32_1c offset");
_Static_assert(offsetof(R2LeafPObjB, u32_20) == 0x20, "R2LeafPObjB.u32_20 offset");
_Static_assert(offsetof(R2LeafPObjB, u32_24) == 0x24, "R2LeafPObjB.u32_24 offset");
_Static_assert(offsetof(R2LeafPObjB, u32_28) == 0x28, "R2LeafPObjB.u32_28 offset");
_Static_assert(offsetof(R2LeafPObjB, u32_2c) == 0x2c, "R2LeafPObjB.u32_2c offset");
_Static_assert(offsetof(R2LeafPObjB, u32_30) == 0x30, "R2LeafPObjB.u32_30 offset");
_Static_assert(offsetof(R2LeafPObjB, arr_30) == 0x30, "R2LeafPObjB.arr_30 offset");
_Static_assert(offsetof(R2LeafPObjB, float_40) == 0x40, "R2LeafPObjB.float_40 offset");
_Static_assert(offsetof(R2LeafPObjB, float_44) == 0x44, "R2LeafPObjB.float_44 offset");
_Static_assert(offsetof(R2LeafPObjB, float_48) == 0x48, "R2LeafPObjB.float_48 offset");
_Static_assert(offsetof(R2LeafPObjB, float_50) == 0x50, "R2LeafPObjB.float_50 offset");
_Static_assert(offsetof(R2LeafPObjB, float_54) == 0x54, "R2LeafPObjB.float_54 offset");
_Static_assert(offsetof(R2LeafPObjB, float_58) == 0x58, "R2LeafPObjB.float_58 offset");
_Static_assert(offsetof(R2LeafPObjB, float_60) == 0x60, "R2LeafPObjB.float_60 offset");
_Static_assert(offsetof(R2LeafPObjB, float_64) == 0x64, "R2LeafPObjB.float_64 offset");
_Static_assert(offsetof(R2LeafPObjB, float_68) == 0x68, "R2LeafPObjB.float_68 offset");
_Static_assert(offsetof(R2LeafPObjB, float_70) == 0x70, "R2LeafPObjB.float_70 offset");
_Static_assert(offsetof(R2LeafPObjB, float_74) == 0x74, "R2LeafPObjB.float_74 offset");
_Static_assert(offsetof(R2LeafPObjB, float_78) == 0x78, "R2LeafPObjB.float_78 offset");
_Static_assert(offsetof(R2LeafPObjB, float_98) == 0x98, "R2LeafPObjB.float_98 offset");
_Static_assert(offsetof(R2LeafPObjB, float_9c) == 0x9c, "R2LeafPObjB.float_9c offset");
_Static_assert(offsetof(R2LeafPObjB, float_a0) == 0xa0, "R2LeafPObjB.float_a0 offset");
_Static_assert(offsetof(R2LeafPObjB, u8_fc) == 0xfc, "R2LeafPObjB.u8_fc offset");
_Static_assert(offsetof(R2LeafPObjB, u8_fd) == 0xfd, "R2LeafPObjB.u8_fd offset");
_Static_assert(offsetof(R2LeafPObjB, u32_100) == 0x100, "R2LeafPObjB.u32_100 offset");
_Static_assert(offsetof(R2LeafPObjB, float_110) == 0x110, "R2LeafPObjB.float_110 offset");
_Static_assert(offsetof(R2LeafPObjB, float_114) == 0x114, "R2LeafPObjB.float_114 offset");
_Static_assert(offsetof(R2LeafPObjB, float_118) == 0x118, "R2LeafPObjB.float_118 offset");
_Static_assert(offsetof(R2LeafPObjB, float_11c) == 0x11c, "R2LeafPObjB.float_11c offset");
_Static_assert(offsetof(R2LeafPObjB, float_130) == 0x130, "R2LeafPObjB.float_130 offset");
_Static_assert(sizeof(R2LeafPObjB) == 0x134, "R2LeafPObjB size");
#endif
/* R2LeafPObjC: guest object layout at 0xb757c; 3 access sites */
typedef struct __attribute__((packed)) R2LeafPObjC {
    u8 pad_0[0x68];
    u16 u16_68; /* +0x68 */
    u16 u16_6a; /* +0x6a */
} R2LeafPObjC;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafPObjC, u16_68) == 0x68, "R2LeafPObjC.u16_68 offset");
_Static_assert(offsetof(R2LeafPObjC, u16_6a) == 0x6a, "R2LeafPObjC.u16_6a offset");
_Static_assert(sizeof(R2LeafPObjC) == 0x6c, "R2LeafPObjC size");
#endif
/* R2LeafPObjD: guest object layout at 0xc3834; 3 access sites */
typedef struct __attribute__((packed)) R2LeafPObjD {
    u32 u32_0; /* +0x0 */
    u32 u32_4; /* +0x4 */
    u8 u8_8; /* +0x8 */
    u8 pad_9[0x3];
    u32 u32_c; /* +0xc */
    u32 u32_10; /* +0x10 */
    u32 u32_14; /* +0x14 */
    u32 u32_18; /* +0x18 */
    u32 u32_1c; /* +0x1c */
    u32 u32_20; /* +0x20 */
    u32 u32_24; /* +0x24 */
    u32 u32_28; /* +0x28 */
    u8 pad_2c[0x4];
    u32 u32_30; /* +0x30 */
    u32 u32_34; /* +0x34 */
} R2LeafPObjD;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafPObjD, u32_0) == 0x0, "R2LeafPObjD.u32_0 offset");
_Static_assert(offsetof(R2LeafPObjD, u32_4) == 0x4, "R2LeafPObjD.u32_4 offset");
_Static_assert(offsetof(R2LeafPObjD, u8_8) == 0x8, "R2LeafPObjD.u8_8 offset");
_Static_assert(offsetof(R2LeafPObjD, u32_c) == 0xc, "R2LeafPObjD.u32_c offset");
_Static_assert(offsetof(R2LeafPObjD, u32_10) == 0x10, "R2LeafPObjD.u32_10 offset");
_Static_assert(offsetof(R2LeafPObjD, u32_14) == 0x14, "R2LeafPObjD.u32_14 offset");
_Static_assert(offsetof(R2LeafPObjD, u32_18) == 0x18, "R2LeafPObjD.u32_18 offset");
_Static_assert(offsetof(R2LeafPObjD, u32_1c) == 0x1c, "R2LeafPObjD.u32_1c offset");
_Static_assert(offsetof(R2LeafPObjD, u32_20) == 0x20, "R2LeafPObjD.u32_20 offset");
_Static_assert(offsetof(R2LeafPObjD, u32_24) == 0x24, "R2LeafPObjD.u32_24 offset");
_Static_assert(offsetof(R2LeafPObjD, u32_28) == 0x28, "R2LeafPObjD.u32_28 offset");
_Static_assert(offsetof(R2LeafPObjD, u32_30) == 0x30, "R2LeafPObjD.u32_30 offset");
_Static_assert(offsetof(R2LeafPObjD, u32_34) == 0x34, "R2LeafPObjD.u32_34 offset");
_Static_assert(sizeof(R2LeafPObjD) == 0x38, "R2LeafPObjD size");
#endif
/* R2LeafPObjE: guest object layout at 0xcda90; 5 access sites */
typedef struct __attribute__((packed)) R2LeafPObjE {
    u32 u32_0; /* +0x0 */
    u32 u32_4; /* +0x4 */
    u32 u32_8; /* +0x8 */
    u32 u32_c; /* +0xc */
    u32 u32_10; /* +0x10 */
    u32 u32_14; /* +0x14 */
    u32 u32_18; /* +0x18 */
    u32 u32_1c; /* +0x1c */
    u32 u32_20; /* +0x20 */
    u8 u8_24; /* +0x24 */
    u8 u8_25; /* +0x25 */
    u8 u8_26; /* +0x26 */
    u8 u8_27; /* +0x27 */
    u32 u32_28; /* +0x28 */
    u32 u32_2c; /* +0x2c */
    u32 u32_30; /* +0x30 */
    u8 u8_34; /* +0x34 */
    u8 pad_35[0x3];
    u32 u32_38; /* +0x38 */
    u8 u8_3c; /* +0x3c */
    u8 pad_3d[0x3];
    u32 u32_40; /* +0x40 */
    u32 u32_44; /* +0x44 */
    u8 u8_48; /* +0x48 */
    u8 pad_49[0x3];
    u32 u32_4c; /* +0x4c */
    u32 u32_50; /* +0x50 */
    u32 u32_54; /* +0x54 */
    u8 u8_58; /* +0x58 */
    u8 u8_59; /* +0x59 */
    u8 u8_5a; /* +0x5a */
    u8 u8_5b; /* +0x5b */
    u32 u32_5c; /* +0x5c */
    u32 u32_60; /* +0x60 */
    u32 u32_64; /* +0x64 */
    u32 u32_68; /* +0x68 */
    u32 u32_6c; /* +0x6c */
    u32 u32_70; /* +0x70 */
    u32 u32_74; /* +0x74 */
    u32 u32_78; /* +0x78 */
    u8 pad_7c[0x44];
    union __attribute__((packed)) {
        u32 u32_c0; /* +0xc0 */
        u32 arr_c0[0x10]; /* +0xc0 */
    };
    union __attribute__((packed)) {
        u32 u32_100; /* +0x100 */
        u32 arr_100[0x10]; /* +0x100 */
    };
    u32 u32_140; /* +0x140 */
    u8 pad_144[0x40];
    union __attribute__((packed)) {
        u32 u32_184; /* +0x184 */
        u32 arr_184[4]; /* +0x184 */
    };
    u32 u32_194; /* +0x194 */
    u8 u8_198; /* +0x198 */
    u8 u8_199; /* +0x199 */
    u8 pad_19a[0x2];
    u32 u32_19c; /* +0x19c */
    u32 u32_1a0; /* +0x1a0 */
    u32 u32_1a4; /* +0x1a4 */
    u32 u32_1a8; /* +0x1a8 */
    u32 u32_1ac; /* +0x1ac */
    u32 u32_1b0; /* +0x1b0 */
    u32 u32_1b4; /* +0x1b4 */
    u32 u32_1b8; /* +0x1b8 */
    u32 u32_1bc; /* +0x1bc */
    u32 u32_1c0; /* +0x1c0 */
    u32 u32_1c4; /* +0x1c4 */
    u32 u32_1c8; /* +0x1c8 */
} R2LeafPObjE;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafPObjE, u32_0) == 0x0, "R2LeafPObjE.u32_0 offset");
_Static_assert(offsetof(R2LeafPObjE, u32_4) == 0x4, "R2LeafPObjE.u32_4 offset");
_Static_assert(offsetof(R2LeafPObjE, u32_8) == 0x8, "R2LeafPObjE.u32_8 offset");
_Static_assert(offsetof(R2LeafPObjE, u32_c) == 0xc, "R2LeafPObjE.u32_c offset");
_Static_assert(offsetof(R2LeafPObjE, u32_10) == 0x10, "R2LeafPObjE.u32_10 offset");
_Static_assert(offsetof(R2LeafPObjE, u32_14) == 0x14, "R2LeafPObjE.u32_14 offset");
_Static_assert(offsetof(R2LeafPObjE, u32_18) == 0x18, "R2LeafPObjE.u32_18 offset");
_Static_assert(offsetof(R2LeafPObjE, u32_1c) == 0x1c, "R2LeafPObjE.u32_1c offset");
_Static_assert(offsetof(R2LeafPObjE, u32_20) == 0x20, "R2LeafPObjE.u32_20 offset");
_Static_assert(offsetof(R2LeafPObjE, u8_24) == 0x24, "R2LeafPObjE.u8_24 offset");
_Static_assert(offsetof(R2LeafPObjE, u8_25) == 0x25, "R2LeafPObjE.u8_25 offset");
_Static_assert(offsetof(R2LeafPObjE, u8_26) == 0x26, "R2LeafPObjE.u8_26 offset");
_Static_assert(offsetof(R2LeafPObjE, u8_27) == 0x27, "R2LeafPObjE.u8_27 offset");
_Static_assert(offsetof(R2LeafPObjE, u32_28) == 0x28, "R2LeafPObjE.u32_28 offset");
_Static_assert(offsetof(R2LeafPObjE, u32_2c) == 0x2c, "R2LeafPObjE.u32_2c offset");
_Static_assert(offsetof(R2LeafPObjE, u32_30) == 0x30, "R2LeafPObjE.u32_30 offset");
_Static_assert(offsetof(R2LeafPObjE, u8_34) == 0x34, "R2LeafPObjE.u8_34 offset");
_Static_assert(offsetof(R2LeafPObjE, u32_38) == 0x38, "R2LeafPObjE.u32_38 offset");
_Static_assert(offsetof(R2LeafPObjE, u8_3c) == 0x3c, "R2LeafPObjE.u8_3c offset");
_Static_assert(offsetof(R2LeafPObjE, u32_40) == 0x40, "R2LeafPObjE.u32_40 offset");
_Static_assert(offsetof(R2LeafPObjE, u32_44) == 0x44, "R2LeafPObjE.u32_44 offset");
_Static_assert(offsetof(R2LeafPObjE, u8_48) == 0x48, "R2LeafPObjE.u8_48 offset");
_Static_assert(offsetof(R2LeafPObjE, u32_4c) == 0x4c, "R2LeafPObjE.u32_4c offset");
_Static_assert(offsetof(R2LeafPObjE, u32_50) == 0x50, "R2LeafPObjE.u32_50 offset");
_Static_assert(offsetof(R2LeafPObjE, u32_54) == 0x54, "R2LeafPObjE.u32_54 offset");
_Static_assert(offsetof(R2LeafPObjE, u8_58) == 0x58, "R2LeafPObjE.u8_58 offset");
_Static_assert(offsetof(R2LeafPObjE, u8_59) == 0x59, "R2LeafPObjE.u8_59 offset");
_Static_assert(offsetof(R2LeafPObjE, u8_5a) == 0x5a, "R2LeafPObjE.u8_5a offset");
_Static_assert(offsetof(R2LeafPObjE, u8_5b) == 0x5b, "R2LeafPObjE.u8_5b offset");
_Static_assert(offsetof(R2LeafPObjE, u32_5c) == 0x5c, "R2LeafPObjE.u32_5c offset");
_Static_assert(offsetof(R2LeafPObjE, u32_60) == 0x60, "R2LeafPObjE.u32_60 offset");
_Static_assert(offsetof(R2LeafPObjE, u32_64) == 0x64, "R2LeafPObjE.u32_64 offset");
_Static_assert(offsetof(R2LeafPObjE, u32_68) == 0x68, "R2LeafPObjE.u32_68 offset");
_Static_assert(offsetof(R2LeafPObjE, u32_6c) == 0x6c, "R2LeafPObjE.u32_6c offset");
_Static_assert(offsetof(R2LeafPObjE, u32_70) == 0x70, "R2LeafPObjE.u32_70 offset");
_Static_assert(offsetof(R2LeafPObjE, u32_74) == 0x74, "R2LeafPObjE.u32_74 offset");
_Static_assert(offsetof(R2LeafPObjE, u32_78) == 0x78, "R2LeafPObjE.u32_78 offset");
_Static_assert(offsetof(R2LeafPObjE, u32_c0) == 0xc0, "R2LeafPObjE.u32_c0 offset");
_Static_assert(offsetof(R2LeafPObjE, u32_100) == 0x100, "R2LeafPObjE.u32_100 offset");
_Static_assert(offsetof(R2LeafPObjE, u32_140) == 0x140, "R2LeafPObjE.u32_140 offset");
_Static_assert(offsetof(R2LeafPObjE, u32_184) == 0x184, "R2LeafPObjE.u32_184 offset");
_Static_assert(offsetof(R2LeafPObjE, arr_184) == 0x184, "R2LeafPObjE.arr_184 offset");
_Static_assert(offsetof(R2LeafPObjE, arr_c0) == 0xc0, "R2LeafPObjE.arr_c0 offset");
_Static_assert(offsetof(R2LeafPObjE, arr_100) == 0x100, "R2LeafPObjE.arr_100 offset");
_Static_assert(offsetof(R2LeafPObjE, u32_194) == 0x194, "R2LeafPObjE.u32_194 offset");
_Static_assert(offsetof(R2LeafPObjE, u8_198) == 0x198, "R2LeafPObjE.u8_198 offset");
_Static_assert(offsetof(R2LeafPObjE, u8_199) == 0x199, "R2LeafPObjE.u8_199 offset");
_Static_assert(offsetof(R2LeafPObjE, u32_19c) == 0x19c, "R2LeafPObjE.u32_19c offset");
_Static_assert(offsetof(R2LeafPObjE, u32_1a0) == 0x1a0, "R2LeafPObjE.u32_1a0 offset");
_Static_assert(offsetof(R2LeafPObjE, u32_1a4) == 0x1a4, "R2LeafPObjE.u32_1a4 offset");
_Static_assert(offsetof(R2LeafPObjE, u32_1a8) == 0x1a8, "R2LeafPObjE.u32_1a8 offset");
_Static_assert(offsetof(R2LeafPObjE, u32_1ac) == 0x1ac, "R2LeafPObjE.u32_1ac offset");
_Static_assert(offsetof(R2LeafPObjE, u32_1b0) == 0x1b0, "R2LeafPObjE.u32_1b0 offset");
_Static_assert(offsetof(R2LeafPObjE, u32_1b4) == 0x1b4, "R2LeafPObjE.u32_1b4 offset");
_Static_assert(offsetof(R2LeafPObjE, u32_1b8) == 0x1b8, "R2LeafPObjE.u32_1b8 offset");
_Static_assert(offsetof(R2LeafPObjE, u32_1bc) == 0x1bc, "R2LeafPObjE.u32_1bc offset");
_Static_assert(offsetof(R2LeafPObjE, u32_1c0) == 0x1c0, "R2LeafPObjE.u32_1c0 offset");
_Static_assert(offsetof(R2LeafPObjE, u32_1c4) == 0x1c4, "R2LeafPObjE.u32_1c4 offset");
_Static_assert(offsetof(R2LeafPObjE, u32_1c8) == 0x1c8, "R2LeafPObjE.u32_1c8 offset");
_Static_assert(sizeof(R2LeafPObjE) == 0x1cc, "R2LeafPObjE size");
#endif
/* R2LeafPObjF: guest object layout at 0xcdf68; 2 access sites */
typedef struct __attribute__((packed)) R2LeafPObjF {
    u8 u8_0; /* +0x0 */
    u8 u8_1; /* +0x1 */
    u8 u8_2; /* +0x2 */
    u8 u8_3; /* +0x3 */
    u32 u32_4; /* +0x4 */
    u32 u32_8; /* +0x8 */
    u32 u32_c; /* +0xc */
    u32 u32_10; /* +0x10 */
} R2LeafPObjF;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafPObjF, u8_0) == 0x0, "R2LeafPObjF.u8_0 offset");
_Static_assert(offsetof(R2LeafPObjF, u8_1) == 0x1, "R2LeafPObjF.u8_1 offset");
_Static_assert(offsetof(R2LeafPObjF, u8_2) == 0x2, "R2LeafPObjF.u8_2 offset");
_Static_assert(offsetof(R2LeafPObjF, u8_3) == 0x3, "R2LeafPObjF.u8_3 offset");
_Static_assert(offsetof(R2LeafPObjF, u32_4) == 0x4, "R2LeafPObjF.u32_4 offset");
_Static_assert(offsetof(R2LeafPObjF, u32_8) == 0x8, "R2LeafPObjF.u32_8 offset");
_Static_assert(offsetof(R2LeafPObjF, u32_c) == 0xc, "R2LeafPObjF.u32_c offset");
_Static_assert(offsetof(R2LeafPObjF, u32_10) == 0x10, "R2LeafPObjF.u32_10 offset");
_Static_assert(sizeof(R2LeafPObjF) == 0x14, "R2LeafPObjF size");
#endif
/* R2LeafPObjG: guest object layout at 0xcef9c; 4 access sites */
typedef struct __attribute__((packed)) R2LeafPObjG {
    u32 u32_0; /* +0x0 */
    u32 u32_4; /* +0x4 */
    u32 u32_8; /* +0x8 */
    u32 u32_c; /* +0xc */
    u32 u32_10; /* +0x10 */
    u32 u32_14; /* +0x14 */
    u32 u32_18; /* +0x18 */
    u32 u32_1c; /* +0x1c */
    u8 u8_20; /* +0x20 */
} R2LeafPObjG;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafPObjG, u32_0) == 0x0, "R2LeafPObjG.u32_0 offset");
_Static_assert(offsetof(R2LeafPObjG, u32_4) == 0x4, "R2LeafPObjG.u32_4 offset");
_Static_assert(offsetof(R2LeafPObjG, u32_8) == 0x8, "R2LeafPObjG.u32_8 offset");
_Static_assert(offsetof(R2LeafPObjG, u32_c) == 0xc, "R2LeafPObjG.u32_c offset");
_Static_assert(offsetof(R2LeafPObjG, u32_10) == 0x10, "R2LeafPObjG.u32_10 offset");
_Static_assert(offsetof(R2LeafPObjG, u32_14) == 0x14, "R2LeafPObjG.u32_14 offset");
_Static_assert(offsetof(R2LeafPObjG, u32_18) == 0x18, "R2LeafPObjG.u32_18 offset");
_Static_assert(offsetof(R2LeafPObjG, u32_1c) == 0x1c, "R2LeafPObjG.u32_1c offset");
_Static_assert(offsetof(R2LeafPObjG, u8_20) == 0x20, "R2LeafPObjG.u8_20 offset");
_Static_assert(sizeof(R2LeafPObjG) == 0x21, "R2LeafPObjG size");
#endif
/* R2LeafPObjH: guest object layout at 0xd64c8; 6 access sites */
typedef struct __attribute__((packed)) R2LeafPObjH {
    u8 pad_0[0xe];
    u8 u8_e; /* +0xe */
    u8 pad_f[0x121];
    GT_PTR32(R2LeafPObjH) ptr_130; /* +0x130 */
} R2LeafPObjH;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafPObjH, u8_e) == 0xe, "R2LeafPObjH.u8_e offset");
_Static_assert(offsetof(R2LeafPObjH, ptr_130) == 0x130, "R2LeafPObjH.ptr_130 offset");
_Static_assert(sizeof(R2LeafPObjH) == 0x134, "R2LeafPObjH size");
#endif
/* R2LeafPObjI: guest object layout at 0xeb814; 5 access sites */
typedef struct __attribute__((packed)) R2LeafPObjI {
    u8 u8_0; /* +0x0 */
    u8 u8_1; /* +0x1 */
    u8 u8_2; /* +0x2 */
    u8 u8_3; /* +0x3 */
    u32 u32_4; /* +0x4 */
    u32 u32_8; /* +0x8 */
    u32 u32_c; /* +0xc */
    u32 u32_10; /* +0x10 */
    u32 u32_14; /* +0x14 */
    u8 pad_18[0x14];
    u8 u8_2c; /* +0x2c */
    u8 u8_2d; /* +0x2d */
} R2LeafPObjI;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafPObjI, u8_0) == 0x0, "R2LeafPObjI.u8_0 offset");
_Static_assert(offsetof(R2LeafPObjI, u8_1) == 0x1, "R2LeafPObjI.u8_1 offset");
_Static_assert(offsetof(R2LeafPObjI, u8_2) == 0x2, "R2LeafPObjI.u8_2 offset");
_Static_assert(offsetof(R2LeafPObjI, u8_3) == 0x3, "R2LeafPObjI.u8_3 offset");
_Static_assert(offsetof(R2LeafPObjI, u32_4) == 0x4, "R2LeafPObjI.u32_4 offset");
_Static_assert(offsetof(R2LeafPObjI, u32_8) == 0x8, "R2LeafPObjI.u32_8 offset");
_Static_assert(offsetof(R2LeafPObjI, u32_c) == 0xc, "R2LeafPObjI.u32_c offset");
_Static_assert(offsetof(R2LeafPObjI, u32_10) == 0x10, "R2LeafPObjI.u32_10 offset");
_Static_assert(offsetof(R2LeafPObjI, u32_14) == 0x14, "R2LeafPObjI.u32_14 offset");
_Static_assert(offsetof(R2LeafPObjI, u8_2c) == 0x2c, "R2LeafPObjI.u8_2c offset");
_Static_assert(offsetof(R2LeafPObjI, u8_2d) == 0x2d, "R2LeafPObjI.u8_2d offset");
_Static_assert(sizeof(R2LeafPObjI) == 0x2e, "R2LeafPObjI size");
#endif
/* R2LeafPObjJ: guest object layout at 0xecf68; 17 access sites */
typedef struct __attribute__((packed)) R2LeafPObjJ {
    union {
        struct __attribute__((packed)) {
        u16 u16_0; /* +0x0 */
        s16 s16_2; /* +0x2 */
        u8 l0_pad_4[0x1];
        u8 u8_5; /* +0x5 */
        u8 l0_pad_6[0x16];
        u16 u16_1c; /* +0x1c */
        u16 u16_1e; /* +0x1e */
        s16 s16_20; /* +0x20 */
        u8 l0_pad_22[0x2];
        u8 u8_24; /* +0x24 */
        u8 l0_pad_25[0x1d];
        s8 s8_42; /* +0x42 */
        u8 u8_43; /* +0x43 */
        u8 u8_44; /* +0x44 */
        u8 l0_pad_45[0x7];
        s8 s8_4c; /* +0x4c */
        u8 u8_4d; /* +0x4d */
        s8 s8_4e; /* +0x4e */
        u8 u8_4f; /* +0x4f */
        s8 s8_50; /* +0x50 */
        u8 l0_pad_51[0x45];
        u8 u8_96; /* +0x96 */
        s8 s8_97; /* +0x97 */
        u8 u8_98; /* +0x98 */
        s8 s8_99; /* +0x99 */
        u8 l0_pad_9a[0x1e];
        u16 u16_b8; /* +0xb8 */
        u16 u16_ba; /* +0xba */
        u8 l0_pad_bc[0x1];
        s8 s8_bd; /* +0xbd */
        u8 l0_pad_be[0x2];
        s8 s8_c0; /* +0xc0 */
        s8 s8_c1; /* +0xc1 */
        s8 s8_c2; /* +0xc2 */
        s8 s8_c3; /* +0xc3 */
        s8 s8_c4; /* +0xc4 */
        s8 s8_c5; /* +0xc5 */
        s8 s8_c6; /* +0xc6 */
        s8 s8_c7; /* +0xc7 */
        s8 s8_c8; /* +0xc8 */
        s8 s8_c9; /* +0xc9 */
        s8 s8_ca; /* +0xca */
        s8 s8_cb; /* +0xcb */
        s8 s8_cc; /* +0xcc */
        s8 s8_cd; /* +0xcd */
        s8 s8_ce; /* +0xce */
        s8 s8_cf; /* +0xcf */
        u8 l0_pad_d0[0x3a];
        u16 u16_10a; /* +0x10a */
        u16 u16_10c; /* +0x10c */
        u8 l0_pad_10e[0xf];
        u8 u8_11d; /* +0x11d */
        u16 u16_11e; /* +0x11e */
        u8 l0_pad_120[0x9];
        u8 u8_129; /* +0x129 */
        u8 u8_12a; /* +0x12a */
        u8 l0_pad_12b[0x32];
        u8 u8_15d; /* +0x15d */
        u8 l0_pad_15e[0x3];
        u8 u8_161; /* +0x161 */
        u8 l0_pad_162[0x2];
        s16 s16_164; /* +0x164 */
        s16 s16_166; /* +0x166 */
        u8 l0_pad_168[0xc];
        s16 s16_174; /* +0x174 */
        s16 s16_176; /* +0x176 */
        };
        struct __attribute__((packed)) {
        u8 l1_pad_0[0x3];
        u8 u8_3; /* +0x3 */
        };
    };
} R2LeafPObjJ;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafPObjJ, u16_0) == 0x0, "R2LeafPObjJ.u16_0 offset");
_Static_assert(offsetof(R2LeafPObjJ, s16_2) == 0x2, "R2LeafPObjJ.s16_2 offset");
_Static_assert(offsetof(R2LeafPObjJ, u8_3) == 0x3, "R2LeafPObjJ.u8_3 offset");
_Static_assert(offsetof(R2LeafPObjJ, u8_5) == 0x5, "R2LeafPObjJ.u8_5 offset");
_Static_assert(offsetof(R2LeafPObjJ, u16_1c) == 0x1c, "R2LeafPObjJ.u16_1c offset");
_Static_assert(offsetof(R2LeafPObjJ, u16_1e) == 0x1e, "R2LeafPObjJ.u16_1e offset");
_Static_assert(offsetof(R2LeafPObjJ, s16_20) == 0x20, "R2LeafPObjJ.s16_20 offset");
_Static_assert(offsetof(R2LeafPObjJ, u8_24) == 0x24, "R2LeafPObjJ.u8_24 offset");
_Static_assert(offsetof(R2LeafPObjJ, s8_42) == 0x42, "R2LeafPObjJ.s8_42 offset");
_Static_assert(offsetof(R2LeafPObjJ, u8_43) == 0x43, "R2LeafPObjJ.u8_43 offset");
_Static_assert(offsetof(R2LeafPObjJ, u8_44) == 0x44, "R2LeafPObjJ.u8_44 offset");
_Static_assert(offsetof(R2LeafPObjJ, s8_4c) == 0x4c, "R2LeafPObjJ.s8_4c offset");
_Static_assert(offsetof(R2LeafPObjJ, u8_4d) == 0x4d, "R2LeafPObjJ.u8_4d offset");
_Static_assert(offsetof(R2LeafPObjJ, s8_4e) == 0x4e, "R2LeafPObjJ.s8_4e offset");
_Static_assert(offsetof(R2LeafPObjJ, u8_4f) == 0x4f, "R2LeafPObjJ.u8_4f offset");
_Static_assert(offsetof(R2LeafPObjJ, s8_50) == 0x50, "R2LeafPObjJ.s8_50 offset");
_Static_assert(offsetof(R2LeafPObjJ, u8_96) == 0x96, "R2LeafPObjJ.u8_96 offset");
_Static_assert(offsetof(R2LeafPObjJ, s8_97) == 0x97, "R2LeafPObjJ.s8_97 offset");
_Static_assert(offsetof(R2LeafPObjJ, u8_98) == 0x98, "R2LeafPObjJ.u8_98 offset");
_Static_assert(offsetof(R2LeafPObjJ, s8_99) == 0x99, "R2LeafPObjJ.s8_99 offset");
_Static_assert(offsetof(R2LeafPObjJ, u16_b8) == 0xb8, "R2LeafPObjJ.u16_b8 offset");
_Static_assert(offsetof(R2LeafPObjJ, u16_ba) == 0xba, "R2LeafPObjJ.u16_ba offset");
_Static_assert(offsetof(R2LeafPObjJ, s8_bd) == 0xbd, "R2LeafPObjJ.s8_bd offset");
_Static_assert(offsetof(R2LeafPObjJ, s8_c0) == 0xc0, "R2LeafPObjJ.s8_c0 offset");
_Static_assert(offsetof(R2LeafPObjJ, s8_c1) == 0xc1, "R2LeafPObjJ.s8_c1 offset");
_Static_assert(offsetof(R2LeafPObjJ, s8_c2) == 0xc2, "R2LeafPObjJ.s8_c2 offset");
_Static_assert(offsetof(R2LeafPObjJ, s8_c3) == 0xc3, "R2LeafPObjJ.s8_c3 offset");
_Static_assert(offsetof(R2LeafPObjJ, s8_c4) == 0xc4, "R2LeafPObjJ.s8_c4 offset");
_Static_assert(offsetof(R2LeafPObjJ, s8_c5) == 0xc5, "R2LeafPObjJ.s8_c5 offset");
_Static_assert(offsetof(R2LeafPObjJ, s8_c6) == 0xc6, "R2LeafPObjJ.s8_c6 offset");
_Static_assert(offsetof(R2LeafPObjJ, s8_c7) == 0xc7, "R2LeafPObjJ.s8_c7 offset");
_Static_assert(offsetof(R2LeafPObjJ, s8_c8) == 0xc8, "R2LeafPObjJ.s8_c8 offset");
_Static_assert(offsetof(R2LeafPObjJ, s8_c9) == 0xc9, "R2LeafPObjJ.s8_c9 offset");
_Static_assert(offsetof(R2LeafPObjJ, s8_ca) == 0xca, "R2LeafPObjJ.s8_ca offset");
_Static_assert(offsetof(R2LeafPObjJ, s8_cb) == 0xcb, "R2LeafPObjJ.s8_cb offset");
_Static_assert(offsetof(R2LeafPObjJ, s8_cc) == 0xcc, "R2LeafPObjJ.s8_cc offset");
_Static_assert(offsetof(R2LeafPObjJ, s8_cd) == 0xcd, "R2LeafPObjJ.s8_cd offset");
_Static_assert(offsetof(R2LeafPObjJ, s8_ce) == 0xce, "R2LeafPObjJ.s8_ce offset");
_Static_assert(offsetof(R2LeafPObjJ, s8_cf) == 0xcf, "R2LeafPObjJ.s8_cf offset");
_Static_assert(offsetof(R2LeafPObjJ, u16_10a) == 0x10a, "R2LeafPObjJ.u16_10a offset");
_Static_assert(offsetof(R2LeafPObjJ, u16_10c) == 0x10c, "R2LeafPObjJ.u16_10c offset");
_Static_assert(offsetof(R2LeafPObjJ, u8_11d) == 0x11d, "R2LeafPObjJ.u8_11d offset");
_Static_assert(offsetof(R2LeafPObjJ, u16_11e) == 0x11e, "R2LeafPObjJ.u16_11e offset");
_Static_assert(offsetof(R2LeafPObjJ, u8_129) == 0x129, "R2LeafPObjJ.u8_129 offset");
_Static_assert(offsetof(R2LeafPObjJ, u8_12a) == 0x12a, "R2LeafPObjJ.u8_12a offset");
_Static_assert(offsetof(R2LeafPObjJ, u8_15d) == 0x15d, "R2LeafPObjJ.u8_15d offset");
_Static_assert(offsetof(R2LeafPObjJ, u8_161) == 0x161, "R2LeafPObjJ.u8_161 offset");
_Static_assert(offsetof(R2LeafPObjJ, s16_164) == 0x164, "R2LeafPObjJ.s16_164 offset");
_Static_assert(offsetof(R2LeafPObjJ, s16_166) == 0x166, "R2LeafPObjJ.s16_166 offset");
_Static_assert(offsetof(R2LeafPObjJ, s16_174) == 0x174, "R2LeafPObjJ.s16_174 offset");
_Static_assert(offsetof(R2LeafPObjJ, s16_176) == 0x176, "R2LeafPObjJ.s16_176 offset");
_Static_assert(sizeof(R2LeafPObjJ) == 0x178, "R2LeafPObjJ size");
#endif
/* R2LeafPObjK: guest object layout at 0x10d044; 6 access sites */
typedef struct __attribute__((packed)) R2LeafPObjK {
    u32 u32_0; /* +0x0 */
    u32 u32_4; /* +0x4 */
    u32 u32_8; /* +0x8 */
    u32 u32_c; /* +0xc */
    u32 u32_10; /* +0x10 */
    u8 u8_14; /* +0x14 */
} R2LeafPObjK;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafPObjK, u32_0) == 0x0, "R2LeafPObjK.u32_0 offset");
_Static_assert(offsetof(R2LeafPObjK, u32_4) == 0x4, "R2LeafPObjK.u32_4 offset");
_Static_assert(offsetof(R2LeafPObjK, u32_8) == 0x8, "R2LeafPObjK.u32_8 offset");
_Static_assert(offsetof(R2LeafPObjK, u32_c) == 0xc, "R2LeafPObjK.u32_c offset");
_Static_assert(offsetof(R2LeafPObjK, u32_10) == 0x10, "R2LeafPObjK.u32_10 offset");
_Static_assert(offsetof(R2LeafPObjK, u8_14) == 0x14, "R2LeafPObjK.u8_14 offset");
_Static_assert(sizeof(R2LeafPObjK) == 0x15, "R2LeafPObjK size");
#endif
/* R2LeafPObjL: guest object layout at 0x116898; 4 access sites */
typedef struct __attribute__((packed)) R2LeafPObjL {
    u32 u32_0; /* +0x0 */
    u32 u32_4; /* +0x4 */
    u32 u32_8; /* +0x8 */
    u32 u32_c; /* +0xc */
    u8 pad_10[0xb4];
    u32 u32_c4; /* +0xc4 */
    u32 u32_c8; /* +0xc8 */
    u32 u32_cc; /* +0xcc */
    u32 u32_d0; /* +0xd0 */
    u32 u32_d4; /* +0xd4 */
    u32 u32_d8; /* +0xd8 */
    u32 u32_dc; /* +0xdc */
    u32 u32_e0; /* +0xe0 */
} R2LeafPObjL;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafPObjL, u32_0) == 0x0, "R2LeafPObjL.u32_0 offset");
_Static_assert(offsetof(R2LeafPObjL, u32_4) == 0x4, "R2LeafPObjL.u32_4 offset");
_Static_assert(offsetof(R2LeafPObjL, u32_8) == 0x8, "R2LeafPObjL.u32_8 offset");
_Static_assert(offsetof(R2LeafPObjL, u32_c) == 0xc, "R2LeafPObjL.u32_c offset");
_Static_assert(offsetof(R2LeafPObjL, u32_c4) == 0xc4, "R2LeafPObjL.u32_c4 offset");
_Static_assert(offsetof(R2LeafPObjL, u32_c8) == 0xc8, "R2LeafPObjL.u32_c8 offset");
_Static_assert(offsetof(R2LeafPObjL, u32_cc) == 0xcc, "R2LeafPObjL.u32_cc offset");
_Static_assert(offsetof(R2LeafPObjL, u32_d0) == 0xd0, "R2LeafPObjL.u32_d0 offset");
_Static_assert(offsetof(R2LeafPObjL, u32_d4) == 0xd4, "R2LeafPObjL.u32_d4 offset");
_Static_assert(offsetof(R2LeafPObjL, u32_d8) == 0xd8, "R2LeafPObjL.u32_d8 offset");
_Static_assert(offsetof(R2LeafPObjL, u32_dc) == 0xdc, "R2LeafPObjL.u32_dc offset");
_Static_assert(offsetof(R2LeafPObjL, u32_e0) == 0xe0, "R2LeafPObjL.u32_e0 offset");
_Static_assert(sizeof(R2LeafPObjL) == 0xe4, "R2LeafPObjL size");
#endif
/* R2LeafPObjM: guest object layout at 0x11bf58; 2 access sites */
typedef struct __attribute__((packed)) R2LeafPObjM {
    u8 pad_0[0xac];
    u32 u32_ac; /* +0xac */
    u8 pad_b0[0x14c];
    u32 u32_1fc; /* +0x1fc */
} R2LeafPObjM;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafPObjM, u32_ac) == 0xac, "R2LeafPObjM.u32_ac offset");
_Static_assert(offsetof(R2LeafPObjM, u32_1fc) == 0x1fc, "R2LeafPObjM.u32_1fc offset");
_Static_assert(sizeof(R2LeafPObjM) == 0x200, "R2LeafPObjM size");
#endif
/* R2LeafPObjN: guest object layout at 0x122ab8; 2 access sites */
typedef struct __attribute__((packed)) R2LeafPObjN {
    u32 u32_0; /* +0x0 */
    u32 u32_4; /* +0x4 */
    u32 u32_8; /* +0x8 */
    u32 u32_c; /* +0xc */
    u8 pad_10[0x1d4];
    u32 u32_1e4; /* +0x1e4 */
    u32 u32_1e8; /* +0x1e8 */
    u32 u32_1ec; /* +0x1ec */
    u32 u32_1f0; /* +0x1f0 */
} R2LeafPObjN;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafPObjN, u32_0) == 0x0, "R2LeafPObjN.u32_0 offset");
_Static_assert(offsetof(R2LeafPObjN, u32_4) == 0x4, "R2LeafPObjN.u32_4 offset");
_Static_assert(offsetof(R2LeafPObjN, u32_8) == 0x8, "R2LeafPObjN.u32_8 offset");
_Static_assert(offsetof(R2LeafPObjN, u32_c) == 0xc, "R2LeafPObjN.u32_c offset");
_Static_assert(offsetof(R2LeafPObjN, u32_1e4) == 0x1e4, "R2LeafPObjN.u32_1e4 offset");
_Static_assert(offsetof(R2LeafPObjN, u32_1e8) == 0x1e8, "R2LeafPObjN.u32_1e8 offset");
_Static_assert(offsetof(R2LeafPObjN, u32_1ec) == 0x1ec, "R2LeafPObjN.u32_1ec offset");
_Static_assert(offsetof(R2LeafPObjN, u32_1f0) == 0x1f0, "R2LeafPObjN.u32_1f0 offset");
_Static_assert(sizeof(R2LeafPObjN) == 0x1f4, "R2LeafPObjN size");
#endif
/* R2LeafPObjO: guest object layout at 0x124194; 11 access sites */
typedef struct __attribute__((packed)) R2LeafPObjO {
    u32 u32_0; /* +0x0 */
    u32 u32_4; /* +0x4 */
    u32 u32_8; /* +0x8 */
    u32 u32_c; /* +0xc */
    u8 pad_10[0x20d4];
    u32 u32_20e4; /* +0x20e4 */
    u32 u32_20e8; /* +0x20e8 */
    u32 u32_20ec; /* +0x20ec */
    u8 pad_20f0[0x4];
    u32 u32_20f4; /* +0x20f4 */
    u32 u32_20f8; /* +0x20f8 */
    u32 u32_20fc; /* +0x20fc */
    u32 u32_2100; /* +0x2100 */
} R2LeafPObjO;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafPObjO, u32_0) == 0x0, "R2LeafPObjO.u32_0 offset");
_Static_assert(offsetof(R2LeafPObjO, u32_4) == 0x4, "R2LeafPObjO.u32_4 offset");
_Static_assert(offsetof(R2LeafPObjO, u32_8) == 0x8, "R2LeafPObjO.u32_8 offset");
_Static_assert(offsetof(R2LeafPObjO, u32_c) == 0xc, "R2LeafPObjO.u32_c offset");
_Static_assert(offsetof(R2LeafPObjO, u32_20e4) == 0x20e4, "R2LeafPObjO.u32_20e4 offset");
_Static_assert(offsetof(R2LeafPObjO, u32_20e8) == 0x20e8, "R2LeafPObjO.u32_20e8 offset");
_Static_assert(offsetof(R2LeafPObjO, u32_20ec) == 0x20ec, "R2LeafPObjO.u32_20ec offset");
_Static_assert(offsetof(R2LeafPObjO, u32_20f4) == 0x20f4, "R2LeafPObjO.u32_20f4 offset");
_Static_assert(offsetof(R2LeafPObjO, u32_20f8) == 0x20f8, "R2LeafPObjO.u32_20f8 offset");
_Static_assert(offsetof(R2LeafPObjO, u32_20fc) == 0x20fc, "R2LeafPObjO.u32_20fc offset");
_Static_assert(offsetof(R2LeafPObjO, u32_2100) == 0x2100, "R2LeafPObjO.u32_2100 offset");
_Static_assert(sizeof(R2LeafPObjO) == 0x2104, "R2LeafPObjO size");
#endif
/* R2LeafPObjP: guest object layout at 0x127440; 1 access sites */
typedef struct __attribute__((packed)) R2LeafPObjP {
    u8 u8_0; /* +0x0 */
    u8 u8_1; /* +0x1 */
    u8 u8_2; /* +0x2 */
    u8 u8_3; /* +0x3 */
    u16 u16_4; /* +0x4 */
    u8 u8_6; /* +0x6 */
    u8 u8_7; /* +0x7 */
    u16 u16_8; /* +0x8 */
    u16 u16_a; /* +0xa */
    u16 u16_c; /* +0xc */
    u16 u16_e; /* +0xe */
    u16 u16_10; /* +0x10 */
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
} R2LeafPObjP;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafPObjP, u8_0) == 0x0, "R2LeafPObjP.u8_0 offset");
_Static_assert(offsetof(R2LeafPObjP, u8_1) == 0x1, "R2LeafPObjP.u8_1 offset");
_Static_assert(offsetof(R2LeafPObjP, u8_2) == 0x2, "R2LeafPObjP.u8_2 offset");
_Static_assert(offsetof(R2LeafPObjP, u8_3) == 0x3, "R2LeafPObjP.u8_3 offset");
_Static_assert(offsetof(R2LeafPObjP, u16_4) == 0x4, "R2LeafPObjP.u16_4 offset");
_Static_assert(offsetof(R2LeafPObjP, u8_6) == 0x6, "R2LeafPObjP.u8_6 offset");
_Static_assert(offsetof(R2LeafPObjP, u8_7) == 0x7, "R2LeafPObjP.u8_7 offset");
_Static_assert(offsetof(R2LeafPObjP, u16_8) == 0x8, "R2LeafPObjP.u16_8 offset");
_Static_assert(offsetof(R2LeafPObjP, u16_a) == 0xa, "R2LeafPObjP.u16_a offset");
_Static_assert(offsetof(R2LeafPObjP, u16_c) == 0xc, "R2LeafPObjP.u16_c offset");
_Static_assert(offsetof(R2LeafPObjP, u16_e) == 0xe, "R2LeafPObjP.u16_e offset");
_Static_assert(offsetof(R2LeafPObjP, u16_10) == 0x10, "R2LeafPObjP.u16_10 offset");
_Static_assert(offsetof(R2LeafPObjP, u8_12) == 0x12, "R2LeafPObjP.u8_12 offset");
_Static_assert(offsetof(R2LeafPObjP, u8_13) == 0x13, "R2LeafPObjP.u8_13 offset");
_Static_assert(offsetof(R2LeafPObjP, u8_14) == 0x14, "R2LeafPObjP.u8_14 offset");
_Static_assert(offsetof(R2LeafPObjP, u8_15) == 0x15, "R2LeafPObjP.u8_15 offset");
_Static_assert(offsetof(R2LeafPObjP, u8_16) == 0x16, "R2LeafPObjP.u8_16 offset");
_Static_assert(offsetof(R2LeafPObjP, u8_17) == 0x17, "R2LeafPObjP.u8_17 offset");
_Static_assert(offsetof(R2LeafPObjP, u8_18) == 0x18, "R2LeafPObjP.u8_18 offset");
_Static_assert(offsetof(R2LeafPObjP, u8_19) == 0x19, "R2LeafPObjP.u8_19 offset");
_Static_assert(offsetof(R2LeafPObjP, u8_1a) == 0x1a, "R2LeafPObjP.u8_1a offset");
_Static_assert(offsetof(R2LeafPObjP, u8_1b) == 0x1b, "R2LeafPObjP.u8_1b offset");
_Static_assert(offsetof(R2LeafPObjP, u8_1c) == 0x1c, "R2LeafPObjP.u8_1c offset");
_Static_assert(offsetof(R2LeafPObjP, u8_1d) == 0x1d, "R2LeafPObjP.u8_1d offset");
_Static_assert(offsetof(R2LeafPObjP, u8_1e) == 0x1e, "R2LeafPObjP.u8_1e offset");
_Static_assert(offsetof(R2LeafPObjP, u8_1f) == 0x1f, "R2LeafPObjP.u8_1f offset");
_Static_assert(sizeof(R2LeafPObjP) == 0x20, "R2LeafPObjP size");
#endif
/* R2LeafPObjQ: guest object layout at 0x1275f4; 2 access sites */
typedef struct __attribute__((packed)) R2LeafPObjQ {
    u8 u8_0; /* +0x0 */
    u8 u8_1; /* +0x1 */
    u8 u8_2; /* +0x2 */
    u8 u8_3; /* +0x3 */
    u16 u16_4; /* +0x4 */
    u8 u8_6; /* +0x6 */
    u8 u8_7; /* +0x7 */
    u16 u16_8; /* +0x8 */
    u16 u16_a; /* +0xa */
    u16 u16_c; /* +0xc */
    u16 u16_e; /* +0xe */
    u16 u16_10; /* +0x10 */
    u8 u8_12; /* +0x12 */
    u8 u8_13; /* +0x13 */
    u8 u8_14; /* +0x14 */
    u8 u8_15; /* +0x15 */
    u32 u32_16; /* +0x16 */
    u32 u32_1a; /* +0x1a */
    u8 u8_1e; /* +0x1e */
    u8 u8_1f; /* +0x1f */
} R2LeafPObjQ;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafPObjQ, u8_0) == 0x0, "R2LeafPObjQ.u8_0 offset");
_Static_assert(offsetof(R2LeafPObjQ, u8_1) == 0x1, "R2LeafPObjQ.u8_1 offset");
_Static_assert(offsetof(R2LeafPObjQ, u8_2) == 0x2, "R2LeafPObjQ.u8_2 offset");
_Static_assert(offsetof(R2LeafPObjQ, u8_3) == 0x3, "R2LeafPObjQ.u8_3 offset");
_Static_assert(offsetof(R2LeafPObjQ, u16_4) == 0x4, "R2LeafPObjQ.u16_4 offset");
_Static_assert(offsetof(R2LeafPObjQ, u8_6) == 0x6, "R2LeafPObjQ.u8_6 offset");
_Static_assert(offsetof(R2LeafPObjQ, u8_7) == 0x7, "R2LeafPObjQ.u8_7 offset");
_Static_assert(offsetof(R2LeafPObjQ, u16_8) == 0x8, "R2LeafPObjQ.u16_8 offset");
_Static_assert(offsetof(R2LeafPObjQ, u16_a) == 0xa, "R2LeafPObjQ.u16_a offset");
_Static_assert(offsetof(R2LeafPObjQ, u16_c) == 0xc, "R2LeafPObjQ.u16_c offset");
_Static_assert(offsetof(R2LeafPObjQ, u16_e) == 0xe, "R2LeafPObjQ.u16_e offset");
_Static_assert(offsetof(R2LeafPObjQ, u16_10) == 0x10, "R2LeafPObjQ.u16_10 offset");
_Static_assert(offsetof(R2LeafPObjQ, u8_12) == 0x12, "R2LeafPObjQ.u8_12 offset");
_Static_assert(offsetof(R2LeafPObjQ, u8_13) == 0x13, "R2LeafPObjQ.u8_13 offset");
_Static_assert(offsetof(R2LeafPObjQ, u8_14) == 0x14, "R2LeafPObjQ.u8_14 offset");
_Static_assert(offsetof(R2LeafPObjQ, u8_15) == 0x15, "R2LeafPObjQ.u8_15 offset");
_Static_assert(offsetof(R2LeafPObjQ, u32_16) == 0x16, "R2LeafPObjQ.u32_16 offset");
_Static_assert(offsetof(R2LeafPObjQ, u32_1a) == 0x1a, "R2LeafPObjQ.u32_1a offset");
_Static_assert(offsetof(R2LeafPObjQ, u8_1e) == 0x1e, "R2LeafPObjQ.u8_1e offset");
_Static_assert(offsetof(R2LeafPObjQ, u8_1f) == 0x1f, "R2LeafPObjQ.u8_1f offset");
_Static_assert(sizeof(R2LeafPObjQ) == 0x20, "R2LeafPObjQ size");
#endif
/* R2LeafPObjR: guest object layout at 0x1276b0; 1 access sites */
typedef struct __attribute__((packed)) R2LeafPObjR {
    u8 u8_0; /* +0x0 */
    u8 u8_1; /* +0x1 */
    u16 u16_2; /* +0x2 */
    u16 u16_4; /* +0x4 */
    u8 u8_6; /* +0x6 */
    u8 u8_7; /* +0x7 */
    u8 u8_8; /* +0x8 */
    u8 u8_9; /* +0x9 */
    u8 u8_a; /* +0xa */
    u8 u8_b; /* +0xb */
    u8 u8_c; /* +0xc */
} R2LeafPObjR;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafPObjR, u8_0) == 0x0, "R2LeafPObjR.u8_0 offset");
_Static_assert(offsetof(R2LeafPObjR, u8_1) == 0x1, "R2LeafPObjR.u8_1 offset");
_Static_assert(offsetof(R2LeafPObjR, u16_2) == 0x2, "R2LeafPObjR.u16_2 offset");
_Static_assert(offsetof(R2LeafPObjR, u16_4) == 0x4, "R2LeafPObjR.u16_4 offset");
_Static_assert(offsetof(R2LeafPObjR, u8_6) == 0x6, "R2LeafPObjR.u8_6 offset");
_Static_assert(offsetof(R2LeafPObjR, u8_7) == 0x7, "R2LeafPObjR.u8_7 offset");
_Static_assert(offsetof(R2LeafPObjR, u8_8) == 0x8, "R2LeafPObjR.u8_8 offset");
_Static_assert(offsetof(R2LeafPObjR, u8_9) == 0x9, "R2LeafPObjR.u8_9 offset");
_Static_assert(offsetof(R2LeafPObjR, u8_a) == 0xa, "R2LeafPObjR.u8_a offset");
_Static_assert(offsetof(R2LeafPObjR, u8_b) == 0xb, "R2LeafPObjR.u8_b offset");
_Static_assert(offsetof(R2LeafPObjR, u8_c) == 0xc, "R2LeafPObjR.u8_c offset");
_Static_assert(sizeof(R2LeafPObjR) == 0xd, "R2LeafPObjR size");
#endif
/* R2LeafPObjS: guest object layout at 0x1276b0; 1 access sites */
typedef struct __attribute__((packed)) R2LeafPObjS {
    union {
        struct __attribute__((packed)) {
        u16 u16_0; /* +0x0 */
        u16 u16_2; /* +0x2 */
        u16 u16_4; /* +0x4 */
        u16 u16_6; /* +0x6 */
        u16 u16_8; /* +0x8 */
        u16 u16_a; /* +0xa */
        };
        struct __attribute__((packed)) {
        u8 l1_pad_0[0x1];
        u8 u8_1; /* +0x1 */
        u8 l1_pad_2[0x5];
        u8 u8_7; /* +0x7 */
        u8 l1_pad_8[0x1];
        u8 u8_9; /* +0x9 */
        u8 l1_pad_a[0x1];
        u8 u8_b; /* +0xb */
        };
    };
} R2LeafPObjS;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafPObjS, u16_0) == 0x0, "R2LeafPObjS.u16_0 offset");
_Static_assert(offsetof(R2LeafPObjS, u8_1) == 0x1, "R2LeafPObjS.u8_1 offset");
_Static_assert(offsetof(R2LeafPObjS, u16_2) == 0x2, "R2LeafPObjS.u16_2 offset");
_Static_assert(offsetof(R2LeafPObjS, u16_4) == 0x4, "R2LeafPObjS.u16_4 offset");
_Static_assert(offsetof(R2LeafPObjS, u16_6) == 0x6, "R2LeafPObjS.u16_6 offset");
_Static_assert(offsetof(R2LeafPObjS, u8_7) == 0x7, "R2LeafPObjS.u8_7 offset");
_Static_assert(offsetof(R2LeafPObjS, u16_8) == 0x8, "R2LeafPObjS.u16_8 offset");
_Static_assert(offsetof(R2LeafPObjS, u8_9) == 0x9, "R2LeafPObjS.u8_9 offset");
_Static_assert(offsetof(R2LeafPObjS, u16_a) == 0xa, "R2LeafPObjS.u16_a offset");
_Static_assert(offsetof(R2LeafPObjS, u8_b) == 0xb, "R2LeafPObjS.u8_b offset");
_Static_assert(sizeof(R2LeafPObjS) == 0xc, "R2LeafPObjS size");
#endif
/* R2LeafPObjT: guest object layout at 0x127724; 3 access sites */
typedef struct __attribute__((packed)) R2LeafPObjT {
    u32 u32_0; /* +0x0 */
    u8 u8_4; /* +0x4 */
    u8 pad_5[0x3];
    u32 u32_8; /* +0x8 */
    u32 u32_c; /* +0xc */
    u32 u32_10; /* +0x10 */
    u8 u8_14; /* +0x14 */
    u8 u8_15; /* +0x15 */
    u8 u8_16; /* +0x16 */
    u8 u8_17; /* +0x17 */
} R2LeafPObjT;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafPObjT, u32_0) == 0x0, "R2LeafPObjT.u32_0 offset");
_Static_assert(offsetof(R2LeafPObjT, u8_4) == 0x4, "R2LeafPObjT.u8_4 offset");
_Static_assert(offsetof(R2LeafPObjT, u32_8) == 0x8, "R2LeafPObjT.u32_8 offset");
_Static_assert(offsetof(R2LeafPObjT, u32_c) == 0xc, "R2LeafPObjT.u32_c offset");
_Static_assert(offsetof(R2LeafPObjT, u32_10) == 0x10, "R2LeafPObjT.u32_10 offset");
_Static_assert(offsetof(R2LeafPObjT, u8_14) == 0x14, "R2LeafPObjT.u8_14 offset");
_Static_assert(offsetof(R2LeafPObjT, u8_15) == 0x15, "R2LeafPObjT.u8_15 offset");
_Static_assert(offsetof(R2LeafPObjT, u8_16) == 0x16, "R2LeafPObjT.u8_16 offset");
_Static_assert(offsetof(R2LeafPObjT, u8_17) == 0x17, "R2LeafPObjT.u8_17 offset");
_Static_assert(sizeof(R2LeafPObjT) == 0x18, "R2LeafPObjT size");
#endif
/* R2LeafPObjU: guest object layout at 0x1280c8; 9 access sites */
typedef struct __attribute__((packed)) R2LeafPObjU {
    u8 u8_0; /* +0x0 */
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
    u8 u8_25; /* +0x25 */
    u8 u8_26; /* +0x26 */
    u8 u8_27; /* +0x27 */
    u8 u8_28; /* +0x28 */
    u8 u8_29; /* +0x29 */
    u8 u8_2a; /* +0x2a */
    u8 u8_2b; /* +0x2b */
    u8 u8_2c; /* +0x2c */
    u8 u8_2d; /* +0x2d */
    u8 u8_2e; /* +0x2e */
    u8 u8_2f; /* +0x2f */
    u8 u8_30; /* +0x30 */
    u8 u8_31; /* +0x31 */
    u8 u8_32; /* +0x32 */
    u8 u8_33; /* +0x33 */
    u8 u8_34; /* +0x34 */
    u8 u8_35; /* +0x35 */
    u8 pad_36[0x2];
    u8 u8_38; /* +0x38 */
    u8 u8_39; /* +0x39 */
    u8 u8_3a; /* +0x3a */
    u8 u8_3b; /* +0x3b */
    u8 u8_3c; /* +0x3c */
    u8 u8_3d; /* +0x3d */
    u8 u8_3e; /* +0x3e */
    u8 u8_3f; /* +0x3f */
    u8 u8_40; /* +0x40 */
    u8 u8_41; /* +0x41 */
    u8 u8_42; /* +0x42 */
    u8 u8_43; /* +0x43 */
    u8 u8_44; /* +0x44 */
    u8 u8_45; /* +0x45 */
    u8 u8_46; /* +0x46 */
    u8 u8_47; /* +0x47 */
    u8 u8_48; /* +0x48 */
    u8 u8_49; /* +0x49 */
    u8 u8_4a; /* +0x4a */
    u8 u8_4b; /* +0x4b */
    u8 u8_4c; /* +0x4c */
    u8 u8_4d; /* +0x4d */
    u8 pad_4e[0x2];
    u8 u8_50; /* +0x50 */
    u8 u8_51; /* +0x51 */
    u8 u8_52; /* +0x52 */
    u8 u8_53; /* +0x53 */
    u8 u8_54; /* +0x54 */
    u8 u8_55; /* +0x55 */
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
    u8 u8_75; /* +0x75 */
    u8 u8_76; /* +0x76 */
    u8 u8_77; /* +0x77 */
    u8 u8_78; /* +0x78 */
    u8 u8_79; /* +0x79 */
    u8 u8_7a; /* +0x7a */
    u8 pad_7b[0x19];
    u8 u8_94; /* +0x94 */
    u8 u8_95; /* +0x95 */
    u8 u8_96; /* +0x96 */
    u8 u8_97; /* +0x97 */
    u8 u8_98; /* +0x98 */
    u8 u8_99; /* +0x99 */
    u8 u8_9a; /* +0x9a */
    u8 u8_9b; /* +0x9b */
    u8 u8_9c; /* +0x9c */
    u8 u8_9d; /* +0x9d */
    u8 u8_9e; /* +0x9e */
    u8 u8_9f; /* +0x9f */
    u8 u8_a0; /* +0xa0 */
    u8 u8_a1; /* +0xa1 */
    u8 u8_a2; /* +0xa2 */
    u8 u8_a3; /* +0xa3 */
    u8 u8_a4; /* +0xa4 */
    u8 u8_a5; /* +0xa5 */
    u8 u8_a6; /* +0xa6 */
    u8 u8_a7; /* +0xa7 */
    u8 u8_a8; /* +0xa8 */
    u8 u8_a9; /* +0xa9 */
    u8 u8_aa; /* +0xaa */
    u8 u8_ab; /* +0xab */
} R2LeafPObjU;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafPObjU, u8_0) == 0x0, "R2LeafPObjU.u8_0 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_1) == 0x1, "R2LeafPObjU.u8_1 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_2) == 0x2, "R2LeafPObjU.u8_2 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_3) == 0x3, "R2LeafPObjU.u8_3 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_4) == 0x4, "R2LeafPObjU.u8_4 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_5) == 0x5, "R2LeafPObjU.u8_5 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_6) == 0x6, "R2LeafPObjU.u8_6 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_7) == 0x7, "R2LeafPObjU.u8_7 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_8) == 0x8, "R2LeafPObjU.u8_8 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_9) == 0x9, "R2LeafPObjU.u8_9 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_a) == 0xa, "R2LeafPObjU.u8_a offset");
_Static_assert(offsetof(R2LeafPObjU, u8_b) == 0xb, "R2LeafPObjU.u8_b offset");
_Static_assert(offsetof(R2LeafPObjU, u8_c) == 0xc, "R2LeafPObjU.u8_c offset");
_Static_assert(offsetof(R2LeafPObjU, u8_d) == 0xd, "R2LeafPObjU.u8_d offset");
_Static_assert(offsetof(R2LeafPObjU, u8_e) == 0xe, "R2LeafPObjU.u8_e offset");
_Static_assert(offsetof(R2LeafPObjU, u8_f) == 0xf, "R2LeafPObjU.u8_f offset");
_Static_assert(offsetof(R2LeafPObjU, u8_10) == 0x10, "R2LeafPObjU.u8_10 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_11) == 0x11, "R2LeafPObjU.u8_11 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_12) == 0x12, "R2LeafPObjU.u8_12 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_13) == 0x13, "R2LeafPObjU.u8_13 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_14) == 0x14, "R2LeafPObjU.u8_14 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_15) == 0x15, "R2LeafPObjU.u8_15 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_16) == 0x16, "R2LeafPObjU.u8_16 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_17) == 0x17, "R2LeafPObjU.u8_17 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_18) == 0x18, "R2LeafPObjU.u8_18 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_19) == 0x19, "R2LeafPObjU.u8_19 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_1a) == 0x1a, "R2LeafPObjU.u8_1a offset");
_Static_assert(offsetof(R2LeafPObjU, u8_1b) == 0x1b, "R2LeafPObjU.u8_1b offset");
_Static_assert(offsetof(R2LeafPObjU, u8_1c) == 0x1c, "R2LeafPObjU.u8_1c offset");
_Static_assert(offsetof(R2LeafPObjU, u8_1d) == 0x1d, "R2LeafPObjU.u8_1d offset");
_Static_assert(offsetof(R2LeafPObjU, u8_1e) == 0x1e, "R2LeafPObjU.u8_1e offset");
_Static_assert(offsetof(R2LeafPObjU, u8_1f) == 0x1f, "R2LeafPObjU.u8_1f offset");
_Static_assert(offsetof(R2LeafPObjU, u8_20) == 0x20, "R2LeafPObjU.u8_20 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_21) == 0x21, "R2LeafPObjU.u8_21 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_22) == 0x22, "R2LeafPObjU.u8_22 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_23) == 0x23, "R2LeafPObjU.u8_23 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_24) == 0x24, "R2LeafPObjU.u8_24 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_25) == 0x25, "R2LeafPObjU.u8_25 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_26) == 0x26, "R2LeafPObjU.u8_26 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_27) == 0x27, "R2LeafPObjU.u8_27 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_28) == 0x28, "R2LeafPObjU.u8_28 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_29) == 0x29, "R2LeafPObjU.u8_29 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_2a) == 0x2a, "R2LeafPObjU.u8_2a offset");
_Static_assert(offsetof(R2LeafPObjU, u8_2b) == 0x2b, "R2LeafPObjU.u8_2b offset");
_Static_assert(offsetof(R2LeafPObjU, u8_2c) == 0x2c, "R2LeafPObjU.u8_2c offset");
_Static_assert(offsetof(R2LeafPObjU, u8_2d) == 0x2d, "R2LeafPObjU.u8_2d offset");
_Static_assert(offsetof(R2LeafPObjU, u8_2e) == 0x2e, "R2LeafPObjU.u8_2e offset");
_Static_assert(offsetof(R2LeafPObjU, u8_2f) == 0x2f, "R2LeafPObjU.u8_2f offset");
_Static_assert(offsetof(R2LeafPObjU, u8_30) == 0x30, "R2LeafPObjU.u8_30 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_31) == 0x31, "R2LeafPObjU.u8_31 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_32) == 0x32, "R2LeafPObjU.u8_32 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_33) == 0x33, "R2LeafPObjU.u8_33 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_34) == 0x34, "R2LeafPObjU.u8_34 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_35) == 0x35, "R2LeafPObjU.u8_35 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_38) == 0x38, "R2LeafPObjU.u8_38 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_39) == 0x39, "R2LeafPObjU.u8_39 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_3a) == 0x3a, "R2LeafPObjU.u8_3a offset");
_Static_assert(offsetof(R2LeafPObjU, u8_3b) == 0x3b, "R2LeafPObjU.u8_3b offset");
_Static_assert(offsetof(R2LeafPObjU, u8_3c) == 0x3c, "R2LeafPObjU.u8_3c offset");
_Static_assert(offsetof(R2LeafPObjU, u8_3d) == 0x3d, "R2LeafPObjU.u8_3d offset");
_Static_assert(offsetof(R2LeafPObjU, u8_3e) == 0x3e, "R2LeafPObjU.u8_3e offset");
_Static_assert(offsetof(R2LeafPObjU, u8_3f) == 0x3f, "R2LeafPObjU.u8_3f offset");
_Static_assert(offsetof(R2LeafPObjU, u8_40) == 0x40, "R2LeafPObjU.u8_40 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_41) == 0x41, "R2LeafPObjU.u8_41 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_42) == 0x42, "R2LeafPObjU.u8_42 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_43) == 0x43, "R2LeafPObjU.u8_43 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_44) == 0x44, "R2LeafPObjU.u8_44 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_45) == 0x45, "R2LeafPObjU.u8_45 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_46) == 0x46, "R2LeafPObjU.u8_46 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_47) == 0x47, "R2LeafPObjU.u8_47 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_48) == 0x48, "R2LeafPObjU.u8_48 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_49) == 0x49, "R2LeafPObjU.u8_49 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_4a) == 0x4a, "R2LeafPObjU.u8_4a offset");
_Static_assert(offsetof(R2LeafPObjU, u8_4b) == 0x4b, "R2LeafPObjU.u8_4b offset");
_Static_assert(offsetof(R2LeafPObjU, u8_4c) == 0x4c, "R2LeafPObjU.u8_4c offset");
_Static_assert(offsetof(R2LeafPObjU, u8_4d) == 0x4d, "R2LeafPObjU.u8_4d offset");
_Static_assert(offsetof(R2LeafPObjU, u8_50) == 0x50, "R2LeafPObjU.u8_50 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_51) == 0x51, "R2LeafPObjU.u8_51 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_52) == 0x52, "R2LeafPObjU.u8_52 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_53) == 0x53, "R2LeafPObjU.u8_53 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_54) == 0x54, "R2LeafPObjU.u8_54 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_55) == 0x55, "R2LeafPObjU.u8_55 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_56) == 0x56, "R2LeafPObjU.u8_56 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_57) == 0x57, "R2LeafPObjU.u8_57 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_58) == 0x58, "R2LeafPObjU.u8_58 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_59) == 0x59, "R2LeafPObjU.u8_59 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_5a) == 0x5a, "R2LeafPObjU.u8_5a offset");
_Static_assert(offsetof(R2LeafPObjU, u8_5b) == 0x5b, "R2LeafPObjU.u8_5b offset");
_Static_assert(offsetof(R2LeafPObjU, u8_5c) == 0x5c, "R2LeafPObjU.u8_5c offset");
_Static_assert(offsetof(R2LeafPObjU, u8_5d) == 0x5d, "R2LeafPObjU.u8_5d offset");
_Static_assert(offsetof(R2LeafPObjU, u8_5e) == 0x5e, "R2LeafPObjU.u8_5e offset");
_Static_assert(offsetof(R2LeafPObjU, u8_5f) == 0x5f, "R2LeafPObjU.u8_5f offset");
_Static_assert(offsetof(R2LeafPObjU, u8_60) == 0x60, "R2LeafPObjU.u8_60 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_61) == 0x61, "R2LeafPObjU.u8_61 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_62) == 0x62, "R2LeafPObjU.u8_62 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_63) == 0x63, "R2LeafPObjU.u8_63 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_64) == 0x64, "R2LeafPObjU.u8_64 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_65) == 0x65, "R2LeafPObjU.u8_65 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_66) == 0x66, "R2LeafPObjU.u8_66 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_67) == 0x67, "R2LeafPObjU.u8_67 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_68) == 0x68, "R2LeafPObjU.u8_68 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_69) == 0x69, "R2LeafPObjU.u8_69 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_6a) == 0x6a, "R2LeafPObjU.u8_6a offset");
_Static_assert(offsetof(R2LeafPObjU, u8_6b) == 0x6b, "R2LeafPObjU.u8_6b offset");
_Static_assert(offsetof(R2LeafPObjU, u8_6c) == 0x6c, "R2LeafPObjU.u8_6c offset");
_Static_assert(offsetof(R2LeafPObjU, u8_6d) == 0x6d, "R2LeafPObjU.u8_6d offset");
_Static_assert(offsetof(R2LeafPObjU, u8_6e) == 0x6e, "R2LeafPObjU.u8_6e offset");
_Static_assert(offsetof(R2LeafPObjU, u8_6f) == 0x6f, "R2LeafPObjU.u8_6f offset");
_Static_assert(offsetof(R2LeafPObjU, u8_70) == 0x70, "R2LeafPObjU.u8_70 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_71) == 0x71, "R2LeafPObjU.u8_71 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_72) == 0x72, "R2LeafPObjU.u8_72 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_73) == 0x73, "R2LeafPObjU.u8_73 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_74) == 0x74, "R2LeafPObjU.u8_74 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_75) == 0x75, "R2LeafPObjU.u8_75 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_76) == 0x76, "R2LeafPObjU.u8_76 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_77) == 0x77, "R2LeafPObjU.u8_77 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_78) == 0x78, "R2LeafPObjU.u8_78 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_79) == 0x79, "R2LeafPObjU.u8_79 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_7a) == 0x7a, "R2LeafPObjU.u8_7a offset");
_Static_assert(offsetof(R2LeafPObjU, u8_94) == 0x94, "R2LeafPObjU.u8_94 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_95) == 0x95, "R2LeafPObjU.u8_95 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_96) == 0x96, "R2LeafPObjU.u8_96 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_97) == 0x97, "R2LeafPObjU.u8_97 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_98) == 0x98, "R2LeafPObjU.u8_98 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_99) == 0x99, "R2LeafPObjU.u8_99 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_9a) == 0x9a, "R2LeafPObjU.u8_9a offset");
_Static_assert(offsetof(R2LeafPObjU, u8_9b) == 0x9b, "R2LeafPObjU.u8_9b offset");
_Static_assert(offsetof(R2LeafPObjU, u8_9c) == 0x9c, "R2LeafPObjU.u8_9c offset");
_Static_assert(offsetof(R2LeafPObjU, u8_9d) == 0x9d, "R2LeafPObjU.u8_9d offset");
_Static_assert(offsetof(R2LeafPObjU, u8_9e) == 0x9e, "R2LeafPObjU.u8_9e offset");
_Static_assert(offsetof(R2LeafPObjU, u8_9f) == 0x9f, "R2LeafPObjU.u8_9f offset");
_Static_assert(offsetof(R2LeafPObjU, u8_a0) == 0xa0, "R2LeafPObjU.u8_a0 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_a1) == 0xa1, "R2LeafPObjU.u8_a1 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_a2) == 0xa2, "R2LeafPObjU.u8_a2 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_a3) == 0xa3, "R2LeafPObjU.u8_a3 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_a4) == 0xa4, "R2LeafPObjU.u8_a4 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_a5) == 0xa5, "R2LeafPObjU.u8_a5 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_a6) == 0xa6, "R2LeafPObjU.u8_a6 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_a7) == 0xa7, "R2LeafPObjU.u8_a7 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_a8) == 0xa8, "R2LeafPObjU.u8_a8 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_a9) == 0xa9, "R2LeafPObjU.u8_a9 offset");
_Static_assert(offsetof(R2LeafPObjU, u8_aa) == 0xaa, "R2LeafPObjU.u8_aa offset");
_Static_assert(offsetof(R2LeafPObjU, u8_ab) == 0xab, "R2LeafPObjU.u8_ab offset");
_Static_assert(sizeof(R2LeafPObjU) == 0xac, "R2LeafPObjU size");
#endif
/* R2LeafPObjV: guest object layout at 0x128d18; 6 access sites */
typedef struct __attribute__((packed)) R2LeafPObjV {
    union {
        struct __attribute__((packed)) {
        u16 u16_0; /* +0x0 */
        u16 u16_2; /* +0x2 */
        u16 u16_4; /* +0x4 */
        u16 u16_6; /* +0x6 */
        u16 u16_8; /* +0x8 */
        u16 u16_a; /* +0xa */
        u16 u16_c; /* +0xc */
        u8 l0_pad_e[0x2];
        u8 u8_10; /* +0x10 */
        u8 u8_11; /* +0x11 */
        u8 u8_12; /* +0x12 */
        u8 u8_13; /* +0x13 */
        u16 u16_14; /* +0x14 */
        u16 u16_16; /* +0x16 */
        u16 u16_18; /* +0x18 */
        u16 u16_1a; /* +0x1a */
        u16 u16_1c; /* +0x1c */
        u8 l0_pad_1e[0x2];
        s16 s16_20; /* +0x20 */
        u8 l0_pad_22[0x2];
        u8 u8_24; /* +0x24 */
        u8 l0_pad_25[0x93];
        u16 u16_b8; /* +0xb8 */
        u16 u16_ba; /* +0xba */
        u8 l0_pad_bc[0x6a];
        u8 u8_126; /* +0x126 */
        u8 l0_pad_127[0x1];
        u8 u8_128; /* +0x128 */
        u8 u8_129; /* +0x129 */
        u8 u8_12a; /* +0x12a */
        u8 l0_pad_12b[0x1];
        u8 u8_12c; /* +0x12c */
        u8 u8_12d; /* +0x12d */
        u8 l0_pad_12e[0x36];
        u16 u16_164; /* +0x164 */
        u16 u16_166; /* +0x166 */
        u8 l0_pad_168[0xc];
        u16 u16_174; /* +0x174 */
        u16 u16_176; /* +0x176 */
        };
        struct __attribute__((packed)) {
        u8 l1_pad_0[0x15];
        u8 u8_15; /* +0x15 */
        u8 l1_pad_16[0x1];
        u8 u8_17; /* +0x17 */
        u8 l1_pad_18[0x1];
        u8 u8_19; /* +0x19 */
        u8 l1_pad_1a[0x1];
        u8 u8_1b; /* +0x1b */
        };
    };
} R2LeafPObjV;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafPObjV, u16_0) == 0x0, "R2LeafPObjV.u16_0 offset");
_Static_assert(offsetof(R2LeafPObjV, u16_2) == 0x2, "R2LeafPObjV.u16_2 offset");
_Static_assert(offsetof(R2LeafPObjV, u16_4) == 0x4, "R2LeafPObjV.u16_4 offset");
_Static_assert(offsetof(R2LeafPObjV, u16_6) == 0x6, "R2LeafPObjV.u16_6 offset");
_Static_assert(offsetof(R2LeafPObjV, u16_8) == 0x8, "R2LeafPObjV.u16_8 offset");
_Static_assert(offsetof(R2LeafPObjV, u16_a) == 0xa, "R2LeafPObjV.u16_a offset");
_Static_assert(offsetof(R2LeafPObjV, u16_c) == 0xc, "R2LeafPObjV.u16_c offset");
_Static_assert(offsetof(R2LeafPObjV, u8_10) == 0x10, "R2LeafPObjV.u8_10 offset");
_Static_assert(offsetof(R2LeafPObjV, u8_11) == 0x11, "R2LeafPObjV.u8_11 offset");
_Static_assert(offsetof(R2LeafPObjV, u8_12) == 0x12, "R2LeafPObjV.u8_12 offset");
_Static_assert(offsetof(R2LeafPObjV, u8_13) == 0x13, "R2LeafPObjV.u8_13 offset");
_Static_assert(offsetof(R2LeafPObjV, u16_14) == 0x14, "R2LeafPObjV.u16_14 offset");
_Static_assert(offsetof(R2LeafPObjV, u8_15) == 0x15, "R2LeafPObjV.u8_15 offset");
_Static_assert(offsetof(R2LeafPObjV, u16_16) == 0x16, "R2LeafPObjV.u16_16 offset");
_Static_assert(offsetof(R2LeafPObjV, u8_17) == 0x17, "R2LeafPObjV.u8_17 offset");
_Static_assert(offsetof(R2LeafPObjV, u16_18) == 0x18, "R2LeafPObjV.u16_18 offset");
_Static_assert(offsetof(R2LeafPObjV, u8_19) == 0x19, "R2LeafPObjV.u8_19 offset");
_Static_assert(offsetof(R2LeafPObjV, u16_1a) == 0x1a, "R2LeafPObjV.u16_1a offset");
_Static_assert(offsetof(R2LeafPObjV, u8_1b) == 0x1b, "R2LeafPObjV.u8_1b offset");
_Static_assert(offsetof(R2LeafPObjV, u16_1c) == 0x1c, "R2LeafPObjV.u16_1c offset");
_Static_assert(offsetof(R2LeafPObjV, s16_20) == 0x20, "R2LeafPObjV.s16_20 offset");
_Static_assert(offsetof(R2LeafPObjV, u8_24) == 0x24, "R2LeafPObjV.u8_24 offset");
_Static_assert(offsetof(R2LeafPObjV, u16_b8) == 0xb8, "R2LeafPObjV.u16_b8 offset");
_Static_assert(offsetof(R2LeafPObjV, u16_ba) == 0xba, "R2LeafPObjV.u16_ba offset");
_Static_assert(offsetof(R2LeafPObjV, u8_126) == 0x126, "R2LeafPObjV.u8_126 offset");
_Static_assert(offsetof(R2LeafPObjV, u8_128) == 0x128, "R2LeafPObjV.u8_128 offset");
_Static_assert(offsetof(R2LeafPObjV, u8_129) == 0x129, "R2LeafPObjV.u8_129 offset");
_Static_assert(offsetof(R2LeafPObjV, u8_12a) == 0x12a, "R2LeafPObjV.u8_12a offset");
_Static_assert(offsetof(R2LeafPObjV, u8_12c) == 0x12c, "R2LeafPObjV.u8_12c offset");
_Static_assert(offsetof(R2LeafPObjV, u8_12d) == 0x12d, "R2LeafPObjV.u8_12d offset");
_Static_assert(offsetof(R2LeafPObjV, u16_164) == 0x164, "R2LeafPObjV.u16_164 offset");
_Static_assert(offsetof(R2LeafPObjV, u16_166) == 0x166, "R2LeafPObjV.u16_166 offset");
_Static_assert(offsetof(R2LeafPObjV, u16_174) == 0x174, "R2LeafPObjV.u16_174 offset");
_Static_assert(offsetof(R2LeafPObjV, u16_176) == 0x176, "R2LeafPObjV.u16_176 offset");
_Static_assert(sizeof(R2LeafPObjV) == 0x178, "R2LeafPObjV size");
#endif
/* R2LeafPObjW: guest object layout at 0x128f9c; 6 access sites */
typedef struct __attribute__((packed)) R2LeafPObjW {
    u16 u16_0; /* +0x0 */
    u16 u16_2; /* +0x2 */
    u8 pad_4[0x3];
    s8 s8_7; /* +0x7 */
    u16 u16_8; /* +0x8 */
} R2LeafPObjW;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafPObjW, u16_0) == 0x0, "R2LeafPObjW.u16_0 offset");
_Static_assert(offsetof(R2LeafPObjW, u16_2) == 0x2, "R2LeafPObjW.u16_2 offset");
_Static_assert(offsetof(R2LeafPObjW, s8_7) == 0x7, "R2LeafPObjW.s8_7 offset");
_Static_assert(offsetof(R2LeafPObjW, u16_8) == 0x8, "R2LeafPObjW.u16_8 offset");
_Static_assert(sizeof(R2LeafPObjW) == 0xa, "R2LeafPObjW size");
#endif
/* R2LeafPObjX: guest object layout at 0x12e558; 1 access sites */
typedef struct __attribute__((packed)) R2LeafPObjX {
    u64 u64_0; /* +0x0 */
} R2LeafPObjX;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2LeafPObjX, u64_0) == 0x0, "R2LeafPObjX.u64_0 offset");
_Static_assert(sizeof(R2LeafPObjX) == 0x8, "R2LeafPObjX size");
#endif

s32 r2_leafp_000afd20_op(s32 value);
s32 r2_leafp_000b1d6c_op(R2LeafPObjA *self, R2LeafPObjA *other);
s32 r2_leafp_000b1d80_op(R2LeafPObjA *self, R2LeafPObjA *other);
void r2_leafp_000b2758_store_float_0x98(R2LeafPObjB *self, R2LeafPObjB *other);
u8* r2_leafp_000b661c_op(void);
void r2_leafp_000b757c_store_ushort_0x68(R2LeafPObjC *self);
void r2_leafp_000b75a0_store_ushort_0x6a(R2LeafPObjC *self);
float r2_leafp_000b75ec_op(float value, R2LeafPObjC *self);
u8* r2_leafp_000c09f0_op(void);
void r2_leafp_000c3834_store_undefined1_0x2(R2LeafPObjD *self);
void r2_leafp_000c3920_op(R2LeafPObjB *self, R2LeafPObjB *other);
void r2_leafp_000c55d0_store_undefined1_0x2(R2LeafPObjD *self, u32 value, u32 value_b);
void r2_leafp_000c5600_store_undefined1_0x2(R2LeafPObjD *self);
void r2_leafp_000c58f0_op(R2LeafPObjB *self, R2LeafPObjB *other);
u8* r2_leafp_000c7360_op(s32 value);
void r2_leafp_000c7910_op(u32 value, R2LeafPObjB *self, R2LeafPObjB *other);
void r2_leafp_000cc4f0_op(R2LeafPObjB *self);
R2LeafPObjB * r2_leafp_000cc4fc_param(R2LeafPObjB *self, R2LeafPObjB *other);
void r2_leafp_000cc89c_op(R2LeafPObjB *self);
void r2_leafp_000cda90_store_undefined1_0x59(R2LeafPObjE *self);
void r2_leafp_000cdd90_op(R2LeafPObjE *self);
R2LeafPObjE * r2_leafp_000cddac_param(R2LeafPObjE *self, R2LeafPObjE *other);
u32 r2_leafp_000cddcc_op(R2LeafPObjE *self, u32 value, u32 value_b, s32 value_c);
void r2_leafp_000cdf68_store_int_0x4(R2LeafPObjF *self, s32 value);
void r2_leafp_000cef9c_store_undefined1_0x8(R2LeafPObjG *self);
R2LeafPObjG * r2_leafp_000cefc8_store_undefined1_0x8(R2LeafPObjG *self, R2LeafPObjG *other);
u32 r2_leafp_000d64c8_get_byte_0x130(R2LeafPObjH *self, u32 value);
void r2_leafp_000d8784_store_byte_0x130(R2LeafPObjH *self, s32 value);
void r2_leafp_000d87c0_store_byte_0x130(R2LeafPObjH *self, s32 value);
s32 r2_leafp_000e0c08_op(R2LeafPObjG *self, s32 value);
void r2_leafp_000e3730_op(R2LeafPObjB *self);
void r2_leafp_000e3790_op(R2LeafPObjB *self, u32 value, u32 value_b, u32 value_c, u32 value_d);
void r2_leafp_000e9494_store_undefined4_0x4(R2LeafPObjF *self);
void r2_leafp_000eb814_op(R2LeafPObjI *self, R2LeafPObjI *other);
void r2_leafp_000eb8b0_op(R2LeafPObjI *self);
void r2_leafp_000ecef4_op(R2LeafPObjA *self);
void r2_leafp_000ecf08_op(R2LeafPObjA *self);
u32 r2_leafp_000ecf68_get_byte_0x3(R2LeafPObjJ *self);
void r2_leafp_000f24d4_op(float value, R2LeafPObjB *self);
s32 r2_leafp_000f2678_op(R2LeafPObjB *self, R2LeafPObjB *other, R2LeafPObjB *third, R2LeafPObjB *fourth);
void r2_leafp_000f26f8_op(R2LeafPObjB *self, R2LeafPObjB *other);
float r2_leafp_000f27c0_op(float value, float value_b, R2LeafPObjB *self);
void r2_leafp_000f2804_op(float value, R2LeafPObjB *self, R2LeafPObjB *other);
void r2_leafp_000f3364_store_undefined1_0x3f(R2LeafPObjB *self, R2LeafPObjB *other, R2LeafPObjB *third, R2LeafPObjB *fourth);
u32 r2_leafp_000f37f4_op(float value, float value_b, float value_c, R2LeafPObjB *self);
u32 r2_leafp_000f3b48_op(R2LeafPObjB *self, R2LeafPObjB *other, R2LeafPObjB *third);
void r2_leafp_000f4688_op(R2LeafPObjB *self, R2LeafPObjB *other, R2LeafPObjB *third);
void r2_leafp_000f4804_op(R2LeafPObjB *self, R2LeafPObjB *other, R2LeafPObjB *third);
u32 r2_leafp_000f9a54_get_uint_0x10(R2LeafPObjB *self);
void r2_leafp_000f9f8c_op(R2LeafPObjB *self);
float r2_leafp_00102304_op(R2LeafPObjB *self, R2LeafPObjB *other);
void r2_leafp_001059b8_op(R2LeafPObjB *self, s32 value);
void r2_leafp_00106f20_op(u32 value, R2LeafPObjB *self);
R2LeafPObjB * r2_leafp_0010a370_param(float value, R2LeafPObjB *self, R2LeafPObjB *other);
void r2_leafp_0010b1b0_op(R2LeafPObjB *self);
float r2_leafp_0010c838_op(s32 value, s32 value_b);
void r2_leafp_0010cee0_store_undefined4_0x4(R2LeafPObjI *self);
void r2_leafp_0010d044_store_byte_0x5(R2LeafPObjK *self);
void r2_leafp_0010d214_op(R2LeafPObjB *self);
void r2_leafp_0010d244_op(R2LeafPObjB *self);
void r2_leafp_0010d56c_op(R2LeafPObjK *self, float value);
void r2_leafp_00111cb4_op(R2LeafPObjK *self, R2LeafPObjK *other);
void r2_leafp_00111db4_op(R2LeafPObjK *self, s32 value);
void r2_leafp_0011212c_op(R2LeafPObjK *self);
void r2_leafp_001121a0_op(u32 value, u32 value_b, s32 value_c, u32 value_d_word);
R2LeafPObjL * r2_leafp_00116898_param(R2LeafPObjL *self, R2LeafPObjL *other);
R2LeafPObjL * r2_leafp_001169b4_param(R2LeafPObjL *self, R2LeafPObjL *other);
void r2_leafp_0011bf58_store_undefined4_0xac(R2LeafPObjM *self);
u32 r2_leafp_0011bf94_get_uint_0x1fc(R2LeafPObjM *self);
void r2_leafp_00122ab8_get_undefined4_0x1e4(R2LeafPObjN *self, R2LeafPObjN *other);
R2LeafPObjO * r2_leafp_00124194_param(R2LeafPObjO *self, R2LeafPObjO *other);
R2LeafPObjO * r2_leafp_001241b8_param(R2LeafPObjO *self, R2LeafPObjO *other);
void r2_leafp_001258a8_op(R2LeafPObjO *self);
void r2_leafp_001263e4_op(R2LeafPObjO *self);
void r2_leafp_00126414_op(R2LeafPObjO *self);
void r2_leafp_00126604_op(R2LeafPObjO *self);
void r2_leafp_001267d0_op(R2LeafPObjO *self);
s32 r2_leafp_0012692c_op(s32 value);
s32 r2_leafp_00126958_op(s32 value);
void r2_leafp_00127410_op(R2LeafPObjO *self, u32 value);
s32 r2_leafp_00127428_get_uint_0x4(R2LeafPObjO *self, u32 value);
void r2_leafp_00127440_store_undefined2_0x4(R2LeafPObjP *self);
void r2_leafp_001275f4_store_undefined2_0x4(R2LeafPObjQ *self, R2LeafPObjQ *other);
void r2_leafp_001276b0_store_ushort_0x2(R2LeafPObjR *self, R2LeafPObjS *other);
void r2_leafp_00127724_store_undefined1_0x17(R2LeafPObjT *self, u32 value, u32 value_b);
u32 r2_leafp_001278f0_op(s32 value);
void r2_leafp_00127904_op(s32 value, u32 value_b_word);
s32 r2_leafp_00127918_op(s32 value);
void r2_leafp_0012792c_op(s32 value, u32 value_b_word);
u32 r2_leafp_00127940_op(s32 value);
void r2_leafp_00127954_op(s32 value, u32 value_b_word);
void r2_leafp_00127f64_store_undefined4_0x10(R2LeafPObjI *self);
void r2_leafp_001280c8_op(R2LeafPObjU *self, R2LeafPObjU *other, R2LeafPObjU *third);
u8* r2_leafp_00128890_op(R2LeafPObjT *self);
u8* r2_leafp_001288c8_op(R2LeafPObjT *self);
void r2_leafp_00128d18_store_undefined1_0x126(R2LeafPObjV *self, R2LeafPObjV *other, R2LeafPObjV *third);
void r2_leafp_00128e18_op(u32 value, R2LeafPObjV *self, R2LeafPObjJ *other);
void r2_leafp_00128e74_store_undefined1_0x129(R2LeafPObjJ *self, R2LeafPObjJ *other, R2LeafPObjV *third);
void r2_leafp_00128f40_op(u32 value, R2LeafPObjJ *self, R2LeafPObjV *other);
void r2_leafp_00128f9c_op(u32 value, R2LeafPObjJ *self, R2LeafPObjW *other);
void r2_leafp_00129108_op(u32 value, R2LeafPObjJ *self, R2LeafPObjW *other);
void r2_leafp_00129164_op(u32 value, R2LeafPObjJ *self, R2LeafPObjW *other);
void r2_leafp_001293e0_op(u32 value, R2LeafPObjJ *self, R2LeafPObjU *other);
void r2_leafp_0012947c_op(u32 value, R2LeafPObjJ *self, R2LeafPObjU *other);
void r2_leafp_00129520_op(u32 value, R2LeafPObjJ *self, R2LeafPObjU *other);
void r2_leafp_001295ec_op(u32 value, R2LeafPObjJ *self, R2LeafPObjW *other);
void r2_leafp_00129648_op(u32 value, R2LeafPObjJ *self, R2LeafPObjW *other);
void r2_leafp_001296a4_op(u32 value, R2LeafPObjJ *self, R2LeafPObjW *other);
void r2_leafp_0012971c_store_undefined1_0x15d(R2LeafPObjJ *self, R2LeafPObjJ *other, R2LeafPObjJ *third);
void r2_leafp_00129d3c_op(u32 value, R2LeafPObjU *self, R2LeafPObjU *other, R2LeafPObjU *third);
u64 r2_leafp_0012c0b0_op(u32 value);
u64 r2_leafp_0012e558_op(R2LeafPObjX *self);

struct R2LeafpSelector_000b2600 {
    u8 first;
    u8 second;
};
struct R2LeafpSource_000f53ec {
    u8 pad_0[0x24];
    u32 f_24;
    u32 f_28;
};
struct R2LeafpOut_000f53ec {
    u32 f_0;
    u32 f_4;
};
#endif
