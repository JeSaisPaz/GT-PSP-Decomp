/* GT PSP EBOOT (EU UCES01245 v2.00) - Range 4u g helpers. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef GT_R7U_G_H
#define GT_R7U_G_H
#include "../include/gt_types.h"
#include "../include/gt_fpu.h"

typedef void (*R4uCode)(void);

typedef struct R4uObj_001376ec_object2 {
    u32 f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
} R4uObj_001376ec_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_001376ec_object2, f_0) == 0x0, "R4uObj_001376ec_object2.f_0");
_Static_assert(offsetof(R4uObj_001376ec_object2, f_8) == 0x8, "R4uObj_001376ec_object2.f_8");
#endif

typedef struct R4uObj_001376ec_tmp2 {
    u8 pad_0[1856];
    float f_740;
    u8 pad_744[4];
    s8 f_748;
    u8 f_749;
} R4uObj_001376ec_tmp2;

_Static_assert(offsetof(R4uObj_001376ec_tmp2, f_740) == 0x740, "R4uObj_001376ec_tmp2.f_740");
_Static_assert(offsetof(R4uObj_001376ec_tmp2, f_748) == 0x748, "R4uObj_001376ec_tmp2.f_748");
_Static_assert(offsetof(R4uObj_001376ec_tmp2, f_749) == 0x749, "R4uObj_001376ec_tmp2.f_749");

typedef struct R4uObj_00137cdc_value {
    u8 pad_0[52];
    float f_34;
    u8 pad_38[28];
    float f_54;
} R4uObj_00137cdc_value;

_Static_assert(offsetof(R4uObj_00137cdc_value, f_34) == 0x34, "R4uObj_00137cdc_value.f_34");
_Static_assert(offsetof(R4uObj_00137cdc_value, f_54) == 0x54, "R4uObj_00137cdc_value.f_54");

typedef struct R4uObj_00137cdc_object2 {
    float f_0;
} R4uObj_00137cdc_object2;

_Static_assert(offsetof(R4uObj_00137cdc_object2, f_0) == 0x0, "R4uObj_00137cdc_object2.f_0");

typedef struct R4uObj_00137cdc_object3 {
    float f_0;
} R4uObj_00137cdc_object3;

_Static_assert(offsetof(R4uObj_00137cdc_object3, f_0) == 0x0, "R4uObj_00137cdc_object3.f_0");

typedef struct R4uObj_001386a8_object {
    float f_0;
} R4uObj_001386a8_object;

_Static_assert(offsetof(R4uObj_001386a8_object, f_0) == 0x0, "R4uObj_001386a8_object.f_0");

typedef struct R4uObj_001386a8_object3 {
    float f_0;
} R4uObj_001386a8_object3;

_Static_assert(offsetof(R4uObj_001386a8_object3, f_0) == 0x0, "R4uObj_001386a8_object3.f_0");

typedef struct R4uObj_0013c218_value {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
} R4uObj_0013c218_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0013c218_value, f_8) == 0x8, "R4uObj_0013c218_value.f_8");
#endif

typedef struct R4uObj_0013c218_tmp {
    u8 pad_0[3];
    s8 f_3;
    u8 f_4;
} R4uObj_0013c218_tmp;

_Static_assert(offsetof(R4uObj_0013c218_tmp, f_3) == 0x3, "R4uObj_0013c218_tmp.f_3");
_Static_assert(offsetof(R4uObj_0013c218_tmp, f_4) == 0x4, "R4uObj_0013c218_tmp.f_4");

typedef struct R4uObj_0013c218_value2 {
    u8 pad_0[1];
    u8 f_1;
    u8 pad_2[9];
    s8 f_b;
} R4uObj_0013c218_value2;

_Static_assert(offsetof(R4uObj_0013c218_value2, f_1) == 0x1, "R4uObj_0013c218_value2.f_1");
_Static_assert(offsetof(R4uObj_0013c218_value2, f_b) == 0xb, "R4uObj_0013c218_value2.f_b");

typedef struct R4uObj_0013c52c_value2 {
    u8 pad_0[4];
    s8 f_4;
    u8 pad_5[8];
    u8 f_d;
} R4uObj_0013c52c_value2;

_Static_assert(offsetof(R4uObj_0013c52c_value2, f_4) == 0x4, "R4uObj_0013c52c_value2.f_4");
_Static_assert(offsetof(R4uObj_0013c52c_value2, f_d) == 0xd, "R4uObj_0013c52c_value2.f_d");

typedef struct R4uObj_0013c52c_value {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
} R4uObj_0013c52c_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0013c52c_value, f_8) == 0x8, "R4uObj_0013c52c_value.f_8");
#endif

typedef struct R4uObj_0013c52c_tmp2 {
    u8 pad_0[11];
    u8 f_b;
} R4uObj_0013c52c_tmp2;

_Static_assert(offsetof(R4uObj_0013c52c_tmp2, f_b) == 0xb, "R4uObj_0013c52c_tmp2.f_b");

typedef struct R4uObj_0013d510_value {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R4uObj_0013d510_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0013d510_value, f_8) == 0x8, "R4uObj_0013d510_value.f_8");
_Static_assert(offsetof(R4uObj_0013d510_value, f_c) == 0xc, "R4uObj_0013d510_value.f_c");
#endif

typedef struct R4uObj_0013d510_tmp {
    u8 pad_0[12];
    u8 f_c;
    u8 f_d;
    u8 pad_e[1];
    u8 f_f;
    u8 pad_10[1384];
    u8 f_578;
    u8 pad_579[63];
    u32 f_5b8;
    u32 f_5bc;
    u8 f_5c0;
    u8 pad_5c1[220];
    u8 f_69d;
    u8 f_69e;
} R4uObj_0013d510_tmp;

_Static_assert(offsetof(R4uObj_0013d510_tmp, f_c) == 0xc, "R4uObj_0013d510_tmp.f_c");
_Static_assert(offsetof(R4uObj_0013d510_tmp, f_d) == 0xd, "R4uObj_0013d510_tmp.f_d");
_Static_assert(offsetof(R4uObj_0013d510_tmp, f_f) == 0xf, "R4uObj_0013d510_tmp.f_f");
_Static_assert(offsetof(R4uObj_0013d510_tmp, f_578) == 0x578, "R4uObj_0013d510_tmp.f_578");
_Static_assert(offsetof(R4uObj_0013d510_tmp, f_5b8) == 0x5b8, "R4uObj_0013d510_tmp.f_5b8");
_Static_assert(offsetof(R4uObj_0013d510_tmp, f_5bc) == 0x5bc, "R4uObj_0013d510_tmp.f_5bc");
_Static_assert(offsetof(R4uObj_0013d510_tmp, f_5c0) == 0x5c0, "R4uObj_0013d510_tmp.f_5c0");
_Static_assert(offsetof(R4uObj_0013d510_tmp, f_69d) == 0x69d, "R4uObj_0013d510_tmp.f_69d");
_Static_assert(offsetof(R4uObj_0013d510_tmp, f_69e) == 0x69e, "R4uObj_0013d510_tmp.f_69e");

typedef struct R4uObj_0013d510_tmp2 {
    u8 pad_0[82];
    s8 f_52;
    u8 pad_53[5149];
    float f_1470;
    u32 f_1474;
} R4uObj_0013d510_tmp2;

_Static_assert(offsetof(R4uObj_0013d510_tmp2, f_52) == 0x52, "R4uObj_0013d510_tmp2.f_52");
_Static_assert(offsetof(R4uObj_0013d510_tmp2, f_1470) == 0x1470, "R4uObj_0013d510_tmp2.f_1470");
_Static_assert(offsetof(R4uObj_0013d510_tmp2, f_1474) == 0x1474, "R4uObj_0013d510_tmp2.f_1474");

typedef struct R4uObj_0013d784_object7 {
    float f_0;
} R4uObj_0013d784_object7;

_Static_assert(offsetof(R4uObj_0013d784_object7, f_0) == 0x0, "R4uObj_0013d784_object7.f_0");

typedef struct R4uObj_0013d784_object6 {
    float f_0;
} R4uObj_0013d784_object6;

_Static_assert(offsetof(R4uObj_0013d784_object6, f_0) == 0x0, "R4uObj_0013d784_object6.f_0");

typedef struct R4uObj_0013d784_object5 {
    float f_0;
} R4uObj_0013d784_object5;

_Static_assert(offsetof(R4uObj_0013d784_object5, f_0) == 0x0, "R4uObj_0013d784_object5.f_0");

typedef struct R4uObj_00141db0_value {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
} R4uObj_00141db0_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00141db0_value, f_8) == 0x8, "R4uObj_00141db0_value.f_8");
#endif

typedef struct R4uObj_00141db0_tmp {
    u8 pad_0[1720];
    float f_6b8;
    u8 pad_6bc[88];
    float f_714;
    float f_718;
    float f_71c;
    float f_720;
} R4uObj_00141db0_tmp;

_Static_assert(offsetof(R4uObj_00141db0_tmp, f_6b8) == 0x6b8, "R4uObj_00141db0_tmp.f_6b8");
_Static_assert(offsetof(R4uObj_00141db0_tmp, f_714) == 0x714, "R4uObj_00141db0_tmp.f_714");
_Static_assert(offsetof(R4uObj_00141db0_tmp, f_718) == 0x718, "R4uObj_00141db0_tmp.f_718");
_Static_assert(offsetof(R4uObj_00141db0_tmp, f_71c) == 0x71c, "R4uObj_00141db0_tmp.f_71c");
_Static_assert(offsetof(R4uObj_00141db0_tmp, f_720) == 0x720, "R4uObj_00141db0_tmp.f_720");

typedef struct R4uObj_00142c70_tmp {
    u8 pad_0[40];
    u32 f_28;
    float f_2c;
    float f_30;
    u8 pad_34[60];
    float f_70;
} R4uObj_00142c70_tmp;

_Static_assert(offsetof(R4uObj_00142c70_tmp, f_28) == 0x28, "R4uObj_00142c70_tmp.f_28");
_Static_assert(offsetof(R4uObj_00142c70_tmp, f_2c) == 0x2c, "R4uObj_00142c70_tmp.f_2c");
_Static_assert(offsetof(R4uObj_00142c70_tmp, f_30) == 0x30, "R4uObj_00142c70_tmp.f_30");
_Static_assert(offsetof(R4uObj_00142c70_tmp, f_70) == 0x70, "R4uObj_00142c70_tmp.f_70");

typedef struct R4uObj_00143918_value {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
} R4uObj_00143918_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00143918_value, f_8) == 0x8, "R4uObj_00143918_value.f_8");
#endif

typedef struct R4uObj_00143918_tmp {
    u8 pad_0[52];
    float f_34;
} R4uObj_00143918_tmp;

_Static_assert(offsetof(R4uObj_00143918_tmp, f_34) == 0x34, "R4uObj_00143918_tmp.f_34");

typedef struct R4uObj_00143918_object2 {
    float f_0;
} R4uObj_00143918_object2;

_Static_assert(offsetof(R4uObj_00143918_object2, f_0) == 0x0, "R4uObj_00143918_object2.f_0");

typedef struct R4uObj_00143918_tmp3 {
    u8 pad_0[1524];
    float f_5f4;
} R4uObj_00143918_tmp3;

_Static_assert(offsetof(R4uObj_00143918_tmp3, f_5f4) == 0x5f4, "R4uObj_00143918_tmp3.f_5f4");

typedef struct R4uObj_0014601c_value {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    s32 f_c;
} R4uObj_0014601c_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0014601c_value, f_8) == 0x8, "R4uObj_0014601c_value.f_8");
_Static_assert(offsetof(R4uObj_0014601c_value, f_c) == 0xc, "R4uObj_0014601c_value.f_c");
#endif

typedef struct R4uObj_0014601c_tmp3 {
    u8 pad_0[1296];
    s8 f_510;
    u8 pad_511[35];
    float f_534;
    u8 pad_538[192];
    s8 f_5f8;
    u8 f_5f9;
    u8 pad_5fa[202];
    float f_6c4;
} R4uObj_0014601c_tmp3;

_Static_assert(offsetof(R4uObj_0014601c_tmp3, f_510) == 0x510, "R4uObj_0014601c_tmp3.f_510");
_Static_assert(offsetof(R4uObj_0014601c_tmp3, f_534) == 0x534, "R4uObj_0014601c_tmp3.f_534");
_Static_assert(offsetof(R4uObj_0014601c_tmp3, f_5f8) == 0x5f8, "R4uObj_0014601c_tmp3.f_5f8");
_Static_assert(offsetof(R4uObj_0014601c_tmp3, f_5f9) == 0x5f9, "R4uObj_0014601c_tmp3.f_5f9");
_Static_assert(offsetof(R4uObj_0014601c_tmp3, f_6c4) == 0x6c4, "R4uObj_0014601c_tmp3.f_6c4");

typedef struct R4uObj_00149cf8_value {
    u8 pad_0[8];
    s32 f_8;
} R4uObj_00149cf8_value;

_Static_assert(offsetof(R4uObj_00149cf8_value, f_8) == 0x8, "R4uObj_00149cf8_value.f_8");

typedef struct R4uObj_00149cf8_tmp {
    u8 pad_0[4];
    s32 f_4;
    u8 pad_8[4];
    u32 f_c;
} R4uObj_00149cf8_tmp;

_Static_assert(offsetof(R4uObj_00149cf8_tmp, f_4) == 0x4, "R4uObj_00149cf8_tmp.f_4");
_Static_assert(offsetof(R4uObj_00149cf8_tmp, f_c) == 0xc, "R4uObj_00149cf8_tmp.f_c");

typedef struct R4uObj_0014b5d0_value {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R4uObj_0014b5d0_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0014b5d0_value, f_8) == 0x8, "R4uObj_0014b5d0_value.f_8");
_Static_assert(offsetof(R4uObj_0014b5d0_value, f_c) == 0xc, "R4uObj_0014b5d0_value.f_c");
#endif

typedef struct R4uObj_0014b5d0_tmp2 {
    u8 pad_0[1340];
    float f_53c;
} R4uObj_0014b5d0_tmp2;

_Static_assert(offsetof(R4uObj_0014b5d0_tmp2, f_53c) == 0x53c, "R4uObj_0014b5d0_tmp2.f_53c");

typedef struct R4uObj_0014d304_object3 {
    float f_0;
} R4uObj_0014d304_object3;

_Static_assert(offsetof(R4uObj_0014d304_object3, f_0) == 0x0, "R4uObj_0014d304_object3.f_0");

typedef struct R4uObj_0014ea5c_value {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
} R4uObj_0014ea5c_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0014ea5c_value, f_8) == 0x8, "R4uObj_0014ea5c_value.f_8");
#endif

typedef struct R4uObj_0014ea5c_tmp2 {
    u8 pad_0[1280];
    u16 f_500;
    u16 f_502;
    u8 pad_504[6];
    u8 f_50a;
    u8 pad_50b[3];
    u8 f_50e;
    u8 f_50f;
    u8 f_510;
    u8 pad_511[1];
    u8 f_512;
    u8 pad_513[5];
    float f_518;
    u32 f_51c;
    u32 f_520;
    u8 pad_524[12];
    u32 f_530;
    u32 f_534;
    u32 f_538;
    u32 f_53c;
    u8 pad_540[32];
    u32 f_560;
} R4uObj_0014ea5c_tmp2;

_Static_assert(offsetof(R4uObj_0014ea5c_tmp2, f_500) == 0x500, "R4uObj_0014ea5c_tmp2.f_500");
_Static_assert(offsetof(R4uObj_0014ea5c_tmp2, f_502) == 0x502, "R4uObj_0014ea5c_tmp2.f_502");
_Static_assert(offsetof(R4uObj_0014ea5c_tmp2, f_50a) == 0x50a, "R4uObj_0014ea5c_tmp2.f_50a");
_Static_assert(offsetof(R4uObj_0014ea5c_tmp2, f_50e) == 0x50e, "R4uObj_0014ea5c_tmp2.f_50e");
_Static_assert(offsetof(R4uObj_0014ea5c_tmp2, f_50f) == 0x50f, "R4uObj_0014ea5c_tmp2.f_50f");
_Static_assert(offsetof(R4uObj_0014ea5c_tmp2, f_510) == 0x510, "R4uObj_0014ea5c_tmp2.f_510");
_Static_assert(offsetof(R4uObj_0014ea5c_tmp2, f_512) == 0x512, "R4uObj_0014ea5c_tmp2.f_512");
_Static_assert(offsetof(R4uObj_0014ea5c_tmp2, f_518) == 0x518, "R4uObj_0014ea5c_tmp2.f_518");
_Static_assert(offsetof(R4uObj_0014ea5c_tmp2, f_51c) == 0x51c, "R4uObj_0014ea5c_tmp2.f_51c");
_Static_assert(offsetof(R4uObj_0014ea5c_tmp2, f_520) == 0x520, "R4uObj_0014ea5c_tmp2.f_520");
_Static_assert(offsetof(R4uObj_0014ea5c_tmp2, f_530) == 0x530, "R4uObj_0014ea5c_tmp2.f_530");
_Static_assert(offsetof(R4uObj_0014ea5c_tmp2, f_534) == 0x534, "R4uObj_0014ea5c_tmp2.f_534");
_Static_assert(offsetof(R4uObj_0014ea5c_tmp2, f_538) == 0x538, "R4uObj_0014ea5c_tmp2.f_538");
_Static_assert(offsetof(R4uObj_0014ea5c_tmp2, f_53c) == 0x53c, "R4uObj_0014ea5c_tmp2.f_53c");
_Static_assert(offsetof(R4uObj_0014ea5c_tmp2, f_560) == 0x560, "R4uObj_0014ea5c_tmp2.f_560");

typedef struct R4uObj_0014ea5c_object2 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
} R4uObj_0014ea5c_object2;

_Static_assert(offsetof(R4uObj_0014ea5c_object2, f_0) == 0x0, "R4uObj_0014ea5c_object2.f_0");
_Static_assert(offsetof(R4uObj_0014ea5c_object2, f_4) == 0x4, "R4uObj_0014ea5c_object2.f_4");
_Static_assert(offsetof(R4uObj_0014ea5c_object2, f_8) == 0x8, "R4uObj_0014ea5c_object2.f_8");
_Static_assert(offsetof(R4uObj_0014ea5c_object2, f_c) == 0xc, "R4uObj_0014ea5c_object2.f_c");
_Static_assert(offsetof(R4uObj_0014ea5c_object2, f_10) == 0x10, "R4uObj_0014ea5c_object2.f_10");

typedef struct R4uObj_00150ff8_value {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    s32 f_c;
} R4uObj_00150ff8_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00150ff8_value, f_8) == 0x8, "R4uObj_00150ff8_value.f_8");
_Static_assert(offsetof(R4uObj_00150ff8_value, f_c) == 0xc, "R4uObj_00150ff8_value.f_c");
#endif

typedef struct R4uObj_00150ff8_tmp {
    u8 pad_0[52];
    float f_34;
    u8 pad_38[76];
    float f_84;
    u8 pad_88[36];
    float f_ac;
} R4uObj_00150ff8_tmp;

_Static_assert(offsetof(R4uObj_00150ff8_tmp, f_34) == 0x34, "R4uObj_00150ff8_tmp.f_34");
_Static_assert(offsetof(R4uObj_00150ff8_tmp, f_84) == 0x84, "R4uObj_00150ff8_tmp.f_84");
_Static_assert(offsetof(R4uObj_00150ff8_tmp, f_ac) == 0xac, "R4uObj_00150ff8_tmp.f_ac");

typedef struct R4uObj_00150ff8_tmp2 {
    u8 pad_0[792];
    float f_318;
    u8 pad_31c[4228];
    float f_13a0;
} R4uObj_00150ff8_tmp2;

_Static_assert(offsetof(R4uObj_00150ff8_tmp2, f_318) == 0x318, "R4uObj_00150ff8_tmp2.f_318");
_Static_assert(offsetof(R4uObj_00150ff8_tmp2, f_13a0) == 0x13a0, "R4uObj_00150ff8_tmp2.f_13a0");

typedef struct R4uObj_00150ff8_tmp5 {
    u8 pad_0[1336];
    float f_538;
} R4uObj_00150ff8_tmp5;

_Static_assert(offsetof(R4uObj_00150ff8_tmp5, f_538) == 0x538, "R4uObj_00150ff8_tmp5.f_538");

typedef struct R4uObj_001551a0_tmp2 {
    u8 pad_0[164];
    s32 f_a4;
    u8 pad_a8[4];
    u32 f_ac;
    s32 f_b0;
    u8 pad_b4[4];
    u32 f_b8;
    s32 f_bc;
    u8 pad_c0[4];
    u32 f_c4;
    s32 f_c8;
} R4uObj_001551a0_tmp2;

_Static_assert(offsetof(R4uObj_001551a0_tmp2, f_a4) == 0xa4, "R4uObj_001551a0_tmp2.f_a4");
_Static_assert(offsetof(R4uObj_001551a0_tmp2, f_ac) == 0xac, "R4uObj_001551a0_tmp2.f_ac");
_Static_assert(offsetof(R4uObj_001551a0_tmp2, f_b0) == 0xb0, "R4uObj_001551a0_tmp2.f_b0");
_Static_assert(offsetof(R4uObj_001551a0_tmp2, f_b8) == 0xb8, "R4uObj_001551a0_tmp2.f_b8");
_Static_assert(offsetof(R4uObj_001551a0_tmp2, f_bc) == 0xbc, "R4uObj_001551a0_tmp2.f_bc");
_Static_assert(offsetof(R4uObj_001551a0_tmp2, f_c4) == 0xc4, "R4uObj_001551a0_tmp2.f_c4");
_Static_assert(offsetof(R4uObj_001551a0_tmp2, f_c8) == 0xc8, "R4uObj_001551a0_tmp2.f_c8");

typedef struct R4uObj_001551a0_object3 {
    u32 f_0;
} R4uObj_001551a0_object3;

_Static_assert(offsetof(R4uObj_001551a0_object3, f_0) == 0x0, "R4uObj_001551a0_object3.f_0");

typedef struct R4uObj_001551a0_object4 {
    s32 f_0;
} R4uObj_001551a0_object4;

_Static_assert(offsetof(R4uObj_001551a0_object4, f_0) == 0x0, "R4uObj_001551a0_object4.f_0");

typedef struct R4uObj_001551a0_object5 {
    u32 f_0;
} R4uObj_001551a0_object5;

_Static_assert(offsetof(R4uObj_001551a0_object5, f_0) == 0x0, "R4uObj_001551a0_object5.f_0");

typedef struct R4uObj_001551a0_object6 {
    s32 f_0;
} R4uObj_001551a0_object6;

_Static_assert(offsetof(R4uObj_001551a0_object6, f_0) == 0x0, "R4uObj_001551a0_object6.f_0");

typedef struct R4uObj_001551a0_object7 {
    u32 f_0;
} R4uObj_001551a0_object7;

_Static_assert(offsetof(R4uObj_001551a0_object7, f_0) == 0x0, "R4uObj_001551a0_object7.f_0");

typedef struct R4uObj_001551a0_object8 {
    s32 f_0;
} R4uObj_001551a0_object8;

_Static_assert(offsetof(R4uObj_001551a0_object8, f_0) == 0x0, "R4uObj_001551a0_object8.f_0");

typedef struct R4uObj_0015ae04_object6 {
    float f_0;
} R4uObj_0015ae04_object6;

_Static_assert(offsetof(R4uObj_0015ae04_object6, f_0) == 0x0, "R4uObj_0015ae04_object6.f_0");

typedef struct R4uObj_0015ae04_object7 {
    float f_0;
} R4uObj_0015ae04_object7;

_Static_assert(offsetof(R4uObj_0015ae04_object7, f_0) == 0x0, "R4uObj_0015ae04_object7.f_0");

typedef struct R4uObj_0015ae04_object8 {
    float f_0;
} R4uObj_0015ae04_object8;

_Static_assert(offsetof(R4uObj_0015ae04_object8, f_0) == 0x0, "R4uObj_0015ae04_object8.f_0");

typedef struct R4uObj_0015ae04_object9 {
    float f_0;
} R4uObj_0015ae04_object9;

_Static_assert(offsetof(R4uObj_0015ae04_object9, f_0) == 0x0, "R4uObj_0015ae04_object9.f_0");

typedef struct R4uObj_0015ae04_object10 {
    u32 f_0;
} R4uObj_0015ae04_object10;

_Static_assert(offsetof(R4uObj_0015ae04_object10, f_0) == 0x0, "R4uObj_0015ae04_object10.f_0");

typedef struct R4uObj_0015ae04_object11 {
    u32 f_0;
} R4uObj_0015ae04_object11;

_Static_assert(offsetof(R4uObj_0015ae04_object11, f_0) == 0x0, "R4uObj_0015ae04_object11.f_0");

typedef struct R4uObj_0015be5c_value {
    u8 pad_0[936];
    float f_3a8;
    float f_3ac;
    float f_3b0;
    float f_3b4;
    float f_3b8;
    float f_3bc;
    float f_3c0;
    float f_3c4;
    float f_3c8;
} R4uObj_0015be5c_value;

_Static_assert(offsetof(R4uObj_0015be5c_value, f_3a8) == 0x3a8, "R4uObj_0015be5c_value.f_3a8");
_Static_assert(offsetof(R4uObj_0015be5c_value, f_3ac) == 0x3ac, "R4uObj_0015be5c_value.f_3ac");
_Static_assert(offsetof(R4uObj_0015be5c_value, f_3b0) == 0x3b0, "R4uObj_0015be5c_value.f_3b0");
_Static_assert(offsetof(R4uObj_0015be5c_value, f_3b4) == 0x3b4, "R4uObj_0015be5c_value.f_3b4");
_Static_assert(offsetof(R4uObj_0015be5c_value, f_3b8) == 0x3b8, "R4uObj_0015be5c_value.f_3b8");
_Static_assert(offsetof(R4uObj_0015be5c_value, f_3bc) == 0x3bc, "R4uObj_0015be5c_value.f_3bc");
_Static_assert(offsetof(R4uObj_0015be5c_value, f_3c0) == 0x3c0, "R4uObj_0015be5c_value.f_3c0");
_Static_assert(offsetof(R4uObj_0015be5c_value, f_3c4) == 0x3c4, "R4uObj_0015be5c_value.f_3c4");
_Static_assert(offsetof(R4uObj_0015be5c_value, f_3c8) == 0x3c8, "R4uObj_0015be5c_value.f_3c8");

typedef struct R4uObj_0015cd4c_tmp {
    u8 pad_0[48];
    float f_30;
    u8 pad_34[196];
    float f_f8;
    float f_fc;
} R4uObj_0015cd4c_tmp;

_Static_assert(offsetof(R4uObj_0015cd4c_tmp, f_30) == 0x30, "R4uObj_0015cd4c_tmp.f_30");
_Static_assert(offsetof(R4uObj_0015cd4c_tmp, f_f8) == 0xf8, "R4uObj_0015cd4c_tmp.f_f8");
_Static_assert(offsetof(R4uObj_0015cd4c_tmp, f_fc) == 0xfc, "R4uObj_0015cd4c_tmp.f_fc");

typedef struct R4uObj_0015d374_object {
    GT_PTR32(void) f_0;
} R4uObj_0015d374_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0015d374_object, f_0) == 0x0, "R4uObj_0015d374_object.f_0");
#endif

typedef struct R4uObj_0015d374_ptr {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    s32 f_8;
} R4uObj_0015d374_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0015d374_ptr, f_0) == 0x0, "R4uObj_0015d374_ptr.f_0");
_Static_assert(offsetof(R4uObj_0015d374_ptr, f_8) == 0x8, "R4uObj_0015d374_ptr.f_8");
#endif

extern float r3g_callee_0013854c(void *);
extern float r3g_callee_00141ef8(void *, s32);
extern float r3g_callee_00143a30(void *);
extern float r3g_callee_0014a87c(float, float, s32, u32, s8);
extern float r3g_callee_0014e550(float);
extern float r3g_callee_0015149c(void *);
extern float r3g_callee_0031acfc(float);
extern float r3g_callee_00345d7c(float);
extern float r3g_callee_00346430(float, float);
extern u32 r3g_callee_0013d06c(float fvalue, float fvalue2, float fvalue3, float fvalue4, void *object5, u32 value6, u32 value7, u32 value8, s32 value9);
extern void r3g_callee_0013e6c4(void *, s32, u32, u32, u32, void *, u32);
extern u32 r3g_callee_00149048(void *);
extern u32 r3g_callee_00149050(s32);
extern u32 r3g_callee_0014be10(float, void *, void *, void *, void *, void *);
extern void r3g_callee_00154b94(void *, s8);
extern void r3g_callee_00159cac(void *, u8);
extern u32 r3g_callee_00330b24(u32);
extern u32 r3g_callee_003dbfd0(void *, void *);
extern u32 r3g_callee_003e00ac(s32, u32, u32);
extern float r3g_data_004da100;
extern float r3g_data_004da104;
extern float r3g_data_004da108;
extern float r3g_data_004da10c;
extern float r3g_data_004da110;
extern float r3g_data_004da114;
extern float r3g_data_004da118;
extern float r3g_data_004da11c;
extern float r3g_data_004da120;
extern float r3g_data_004da124;
extern float r3g_data_004da128;
extern float r3g_data_004da12c;
extern float r3g_data_004eea14;
extern float r3g_data_004eea18;
extern float r3g_data_004eea1c;
extern float r3g_data_004eea20;
extern float r3g_data_004eea24;
extern u32 r3g_data_004eeab0;
extern float r3g_data_004eeea4;
extern float r3g_data_004eeea8;
extern float r3g_data_004eeeac;
extern float r3g_data_004eeeb0;
extern float r3g_data_004eeeb4;
extern float r3g_data_004eeeb8;
extern float r3g_data_004eeebc;
extern float r3g_data_004eeec0;
extern float r3g_data_004eeec4;
extern float r3g_data_004eeec8;
extern float r3g_data_004eeecc;
extern float r3g_data_004eeed0;
extern float r3g_data_004eeed4;
extern float r3g_data_004eeed8;
extern float r3g_data_004eeedc;
extern float r3g_data_004eeee0;
extern float r3g_data_004eeee4;
extern float r3g_data_004eeee8;
extern float r3g_data_004eeeec;
extern float r3g_data_004eeef0;
extern float r3g_data_004eeef4;
extern float r3g_data_004eeef8;
extern float r3g_data_004eeefc;
extern float r3g_data_004eef00;
extern float r3g_data_004eef04;
extern float r3g_data_004eef88;
extern float r3g_data_004eef8c;
extern float r3g_data_004eef90;
extern float r3g_data_004eef94;
extern float r3g_data_004eefec;
extern float r3g_data_004eeff0;
extern u32 r3g_data_004eeff4;
extern u32 r3g_data_004eeff8;
extern u32 r3g_data_004eeffc;
extern u32 r3g_data_004ef000;
extern float r3g_data_004ef004;
extern float r3g_data_004ef008;
extern float r3g_data_004ef00c;
extern float r3g_data_004ef010;
extern float r3g_data_004ef014;
extern float r3g_data_004ef018;
extern float r3g_data_004ef430;
extern float r3g_data_004ef434;
extern float r3g_data_004ef438;
extern float r3g_data_004ef43c;
extern u32 r3g_data_004ef5a0;
extern u32 r3g_data_004ef5a4;
extern float r3g_data_004ef5a8;
extern float r3g_data_004ef5ac;
extern float r3g_data_004ef5b0;
extern u32 r3g_data_004ef5b4;
extern float r3g_data_004ef5b8;
extern float r3g_data_004ef5bc;
extern float r3g_data_004ef5c0;
extern u32 r3g_data_004ef5c4;
extern u32 r3g_data_004ef5c8;
extern u32 r3g_data_004ef5cc;
extern u32 r3g_data_004ef5d0;
extern float r3g_data_004ef5d4;
extern float r3g_data_004ef5d8;
extern u32 r3g_data_004ef5dc;
extern u32 r3g_data_004ef5e0;
extern float r3g_data_004ef5e4;
extern float r3g_data_004ef5e8;
extern u32 r3g_data_0056550c;
extern u8 r3g_callee_00157bc4(void *);
extern u8 r3g_data_004da054;
extern u8 r3g_data_004da055;
extern u8 r3g_data_004da056;
extern u8 r3g_data_004da057;
extern u8 r3g_data_004da058;
extern u8 r3g_data_004da059;
extern u8 r3g_data_004da05a;
extern u8 r3g_data_004da05e;
extern u8 r3g_data_004da05f;
extern u8 r3g_data_004da060;
extern u8 r3g_data_004da061;
extern u8 r3g_data_004da062;
extern u8 r3g_data_004da063;
extern u8 r3g_data_004da064;
extern u8 r3g_data_004da065;
extern u8 r3g_data_004da066;
extern u8 r3g_data_004da067;
extern u8 r3g_data_004da068;
extern u8 r3g_data_004da069;
extern u8 r3g_data_004da06a;
extern u8 r3g_data_004da06b;
extern u8 r3g_data_004da06c;
extern u8 r3g_data_004da06d;
extern u8 r3g_data_004da06e;
extern u8 r3g_data_004da230;
extern u8 r3g_data_004da23e;
extern u8 r3g_data_004da23f;
extern u8 r3g_data_004da240;
extern u8 r3g_data_004da241;
extern u8 r3g_data_004da242;
extern u8 r3g_data_004da243;
extern u8 r3g_data_004da244;
extern u8 r3g_data_004da245;
extern u8 r3g_data_004da246;
extern u8 r3g_data_004da247;
extern u8 r3g_data_004da248;
extern u8 r3g_data_004da249;
extern u8 r3g_data_004da24c;
extern u8 r3g_data_004da2a0;
extern u8 r3g_data_004da2f4;
extern u8 r3g_data_004da3f1;
extern u8 r3g_data_004da3f2;
extern u8 r3g_data_004da3f3;
extern u8 r3g_data_004da3f4;
extern u8 r3g_data_004da3f6;
extern u8 r3g_data_004da3f7;
extern u8 r3g_data_004da400;
extern u8 r3g_data_004da401;
extern u8 r3g_data_004da402;
extern u8 r3g_data_004da405;
extern u8 r3g_data_004da406;
extern u8 r3g_data_004da40c;
extern u8 r3g_data_004da40d;
extern u8 r3g_data_004da410;
extern u8 r3g_data_004da411;
extern u8 r3g_data_004da414;
extern u8 r3g_data_004da415;
extern u8 r3g_data_004da60a;
extern u8 r3g_data_004da60c;
extern u8 r3g_data_004da60e;
extern u8 r3g_data_004da639;
extern u8 r3g_data_004da63a;
extern u8 r3g_data_004da63b;
extern u8 r3g_data_004da669;
extern u8 r3g_data_004da66a;
extern u8 r3g_data_004da66f;
extern u8 r3g_data_004da688;
extern u8 r3g_data_004da689;
extern u8 r3g_data_004da68c;
extern u8 r3g_data_004da6cd;
extern u8 r3g_data_004da6ce;
extern u8 r3g_data_004da6cf;
extern u8 r3g_data_004da6d0;
extern u8 r3g_data_004da6d1;
extern u8 r3g_data_004da6d2;
extern u8 r3g_data_004da6d3;
extern u8 r3g_data_004da6d4;
extern u8 r3g_data_004da6d5;
extern u8 r3g_data_004da6d6;
extern u8 r3g_data_004da6d7;
extern u8 r3g_data_004da6d8;
extern u8 r3g_data_004da6d9;
extern u8 r3g_data_004da6da;
extern u8 r3g_data_004da6db;
extern u8 r3g_data_004da6dc;
extern u8 r3g_data_004da6dd;
extern u8 r3g_data_004da6de;
extern u8 r3g_data_004da6df;
extern u8 r3g_data_004da6e8;
extern u8 r3g_data_004da6e9;
extern u8 r3g_data_004da6ea;
extern u8 r3g_data_004da700;
extern u8 r3g_data_004eef98;
extern u8 r3g_data_004eef9c;
extern u8 r3g_data_004eefac;
extern u8 r3g_data_004eefbc;
extern u8 r3g_data_004eefcc;
extern u8 r3g_data_004eefdc;
extern u8 r3g_data_004ef01c;
extern u8 r3g_data_004ef12c;
extern u8 r3g_data_004ef23c;
extern u8 r3g_data_004ef5f0;
extern u8 r3g_str_0049e298[];
extern void * r3g_callee2_00151300(void *, s32);
extern void * r3g_callee_00140a70(void);
extern void * r3g_callee_00148f40(void *, s32);
extern void * r3g_callee_00148ff8(void *, u32);
extern void * r3g_callee_00151300(s32, s32);
extern void * r3g_callee_00155180(void *, u32);
extern void r3g_callee_00137a0c(void);
extern void r3g_callee_0013aec4(void *);
extern void r3g_callee_0013c218(void *, s32, u8);
extern void r3g_callee_0013c290(void *, s32);
extern void r3g_callee_0013c328(void *, s32, s32);
extern void r3g_callee_0013c52c(void *, void *);
extern void r3g_callee_0013cba8(void *);
extern void r3g_callee_0013cbf8(void *);
extern void r3g_callee_0013dd74(u32, u32, u32, u32);
extern void r3g_callee_0013e548(u32, u32, u32);
extern void r3g_callee_0014019c(void);
extern void r3g_callee_001415e0(void);
extern void r3g_callee_00141654(void *);
extern void r3g_callee_00141664(void *, void *);
extern void r3g_callee_001426a0(void *, s32, s8);
extern void r3g_callee_001441b8(void *);
extern void r3g_callee_00145984(void *, s32);
extern void r3g_callee_00145dc4(void *);
extern void r3g_callee_00148460(void *, s32, s32, u32);
extern void r3g_callee_00148a04(void *, void *, void *);
extern void r3g_callee_0014a678(void);
extern void r3g_callee_0014b438(void);
extern void r3g_callee_0014c77c(u32, void *, void *, u32);
extern u32 r3g_callee_0014d1bc(void *, void *, void *);
extern void r3g_callee_0014d3d8(void);
extern void r3g_callee_0014d944(void *, void *);
extern void r3g_callee_0014df24(u32, u32);
extern void r3g_callee_0014e5d4(void *, u8);
extern void r3g_callee_0014e5ec(void *, s32, u32, u32);
extern void r3g_callee_00150898(void);
extern void r3g_callee_00150aec(void *);
extern void r3g_callee_00150f2c(void);
extern void r3g_callee_0015145c(void *);
extern void r3g_callee_001527b4(float, void *);
extern void r3g_callee_00153148(void *);
extern void r3g_callee_00153478(u32, u32, u32, void *);
extern void r3g_callee_00153b18(void *);
extern void r3g_callee_001542f8(void *);
extern void r3g_callee_00154354(void);
extern void r3g_callee_0015461c(void *);
extern void r3g_callee_0015471c(void);
extern void r3g_callee_001554d8(void);
extern void r3g_callee_00157454(void);
extern void r3g_callee_00157b58(void *, s8);
extern void r3g_callee_0015aef8(void *, void *, s32, s32);
extern void r3g_callee_0015be28(s32);
extern void r3g_callee_0015be5c(s32);
extern void r3g_callee_0015bfbc(void *, void *, float);
extern void r3g_callee_0015ca48(void *, s32, s32);
extern void r3g_callee_00330888(s32);

float fn_str_fn_22_dpppd_00145b04(float fvalue, s32 value2);
float r3g_g_00141f2c(void *object1, u32 value2);
float r3g_g_00143918(R4uObj_00143918_value *value, R4uObj_00143918_object2 *object2);
s32 r3g_g_0014d304(u32 value, void *value2, R4uObj_0014d304_object3 *object3, u8 *object4);
u32 r3g_g_00149cf8(R4uObj_00149cf8_value *value, s32 value2, u32 value3, u32 value4);
u32 r3g_g_001551a0(u32 value, u32 value2, R4uObj_001551a0_object3 *object3, R4uObj_001551a0_object4 *object4, R4uObj_001551a0_object5 *object5, R4uObj_001551a0_object6 *object6, R4uObj_001551a0_object7 *object7, R4uObj_001551a0_object8 *object8);
u32 r3g_g_0015e5e0(s32 value, u32 value2, u32 value3);
void r3g_00140100(void *value, u32 value2, u32 value3, s32 value4);
void r3g_g_001376ec(float fvalue, R4uObj_001376ec_object2 *object2, s32 value3, u8 value4);
void r3g_g_00137cdc(R4uObj_00137cdc_value *value, R4uObj_00137cdc_object2 *object2, R4uObj_00137cdc_object3 *object3);
void r3g_g_001386a8(R4uObj_001386a8_object *object, void *value2, R4uObj_001386a8_object3 *object3, void *value4);
void r3g_g_0013c218(R4uObj_0013c218_value *value, R4uObj_0013c218_value2 *value2, u8 value3);
void r3g_g_0013c52c(R4uObj_0013c52c_value *value, R4uObj_0013c52c_value2 *value2);
void r3g_g_0013c5ac(void *value, u32 value2, u32 value3);
void r3g_g_0013d510(R4uObj_0013d510_value *value, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, float fvalue8, float fvalue9);
void r3g_g_0013d784(float fvalue, float fvalue2, float fvalue3, float fvalue4, R4uObj_0013d784_object5 *object5, R4uObj_0013d784_object6 *object6, R4uObj_0013d784_object7 *object7);
void r3g_g_00140304(void);
void r3g_g_00141db0(R4uObj_00141db0_value *value);
void r3g_g_00142c70(u32 value);
void r3g_g_001435f0(void);
void r3g_g_0014601c(R4uObj_0014601c_value *value);
void r3g_g_00149114(s32 value, void *value2);
void r3g_g_0014a9b4(float value_f, u32 value2, u32 value3);
void r3g_g_0014b5d0(R4uObj_0014b5d0_value *value);
u32 r3g_g_0014d280(u32 value, void *value2);
void r3g_g_0014df24(void);
void r3g_g_0014ea5c(R4uObj_0014ea5c_value *value, R4uObj_0014ea5c_object2 *object2);
void r3g_g_00150ff8(R4uObj_00150ff8_value *value);
void r3g_g_00157454(void);
void r3g_g_0015ae04(float fvalue, float fvalue2, float fvalue3, float fvalue4, float fvalue5, R4uObj_0015ae04_object6 *object6, R4uObj_0015ae04_object7 *object7, R4uObj_0015ae04_object8 *object8, R4uObj_0015ae04_object9 *object9, R4uObj_0015ae04_object10 *object10, R4uObj_0015ae04_object11 *object11);
void r3g_g_0015be28(s32 value);
void r3g_g_0015be5c(R4uObj_0015be5c_value *value);
void r3g_g_0015cd4c(u32 value);
void r3g_g_0015d374(R4uObj_0015d374_object *object, s32 value2);

#endif
