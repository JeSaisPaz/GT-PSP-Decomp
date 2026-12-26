/* GT PSP EBOOT tail operations (Range 2, mechanical stage). */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef R2_TAIL_OPS_H
#define R2_TAIL_OPS_H

#include "../include/gt_types.h"
typedef struct R2TailPoly R2TailPoly;
typedef struct R2TailObj_000ba160 R2TailObj_000ba160;
typedef struct R2TailObj_000c7bc8 R2TailObj_000c7bc8;
typedef struct R2TailObj_000d4154 R2TailObj_000d4154;
typedef struct R2TailSortRec_000ef60c R2TailSortRec_000ef60c;
typedef struct GenObj_tailfin_arg0_d76d96 GenObj_tailfin_arg0_d76d96;
typedef struct GenObj_tailfin_000a4710_tmp GenObj_tailfin_000a4710_tmp;
typedef struct GenObj_tailfin_GenObjNest_000a4710_1 GenObj_tailfin_GenObjNest_000a4710_1;
typedef struct GenObj_tailfin_arg0_7c3ca7 GenObj_tailfin_arg0_7c3ca7;
typedef struct GenObj_tailfin_000a5730_tmp GenObj_tailfin_000a5730_tmp;
typedef struct GenObj_tailfin_GenObjNest_000a5730_1 GenObj_tailfin_GenObjNest_000a5730_1;
typedef struct GenObj_tailfin_000a8d24_tmp4 GenObj_tailfin_000a8d24_tmp4;
typedef struct GenObj_tailfin_000a8d24_tmp2 GenObj_tailfin_000a8d24_tmp2;
typedef struct GenObj_tailfin_arg0_d3ce56 GenObj_tailfin_arg0_d3ce56;
typedef struct GenObj_tailfin_arg0_18d811 GenObj_tailfin_arg0_18d811;
typedef struct GenObj_tailfin_000a9340_tmp GenObj_tailfin_000a9340_tmp;
typedef struct GenObj_tailfin_GenObjNest_000a9340_1 GenObj_tailfin_GenObjNest_000a9340_1;
typedef struct GenObj_tailfin_arg0_5c6261 GenObj_tailfin_arg0_5c6261;
typedef struct GenObj_tailfin_arg1_ece6aa GenObj_tailfin_arg1_ece6aa;
typedef struct GenObj_tailfin_000b0f3c_tmp3 GenObj_tailfin_000b0f3c_tmp3;
typedef struct GenObj_tailfin_000b0f3c_tmp GenObj_tailfin_000b0f3c_tmp;
typedef struct GenObj_tailfin_GenObjNest_000b0f3c_1 GenObj_tailfin_GenObjNest_000b0f3c_1;
typedef struct GenObj_tailfin_arg1_122478 GenObj_tailfin_arg1_122478;
typedef struct GenObj_tailfin_000b323c_tmp7 GenObj_tailfin_000b323c_tmp7;
typedef struct GenObj_tailfin_arg1_41449e GenObj_tailfin_arg1_41449e;
typedef struct GenObj_tailfin_arg0_86d5ca GenObj_tailfin_arg0_86d5ca;
typedef struct GenObj_tailfin_GenObjNest_000b6534_1 GenObj_tailfin_GenObjNest_000b6534_1;
typedef struct GenObj_tailfin_arg3_75694b GenObj_tailfin_arg3_75694b;
typedef struct GenObj_tailfin_arg4_0b142c GenObj_tailfin_arg4_0b142c;
typedef struct GenObj_tailfin_arg0_ffbdc4 GenObj_tailfin_arg0_ffbdc4;
typedef struct GenObj_tailfin_arg2_c13b66 GenObj_tailfin_arg2_c13b66;
typedef struct GenObj_tailfin_arg1_683bba GenObj_tailfin_arg1_683bba;
typedef struct GenObj_tailfin_000b7cf8_tmp GenObj_tailfin_000b7cf8_tmp;
typedef struct GenObj_tailfin_arg1_855b81 GenObj_tailfin_arg1_855b81;
typedef struct GenObj_tailfin_GenObjNest_000b7cf8_1 GenObj_tailfin_GenObjNest_000b7cf8_1;
typedef struct GenObj_tailfin_000b7d58_tmp GenObj_tailfin_000b7d58_tmp;
typedef struct GenObj_tailfin_arg1_35d3f7 GenObj_tailfin_arg1_35d3f7;
typedef struct GenObj_tailfin_GenObjNest_000b7d58_1 GenObj_tailfin_GenObjNest_000b7d58_1;
typedef struct GenObj_tailfin_arg0_bd7058 GenObj_tailfin_arg0_bd7058;
typedef struct GenObj_tailfin_000b8c9c_tmp3 GenObj_tailfin_000b8c9c_tmp3;
typedef struct GenObj_tailfin_000b8c9c_tmp GenObj_tailfin_000b8c9c_tmp;
typedef struct GenObj_tailfin_GenObjNest_000b8c9c_2 GenObj_tailfin_GenObjNest_000b8c9c_2;
typedef struct GenObj_tailfin_arg2_40ac7e GenObj_tailfin_arg2_40ac7e;
typedef struct GenObj_tailfin_arg3_fb038d GenObj_tailfin_arg3_fb038d;
typedef struct GenObj_tailfin_000b9288_tmp2 GenObj_tailfin_000b9288_tmp2;
typedef struct GenObj_tailfin_000b9288_tmp GenObj_tailfin_000b9288_tmp;
typedef struct GenObj_tailfin_arg5_92cdaf GenObj_tailfin_arg5_92cdaf;
typedef struct GenObj_tailfin_arg4_dc4913 GenObj_tailfin_arg4_dc4913;
typedef struct GenObj_tailfin_GenObjNest_000b9288_1 GenObj_tailfin_GenObjNest_000b9288_1;
typedef struct GenObj_tailfin_arg0_b00ad3 GenObj_tailfin_arg0_b00ad3;
typedef struct GenObj_tailfin_000bba4c_tmp3 GenObj_tailfin_000bba4c_tmp3;
typedef struct GenObj_tailfin_000bba4c_tmp4 GenObj_tailfin_000bba4c_tmp4;
typedef struct GenObj_tailfin_000bba4c_tmp2 GenObj_tailfin_000bba4c_tmp2;
typedef struct GenObj_tailfin_GenObjNest_000bba4c_1 GenObj_tailfin_GenObjNest_000bba4c_1;
typedef struct GenObj_tailfin_GenObjNest_000bba4c_2 GenObj_tailfin_GenObjNest_000bba4c_2;
typedef struct GenObj_tailfin_GenObjNest_000bba4c_3 GenObj_tailfin_GenObjNest_000bba4c_3;
typedef struct GenObj_tailfin_000c12a0_tmp GenObj_tailfin_000c12a0_tmp;
typedef struct GenObj_tailfin_000c1324_tmp GenObj_tailfin_000c1324_tmp;
typedef struct GenObj_tailfin_arg0_682b06 GenObj_tailfin_arg0_682b06;
typedef struct GenObj_tailfin_000c2b34_tmp GenObj_tailfin_000c2b34_tmp;
typedef struct GenObj_tailfin_arg3_ddcd27 GenObj_tailfin_arg3_ddcd27;
typedef struct GenObj_tailfin_arg0_8d8667 GenObj_tailfin_arg0_8d8667;
typedef struct GenObj_tailfin_000c5c08_ptr GenObj_tailfin_000c5c08_ptr;
typedef struct GenObj_tailfin_arg0_feefd5 GenObj_tailfin_arg0_feefd5;
typedef struct GenObj_tailfin_000c5f48_tmp GenObj_tailfin_000c5f48_tmp;
typedef struct GenObj_tailfin_GenObjNest_000c5f48_1 GenObj_tailfin_GenObjNest_000c5f48_1;
typedef struct GenObj_tailfin_arg0_b8b7c8 GenObj_tailfin_arg0_b8b7c8;
typedef struct GenObj_tailfin_000cbdc8_tmp GenObj_tailfin_000cbdc8_tmp;
typedef struct GenObj_tailfin_GenObjNest_000cbdc8_1 GenObj_tailfin_GenObjNest_000cbdc8_1;
typedef struct GenObj_tailfin_arg0_06692d GenObj_tailfin_arg0_06692d;
typedef struct GenObj_tailfin_000cd2ac_tmp GenObj_tailfin_000cd2ac_tmp;
typedef struct GenObj_tailfin_000cd2ac_tmp2 GenObj_tailfin_000cd2ac_tmp2;
typedef struct GenObj_tailfin_000d1588_ptr GenObj_tailfin_000d1588_ptr;
typedef struct GenObj_tailfin_000d1588_ptr2 GenObj_tailfin_000d1588_ptr2;
typedef struct GenObj_tailfin_000d2c00_tmp GenObj_tailfin_000d2c00_tmp;
typedef struct GenObj_tailfin_arg0_c70704 GenObj_tailfin_arg0_c70704;
typedef struct GenObj_tailfin_000d3560_tmp GenObj_tailfin_000d3560_tmp;
typedef struct GenObj_tailfin_000db180_tmp2 GenObj_tailfin_000db180_tmp2;
typedef struct GenObj_tailfin_arg0_3d2198 GenObj_tailfin_arg0_3d2198;
typedef struct GenObj_tailfin_000db324_tmp GenObj_tailfin_000db324_tmp;
typedef struct GenObj_tailfin_GenObjNest_000db324_1 GenObj_tailfin_GenObjNest_000db324_1;
typedef struct GenObj_tailfin_arg0_e3618a GenObj_tailfin_arg0_e3618a;
typedef struct GenObj_tailfin_000ec064_tmp4 GenObj_tailfin_000ec064_tmp4;
typedef struct GenObj_tailfin_GenObjNest_000ec064_1 GenObj_tailfin_GenObjNest_000ec064_1;
typedef struct GenObj_tailfin_arg0_8ac362 GenObj_tailfin_arg0_8ac362;
typedef struct GenObj_tailfin_arg1_31e67e GenObj_tailfin_arg1_31e67e;
typedef struct GenObj_tailfin_000ec24c_ptr GenObj_tailfin_000ec24c_ptr;
typedef struct GenObj_tailfin_000ec24c_ptr2 GenObj_tailfin_000ec24c_ptr2;
typedef struct GenObj_tailfin_GenObjNest_000ec24c_1 GenObj_tailfin_GenObjNest_000ec24c_1;
typedef struct GenObj_tailfin_arg0_000904 GenObj_tailfin_arg0_000904;
typedef struct GenObj_tailfin_GenObjNest_000ec534_1 GenObj_tailfin_GenObjNest_000ec534_1;
typedef struct GenObj_tailfin_arg0_5c3159 GenObj_tailfin_arg0_5c3159;
typedef struct GenObj_tailfin_GenObjNest_000ed9dc_1 GenObj_tailfin_GenObjNest_000ed9dc_1;
struct GenObj_tailfin_arg0_d76d96 {
    u8 pad_0[4];
    union __attribute__((packed)) {
        u32 f_4;
        GT_PTR32(void) f_4_ptr;
    };
    union __attribute__((packed)) {
        u32 f_8;
        GT_PTR32(void) f_8_ptr;
    };
    float f_c;
    float f_10;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tailfin_arg0_d76d96, f_4) == 0x4, "GenObj_tailfin_arg0_d76d96.f_4");
_Static_assert(offsetof(GenObj_tailfin_arg0_d76d96, f_8) == 0x8, "GenObj_tailfin_arg0_d76d96.f_8");
_Static_assert(offsetof(GenObj_tailfin_arg0_d76d96, f_c) == 0xc, "GenObj_tailfin_arg0_d76d96.f_c");
_Static_assert(offsetof(GenObj_tailfin_arg0_d76d96, f_10) == 0x10, "GenObj_tailfin_arg0_d76d96.f_10");
#endif
struct GenObj_tailfin_000a4710_tmp {
    u8 pad_0[52];
    u32 f_34;
    u32 f_38;
    u32 f_3c;
    u32 f_40;
};
_Static_assert(offsetof(GenObj_tailfin_000a4710_tmp, f_34) == 0x34, "GenObj_tailfin_000a4710_tmp.f_34");
_Static_assert(offsetof(GenObj_tailfin_000a4710_tmp, f_38) == 0x38, "GenObj_tailfin_000a4710_tmp.f_38");
_Static_assert(offsetof(GenObj_tailfin_000a4710_tmp, f_3c) == 0x3c, "GenObj_tailfin_000a4710_tmp.f_3c");
_Static_assert(offsetof(GenObj_tailfin_000a4710_tmp, f_40) == 0x40, "GenObj_tailfin_000a4710_tmp.f_40");
struct GenObj_tailfin_GenObjNest_000a4710_1 {
    u32 f_0;
};
_Static_assert(offsetof(GenObj_tailfin_GenObjNest_000a4710_1, f_0) == 0x0, "GenObj_tailfin_GenObjNest_000a4710_1.f_0");
struct GenObj_tailfin_arg0_7c3ca7 {
    u8 pad_0[4];
    u32 f_4;
    GT_PTR32(GenObj_tailfin_GenObjNest_000a5730_1) f_8;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tailfin_arg0_7c3ca7, f_4) == 0x4, "GenObj_tailfin_arg0_7c3ca7.f_4");
_Static_assert(offsetof(GenObj_tailfin_arg0_7c3ca7, f_8) == 0x8, "GenObj_tailfin_arg0_7c3ca7.f_8");
#endif
struct GenObj_tailfin_000a5730_tmp {
    u8 pad_0[12];
    u32 f_c;
    u8 pad_10[68];
    u32 f_54;
};
_Static_assert(offsetof(GenObj_tailfin_000a5730_tmp, f_c) == 0xc, "GenObj_tailfin_000a5730_tmp.f_c");
_Static_assert(offsetof(GenObj_tailfin_000a5730_tmp, f_54) == 0x54, "GenObj_tailfin_000a5730_tmp.f_54");
struct GenObj_tailfin_GenObjNest_000a5730_1 {
    u8 pad_0[12];
    s32 f_c;
};
_Static_assert(offsetof(GenObj_tailfin_GenObjNest_000a5730_1, f_c) == 0xc, "GenObj_tailfin_GenObjNest_000a5730_1.f_c");
struct GenObj_tailfin_000a8d24_tmp4 {
    u8 pad_0[20];
    u32 f_14;
    u32 f_18;
    u8 pad_1c[8];
    u32 f_24;
    u8 pad_28[24];
    GT_PTR32(void) f_40;
    u32 f_44;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tailfin_000a8d24_tmp4, f_14) == 0x14, "GenObj_tailfin_000a8d24_tmp4.f_14");
_Static_assert(offsetof(GenObj_tailfin_000a8d24_tmp4, f_18) == 0x18, "GenObj_tailfin_000a8d24_tmp4.f_18");
_Static_assert(offsetof(GenObj_tailfin_000a8d24_tmp4, f_24) == 0x24, "GenObj_tailfin_000a8d24_tmp4.f_24");
_Static_assert(offsetof(GenObj_tailfin_000a8d24_tmp4, f_40) == 0x40, "GenObj_tailfin_000a8d24_tmp4.f_40");
_Static_assert(offsetof(GenObj_tailfin_000a8d24_tmp4, f_44) == 0x44, "GenObj_tailfin_000a8d24_tmp4.f_44");
#endif
struct GenObj_tailfin_000a8d24_tmp2 {
    u8 pad_0[4];
    u32 f_4;
    u32 f_8;
};
_Static_assert(offsetof(GenObj_tailfin_000a8d24_tmp2, f_4) == 0x4, "GenObj_tailfin_000a8d24_tmp2.f_4");
_Static_assert(offsetof(GenObj_tailfin_000a8d24_tmp2, f_8) == 0x8, "GenObj_tailfin_000a8d24_tmp2.f_8");
struct GenObj_tailfin_arg0_d3ce56 {
    u8 pad_0[60];
    float f_3c;
    float f_40;
    u8 pad_44[48];
    float f_74;
    float f_78;
};
_Static_assert(offsetof(GenObj_tailfin_arg0_d3ce56, f_3c) == 0x3c, "GenObj_tailfin_arg0_d3ce56.f_3c");
_Static_assert(offsetof(GenObj_tailfin_arg0_d3ce56, f_40) == 0x40, "GenObj_tailfin_arg0_d3ce56.f_40");
_Static_assert(offsetof(GenObj_tailfin_arg0_d3ce56, f_74) == 0x74, "GenObj_tailfin_arg0_d3ce56.f_74");
_Static_assert(offsetof(GenObj_tailfin_arg0_d3ce56, f_78) == 0x78, "GenObj_tailfin_arg0_d3ce56.f_78");
struct GenObj_tailfin_arg0_18d811 {
    u8 pad_0[992];
    float f_3e0;
    float f_3e4;
    union __attribute__((packed)) {
        s32 f_3e8;
        u32 f_3e8_u32;
    };
    GT_PTR32(GenObj_tailfin_GenObjNest_000a9340_1) f_3ec;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tailfin_arg0_18d811, f_3e0) == 0x3e0, "GenObj_tailfin_arg0_18d811.f_3e0");
_Static_assert(offsetof(GenObj_tailfin_arg0_18d811, f_3e4) == 0x3e4, "GenObj_tailfin_arg0_18d811.f_3e4");
_Static_assert(offsetof(GenObj_tailfin_arg0_18d811, f_3e8) == 0x3e8, "GenObj_tailfin_arg0_18d811.f_3e8");
_Static_assert(offsetof(GenObj_tailfin_arg0_18d811, f_3ec) == 0x3ec, "GenObj_tailfin_arg0_18d811.f_3ec");
#endif
struct GenObj_tailfin_000a9340_tmp {
    u8 pad_0[4];
    u32 f_4;
    u32 f_8;
};
_Static_assert(offsetof(GenObj_tailfin_000a9340_tmp, f_4) == 0x4, "GenObj_tailfin_000a9340_tmp.f_4");
_Static_assert(offsetof(GenObj_tailfin_000a9340_tmp, f_8) == 0x8, "GenObj_tailfin_000a9340_tmp.f_8");
struct GenObj_tailfin_GenObjNest_000a9340_1 {
    union __attribute__((packed)) {
        float f_0;
        u32 f_0_u32;
    };
    u8 pad_4[4];
    float f_8;
};
_Static_assert(offsetof(GenObj_tailfin_GenObjNest_000a9340_1, f_0) == 0x0, "GenObj_tailfin_GenObjNest_000a9340_1.f_0");
_Static_assert(offsetof(GenObj_tailfin_GenObjNest_000a9340_1, f_8) == 0x8, "GenObj_tailfin_GenObjNest_000a9340_1.f_8");
struct GenObj_tailfin_arg0_5c6261 {
    u8 pad_0[4];
    s32 f_4;
    s32 f_8;
    GT_PTR32(GenObj_tailfin_GenObjNest_000b0f3c_1) f_c;
    union __attribute__((packed)) {
        s32 f_10;
        u32 f_10_u32;
    };
    u32 f_14;
    s32 f_18;
    s32 f_1c;
    s32 f_20;
    u8 pad_24[4];
    GT_PTR32(GenObj_tailfin_000b0f3c_tmp3) f_28;
    s32 f_2c;
    s32 f_30;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tailfin_arg0_5c6261, f_4) == 0x4, "GenObj_tailfin_arg0_5c6261.f_4");
_Static_assert(offsetof(GenObj_tailfin_arg0_5c6261, f_8) == 0x8, "GenObj_tailfin_arg0_5c6261.f_8");
_Static_assert(offsetof(GenObj_tailfin_arg0_5c6261, f_c) == 0xc, "GenObj_tailfin_arg0_5c6261.f_c");
_Static_assert(offsetof(GenObj_tailfin_arg0_5c6261, f_10) == 0x10, "GenObj_tailfin_arg0_5c6261.f_10");
_Static_assert(offsetof(GenObj_tailfin_arg0_5c6261, f_14) == 0x14, "GenObj_tailfin_arg0_5c6261.f_14");
_Static_assert(offsetof(GenObj_tailfin_arg0_5c6261, f_18) == 0x18, "GenObj_tailfin_arg0_5c6261.f_18");
_Static_assert(offsetof(GenObj_tailfin_arg0_5c6261, f_1c) == 0x1c, "GenObj_tailfin_arg0_5c6261.f_1c");
_Static_assert(offsetof(GenObj_tailfin_arg0_5c6261, f_20) == 0x20, "GenObj_tailfin_arg0_5c6261.f_20");
_Static_assert(offsetof(GenObj_tailfin_arg0_5c6261, f_28) == 0x28, "GenObj_tailfin_arg0_5c6261.f_28");
_Static_assert(offsetof(GenObj_tailfin_arg0_5c6261, f_2c) == 0x2c, "GenObj_tailfin_arg0_5c6261.f_2c");
_Static_assert(offsetof(GenObj_tailfin_arg0_5c6261, f_30) == 0x30, "GenObj_tailfin_arg0_5c6261.f_30");
#endif
struct GenObj_tailfin_arg1_ece6aa {
    u8 pad_0[4];
    u32 f_4;
    u32 f_8;
    s32 f_c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tailfin_arg1_ece6aa, f_4) == 0x4, "GenObj_tailfin_arg1_ece6aa.f_4");
_Static_assert(offsetof(GenObj_tailfin_arg1_ece6aa, f_8) == 0x8, "GenObj_tailfin_arg1_ece6aa.f_8");
_Static_assert(offsetof(GenObj_tailfin_arg1_ece6aa, f_c) == 0xc, "GenObj_tailfin_arg1_ece6aa.f_c");
#endif
struct __attribute__((packed)) GenObj_tailfin_000b0f3c_tmp3 {
    u8 pad_0[2];
    u16 f_2;
    u8 pad_4[4];
    s32 f_8;
    u8 pad_c[136];
    union __attribute__((packed)) {
        union {
            GT_PTR32(GenObj_tailfin_000b0f3c_tmp) f_94;
            GT_PTR32(GenObj_tailfin_000b0f3c_tmp) f_94_ptr1;
            u8 f_94_u8;
        };
        struct { u8 pad_alias_97_f_97[3]; union __attribute__((packed)) { GT_PTR32(GenObj_tailfin_000b0f3c_tmp) f_97; u8 f_97_u8; }; } __attribute__((packed));
    };
    u8 pad_9b[11];
    s8 f_a6;
    union __attribute__((packed)) {
        s8 f_a7;
        u8 f_a7_u8;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tailfin_000b0f3c_tmp3, f_2) == 0x2, "GenObj_tailfin_000b0f3c_tmp3.f_2");
_Static_assert(offsetof(GenObj_tailfin_000b0f3c_tmp3, f_8) == 0x8, "GenObj_tailfin_000b0f3c_tmp3.f_8");
_Static_assert(offsetof(GenObj_tailfin_000b0f3c_tmp3, f_94) == 0x94, "GenObj_tailfin_000b0f3c_tmp3.f_94");
_Static_assert(offsetof(GenObj_tailfin_000b0f3c_tmp3, f_97) == 0x97, "GenObj_tailfin_000b0f3c_tmp3.f_97");
_Static_assert(offsetof(GenObj_tailfin_000b0f3c_tmp3, f_a6) == 0xa6, "GenObj_tailfin_000b0f3c_tmp3.f_a6");
_Static_assert(offsetof(GenObj_tailfin_000b0f3c_tmp3, f_a7) == 0xa7, "GenObj_tailfin_000b0f3c_tmp3.f_a7");
#endif
struct GenObj_tailfin_000b0f3c_tmp {
    u8 pad_0[24];
    s32 f_18;
};
_Static_assert(offsetof(GenObj_tailfin_000b0f3c_tmp, f_18) == 0x18, "GenObj_tailfin_000b0f3c_tmp.f_18");
struct GenObj_tailfin_GenObjNest_000b0f3c_1 {
    u8 pad_0[3];
    s8 f_3;
};
_Static_assert(offsetof(GenObj_tailfin_GenObjNest_000b0f3c_1, f_3) == 0x3, "GenObj_tailfin_GenObjNest_000b0f3c_1.f_3");
struct GenObj_tailfin_arg1_122478 {
    u8 pad_0[380];
    union { u32 f_17c; GT_PTR32(void) f_17c_ptr; };
    u8 pad_180[4];
    union __attribute__((packed)) {
        u32 f_184;
        GT_PTR32(void) f_184_ptr;
    };
    union __attribute__((packed)) {
        u32 f_188;
        GT_PTR32(void) f_188_ptr1;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tailfin_arg1_122478, f_17c) == 0x17c, "GenObj_tailfin_arg1_122478.f_17c");
_Static_assert(offsetof(GenObj_tailfin_arg1_122478, f_184) == 0x184, "GenObj_tailfin_arg1_122478.f_184");
_Static_assert(offsetof(GenObj_tailfin_arg1_122478, f_188) == 0x188, "GenObj_tailfin_arg1_122478.f_188");
#endif
struct GenObj_tailfin_000b323c_tmp7 {
    u8 pad_0[68];
    u32 f_44;
};
_Static_assert(offsetof(GenObj_tailfin_000b323c_tmp7, f_44) == 0x44, "GenObj_tailfin_000b323c_tmp7.f_44");
struct GenObj_tailfin_arg1_41449e {
    union __attribute__((packed)) {
        u16 f_0;
        GT_PTR32(void) f_0_ptr1;
        GT_PTR32(void) f_0_ptr2;
    };
    u32 f_4;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tailfin_arg1_41449e, f_0) == 0x0, "GenObj_tailfin_arg1_41449e.f_0");
_Static_assert(offsetof(GenObj_tailfin_arg1_41449e, f_4) == 0x4, "GenObj_tailfin_arg1_41449e.f_4");
#endif
struct GenObj_tailfin_arg0_86d5ca {
    union __attribute__((packed)) {
        GT_PTR32(GenObj_tailfin_GenObjNest_000b6534_1) f_0;
        GT_PTR32(void) f_0_ptr1;
        GT_PTR32(void) f_0_ptr2;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tailfin_arg0_86d5ca, f_0) == 0x0, "GenObj_tailfin_arg0_86d5ca.f_0");
#endif
struct GenObj_tailfin_GenObjNest_000b6534_1 {
    union __attribute__((packed)) {
        GT_PTR32(void) f_0;
        struct { u8 pad_alias_1_f_1[1]; u8 f_1; } __attribute__((packed));
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tailfin_GenObjNest_000b6534_1, f_0) == 0x0, "GenObj_tailfin_GenObjNest_000b6534_1.f_0");
_Static_assert(offsetof(GenObj_tailfin_GenObjNest_000b6534_1, f_1) == 0x1, "GenObj_tailfin_GenObjNest_000b6534_1.f_1");
#endif
struct GenObj_tailfin_arg3_75694b {
    u8 pad_0[12];
    union __attribute__((packed)) {
        s32 f_c;
        u32 f_c_u32;
    };
};
_Static_assert(offsetof(GenObj_tailfin_arg3_75694b, f_c) == 0xc, "GenObj_tailfin_arg3_75694b.f_c");
struct GenObj_tailfin_arg4_0b142c {
    u8 pad_0[14];
    s8 f_e;
    s8 f_f;
};
_Static_assert(offsetof(GenObj_tailfin_arg4_0b142c, f_e) == 0xe, "GenObj_tailfin_arg4_0b142c.f_e");
_Static_assert(offsetof(GenObj_tailfin_arg4_0b142c, f_f) == 0xf, "GenObj_tailfin_arg4_0b142c.f_f");
struct GenObj_tailfin_arg0_ffbdc4 {
    u8 pad_0[4];
    float f_4;
    u8 pad_8[4];
    float f_c;
    float f_10;
    float f_14;
    u8 pad_18[126];
    u8 f_96;
    union __attribute__((packed)) {
        s8 f_97;
        u8 f_97_u8;
    };
    u8 f_98;
    u8 f_99;
};
_Static_assert(offsetof(GenObj_tailfin_arg0_ffbdc4, f_4) == 0x4, "GenObj_tailfin_arg0_ffbdc4.f_4");
_Static_assert(offsetof(GenObj_tailfin_arg0_ffbdc4, f_c) == 0xc, "GenObj_tailfin_arg0_ffbdc4.f_c");
_Static_assert(offsetof(GenObj_tailfin_arg0_ffbdc4, f_10) == 0x10, "GenObj_tailfin_arg0_ffbdc4.f_10");
_Static_assert(offsetof(GenObj_tailfin_arg0_ffbdc4, f_14) == 0x14, "GenObj_tailfin_arg0_ffbdc4.f_14");
_Static_assert(offsetof(GenObj_tailfin_arg0_ffbdc4, f_96) == 0x96, "GenObj_tailfin_arg0_ffbdc4.f_96");
_Static_assert(offsetof(GenObj_tailfin_arg0_ffbdc4, f_97) == 0x97, "GenObj_tailfin_arg0_ffbdc4.f_97");
_Static_assert(offsetof(GenObj_tailfin_arg0_ffbdc4, f_98) == 0x98, "GenObj_tailfin_arg0_ffbdc4.f_98");
_Static_assert(offsetof(GenObj_tailfin_arg0_ffbdc4, f_99) == 0x99, "GenObj_tailfin_arg0_ffbdc4.f_99");
struct GenObj_tailfin_arg2_c13b66 {
    u8 pad_0[2];
    u8 f_2;
    u8 f_3;
};
_Static_assert(offsetof(GenObj_tailfin_arg2_c13b66, f_2) == 0x2, "GenObj_tailfin_arg2_c13b66.f_2");
_Static_assert(offsetof(GenObj_tailfin_arg2_c13b66, f_3) == 0x3, "GenObj_tailfin_arg2_c13b66.f_3");
struct GenObj_tailfin_arg1_683bba {
    u8 pad_0[8];
    u8 f_8;
    u8 f_9;
    u8 f_a;
    u8 f_b;
};
_Static_assert(offsetof(GenObj_tailfin_arg1_683bba, f_8) == 0x8, "GenObj_tailfin_arg1_683bba.f_8");
_Static_assert(offsetof(GenObj_tailfin_arg1_683bba, f_9) == 0x9, "GenObj_tailfin_arg1_683bba.f_9");
_Static_assert(offsetof(GenObj_tailfin_arg1_683bba, f_a) == 0xa, "GenObj_tailfin_arg1_683bba.f_a");
_Static_assert(offsetof(GenObj_tailfin_arg1_683bba, f_b) == 0xb, "GenObj_tailfin_arg1_683bba.f_b");
struct GenObj_tailfin_000b7cf8_tmp {
    u8 pad_0[20];
    u32 f_14;
};
_Static_assert(offsetof(GenObj_tailfin_000b7cf8_tmp, f_14) == 0x14, "GenObj_tailfin_000b7cf8_tmp.f_14");
struct GenObj_tailfin_arg1_855b81 {
    u8 pad_0[36];
    GT_PTR32(GenObj_tailfin_GenObjNest_000b7cf8_1) f_24;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tailfin_arg1_855b81, f_24) == 0x24, "GenObj_tailfin_arg1_855b81.f_24");
#endif
struct GenObj_tailfin_GenObjNest_000b7cf8_1 {
    u8 pad_0[28];
    union __attribute__((packed)) {
        float f_1c;
        u32 f_1c_u32;
    };
};
_Static_assert(offsetof(GenObj_tailfin_GenObjNest_000b7cf8_1, f_1c) == 0x1c, "GenObj_tailfin_GenObjNest_000b7cf8_1.f_1c");
struct GenObj_tailfin_000b7d58_tmp {
    u8 pad_0[20];
    u32 f_14;
};
_Static_assert(offsetof(GenObj_tailfin_000b7d58_tmp, f_14) == 0x14, "GenObj_tailfin_000b7d58_tmp.f_14");
struct GenObj_tailfin_arg1_35d3f7 {
    u8 pad_0[36];
    GT_PTR32(GenObj_tailfin_GenObjNest_000b7d58_1) f_24;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tailfin_arg1_35d3f7, f_24) == 0x24, "GenObj_tailfin_arg1_35d3f7.f_24");
#endif
struct GenObj_tailfin_GenObjNest_000b7d58_1 {
    u8 pad_0[24];
    union __attribute__((packed)) {
        float f_18;
        u32 f_18_u32;
    };
};
_Static_assert(offsetof(GenObj_tailfin_GenObjNest_000b7d58_1, f_18) == 0x18, "GenObj_tailfin_GenObjNest_000b7d58_1.f_18");
struct GenObj_tailfin_arg0_bd7058 {
    u8 pad_0[4];
    GT_PTR32(GenObj_tailfin_GenObjNest_000b8c9c_2) f_4;
    GT_PTR32(GenObj_tailfin_000b8c9c_tmp) f_8;
    u32 f_c;
    u32 f_10;
    u8 pad_14[16];
    GT_PTR32(GenObj_tailfin_000b8c9c_tmp3) f_24;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tailfin_arg0_bd7058, f_4) == 0x4, "GenObj_tailfin_arg0_bd7058.f_4");
_Static_assert(offsetof(GenObj_tailfin_arg0_bd7058, f_8) == 0x8, "GenObj_tailfin_arg0_bd7058.f_8");
_Static_assert(offsetof(GenObj_tailfin_arg0_bd7058, f_c) == 0xc, "GenObj_tailfin_arg0_bd7058.f_c");
_Static_assert(offsetof(GenObj_tailfin_arg0_bd7058, f_10) == 0x10, "GenObj_tailfin_arg0_bd7058.f_10");
_Static_assert(offsetof(GenObj_tailfin_arg0_bd7058, f_24) == 0x24, "GenObj_tailfin_arg0_bd7058.f_24");
#endif
struct GenObj_tailfin_000b8c9c_tmp3 {
    u8 pad_0[8];
    s32 f_8;
    u8 pad_c[28];
    float f_28;
    u8 pad_2c[15];
    union __attribute__((packed)) {
        s8 f_3b;
        u8 f_3b_u8;
    };
};
_Static_assert(offsetof(GenObj_tailfin_000b8c9c_tmp3, f_8) == 0x8, "GenObj_tailfin_000b8c9c_tmp3.f_8");
_Static_assert(offsetof(GenObj_tailfin_000b8c9c_tmp3, f_28) == 0x28, "GenObj_tailfin_000b8c9c_tmp3.f_28");
_Static_assert(offsetof(GenObj_tailfin_000b8c9c_tmp3, f_3b) == 0x3b, "GenObj_tailfin_000b8c9c_tmp3.f_3b");
struct GenObj_tailfin_000b8c9c_tmp {
    u8 pad_0[1268];
    float f_4f4;
    u8 pad_4f8[150];
    s16 f_58e;
};
_Static_assert(offsetof(GenObj_tailfin_000b8c9c_tmp, f_4f4) == 0x4f4, "GenObj_tailfin_000b8c9c_tmp.f_4f4");
_Static_assert(offsetof(GenObj_tailfin_000b8c9c_tmp, f_58e) == 0x58e, "GenObj_tailfin_000b8c9c_tmp.f_58e");
struct GenObj_tailfin_GenObjNest_000b8c9c_2 {
    u8 pad_0[572];
    u16 f_23c;
    u8 pad_23e[104];
    u16 f_2a6;
};
_Static_assert(offsetof(GenObj_tailfin_GenObjNest_000b8c9c_2, f_23c) == 0x23c, "GenObj_tailfin_GenObjNest_000b8c9c_2.f_23c");
_Static_assert(offsetof(GenObj_tailfin_GenObjNest_000b8c9c_2, f_2a6) == 0x2a6, "GenObj_tailfin_GenObjNest_000b8c9c_2.f_2a6");
struct GenObj_tailfin_arg2_40ac7e {
    u8 pad_0[18];
    s8 f_12;
    u8 pad_13[9];
    u32 f_1c;
    u8 pad_20[8];
    s8 f_28;
    u8 pad_29[27];
    float f_44;
    float f_48;
};
_Static_assert(offsetof(GenObj_tailfin_arg2_40ac7e, f_12) == 0x12, "GenObj_tailfin_arg2_40ac7e.f_12");
_Static_assert(offsetof(GenObj_tailfin_arg2_40ac7e, f_1c) == 0x1c, "GenObj_tailfin_arg2_40ac7e.f_1c");
_Static_assert(offsetof(GenObj_tailfin_arg2_40ac7e, f_28) == 0x28, "GenObj_tailfin_arg2_40ac7e.f_28");
_Static_assert(offsetof(GenObj_tailfin_arg2_40ac7e, f_44) == 0x44, "GenObj_tailfin_arg2_40ac7e.f_44");
_Static_assert(offsetof(GenObj_tailfin_arg2_40ac7e, f_48) == 0x48, "GenObj_tailfin_arg2_40ac7e.f_48");
struct GenObj_tailfin_arg3_fb038d {
    GT_PTR32(GenObj_tailfin_000b9288_tmp) f_0;
    GT_PTR32(void) f_4;
    s32 f_8;
    s32 f_c;
    u8 pad_10[408];
    float f_1a8;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tailfin_arg3_fb038d, f_0) == 0x0, "GenObj_tailfin_arg3_fb038d.f_0");
_Static_assert(offsetof(GenObj_tailfin_arg3_fb038d, f_4) == 0x4, "GenObj_tailfin_arg3_fb038d.f_4");
_Static_assert(offsetof(GenObj_tailfin_arg3_fb038d, f_8) == 0x8, "GenObj_tailfin_arg3_fb038d.f_8");
_Static_assert(offsetof(GenObj_tailfin_arg3_fb038d, f_c) == 0xc, "GenObj_tailfin_arg3_fb038d.f_c");
_Static_assert(offsetof(GenObj_tailfin_arg3_fb038d, f_1a8) == 0x1a8, "GenObj_tailfin_arg3_fb038d.f_1a8");
#endif
struct GenObj_tailfin_000b9288_tmp2 {
    u8 pad_0[808];
    float f_328;
    u8 pad_32c[4256];
    float f_13cc;
};
_Static_assert(offsetof(GenObj_tailfin_000b9288_tmp2, f_328) == 0x328, "GenObj_tailfin_000b9288_tmp2.f_328");
_Static_assert(offsetof(GenObj_tailfin_000b9288_tmp2, f_13cc) == 0x13cc, "GenObj_tailfin_000b9288_tmp2.f_13cc");
struct GenObj_tailfin_000b9288_tmp {
    u8 pad_0[84];
    s32 f_54;
    u8 pad_58[276];
    float f_16c;
    u8 pad_170[4576];
    union __attribute__((packed)) {
        float f_1350;
        u32 f_1350_u32;
    };
    u8 pad_1354[12];
    float f_1360;
    u8 pad_1364[24];
    union __attribute__((packed)) {
        float f_137c;
        u32 f_137c_u32;
    };
    u8 pad_1380[44];
    float f_13ac;
    u8 pad_13b0[48];
    s16 f_13e0;
};
_Static_assert(offsetof(GenObj_tailfin_000b9288_tmp, f_54) == 0x54, "GenObj_tailfin_000b9288_tmp.f_54");
_Static_assert(offsetof(GenObj_tailfin_000b9288_tmp, f_16c) == 0x16c, "GenObj_tailfin_000b9288_tmp.f_16c");
_Static_assert(offsetof(GenObj_tailfin_000b9288_tmp, f_1350) == 0x1350, "GenObj_tailfin_000b9288_tmp.f_1350");
_Static_assert(offsetof(GenObj_tailfin_000b9288_tmp, f_1360) == 0x1360, "GenObj_tailfin_000b9288_tmp.f_1360");
_Static_assert(offsetof(GenObj_tailfin_000b9288_tmp, f_137c) == 0x137c, "GenObj_tailfin_000b9288_tmp.f_137c");
_Static_assert(offsetof(GenObj_tailfin_000b9288_tmp, f_13ac) == 0x13ac, "GenObj_tailfin_000b9288_tmp.f_13ac");
_Static_assert(offsetof(GenObj_tailfin_000b9288_tmp, f_13e0) == 0x13e0, "GenObj_tailfin_000b9288_tmp.f_13e0");
struct GenObj_tailfin_arg5_92cdaf {
    u8 pad_0[4];
    float f_4;
    u8 pad_8[416];
    float f_1a8;
};
_Static_assert(offsetof(GenObj_tailfin_arg5_92cdaf, f_4) == 0x4, "GenObj_tailfin_arg5_92cdaf.f_4");
_Static_assert(offsetof(GenObj_tailfin_arg5_92cdaf, f_1a8) == 0x1a8, "GenObj_tailfin_arg5_92cdaf.f_1a8");
struct GenObj_tailfin_arg4_dc4913 {
    u8 pad_0[68];
    float f_44;
    float f_48;
};
_Static_assert(offsetof(GenObj_tailfin_arg4_dc4913, f_44) == 0x44, "GenObj_tailfin_arg4_dc4913.f_44");
_Static_assert(offsetof(GenObj_tailfin_arg4_dc4913, f_48) == 0x48, "GenObj_tailfin_arg4_dc4913.f_48");
struct GenObj_tailfin_GenObjNest_000b9288_1 {
    u8 pad_0[4944];
    float f_1350;
    u8 pad_1354[40];
    float f_137c;
};
_Static_assert(offsetof(GenObj_tailfin_GenObjNest_000b9288_1, f_1350) == 0x1350, "GenObj_tailfin_GenObjNest_000b9288_1.f_1350");
_Static_assert(offsetof(GenObj_tailfin_GenObjNest_000b9288_1, f_137c) == 0x137c, "GenObj_tailfin_GenObjNest_000b9288_1.f_137c");
struct GenObj_tailfin_arg0_b00ad3 {
    u32 f_0;
    GT_PTR32(GenObj_tailfin_GenObjNest_000bba4c_3) f_4;
    GT_PTR32(GenObj_tailfin_000bba4c_tmp4) f_8;
    u8 pad_c[24];
    GT_PTR32(GenObj_tailfin_000bba4c_tmp3) f_24;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tailfin_arg0_b00ad3, f_0) == 0x0, "GenObj_tailfin_arg0_b00ad3.f_0");
_Static_assert(offsetof(GenObj_tailfin_arg0_b00ad3, f_4) == 0x4, "GenObj_tailfin_arg0_b00ad3.f_4");
_Static_assert(offsetof(GenObj_tailfin_arg0_b00ad3, f_8) == 0x8, "GenObj_tailfin_arg0_b00ad3.f_8");
_Static_assert(offsetof(GenObj_tailfin_arg0_b00ad3, f_24) == 0x24, "GenObj_tailfin_arg0_b00ad3.f_24");
#endif
struct GenObj_tailfin_000bba4c_tmp3 {
    u8 pad_0[12];
    union __attribute__((packed)) {
        s16 f_c;
        u16 f_c_u16;
    };
    u8 pad_e[2];
    union __attribute__((packed)) {
        s8 f_10;
        u8 f_10_u8;
    };
    u8 pad_11[15];
    float f_20;
    u8 pad_24[4];
    float f_28;
    float f_2c;
    u8 pad_30[20];
    float f_44;
    u16 f_48;
    u8 pad_4a[7];
    s8 f_51;
    s8 f_52;
    u8 pad_53[13];
    float f_60;
    u8 pad_64[10];
    u8 f_6e;
    u8 pad_6f[39];
    u8 f_96;
};
_Static_assert(offsetof(GenObj_tailfin_000bba4c_tmp3, f_c) == 0xc, "GenObj_tailfin_000bba4c_tmp3.f_c");
_Static_assert(offsetof(GenObj_tailfin_000bba4c_tmp3, f_10) == 0x10, "GenObj_tailfin_000bba4c_tmp3.f_10");
_Static_assert(offsetof(GenObj_tailfin_000bba4c_tmp3, f_20) == 0x20, "GenObj_tailfin_000bba4c_tmp3.f_20");
_Static_assert(offsetof(GenObj_tailfin_000bba4c_tmp3, f_28) == 0x28, "GenObj_tailfin_000bba4c_tmp3.f_28");
_Static_assert(offsetof(GenObj_tailfin_000bba4c_tmp3, f_2c) == 0x2c, "GenObj_tailfin_000bba4c_tmp3.f_2c");
_Static_assert(offsetof(GenObj_tailfin_000bba4c_tmp3, f_44) == 0x44, "GenObj_tailfin_000bba4c_tmp3.f_44");
_Static_assert(offsetof(GenObj_tailfin_000bba4c_tmp3, f_48) == 0x48, "GenObj_tailfin_000bba4c_tmp3.f_48");
_Static_assert(offsetof(GenObj_tailfin_000bba4c_tmp3, f_51) == 0x51, "GenObj_tailfin_000bba4c_tmp3.f_51");
_Static_assert(offsetof(GenObj_tailfin_000bba4c_tmp3, f_52) == 0x52, "GenObj_tailfin_000bba4c_tmp3.f_52");
_Static_assert(offsetof(GenObj_tailfin_000bba4c_tmp3, f_60) == 0x60, "GenObj_tailfin_000bba4c_tmp3.f_60");
_Static_assert(offsetof(GenObj_tailfin_000bba4c_tmp3, f_6e) == 0x6e, "GenObj_tailfin_000bba4c_tmp3.f_6e");
_Static_assert(offsetof(GenObj_tailfin_000bba4c_tmp3, f_96) == 0x96, "GenObj_tailfin_000bba4c_tmp3.f_96");
struct GenObj_tailfin_000bba4c_tmp4 {
    u8 pad_0[1716];
    union __attribute__((packed)) {
        float f_6b4;
        u32 f_6b4_u32;
    };
    u8 pad_6b8[12];
    float f_6c4;
};
_Static_assert(offsetof(GenObj_tailfin_000bba4c_tmp4, f_6b4) == 0x6b4, "GenObj_tailfin_000bba4c_tmp4.f_6b4");
_Static_assert(offsetof(GenObj_tailfin_000bba4c_tmp4, f_6c4) == 0x6c4, "GenObj_tailfin_000bba4c_tmp4.f_6c4");
struct GenObj_tailfin_000bba4c_tmp2 {
    u8 pad_0[12];
    GT_PTR32(GenObj_tailfin_GenObjNest_000bba4c_1) f_c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tailfin_000bba4c_tmp2, f_c) == 0xc, "GenObj_tailfin_000bba4c_tmp2.f_c");
#endif
struct GenObj_tailfin_GenObjNest_000bba4c_1 {
    u8 pad_0[1716];
    float f_6b4;
};
_Static_assert(offsetof(GenObj_tailfin_GenObjNest_000bba4c_1, f_6b4) == 0x6b4, "GenObj_tailfin_GenObjNest_000bba4c_1.f_6b4");
struct GenObj_tailfin_GenObjNest_000bba4c_2 {
    u8 pad_0[1716];
    float f_6b4;
    u8 pad_6b8[12];
    float f_6c4;
};
_Static_assert(offsetof(GenObj_tailfin_GenObjNest_000bba4c_2, f_6b4) == 0x6b4, "GenObj_tailfin_GenObjNest_000bba4c_2.f_6b4");
_Static_assert(offsetof(GenObj_tailfin_GenObjNest_000bba4c_2, f_6c4) == 0x6c4, "GenObj_tailfin_GenObjNest_000bba4c_2.f_6c4");
struct GenObj_tailfin_GenObjNest_000bba4c_3 {
    u8 pad_0[5036];
    float f_13ac;
};
_Static_assert(offsetof(GenObj_tailfin_GenObjNest_000bba4c_3, f_13ac) == 0x13ac, "GenObj_tailfin_GenObjNest_000bba4c_3.f_13ac");
struct GenObj_tailfin_000c12a0_tmp {
    u8 pad_0[2];
    s8 f_2;
};
_Static_assert(offsetof(GenObj_tailfin_000c12a0_tmp, f_2) == 0x2, "GenObj_tailfin_000c12a0_tmp.f_2");
struct GenObj_tailfin_000c1324_tmp {
    u8 pad_0[2];
    s8 f_2;
};
_Static_assert(offsetof(GenObj_tailfin_000c1324_tmp, f_2) == 0x2, "GenObj_tailfin_000c1324_tmp.f_2");
struct GenObj_tailfin_arg0_682b06 {
    union __attribute__((packed)) {
        s32 f_0;
        GT_PTR32(void) f_0_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tailfin_arg0_682b06, f_0) == 0x0, "GenObj_tailfin_arg0_682b06.f_0");
#endif
struct GenObj_tailfin_000c2b34_tmp {
    u8 pad_0[20];
    float f_14;
};
_Static_assert(offsetof(GenObj_tailfin_000c2b34_tmp, f_14) == 0x14, "GenObj_tailfin_000c2b34_tmp.f_14");
struct GenObj_tailfin_arg3_ddcd27 {
    union __attribute__((packed)) {
        GT_PTR32(GenObj_tailfin_000c2b34_tmp) f_0;
        s32 f_0_s32;
        GT_PTR32(void) f_0_ptr2;
        GT_PTR32(void) f_0_ptr3;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tailfin_arg3_ddcd27, f_0) == 0x0, "GenObj_tailfin_arg3_ddcd27.f_0");
#endif
struct GenObj_tailfin_arg0_8d8667 {
    u8 pad_0[40];
    union __attribute__((packed)) {
        s32 f_28;
        u32 f_28_u32;
    };
};
_Static_assert(offsetof(GenObj_tailfin_arg0_8d8667, f_28) == 0x28, "GenObj_tailfin_arg0_8d8667.f_28");
struct GenObj_tailfin_000c5c08_ptr {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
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
};
_Static_assert(offsetof(GenObj_tailfin_000c5c08_ptr, f_0) == 0x0, "GenObj_tailfin_000c5c08_ptr.f_0");
_Static_assert(offsetof(GenObj_tailfin_000c5c08_ptr, f_4) == 0x4, "GenObj_tailfin_000c5c08_ptr.f_4");
_Static_assert(offsetof(GenObj_tailfin_000c5c08_ptr, f_8) == 0x8, "GenObj_tailfin_000c5c08_ptr.f_8");
_Static_assert(offsetof(GenObj_tailfin_000c5c08_ptr, f_c) == 0xc, "GenObj_tailfin_000c5c08_ptr.f_c");
_Static_assert(offsetof(GenObj_tailfin_000c5c08_ptr, f_10) == 0x10, "GenObj_tailfin_000c5c08_ptr.f_10");
_Static_assert(offsetof(GenObj_tailfin_000c5c08_ptr, f_14) == 0x14, "GenObj_tailfin_000c5c08_ptr.f_14");
_Static_assert(offsetof(GenObj_tailfin_000c5c08_ptr, f_18) == 0x18, "GenObj_tailfin_000c5c08_ptr.f_18");
_Static_assert(offsetof(GenObj_tailfin_000c5c08_ptr, f_1c) == 0x1c, "GenObj_tailfin_000c5c08_ptr.f_1c");
_Static_assert(offsetof(GenObj_tailfin_000c5c08_ptr, f_20) == 0x20, "GenObj_tailfin_000c5c08_ptr.f_20");
_Static_assert(offsetof(GenObj_tailfin_000c5c08_ptr, f_24) == 0x24, "GenObj_tailfin_000c5c08_ptr.f_24");
_Static_assert(offsetof(GenObj_tailfin_000c5c08_ptr, f_28) == 0x28, "GenObj_tailfin_000c5c08_ptr.f_28");
_Static_assert(offsetof(GenObj_tailfin_000c5c08_ptr, f_2c) == 0x2c, "GenObj_tailfin_000c5c08_ptr.f_2c");
_Static_assert(offsetof(GenObj_tailfin_000c5c08_ptr, f_30) == 0x30, "GenObj_tailfin_000c5c08_ptr.f_30");
_Static_assert(offsetof(GenObj_tailfin_000c5c08_ptr, f_34) == 0x34, "GenObj_tailfin_000c5c08_ptr.f_34");
_Static_assert(offsetof(GenObj_tailfin_000c5c08_ptr, f_38) == 0x38, "GenObj_tailfin_000c5c08_ptr.f_38");
_Static_assert(offsetof(GenObj_tailfin_000c5c08_ptr, f_3c) == 0x3c, "GenObj_tailfin_000c5c08_ptr.f_3c");
_Static_assert(offsetof(GenObj_tailfin_000c5c08_ptr, f_40) == 0x40, "GenObj_tailfin_000c5c08_ptr.f_40");
_Static_assert(offsetof(GenObj_tailfin_000c5c08_ptr, f_44) == 0x44, "GenObj_tailfin_000c5c08_ptr.f_44");
_Static_assert(offsetof(GenObj_tailfin_000c5c08_ptr, f_48) == 0x48, "GenObj_tailfin_000c5c08_ptr.f_48");
_Static_assert(offsetof(GenObj_tailfin_000c5c08_ptr, f_4c) == 0x4c, "GenObj_tailfin_000c5c08_ptr.f_4c");
_Static_assert(offsetof(GenObj_tailfin_000c5c08_ptr, f_50) == 0x50, "GenObj_tailfin_000c5c08_ptr.f_50");
_Static_assert(offsetof(GenObj_tailfin_000c5c08_ptr, f_54) == 0x54, "GenObj_tailfin_000c5c08_ptr.f_54");
_Static_assert(offsetof(GenObj_tailfin_000c5c08_ptr, f_58) == 0x58, "GenObj_tailfin_000c5c08_ptr.f_58");
_Static_assert(offsetof(GenObj_tailfin_000c5c08_ptr, f_5c) == 0x5c, "GenObj_tailfin_000c5c08_ptr.f_5c");
struct GenObj_tailfin_arg0_feefd5 {
    u8 pad_0[12];
    union __attribute__((packed)) {
        s32 f_c;
        u32 f_c_u32;
    };
    union __attribute__((packed)) {
        s32 f_10;
        u32 f_10_u32;
    };
    union __attribute__((packed)) {
        s32 f_14;
        u32 f_14_u32;
    };
    GT_PTR32(GenObj_tailfin_GenObjNest_000c5f48_1) f_18;
    union __attribute__((packed)) {
        s32 f_1c;
        u32 f_1c_u32;
    };
    union __attribute__((packed)) {
        s32 f_20;
        u32 f_20_u32;
    };
    union __attribute__((packed)) {
        u32 f_24;
        GT_PTR32(void) f_24_ptr;
    };
    union __attribute__((packed)) {
        s32 f_28;
        u32 f_28_u32;
    };
    u8 pad_2c[308];
    float f_160;
    float f_164;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tailfin_arg0_feefd5, f_c) == 0xc, "GenObj_tailfin_arg0_feefd5.f_c");
_Static_assert(offsetof(GenObj_tailfin_arg0_feefd5, f_10) == 0x10, "GenObj_tailfin_arg0_feefd5.f_10");
_Static_assert(offsetof(GenObj_tailfin_arg0_feefd5, f_14) == 0x14, "GenObj_tailfin_arg0_feefd5.f_14");
_Static_assert(offsetof(GenObj_tailfin_arg0_feefd5, f_18) == 0x18, "GenObj_tailfin_arg0_feefd5.f_18");
_Static_assert(offsetof(GenObj_tailfin_arg0_feefd5, f_1c) == 0x1c, "GenObj_tailfin_arg0_feefd5.f_1c");
_Static_assert(offsetof(GenObj_tailfin_arg0_feefd5, f_20) == 0x20, "GenObj_tailfin_arg0_feefd5.f_20");
_Static_assert(offsetof(GenObj_tailfin_arg0_feefd5, f_24) == 0x24, "GenObj_tailfin_arg0_feefd5.f_24");
_Static_assert(offsetof(GenObj_tailfin_arg0_feefd5, f_28) == 0x28, "GenObj_tailfin_arg0_feefd5.f_28");
_Static_assert(offsetof(GenObj_tailfin_arg0_feefd5, f_160) == 0x160, "GenObj_tailfin_arg0_feefd5.f_160");
_Static_assert(offsetof(GenObj_tailfin_arg0_feefd5, f_164) == 0x164, "GenObj_tailfin_arg0_feefd5.f_164");
#endif
struct GenObj_tailfin_000c5f48_tmp {
    u8 pad_0[352];
    u32 f_160;
    u32 f_164;
};
_Static_assert(offsetof(GenObj_tailfin_000c5f48_tmp, f_160) == 0x160, "GenObj_tailfin_000c5f48_tmp.f_160");
_Static_assert(offsetof(GenObj_tailfin_000c5f48_tmp, f_164) == 0x164, "GenObj_tailfin_000c5f48_tmp.f_164");
struct GenObj_tailfin_GenObjNest_000c5f48_1 {
    u8 pad_0[24];
    s32 f_18;
};
_Static_assert(offsetof(GenObj_tailfin_GenObjNest_000c5f48_1, f_18) == 0x18, "GenObj_tailfin_GenObjNest_000c5f48_1.f_18");
struct GenObj_tailfin_arg0_b8b7c8 {
    GT_PTR32(GenObj_tailfin_GenObjNest_000cbdc8_1) f_0;
    u8 pad_4[8];
    GT_PTR32(s32) f_c;
    s32 f_10;
    u8 pad_14[129];
    u8 f_95;
    u8 pad_96[2];
    s32 f_98;
    s32 f_9c;
    s32 f_a0;
    u8 f_a4;
    u8 f_a5;
    u8 pad_a6[126];
    union __attribute__((packed)) {
        s32 f_124;
        GT_PTR32(u8) f_124_ptr1;
        GT_PTR32(void) f_124_ptr2;
        GT_PTR32(void) f_124_ptr3;
    };
    u8 pad_128[24];
    s32 f_140;
    s32 f_144;
    s32 f_148;
    s32 f_14c;
    s32 f_150;
    s32 f_154;
    float f_158;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tailfin_arg0_b8b7c8, f_0) == 0x0, "GenObj_tailfin_arg0_b8b7c8.f_0");
_Static_assert(offsetof(GenObj_tailfin_arg0_b8b7c8, f_c) == 0xc, "GenObj_tailfin_arg0_b8b7c8.f_c");
_Static_assert(offsetof(GenObj_tailfin_arg0_b8b7c8, f_10) == 0x10, "GenObj_tailfin_arg0_b8b7c8.f_10");
_Static_assert(offsetof(GenObj_tailfin_arg0_b8b7c8, f_95) == 0x95, "GenObj_tailfin_arg0_b8b7c8.f_95");
_Static_assert(offsetof(GenObj_tailfin_arg0_b8b7c8, f_98) == 0x98, "GenObj_tailfin_arg0_b8b7c8.f_98");
_Static_assert(offsetof(GenObj_tailfin_arg0_b8b7c8, f_9c) == 0x9c, "GenObj_tailfin_arg0_b8b7c8.f_9c");
_Static_assert(offsetof(GenObj_tailfin_arg0_b8b7c8, f_a0) == 0xa0, "GenObj_tailfin_arg0_b8b7c8.f_a0");
_Static_assert(offsetof(GenObj_tailfin_arg0_b8b7c8, f_a4) == 0xa4, "GenObj_tailfin_arg0_b8b7c8.f_a4");
_Static_assert(offsetof(GenObj_tailfin_arg0_b8b7c8, f_a5) == 0xa5, "GenObj_tailfin_arg0_b8b7c8.f_a5");
_Static_assert(offsetof(GenObj_tailfin_arg0_b8b7c8, f_124) == 0x124, "GenObj_tailfin_arg0_b8b7c8.f_124");
_Static_assert(offsetof(GenObj_tailfin_arg0_b8b7c8, f_140) == 0x140, "GenObj_tailfin_arg0_b8b7c8.f_140");
_Static_assert(offsetof(GenObj_tailfin_arg0_b8b7c8, f_144) == 0x144, "GenObj_tailfin_arg0_b8b7c8.f_144");
_Static_assert(offsetof(GenObj_tailfin_arg0_b8b7c8, f_148) == 0x148, "GenObj_tailfin_arg0_b8b7c8.f_148");
_Static_assert(offsetof(GenObj_tailfin_arg0_b8b7c8, f_14c) == 0x14c, "GenObj_tailfin_arg0_b8b7c8.f_14c");
_Static_assert(offsetof(GenObj_tailfin_arg0_b8b7c8, f_150) == 0x150, "GenObj_tailfin_arg0_b8b7c8.f_150");
_Static_assert(offsetof(GenObj_tailfin_arg0_b8b7c8, f_154) == 0x154, "GenObj_tailfin_arg0_b8b7c8.f_154");
_Static_assert(offsetof(GenObj_tailfin_arg0_b8b7c8, f_158) == 0x158, "GenObj_tailfin_arg0_b8b7c8.f_158");
#endif
struct GenObj_tailfin_000cbdc8_tmp {
    u8 pad_0[12];
    s32 f_c;
};
_Static_assert(offsetof(GenObj_tailfin_000cbdc8_tmp, f_c) == 0xc, "GenObj_tailfin_000cbdc8_tmp.f_c");
struct GenObj_tailfin_GenObjNest_000cbdc8_1 {
    u8 pad_0[332];
    u32 f_14c;
};
_Static_assert(offsetof(GenObj_tailfin_GenObjNest_000cbdc8_1, f_14c) == 0x14c, "GenObj_tailfin_GenObjNest_000cbdc8_1.f_14c");
struct GenObj_tailfin_arg0_06692d {
    float f_0;
    u8 pad_4[20];
    u32 f_18;
};
_Static_assert(offsetof(GenObj_tailfin_arg0_06692d, f_0) == 0x0, "GenObj_tailfin_arg0_06692d.f_0");
_Static_assert(offsetof(GenObj_tailfin_arg0_06692d, f_18) == 0x18, "GenObj_tailfin_arg0_06692d.f_18");
struct GenObj_tailfin_000cd2ac_tmp {
    u8 pad_0[16];
    s32 f_10;
};
_Static_assert(offsetof(GenObj_tailfin_000cd2ac_tmp, f_10) == 0x10, "GenObj_tailfin_000cd2ac_tmp.f_10");
struct GenObj_tailfin_000cd2ac_tmp2 {
    u8 pad_0[16];
    u32 f_10;
};
_Static_assert(offsetof(GenObj_tailfin_000cd2ac_tmp2, f_10) == 0x10, "GenObj_tailfin_000cd2ac_tmp2.f_10");
struct GenObj_tailfin_000d1588_ptr {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
};
_Static_assert(offsetof(GenObj_tailfin_000d1588_ptr, f_0) == 0x0, "GenObj_tailfin_000d1588_ptr.f_0");
_Static_assert(offsetof(GenObj_tailfin_000d1588_ptr, f_4) == 0x4, "GenObj_tailfin_000d1588_ptr.f_4");
_Static_assert(offsetof(GenObj_tailfin_000d1588_ptr, f_8) == 0x8, "GenObj_tailfin_000d1588_ptr.f_8");
_Static_assert(offsetof(GenObj_tailfin_000d1588_ptr, f_c) == 0xc, "GenObj_tailfin_000d1588_ptr.f_c");
struct GenObj_tailfin_000d1588_ptr2 {
    union __attribute__((packed)) {
        union {
            u32 f_0;
            u8 f_0_u8;
        };
        struct { u8 pad_alias_1_f_1[1]; u8 f_1; } __attribute__((packed));
    };
    u32 f_4;
    u32 f_8;
    u32 f_c;
};
_Static_assert(offsetof(GenObj_tailfin_000d1588_ptr2, f_0) == 0x0, "GenObj_tailfin_000d1588_ptr2.f_0");
_Static_assert(offsetof(GenObj_tailfin_000d1588_ptr2, f_1) == 0x1, "GenObj_tailfin_000d1588_ptr2.f_1");
_Static_assert(offsetof(GenObj_tailfin_000d1588_ptr2, f_4) == 0x4, "GenObj_tailfin_000d1588_ptr2.f_4");
_Static_assert(offsetof(GenObj_tailfin_000d1588_ptr2, f_8) == 0x8, "GenObj_tailfin_000d1588_ptr2.f_8");
_Static_assert(offsetof(GenObj_tailfin_000d1588_ptr2, f_c) == 0xc, "GenObj_tailfin_000d1588_ptr2.f_c");
struct GenObj_tailfin_000d2c00_tmp {
    u8 pad_0[88];
    union __attribute__((packed)) {
        s32 f_58;
        u32 f_58_u32;
    };
    union __attribute__((packed)) {
        s32 f_5c;
        u32 f_5c_u32;
    };
};
_Static_assert(offsetof(GenObj_tailfin_000d2c00_tmp, f_58) == 0x58, "GenObj_tailfin_000d2c00_tmp.f_58");
_Static_assert(offsetof(GenObj_tailfin_000d2c00_tmp, f_5c) == 0x5c, "GenObj_tailfin_000d2c00_tmp.f_5c");
struct GenObj_tailfin_arg0_c70704 {
    u8 pad_0[88];
    u32 f_58;
    u32 f_5c;
    u8 pad_60[96];
    union __attribute__((packed)) {
        u32 f_c0;
        GT_PTR32(void) f_c0_ptr;
    };
    u8 pad_c4[108];
    union __attribute__((packed)) {
        u32 f_130;
        GT_PTR32(void) f_130_ptr;
    };
    u8 pad_134[1292];
    union __attribute__((packed)) {
        u32 f_640;
        GT_PTR32(void) f_640_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tailfin_arg0_c70704, f_58) == 0x58, "GenObj_tailfin_arg0_c70704.f_58");
_Static_assert(offsetof(GenObj_tailfin_arg0_c70704, f_5c) == 0x5c, "GenObj_tailfin_arg0_c70704.f_5c");
_Static_assert(offsetof(GenObj_tailfin_arg0_c70704, f_c0) == 0xc0, "GenObj_tailfin_arg0_c70704.f_c0");
_Static_assert(offsetof(GenObj_tailfin_arg0_c70704, f_130) == 0x130, "GenObj_tailfin_arg0_c70704.f_130");
_Static_assert(offsetof(GenObj_tailfin_arg0_c70704, f_640) == 0x640, "GenObj_tailfin_arg0_c70704.f_640");
#endif
struct GenObj_tailfin_000d3560_tmp {
    u8 pad_0[28];
    s32 f_1c;
};
_Static_assert(offsetof(GenObj_tailfin_000d3560_tmp, f_1c) == 0x1c, "GenObj_tailfin_000d3560_tmp.f_1c");
struct GenObj_tailfin_000db180_tmp2 {
    u8 pad_0[124];
    u32 f_7c;
};
_Static_assert(offsetof(GenObj_tailfin_000db180_tmp2, f_7c) == 0x7c, "GenObj_tailfin_000db180_tmp2.f_7c");
struct GenObj_tailfin_arg0_3d2198 {
    u8 pad_0[1560];
    GT_PTR32(GenObj_tailfin_GenObjNest_000db324_1) f_618;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tailfin_arg0_3d2198, f_618) == 0x618, "GenObj_tailfin_arg0_3d2198.f_618");
#endif
struct GenObj_tailfin_000db324_tmp {
    u8 pad_0[124];
    u32 f_7c;
};
_Static_assert(offsetof(GenObj_tailfin_000db324_tmp, f_7c) == 0x7c, "GenObj_tailfin_000db324_tmp.f_7c");
struct GenObj_tailfin_GenObjNest_000db324_1 {
    u8 pad_0[560];
    u32 f_230;
};
_Static_assert(offsetof(GenObj_tailfin_GenObjNest_000db324_1, f_230) == 0x230, "GenObj_tailfin_GenObjNest_000db324_1.f_230");
struct GenObj_tailfin_arg0_e3618a {
    u8 pad_0[183];
    u8 f_b7;
    u8 pad_b8[17];
    u8 f_c9;
    u8 pad_ca[2];
    GT_PTR32(GenObj_tailfin_000ec064_tmp4) f_cc;
    u8 pad_d0[4];
    union __attribute__((packed)) {
        s32 f_d4;
        u32 f_d4_u32;
    };
    u32 f_d8;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tailfin_arg0_e3618a, f_b7) == 0xb7, "GenObj_tailfin_arg0_e3618a.f_b7");
_Static_assert(offsetof(GenObj_tailfin_arg0_e3618a, f_c9) == 0xc9, "GenObj_tailfin_arg0_e3618a.f_c9");
_Static_assert(offsetof(GenObj_tailfin_arg0_e3618a, f_cc) == 0xcc, "GenObj_tailfin_arg0_e3618a.f_cc");
_Static_assert(offsetof(GenObj_tailfin_arg0_e3618a, f_d4) == 0xd4, "GenObj_tailfin_arg0_e3618a.f_d4");
_Static_assert(offsetof(GenObj_tailfin_arg0_e3618a, f_d8) == 0xd8, "GenObj_tailfin_arg0_e3618a.f_d8");
#endif
struct GenObj_tailfin_000ec064_tmp4 {
    u32 f_0;
    s32 f_4;
    s32 f_8;
    u32 f_c;
};
_Static_assert(offsetof(GenObj_tailfin_000ec064_tmp4, f_0) == 0x0, "GenObj_tailfin_000ec064_tmp4.f_0");
_Static_assert(offsetof(GenObj_tailfin_000ec064_tmp4, f_8) == 0x8, "GenObj_tailfin_000ec064_tmp4.f_8");
_Static_assert(offsetof(GenObj_tailfin_000ec064_tmp4, f_c) == 0xc, "GenObj_tailfin_000ec064_tmp4.f_c");
struct GenObj_tailfin_GenObjNest_000ec064_1 {
    u32 f_0;
};
_Static_assert(offsetof(GenObj_tailfin_GenObjNest_000ec064_1, f_0) == 0x0, "GenObj_tailfin_GenObjNest_000ec064_1.f_0");
struct GenObj_tailfin_arg0_8ac362 {
    u8 pad_0[4];
    union __attribute__((packed)) {
        s32 f_4;
        u32 f_4_u32;
    };
    union __attribute__((packed)) {
        s32 f_8;
        u32 f_8_u32;
    };
    union __attribute__((packed)) {
        s32 f_c;
        u32 f_c_u32;
    };
    union __attribute__((packed)) {
        s32 f_10;
        u32 f_10_u32;
    };
    union __attribute__((packed)) {
        s32 f_14;
        u32 f_14_u32;
    };
    union __attribute__((packed)) {
        s32 f_18;
        u32 f_18_u32;
    };
    union __attribute__((packed)) {
        s32 f_1c;
        u32 f_1c_u32;
    };
    u8 pad_20[4];
    u8 f_24;
    u8 pad_25[167];
    GT_PTR32(GenObj_tailfin_000ec24c_ptr) f_cc;
    u8 pad_d0[4];
    union __attribute__((packed)) {
        u32 f_d4;
        GT_PTR32(void) f_d4_ptr;
    };
    u8 pad_d8[16];
    union __attribute__((packed)) {
        s32 f_e8;
        u32 f_e8_u32;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tailfin_arg0_8ac362, f_4) == 0x4, "GenObj_tailfin_arg0_8ac362.f_4");
_Static_assert(offsetof(GenObj_tailfin_arg0_8ac362, f_8) == 0x8, "GenObj_tailfin_arg0_8ac362.f_8");
_Static_assert(offsetof(GenObj_tailfin_arg0_8ac362, f_c) == 0xc, "GenObj_tailfin_arg0_8ac362.f_c");
_Static_assert(offsetof(GenObj_tailfin_arg0_8ac362, f_10) == 0x10, "GenObj_tailfin_arg0_8ac362.f_10");
_Static_assert(offsetof(GenObj_tailfin_arg0_8ac362, f_14) == 0x14, "GenObj_tailfin_arg0_8ac362.f_14");
_Static_assert(offsetof(GenObj_tailfin_arg0_8ac362, f_18) == 0x18, "GenObj_tailfin_arg0_8ac362.f_18");
_Static_assert(offsetof(GenObj_tailfin_arg0_8ac362, f_1c) == 0x1c, "GenObj_tailfin_arg0_8ac362.f_1c");
_Static_assert(offsetof(GenObj_tailfin_arg0_8ac362, f_24) == 0x24, "GenObj_tailfin_arg0_8ac362.f_24");
_Static_assert(offsetof(GenObj_tailfin_arg0_8ac362, f_cc) == 0xcc, "GenObj_tailfin_arg0_8ac362.f_cc");
_Static_assert(offsetof(GenObj_tailfin_arg0_8ac362, f_d4) == 0xd4, "GenObj_tailfin_arg0_8ac362.f_d4");
_Static_assert(offsetof(GenObj_tailfin_arg0_8ac362, f_e8) == 0xe8, "GenObj_tailfin_arg0_8ac362.f_e8");
#endif
struct GenObj_tailfin_arg1_31e67e {
    s32 f_0;
    s32 f_4;
};
_Static_assert(offsetof(GenObj_tailfin_arg1_31e67e, f_0) == 0x0, "GenObj_tailfin_arg1_31e67e.f_0");
_Static_assert(offsetof(GenObj_tailfin_arg1_31e67e, f_4) == 0x4, "GenObj_tailfin_arg1_31e67e.f_4");
struct GenObj_tailfin_000ec24c_ptr {
    union __attribute__((packed)) {
        GT_PTR32(GenObj_tailfin_000ec24c_ptr2) f_0;
        u32 f_0_u32;
    };
    u32 f_4;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tailfin_000ec24c_ptr, f_0) == 0x0, "GenObj_tailfin_000ec24c_ptr.f_0");
#endif
struct GenObj_tailfin_000ec24c_ptr2 {
    u32 f_0;
    u32 f_4;
};
_Static_assert(offsetof(GenObj_tailfin_000ec24c_ptr2, f_0) == 0x0, "GenObj_tailfin_000ec24c_ptr2.f_0");
_Static_assert(offsetof(GenObj_tailfin_000ec24c_ptr2, f_4) == 0x4, "GenObj_tailfin_000ec24c_ptr2.f_4");
struct GenObj_tailfin_GenObjNest_000ec24c_1 {
    u32 f_0;
};
_Static_assert(offsetof(GenObj_tailfin_GenObjNest_000ec24c_1, f_0) == 0x0, "GenObj_tailfin_GenObjNest_000ec24c_1.f_0");
struct GenObj_tailfin_arg0_000904 {
    u8 pad_0[204];
    GT_PTR32(GenObj_tailfin_GenObjNest_000ec534_1) f_cc;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tailfin_arg0_000904, f_cc) == 0xcc, "GenObj_tailfin_arg0_000904.f_cc");
#endif
struct GenObj_tailfin_GenObjNest_000ec534_1 {
    u32 f_0;
    s32 f_4;
    s32 f_8;
};
_Static_assert(offsetof(GenObj_tailfin_GenObjNest_000ec534_1, f_0) == 0x0, "GenObj_tailfin_GenObjNest_000ec534_1.f_0");
_Static_assert(offsetof(GenObj_tailfin_GenObjNest_000ec534_1, f_8) == 0x8, "GenObj_tailfin_GenObjNest_000ec534_1.f_8");
struct GenObj_tailfin_arg0_5c3159 {
    union __attribute__((packed)) {
        GT_PTR32(GenObj_tailfin_GenObjNest_000ed9dc_1) f_0;
        GT_PTR32(void) f_0_ptr1;
        GT_PTR32(void) f_0_ptr2;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tailfin_arg0_5c3159, f_0) == 0x0, "GenObj_tailfin_arg0_5c3159.f_0");
#endif
struct GenObj_tailfin_GenObjNest_000ed9dc_1 {
    union __attribute__((packed)) {
        GT_PTR32(void) f_0;
        struct { u8 pad_alias_1_f_1[1]; u8 f_1; } __attribute__((packed));
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tailfin_GenObjNest_000ed9dc_1, f_0) == 0x0, "GenObj_tailfin_GenObjNest_000ed9dc_1.f_0");
_Static_assert(offsetof(GenObj_tailfin_GenObjNest_000ed9dc_1, f_1) == 0x1, "GenObj_tailfin_GenObjNest_000ed9dc_1.f_1");
#endif
extern void r2_fn_p_003ada00(void *a, u32 b, u32 c, void *d, u32 e);
extern void r2_fn_b_003ada00(void *object, u32 value2, void *object3, u32 value4, u32 value5);
extern void r2_fn_p_003ad91c(void *a, u32 b, u32 c, void *d, u32 e);
extern void r2_fn_003ad91c(void *object, u32 value2, s32 value3, u32 value4, u32 value5);
extern void r2_fn_003ada00(void *object, s32 value2, u32 value3, u32 value4, u32 value5);

typedef struct GenObj_t18_arg0_8d8667 GenObj_t18_arg0_8d8667;
typedef struct GenObj_t18_000c5c08_ptr GenObj_t18_000c5c08_ptr;
typedef struct GenObj_t18_arg0_5c6261 GenObj_t18_arg0_5c6261;
typedef struct GenObj_t18_arg1_ece6aa GenObj_t18_arg1_ece6aa;
typedef struct GenObj_t18_000b0f3c_tmp3 GenObj_t18_000b0f3c_tmp3;
typedef struct GenObj_t18_000b0f3c_tmp GenObj_t18_000b0f3c_tmp;
typedef struct GenObj_t18_GenObjNest_000b0f3c_1 GenObj_t18_GenObjNest_000b0f3c_1;
typedef struct GenObj_t18_arg0_b00ad3 GenObj_t18_arg0_b00ad3;
typedef struct GenObj_t18_000bba4c_tmp3 GenObj_t18_000bba4c_tmp3;
typedef struct GenObj_t18_000bba4c_tmp4 GenObj_t18_000bba4c_tmp4;
typedef struct GenObj_t18_000bba4c_tmp2 GenObj_t18_000bba4c_tmp2;
typedef struct GenObj_t18_GenObjNest_000bba4c_1 GenObj_t18_GenObjNest_000bba4c_1;
typedef struct GenObj_t18_GenObjNest_000bba4c_2 GenObj_t18_GenObjNest_000bba4c_2;
typedef struct GenObj_t18_GenObjNest_000bba4c_3 GenObj_t18_GenObjNest_000bba4c_3;
typedef struct GenObj_t18_arg0_624d60 GenObj_t18_arg0_624d60;
typedef struct GenObj_t18_000e1454_tmp4 GenObj_t18_000e1454_tmp4;
typedef struct GenObj_t18_arg1_0b0324 GenObj_t18_arg1_0b0324;
typedef struct GenObj_t18_000e1454_tmp2 GenObj_t18_000e1454_tmp2;
typedef struct GenObj_t18_000e1454_ptr3 GenObj_t18_000e1454_ptr3;
typedef struct GenObj_t18_000e1454_ptr2 GenObj_t18_000e1454_ptr2;
typedef struct GenObj_t18_GenObjNest_000e1454_1 GenObj_t18_GenObjNest_000e1454_1;
typedef struct GenObj_t18_arg0_0ccf56 GenObj_t18_arg0_0ccf56;
typedef struct GenObj_t18_000efbc4_fval3 GenObj_t18_000efbc4_fval3;
typedef struct GenObj_t18_GenObjNest_000efbc4_1 GenObj_t18_GenObjNest_000efbc4_1;
typedef struct GenObj_t18_arg0_2ca8db GenObj_t18_arg0_2ca8db;
typedef struct GenObj_t18_arg1_38add4 GenObj_t18_arg1_38add4;
typedef struct GenObj_t18_000b6628_ptr2 GenObj_t18_000b6628_ptr2;
typedef struct GenObj_t18_000b6628_ptr3 GenObj_t18_000b6628_ptr3;
typedef struct GenObj_t18_arg2_ef3e32 GenObj_t18_arg2_ef3e32;
typedef struct GenObj_t18_arg3_905fb6 GenObj_t18_arg3_905fb6;
typedef struct GenObj_t18_arg2_d12e4a GenObj_t18_arg2_d12e4a;
typedef struct GenObj_t18_000b35d8_fval6 GenObj_t18_000b35d8_fval6;
typedef struct GenObj_t18_arg3_9256ca GenObj_t18_arg3_9256ca;
typedef struct GenObj_t18_arg0_2fd60b GenObj_t18_arg0_2fd60b;
typedef struct GenObj_t18_000c8114_ptr GenObj_t18_000c8114_ptr;
typedef struct GenObj_t18_arg0_a2890d GenObj_t18_arg0_a2890d;
typedef struct GenObj_t18_000c8114_ptr3 GenObj_t18_000c8114_ptr3;
typedef struct GenObj_t18_000c8114_ptr2 GenObj_t18_000c8114_ptr2;
typedef struct GenObj_t18_GenObjNest_000c8114_1 GenObj_t18_GenObjNest_000c8114_1;
typedef struct GenFrame_000c5c08 GenFrame_000c5c08;
typedef struct GenFrame_000efbc4 GenFrame_000efbc4;
typedef struct GenFrame_000b35d8 GenFrame_000b35d8;
typedef struct GenFrame_000c8114 GenFrame_000c8114;
struct GenFrame_000c5c08 {
    u32 f_90;
    u32 f_8c;
    u32 f_88;
    u8 pad_c[4];
    u32 f_80;
    u32 f_7c;
    u32 f_78;
    u8 pad_1c[4];
    u32 f_70;
    u32 f_6c;
    u32 f_68;
    u8 pad_2c[4];
    u32 f_60;
    u32 f_5c;
    u32 f_58;
    u8 pad_3c[4];
    s32 f_50;
    s32 f_4c;
    s32 f_48;
    u8 pad_end[4];
};
_Static_assert(offsetof(GenFrame_000c5c08, f_90) == 0x0, "GenFrame_000c5c08.f_90");
_Static_assert(offsetof(GenFrame_000c5c08, f_8c) == 0x4, "GenFrame_000c5c08.f_8c");
_Static_assert(offsetof(GenFrame_000c5c08, f_88) == 0x8, "GenFrame_000c5c08.f_88");
_Static_assert(offsetof(GenFrame_000c5c08, f_80) == 0x10, "GenFrame_000c5c08.f_80");
_Static_assert(offsetof(GenFrame_000c5c08, f_7c) == 0x14, "GenFrame_000c5c08.f_7c");
_Static_assert(offsetof(GenFrame_000c5c08, f_78) == 0x18, "GenFrame_000c5c08.f_78");
_Static_assert(offsetof(GenFrame_000c5c08, f_70) == 0x20, "GenFrame_000c5c08.f_70");
_Static_assert(offsetof(GenFrame_000c5c08, f_6c) == 0x24, "GenFrame_000c5c08.f_6c");
_Static_assert(offsetof(GenFrame_000c5c08, f_68) == 0x28, "GenFrame_000c5c08.f_68");
_Static_assert(offsetof(GenFrame_000c5c08, f_60) == 0x30, "GenFrame_000c5c08.f_60");
_Static_assert(offsetof(GenFrame_000c5c08, f_5c) == 0x34, "GenFrame_000c5c08.f_5c");
_Static_assert(offsetof(GenFrame_000c5c08, f_58) == 0x38, "GenFrame_000c5c08.f_58");
_Static_assert(offsetof(GenFrame_000c5c08, f_50) == 0x40, "GenFrame_000c5c08.f_50");
_Static_assert(offsetof(GenFrame_000c5c08, f_4c) == 0x44, "GenFrame_000c5c08.f_4c");
_Static_assert(offsetof(GenFrame_000c5c08, f_48) == 0x48, "GenFrame_000c5c08.f_48");
struct GenFrame_000efbc4 {
    float f_10d0;
    float f_10cc;
    u8 pad_8[8];
    float f_10c0;
    float f_10bc;
    u8 pad_18[8];
    float f_10b0;
    float f_10ac;
    u8 pad_28[24];
    u8 f_1090[76];
    float f_1044[1025];
} __attribute__((aligned(16)));
_Static_assert(offsetof(GenFrame_000efbc4, f_10d0) == 0x0, "GenFrame_000efbc4.f_10d0");
_Static_assert(offsetof(GenFrame_000efbc4, f_10cc) == 0x4, "GenFrame_000efbc4.f_10cc");
_Static_assert(offsetof(GenFrame_000efbc4, f_10c0) == 0x10, "GenFrame_000efbc4.f_10c0");
_Static_assert(offsetof(GenFrame_000efbc4, f_10bc) == 0x14, "GenFrame_000efbc4.f_10bc");
_Static_assert(offsetof(GenFrame_000efbc4, f_10b0) == 0x20, "GenFrame_000efbc4.f_10b0");
_Static_assert(offsetof(GenFrame_000efbc4, f_10ac) == 0x24, "GenFrame_000efbc4.f_10ac");
_Static_assert(offsetof(GenFrame_000efbc4, f_1090) == 0x40, "GenFrame_000efbc4.f_1090");
_Static_assert(offsetof(GenFrame_000efbc4, f_1044) == 0x8c, "GenFrame_000efbc4.f_1044");
typedef struct GenPmfTarget { u32 pad_00; u32 function_04; u32 adjust_08; } GenPmfTarget;
typedef struct GenPmfObject { GT_PTR32(const u8) vtable; } __attribute__((packed)) GenPmfObject;
typedef void (*GenPmfDispatchFn)(GenPmfObject *receiver, u32 arg);
typedef struct GenPmfDispatchSlot { GT_FNPTR32(GenPmfDispatchFn) fn; } __attribute__((packed)) GenPmfDispatchSlot;
static __inline__ __attribute__((unused)) GenPmfObject *gen_pmf_adjust(GenPmfObject *object, u32 adjust)
{
    return (GenPmfObject *)((u8 *)object + (u32)((s32)adjust >> 1));
}

static __inline__ __attribute__((unused)) GenPmfDispatchFn gen_pmf_fn(const GenPmfObject *object, u32 function, u32 adjust)
{
    if ((adjust & 1u) != 0u)
        return GT_LOAD_FN(GenPmfDispatchFn, ((const GenPmfDispatchSlot *)((const u8 *)GT_LOAD_P(const u8, object->vtable) + function))->fn);
    { union { u32 word; GT_FNPTR32(GenPmfDispatchFn) fn; } u; u.word = function; return GT_LOAD_FN(GenPmfDispatchFn, u.fn); }
}

struct GenFrame_000b35d8 {
    float f_1b0[40];
    float f_110;
    u8 pad_a4[4];
    float f_108;
    u8 pad_ac[4];
    float f_100;
    u8 pad_b4[4];
    float f_f8;
    u8 pad_bc[4];
    float f_f0[19];
    float f_a4;
    float f_a0;
    float f_9c;
    float f_98;
    float f_94;
    float f_90;
    u8 pad_124[4];
    float f_88;
    float f_84;
    float f_80;
    float f_7c;
    float f_78;
    float f_74;
    float f_70;
    float f_6c;
    float f_68;
    float f_64;
    float f_60;
    float f_5c;
    float f_58;
    float f_54;
    float f_50;
    float f_4c;
    float f_48;
} __attribute__((aligned(16)));
_Static_assert(offsetof(GenFrame_000b35d8, f_1b0) == 0x0, "GenFrame_000b35d8.f_1b0");
_Static_assert(offsetof(GenFrame_000b35d8, f_110) == 0xa0, "GenFrame_000b35d8.f_110");
_Static_assert(offsetof(GenFrame_000b35d8, f_108) == 0xa8, "GenFrame_000b35d8.f_108");
_Static_assert(offsetof(GenFrame_000b35d8, f_100) == 0xb0, "GenFrame_000b35d8.f_100");
_Static_assert(offsetof(GenFrame_000b35d8, f_f8) == 0xb8, "GenFrame_000b35d8.f_f8");
_Static_assert(offsetof(GenFrame_000b35d8, f_f0) == 0xc0, "GenFrame_000b35d8.f_f0");
_Static_assert(offsetof(GenFrame_000b35d8, f_a4) == 0x10c, "GenFrame_000b35d8.f_a4");
_Static_assert(offsetof(GenFrame_000b35d8, f_a0) == 0x110, "GenFrame_000b35d8.f_a0");
_Static_assert(offsetof(GenFrame_000b35d8, f_9c) == 0x114, "GenFrame_000b35d8.f_9c");
_Static_assert(offsetof(GenFrame_000b35d8, f_98) == 0x118, "GenFrame_000b35d8.f_98");
_Static_assert(offsetof(GenFrame_000b35d8, f_94) == 0x11c, "GenFrame_000b35d8.f_94");
_Static_assert(offsetof(GenFrame_000b35d8, f_90) == 0x120, "GenFrame_000b35d8.f_90");
_Static_assert(offsetof(GenFrame_000b35d8, f_88) == 0x128, "GenFrame_000b35d8.f_88");
_Static_assert(offsetof(GenFrame_000b35d8, f_84) == 0x12c, "GenFrame_000b35d8.f_84");
_Static_assert(offsetof(GenFrame_000b35d8, f_80) == 0x130, "GenFrame_000b35d8.f_80");
_Static_assert(offsetof(GenFrame_000b35d8, f_7c) == 0x134, "GenFrame_000b35d8.f_7c");
_Static_assert(offsetof(GenFrame_000b35d8, f_78) == 0x138, "GenFrame_000b35d8.f_78");
_Static_assert(offsetof(GenFrame_000b35d8, f_74) == 0x13c, "GenFrame_000b35d8.f_74");
_Static_assert(offsetof(GenFrame_000b35d8, f_70) == 0x140, "GenFrame_000b35d8.f_70");
_Static_assert(offsetof(GenFrame_000b35d8, f_6c) == 0x144, "GenFrame_000b35d8.f_6c");
_Static_assert(offsetof(GenFrame_000b35d8, f_68) == 0x148, "GenFrame_000b35d8.f_68");
_Static_assert(offsetof(GenFrame_000b35d8, f_64) == 0x14c, "GenFrame_000b35d8.f_64");
_Static_assert(offsetof(GenFrame_000b35d8, f_60) == 0x150, "GenFrame_000b35d8.f_60");
_Static_assert(offsetof(GenFrame_000b35d8, f_5c) == 0x154, "GenFrame_000b35d8.f_5c");
_Static_assert(offsetof(GenFrame_000b35d8, f_58) == 0x158, "GenFrame_000b35d8.f_58");
_Static_assert(offsetof(GenFrame_000b35d8, f_54) == 0x15c, "GenFrame_000b35d8.f_54");
_Static_assert(offsetof(GenFrame_000b35d8, f_50) == 0x160, "GenFrame_000b35d8.f_50");
_Static_assert(offsetof(GenFrame_000b35d8, f_4c) == 0x164, "GenFrame_000b35d8.f_4c");
_Static_assert(offsetof(GenFrame_000b35d8, f_48) == 0x168, "GenFrame_000b35d8.f_48");
struct GenFrame_000c8114 {
    u32 f_210;
    u32 f_20c;
    u32 f_208;
    u32 f_204;
    float f_200;
    u32 f_1fc;
    u32 f_1f8;
    u32 f_1f4;
    u32 f_1f0;
    u32 f_1ec;
    u32 f_1e8;
    u32 f_1e4;
    float f_1e0;
    u32 f_1dc;
    u32 f_1d8;
    u32 f_1d4;
    u32 f_1d0;
    u32 f_1cc;
    u32 f_1c8;
    u32 f_1c4;
    float f_1c0;
    u32 f_1bc;
    u32 f_1b8;
    u32 f_1b4;
    float f_1b0;
    u32 f_1ac;
    u32 f_1a8;
    u32 f_1a4;
    u32 f_1a0[3];
    u8 f_194[12];
    u32 f_188;
    float f_184;
    u32 f_180;
    u32 f_17c[6];
    u32 f_164;
    float f_160;
    u32 f_15c;
    u32 f_158[3];
    u8 f_14c[12];
    u32 f_140;
    float f_13c;
    u32 f_138;
    u32 f_134[6];
    u32 f_11c;
    float f_118;
    u32 f_114;
    u32 f_110[6];
    u32 f_f8;
    float f_f4;
    u32 f_f0;
    u32 f_ec[6];
    u32 f_d4;
    float f_d0;
    u32 f_cc;
    u32 f_c8[6];
    u32 f_b0;
    float f_ac;
    u32 f_a8;
    u32 f_a4[4];
    u8 f_94[16];
    u8 f_84[16];
    u8 f_74[20];
    GT_PTR32(GenObj_t18_GenObjNest_000c8114_1) f_60;
    s32 f_5c;
} __attribute__((aligned(16)));
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenFrame_000c8114, f_210) == 0x0, "GenFrame_000c8114.f_210");
_Static_assert(offsetof(GenFrame_000c8114, f_20c) == 0x4, "GenFrame_000c8114.f_20c");
_Static_assert(offsetof(GenFrame_000c8114, f_208) == 0x8, "GenFrame_000c8114.f_208");
_Static_assert(offsetof(GenFrame_000c8114, f_204) == 0xc, "GenFrame_000c8114.f_204");
_Static_assert(offsetof(GenFrame_000c8114, f_200) == 0x10, "GenFrame_000c8114.f_200");
_Static_assert(offsetof(GenFrame_000c8114, f_1fc) == 0x14, "GenFrame_000c8114.f_1fc");
_Static_assert(offsetof(GenFrame_000c8114, f_1f8) == 0x18, "GenFrame_000c8114.f_1f8");
_Static_assert(offsetof(GenFrame_000c8114, f_1f4) == 0x1c, "GenFrame_000c8114.f_1f4");
_Static_assert(offsetof(GenFrame_000c8114, f_1f0) == 0x20, "GenFrame_000c8114.f_1f0");
_Static_assert(offsetof(GenFrame_000c8114, f_1ec) == 0x24, "GenFrame_000c8114.f_1ec");
_Static_assert(offsetof(GenFrame_000c8114, f_1e8) == 0x28, "GenFrame_000c8114.f_1e8");
_Static_assert(offsetof(GenFrame_000c8114, f_1e4) == 0x2c, "GenFrame_000c8114.f_1e4");
_Static_assert(offsetof(GenFrame_000c8114, f_1e0) == 0x30, "GenFrame_000c8114.f_1e0");
_Static_assert(offsetof(GenFrame_000c8114, f_1dc) == 0x34, "GenFrame_000c8114.f_1dc");
_Static_assert(offsetof(GenFrame_000c8114, f_1d8) == 0x38, "GenFrame_000c8114.f_1d8");
_Static_assert(offsetof(GenFrame_000c8114, f_1d4) == 0x3c, "GenFrame_000c8114.f_1d4");
_Static_assert(offsetof(GenFrame_000c8114, f_1d0) == 0x40, "GenFrame_000c8114.f_1d0");
_Static_assert(offsetof(GenFrame_000c8114, f_1cc) == 0x44, "GenFrame_000c8114.f_1cc");
_Static_assert(offsetof(GenFrame_000c8114, f_1c8) == 0x48, "GenFrame_000c8114.f_1c8");
_Static_assert(offsetof(GenFrame_000c8114, f_1c4) == 0x4c, "GenFrame_000c8114.f_1c4");
_Static_assert(offsetof(GenFrame_000c8114, f_1c0) == 0x50, "GenFrame_000c8114.f_1c0");
_Static_assert(offsetof(GenFrame_000c8114, f_1bc) == 0x54, "GenFrame_000c8114.f_1bc");
_Static_assert(offsetof(GenFrame_000c8114, f_1b8) == 0x58, "GenFrame_000c8114.f_1b8");
_Static_assert(offsetof(GenFrame_000c8114, f_1b4) == 0x5c, "GenFrame_000c8114.f_1b4");
_Static_assert(offsetof(GenFrame_000c8114, f_1b0) == 0x60, "GenFrame_000c8114.f_1b0");
_Static_assert(offsetof(GenFrame_000c8114, f_1ac) == 0x64, "GenFrame_000c8114.f_1ac");
_Static_assert(offsetof(GenFrame_000c8114, f_1a8) == 0x68, "GenFrame_000c8114.f_1a8");
_Static_assert(offsetof(GenFrame_000c8114, f_1a4) == 0x6c, "GenFrame_000c8114.f_1a4");
_Static_assert(offsetof(GenFrame_000c8114, f_1a0) == 0x70, "GenFrame_000c8114.f_1a0");
_Static_assert(offsetof(GenFrame_000c8114, f_194) == 0x7c, "GenFrame_000c8114.f_194");
_Static_assert(offsetof(GenFrame_000c8114, f_188) == 0x88, "GenFrame_000c8114.f_188");
_Static_assert(offsetof(GenFrame_000c8114, f_184) == 0x8c, "GenFrame_000c8114.f_184");
_Static_assert(offsetof(GenFrame_000c8114, f_180) == 0x90, "GenFrame_000c8114.f_180");
_Static_assert(offsetof(GenFrame_000c8114, f_17c) == 0x94, "GenFrame_000c8114.f_17c");
_Static_assert(offsetof(GenFrame_000c8114, f_164) == 0xac, "GenFrame_000c8114.f_164");
_Static_assert(offsetof(GenFrame_000c8114, f_160) == 0xb0, "GenFrame_000c8114.f_160");
_Static_assert(offsetof(GenFrame_000c8114, f_15c) == 0xb4, "GenFrame_000c8114.f_15c");
_Static_assert(offsetof(GenFrame_000c8114, f_158) == 0xb8, "GenFrame_000c8114.f_158");
_Static_assert(offsetof(GenFrame_000c8114, f_14c) == 0xc4, "GenFrame_000c8114.f_14c");
_Static_assert(offsetof(GenFrame_000c8114, f_140) == 0xd0, "GenFrame_000c8114.f_140");
_Static_assert(offsetof(GenFrame_000c8114, f_13c) == 0xd4, "GenFrame_000c8114.f_13c");
_Static_assert(offsetof(GenFrame_000c8114, f_138) == 0xd8, "GenFrame_000c8114.f_138");
_Static_assert(offsetof(GenFrame_000c8114, f_134) == 0xdc, "GenFrame_000c8114.f_134");
_Static_assert(offsetof(GenFrame_000c8114, f_11c) == 0xf4, "GenFrame_000c8114.f_11c");
_Static_assert(offsetof(GenFrame_000c8114, f_118) == 0xf8, "GenFrame_000c8114.f_118");
_Static_assert(offsetof(GenFrame_000c8114, f_114) == 0xfc, "GenFrame_000c8114.f_114");
_Static_assert(offsetof(GenFrame_000c8114, f_110) == 0x100, "GenFrame_000c8114.f_110");
_Static_assert(offsetof(GenFrame_000c8114, f_f8) == 0x118, "GenFrame_000c8114.f_f8");
_Static_assert(offsetof(GenFrame_000c8114, f_f4) == 0x11c, "GenFrame_000c8114.f_f4");
_Static_assert(offsetof(GenFrame_000c8114, f_f0) == 0x120, "GenFrame_000c8114.f_f0");
_Static_assert(offsetof(GenFrame_000c8114, f_ec) == 0x124, "GenFrame_000c8114.f_ec");
_Static_assert(offsetof(GenFrame_000c8114, f_d4) == 0x13c, "GenFrame_000c8114.f_d4");
_Static_assert(offsetof(GenFrame_000c8114, f_d0) == 0x140, "GenFrame_000c8114.f_d0");
_Static_assert(offsetof(GenFrame_000c8114, f_cc) == 0x144, "GenFrame_000c8114.f_cc");
_Static_assert(offsetof(GenFrame_000c8114, f_c8) == 0x148, "GenFrame_000c8114.f_c8");
_Static_assert(offsetof(GenFrame_000c8114, f_b0) == 0x160, "GenFrame_000c8114.f_b0");
_Static_assert(offsetof(GenFrame_000c8114, f_ac) == 0x164, "GenFrame_000c8114.f_ac");
_Static_assert(offsetof(GenFrame_000c8114, f_a8) == 0x168, "GenFrame_000c8114.f_a8");
_Static_assert(offsetof(GenFrame_000c8114, f_a4) == 0x16c, "GenFrame_000c8114.f_a4");
_Static_assert(offsetof(GenFrame_000c8114, f_94) == 0x17c, "GenFrame_000c8114.f_94");
_Static_assert(offsetof(GenFrame_000c8114, f_84) == 0x18c, "GenFrame_000c8114.f_84");
_Static_assert(offsetof(GenFrame_000c8114, f_74) == 0x19c, "GenFrame_000c8114.f_74");
_Static_assert(offsetof(GenFrame_000c8114, f_60) == 0x1b0, "GenFrame_000c8114.f_60");
_Static_assert(offsetof(GenFrame_000c8114, f_5c) == 0x1b4, "GenFrame_000c8114.f_5c");
#endif
struct GenObj_t18_arg0_8d8667 {
    u8 pad_0[40];
    union __attribute__((packed)) {
        s32 f_28;
        u32 f_28_u32;
    };
};
_Static_assert(offsetof(GenObj_t18_arg0_8d8667, f_28) == 0x28, "GenObj_t18_arg0_8d8667.f_28");
struct GenObj_t18_000c5c08_ptr {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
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
};
_Static_assert(offsetof(GenObj_t18_000c5c08_ptr, f_0) == 0x0, "GenObj_t18_000c5c08_ptr.f_0");
_Static_assert(offsetof(GenObj_t18_000c5c08_ptr, f_4) == 0x4, "GenObj_t18_000c5c08_ptr.f_4");
_Static_assert(offsetof(GenObj_t18_000c5c08_ptr, f_8) == 0x8, "GenObj_t18_000c5c08_ptr.f_8");
_Static_assert(offsetof(GenObj_t18_000c5c08_ptr, f_c) == 0xc, "GenObj_t18_000c5c08_ptr.f_c");
_Static_assert(offsetof(GenObj_t18_000c5c08_ptr, f_10) == 0x10, "GenObj_t18_000c5c08_ptr.f_10");
_Static_assert(offsetof(GenObj_t18_000c5c08_ptr, f_14) == 0x14, "GenObj_t18_000c5c08_ptr.f_14");
_Static_assert(offsetof(GenObj_t18_000c5c08_ptr, f_18) == 0x18, "GenObj_t18_000c5c08_ptr.f_18");
_Static_assert(offsetof(GenObj_t18_000c5c08_ptr, f_1c) == 0x1c, "GenObj_t18_000c5c08_ptr.f_1c");
_Static_assert(offsetof(GenObj_t18_000c5c08_ptr, f_20) == 0x20, "GenObj_t18_000c5c08_ptr.f_20");
_Static_assert(offsetof(GenObj_t18_000c5c08_ptr, f_24) == 0x24, "GenObj_t18_000c5c08_ptr.f_24");
_Static_assert(offsetof(GenObj_t18_000c5c08_ptr, f_28) == 0x28, "GenObj_t18_000c5c08_ptr.f_28");
_Static_assert(offsetof(GenObj_t18_000c5c08_ptr, f_2c) == 0x2c, "GenObj_t18_000c5c08_ptr.f_2c");
_Static_assert(offsetof(GenObj_t18_000c5c08_ptr, f_30) == 0x30, "GenObj_t18_000c5c08_ptr.f_30");
_Static_assert(offsetof(GenObj_t18_000c5c08_ptr, f_34) == 0x34, "GenObj_t18_000c5c08_ptr.f_34");
_Static_assert(offsetof(GenObj_t18_000c5c08_ptr, f_38) == 0x38, "GenObj_t18_000c5c08_ptr.f_38");
_Static_assert(offsetof(GenObj_t18_000c5c08_ptr, f_3c) == 0x3c, "GenObj_t18_000c5c08_ptr.f_3c");
_Static_assert(offsetof(GenObj_t18_000c5c08_ptr, f_40) == 0x40, "GenObj_t18_000c5c08_ptr.f_40");
_Static_assert(offsetof(GenObj_t18_000c5c08_ptr, f_44) == 0x44, "GenObj_t18_000c5c08_ptr.f_44");
_Static_assert(offsetof(GenObj_t18_000c5c08_ptr, f_48) == 0x48, "GenObj_t18_000c5c08_ptr.f_48");
_Static_assert(offsetof(GenObj_t18_000c5c08_ptr, f_4c) == 0x4c, "GenObj_t18_000c5c08_ptr.f_4c");
_Static_assert(offsetof(GenObj_t18_000c5c08_ptr, f_50) == 0x50, "GenObj_t18_000c5c08_ptr.f_50");
_Static_assert(offsetof(GenObj_t18_000c5c08_ptr, f_54) == 0x54, "GenObj_t18_000c5c08_ptr.f_54");
_Static_assert(offsetof(GenObj_t18_000c5c08_ptr, f_58) == 0x58, "GenObj_t18_000c5c08_ptr.f_58");
_Static_assert(offsetof(GenObj_t18_000c5c08_ptr, f_5c) == 0x5c, "GenObj_t18_000c5c08_ptr.f_5c");
struct GenObj_t18_arg0_5c6261 {
    u8 pad_0[4];
    s32 f_4;
    s32 f_8;
    GT_PTR32(GenObj_t18_GenObjNest_000b0f3c_1) f_c;
    union __attribute__((packed)) {
        s32 f_10;
        u32 f_10_u32;
    };
    u32 f_14;
    s32 f_18;
    s32 f_1c;
    s32 f_20;
    u8 pad_24[4];
    GT_PTR32(GenObj_t18_000b0f3c_tmp3) f_28;
    s32 f_2c;
    s32 f_30;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t18_arg0_5c6261, f_4) == 0x4, "GenObj_t18_arg0_5c6261.f_4");
_Static_assert(offsetof(GenObj_t18_arg0_5c6261, f_8) == 0x8, "GenObj_t18_arg0_5c6261.f_8");
_Static_assert(offsetof(GenObj_t18_arg0_5c6261, f_c) == 0xc, "GenObj_t18_arg0_5c6261.f_c");
_Static_assert(offsetof(GenObj_t18_arg0_5c6261, f_10) == 0x10, "GenObj_t18_arg0_5c6261.f_10");
_Static_assert(offsetof(GenObj_t18_arg0_5c6261, f_14) == 0x14, "GenObj_t18_arg0_5c6261.f_14");
_Static_assert(offsetof(GenObj_t18_arg0_5c6261, f_18) == 0x18, "GenObj_t18_arg0_5c6261.f_18");
_Static_assert(offsetof(GenObj_t18_arg0_5c6261, f_1c) == 0x1c, "GenObj_t18_arg0_5c6261.f_1c");
_Static_assert(offsetof(GenObj_t18_arg0_5c6261, f_20) == 0x20, "GenObj_t18_arg0_5c6261.f_20");
_Static_assert(offsetof(GenObj_t18_arg0_5c6261, f_28) == 0x28, "GenObj_t18_arg0_5c6261.f_28");
_Static_assert(offsetof(GenObj_t18_arg0_5c6261, f_2c) == 0x2c, "GenObj_t18_arg0_5c6261.f_2c");
_Static_assert(offsetof(GenObj_t18_arg0_5c6261, f_30) == 0x30, "GenObj_t18_arg0_5c6261.f_30");
#endif
struct GenObj_t18_arg1_ece6aa {
    u8 pad_0[4];
    u32 f_4;
    GT_PTR32(GenObj_t18_000b0f3c_tmp) f_8;
    s32 f_c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t18_arg1_ece6aa, f_4) == 0x4, "GenObj_t18_arg1_ece6aa.f_4");
_Static_assert(offsetof(GenObj_t18_arg1_ece6aa, f_8) == 0x8, "GenObj_t18_arg1_ece6aa.f_8");
_Static_assert(offsetof(GenObj_t18_arg1_ece6aa, f_c) == 0xc, "GenObj_t18_arg1_ece6aa.f_c");
#endif
struct __attribute__((packed)) GenObj_t18_000b0f3c_tmp3 {
    u8 pad_0[2];
    u16 f_2;
    u8 pad_4[4];
    s32 f_8;
    u8 pad_c[136];
    union __attribute__((packed)) {
        union {
            GT_PTR32(GenObj_t18_000b0f3c_tmp) f_94;
            GT_PTR32(GenObj_t18_000b0f3c_tmp) f_94_ptr1;
        };
        struct { u8 pad_alias_97_f_97[3]; GT_PTR32(GenObj_t18_000b0f3c_tmp) f_97; } __attribute__((packed));
    };
    u8 pad_9b[11];
    s8 f_a6;
    union __attribute__((packed)) {
        s8 f_a7;
        u8 f_a7_u8;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t18_000b0f3c_tmp3, f_2) == 0x2, "GenObj_t18_000b0f3c_tmp3.f_2");
_Static_assert(offsetof(GenObj_t18_000b0f3c_tmp3, f_8) == 0x8, "GenObj_t18_000b0f3c_tmp3.f_8");
_Static_assert(offsetof(GenObj_t18_000b0f3c_tmp3, f_94) == 0x94, "GenObj_t18_000b0f3c_tmp3.f_94");
_Static_assert(offsetof(GenObj_t18_000b0f3c_tmp3, f_97) == 0x97, "GenObj_t18_000b0f3c_tmp3.f_97");
_Static_assert(offsetof(GenObj_t18_000b0f3c_tmp3, f_a6) == 0xa6, "GenObj_t18_000b0f3c_tmp3.f_a6");
_Static_assert(offsetof(GenObj_t18_000b0f3c_tmp3, f_a7) == 0xa7, "GenObj_t18_000b0f3c_tmp3.f_a7");
#endif
struct GenObj_t18_000b0f3c_tmp {
    u8 pad_0[24];
    s32 f_18;
};
_Static_assert(offsetof(GenObj_t18_000b0f3c_tmp, f_18) == 0x18, "GenObj_t18_000b0f3c_tmp.f_18");
struct GenObj_t18_GenObjNest_000b0f3c_1 {
    u8 pad_0[3];
    s8 f_3;
};
_Static_assert(offsetof(GenObj_t18_GenObjNest_000b0f3c_1, f_3) == 0x3, "GenObj_t18_GenObjNest_000b0f3c_1.f_3");
struct GenObj_t18_arg0_b00ad3 {
    u32 f_0;
    GT_PTR32(GenObj_t18_GenObjNest_000bba4c_3) f_4;
    GT_PTR32(GenObj_t18_000bba4c_tmp4) f_8;
    u8 pad_c[24];
    GT_PTR32(GenObj_t18_000bba4c_tmp3) f_24;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t18_arg0_b00ad3, f_0) == 0x0, "GenObj_t18_arg0_b00ad3.f_0");
_Static_assert(offsetof(GenObj_t18_arg0_b00ad3, f_4) == 0x4, "GenObj_t18_arg0_b00ad3.f_4");
_Static_assert(offsetof(GenObj_t18_arg0_b00ad3, f_8) == 0x8, "GenObj_t18_arg0_b00ad3.f_8");
_Static_assert(offsetof(GenObj_t18_arg0_b00ad3, f_24) == 0x24, "GenObj_t18_arg0_b00ad3.f_24");
#endif
struct GenObj_t18_000bba4c_tmp3 {
    u8 pad_0[12];
    union __attribute__((packed)) {
        s16 f_c;
        u16 f_c_u16;
    };
    u8 pad_e[2];
    union __attribute__((packed)) {
        s8 f_10;
        u8 f_10_u8;
    };
    u8 pad_11[15];
    float f_20;
    u8 pad_24[4];
    float f_28;
    float f_2c;
    u8 pad_30[20];
    float f_44;
    u16 f_48;
    u8 pad_4a[7];
    s8 f_51;
    s8 f_52;
    u8 pad_53[13];
    float f_60;
    u8 pad_64[10];
    u8 f_6e;
    u8 pad_6f[39];
    u8 f_96;
};
_Static_assert(offsetof(GenObj_t18_000bba4c_tmp3, f_c) == 0xc, "GenObj_t18_000bba4c_tmp3.f_c");
_Static_assert(offsetof(GenObj_t18_000bba4c_tmp3, f_10) == 0x10, "GenObj_t18_000bba4c_tmp3.f_10");
_Static_assert(offsetof(GenObj_t18_000bba4c_tmp3, f_20) == 0x20, "GenObj_t18_000bba4c_tmp3.f_20");
_Static_assert(offsetof(GenObj_t18_000bba4c_tmp3, f_28) == 0x28, "GenObj_t18_000bba4c_tmp3.f_28");
_Static_assert(offsetof(GenObj_t18_000bba4c_tmp3, f_2c) == 0x2c, "GenObj_t18_000bba4c_tmp3.f_2c");
_Static_assert(offsetof(GenObj_t18_000bba4c_tmp3, f_44) == 0x44, "GenObj_t18_000bba4c_tmp3.f_44");
_Static_assert(offsetof(GenObj_t18_000bba4c_tmp3, f_48) == 0x48, "GenObj_t18_000bba4c_tmp3.f_48");
_Static_assert(offsetof(GenObj_t18_000bba4c_tmp3, f_51) == 0x51, "GenObj_t18_000bba4c_tmp3.f_51");
_Static_assert(offsetof(GenObj_t18_000bba4c_tmp3, f_52) == 0x52, "GenObj_t18_000bba4c_tmp3.f_52");
_Static_assert(offsetof(GenObj_t18_000bba4c_tmp3, f_60) == 0x60, "GenObj_t18_000bba4c_tmp3.f_60");
_Static_assert(offsetof(GenObj_t18_000bba4c_tmp3, f_6e) == 0x6e, "GenObj_t18_000bba4c_tmp3.f_6e");
_Static_assert(offsetof(GenObj_t18_000bba4c_tmp3, f_96) == 0x96, "GenObj_t18_000bba4c_tmp3.f_96");
struct GenObj_t18_000bba4c_tmp4 {
    u8 pad_0[1716];
    union __attribute__((packed)) {
        float f_6b4;
        u32 f_6b4_u32;
    };
    u8 pad_6b8[12];
    float f_6c4;
};
_Static_assert(offsetof(GenObj_t18_000bba4c_tmp4, f_6b4) == 0x6b4, "GenObj_t18_000bba4c_tmp4.f_6b4");
_Static_assert(offsetof(GenObj_t18_000bba4c_tmp4, f_6c4) == 0x6c4, "GenObj_t18_000bba4c_tmp4.f_6c4");
struct GenObj_t18_000bba4c_tmp2 {
    u8 pad_0[12];
    GT_PTR32(GenObj_t18_GenObjNest_000bba4c_1) f_c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t18_000bba4c_tmp2, f_c) == 0xc, "GenObj_t18_000bba4c_tmp2.f_c");
#endif
struct GenObj_t18_GenObjNest_000bba4c_1 {
    u8 pad_0[1716];
    float f_6b4;
};
_Static_assert(offsetof(GenObj_t18_GenObjNest_000bba4c_1, f_6b4) == 0x6b4, "GenObj_t18_GenObjNest_000bba4c_1.f_6b4");
struct GenObj_t18_GenObjNest_000bba4c_2 {
    u8 pad_0[1716];
    float f_6b4;
    u8 pad_6b8[12];
    float f_6c4;
};
_Static_assert(offsetof(GenObj_t18_GenObjNest_000bba4c_2, f_6b4) == 0x6b4, "GenObj_t18_GenObjNest_000bba4c_2.f_6b4");
_Static_assert(offsetof(GenObj_t18_GenObjNest_000bba4c_2, f_6c4) == 0x6c4, "GenObj_t18_GenObjNest_000bba4c_2.f_6c4");
struct GenObj_t18_GenObjNest_000bba4c_3 {
    u8 pad_0[5036];
    float f_13ac;
};
_Static_assert(offsetof(GenObj_t18_GenObjNest_000bba4c_3, f_13ac) == 0x13ac, "GenObj_t18_GenObjNest_000bba4c_3.f_13ac");
struct GenObj_t18_arg0_624d60 {
    GT_PTR32(GenObj_t18_000e1454_tmp4) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t18_arg0_624d60, f_0) == 0x0, "GenObj_t18_arg0_624d60.f_0");
#endif
struct __attribute__((packed)) GenObj_t18_000e1454_tmp4 {
    u8 pad_0[276];
    union __attribute__((packed)) {
        s32 f_114;
        GT_PTR32(void) f_114_ptr;
    };
    u8 pad_118[4];
    union __attribute__((packed)) {
        s32 f_11c;
        u32 f_11c_u32;
    };
    u8 pad_120[1012];
    union __attribute__((packed)) {
        u8 f_514;
        u8 pad_515[4];
        u8 f_514_u8;
    };
    u8 pad_518[4];
    u32 f_51c;
    u8 pad_520[6];
    union __attribute__((packed)) {
        u32 f_526;
        u8 f_526_u8;
    };
    u8 pad_52a[30];
    union { GT_PTR32(GenObj_t18_000e1454_tmp2) f_548; s32 f_548_s32; };
    union __attribute__((packed)) {
        s32 f_54c;
        GT_PTR32(void) f_54c_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t18_000e1454_tmp4, f_114) == 0x114, "GenObj_t18_000e1454_tmp4.f_114");
_Static_assert(offsetof(GenObj_t18_000e1454_tmp4, f_11c) == 0x11c, "GenObj_t18_000e1454_tmp4.f_11c");
_Static_assert(offsetof(GenObj_t18_000e1454_tmp4, f_514) == 0x514, "GenObj_t18_000e1454_tmp4.f_514");
_Static_assert(offsetof(GenObj_t18_000e1454_tmp4, f_51c) == 0x51c, "GenObj_t18_000e1454_tmp4.f_51c");
_Static_assert(offsetof(GenObj_t18_000e1454_tmp4, f_526) == 0x526, "GenObj_t18_000e1454_tmp4.f_526");
_Static_assert(offsetof(GenObj_t18_000e1454_tmp4, f_548) == 0x548, "GenObj_t18_000e1454_tmp4.f_548");
_Static_assert(offsetof(GenObj_t18_000e1454_tmp4, f_54c) == 0x54c, "GenObj_t18_000e1454_tmp4.f_54c");
#endif
struct GenObj_t18_arg1_0b0324 {
    u8 f_0;
    u8 f_1;
    u16 f_2;
    u8 pad_4[6];
    u16 f_a;
    u16 f_c;
    u8 f_e;
    u8 pad_f[1];
    u16 f_10;
    u8 pad_12[1];
    u8 f_13;
    u32 f_14;
    u8 f_18;
    u8 f_19;
    u8 f_1a;
    u8 f_1b;
    u8 pad_1c[4];
    u32 f_20;
    u32 f_24;
    u32 f_28;
    u32 f_2c;
    s32 f_30;
    union __attribute__((packed)) {
        GT_PTR32(GenObj_t18_000e1454_tmp2) f_34;
        GT_PTR32(GenObj_t18_000e1454_tmp2) f_34_ptr1;
    };
    u32 f_38;
    u32 f_3c;
    union __attribute__((packed)) {
        GT_PTR32(GenObj_t18_000e1454_tmp2) f_40;
        GT_PTR32(GenObj_t18_000e1454_tmp2) f_40_ptr1;
    };
    union __attribute__((packed)) {
        GT_PTR32(GenObj_t18_000e1454_tmp4) f_44;
        GT_PTR32(GenObj_t18_000e1454_tmp4) f_44_ptr1;
    };
    u32 f_48;
    u32 f_4c;
    u32 f_50;
    u32 f_54;
    u32 f_58;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t18_arg1_0b0324, f_0) == 0x0, "GenObj_t18_arg1_0b0324.f_0");
_Static_assert(offsetof(GenObj_t18_arg1_0b0324, f_1) == 0x1, "GenObj_t18_arg1_0b0324.f_1");
_Static_assert(offsetof(GenObj_t18_arg1_0b0324, f_2) == 0x2, "GenObj_t18_arg1_0b0324.f_2");
_Static_assert(offsetof(GenObj_t18_arg1_0b0324, f_a) == 0xa, "GenObj_t18_arg1_0b0324.f_a");
_Static_assert(offsetof(GenObj_t18_arg1_0b0324, f_c) == 0xc, "GenObj_t18_arg1_0b0324.f_c");
_Static_assert(offsetof(GenObj_t18_arg1_0b0324, f_e) == 0xe, "GenObj_t18_arg1_0b0324.f_e");
_Static_assert(offsetof(GenObj_t18_arg1_0b0324, f_10) == 0x10, "GenObj_t18_arg1_0b0324.f_10");
_Static_assert(offsetof(GenObj_t18_arg1_0b0324, f_13) == 0x13, "GenObj_t18_arg1_0b0324.f_13");
_Static_assert(offsetof(GenObj_t18_arg1_0b0324, f_14) == 0x14, "GenObj_t18_arg1_0b0324.f_14");
_Static_assert(offsetof(GenObj_t18_arg1_0b0324, f_18) == 0x18, "GenObj_t18_arg1_0b0324.f_18");
_Static_assert(offsetof(GenObj_t18_arg1_0b0324, f_19) == 0x19, "GenObj_t18_arg1_0b0324.f_19");
_Static_assert(offsetof(GenObj_t18_arg1_0b0324, f_1a) == 0x1a, "GenObj_t18_arg1_0b0324.f_1a");
_Static_assert(offsetof(GenObj_t18_arg1_0b0324, f_1b) == 0x1b, "GenObj_t18_arg1_0b0324.f_1b");
_Static_assert(offsetof(GenObj_t18_arg1_0b0324, f_20) == 0x20, "GenObj_t18_arg1_0b0324.f_20");
_Static_assert(offsetof(GenObj_t18_arg1_0b0324, f_24) == 0x24, "GenObj_t18_arg1_0b0324.f_24");
_Static_assert(offsetof(GenObj_t18_arg1_0b0324, f_28) == 0x28, "GenObj_t18_arg1_0b0324.f_28");
_Static_assert(offsetof(GenObj_t18_arg1_0b0324, f_2c) == 0x2c, "GenObj_t18_arg1_0b0324.f_2c");
_Static_assert(offsetof(GenObj_t18_arg1_0b0324, f_30) == 0x30, "GenObj_t18_arg1_0b0324.f_30");
_Static_assert(offsetof(GenObj_t18_arg1_0b0324, f_34) == 0x34, "GenObj_t18_arg1_0b0324.f_34");
_Static_assert(offsetof(GenObj_t18_arg1_0b0324, f_38) == 0x38, "GenObj_t18_arg1_0b0324.f_38");
_Static_assert(offsetof(GenObj_t18_arg1_0b0324, f_3c) == 0x3c, "GenObj_t18_arg1_0b0324.f_3c");
_Static_assert(offsetof(GenObj_t18_arg1_0b0324, f_40) == 0x40, "GenObj_t18_arg1_0b0324.f_40");
_Static_assert(offsetof(GenObj_t18_arg1_0b0324, f_44) == 0x44, "GenObj_t18_arg1_0b0324.f_44");
_Static_assert(offsetof(GenObj_t18_arg1_0b0324, f_48) == 0x48, "GenObj_t18_arg1_0b0324.f_48");
_Static_assert(offsetof(GenObj_t18_arg1_0b0324, f_4c) == 0x4c, "GenObj_t18_arg1_0b0324.f_4c");
_Static_assert(offsetof(GenObj_t18_arg1_0b0324, f_50) == 0x50, "GenObj_t18_arg1_0b0324.f_50");
_Static_assert(offsetof(GenObj_t18_arg1_0b0324, f_54) == 0x54, "GenObj_t18_arg1_0b0324.f_54");
_Static_assert(offsetof(GenObj_t18_arg1_0b0324, f_58) == 0x58, "GenObj_t18_arg1_0b0324.f_58");
#endif
struct GenObj_t18_000e1454_tmp2 {
    u8 pad_0[640];
    s8 f_280;
    u8 pad_281[655];
    u32 f_510;
    u8 f_514;
};
_Static_assert(offsetof(GenObj_t18_000e1454_tmp2, f_280) == 0x280, "GenObj_t18_000e1454_tmp2.f_280");
_Static_assert(offsetof(GenObj_t18_000e1454_tmp2, f_510) == 0x510, "GenObj_t18_000e1454_tmp2.f_510");
_Static_assert(offsetof(GenObj_t18_000e1454_tmp2, f_514) == 0x514, "GenObj_t18_000e1454_tmp2.f_514");
struct GenObj_t18_000e1454_ptr3 {
    u8 f_0;
    u8 f_1;
    u8 pad_2[8];
    u16 f_a;
    u16 f_c;
    u8 f_e;
    u8 pad_f[1];
    u16 f_10;
    u8 pad_12[1];
    u8 f_13;
    u32 f_14;
    u8 f_18;
    u8 f_19;
    u8 f_1a;
    u8 f_1b;
    u8 pad_1c[4];
    u32 f_20;
    u32 f_24;
    u32 f_28;
    u32 f_2c;
    s32 f_30;
    union { GT_PTR32(GenObj_t18_000e1454_tmp2) f_34; s32 f_34_s32; };
    u32 f_38;
    u32 f_3c;
    GT_PTR32(GenObj_t18_000e1454_tmp2) f_40;
    GT_PTR32(GenObj_t18_000e1454_tmp4) f_44;
    u32 f_48;
    u32 f_4c;
    u32 f_50;
    u32 f_54;
    u32 f_58;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t18_000e1454_ptr3, f_0) == 0x0, "GenObj_t18_000e1454_ptr3.f_0");
_Static_assert(offsetof(GenObj_t18_000e1454_ptr3, f_1) == 0x1, "GenObj_t18_000e1454_ptr3.f_1");
_Static_assert(offsetof(GenObj_t18_000e1454_ptr3, f_a) == 0xa, "GenObj_t18_000e1454_ptr3.f_a");
_Static_assert(offsetof(GenObj_t18_000e1454_ptr3, f_c) == 0xc, "GenObj_t18_000e1454_ptr3.f_c");
_Static_assert(offsetof(GenObj_t18_000e1454_ptr3, f_e) == 0xe, "GenObj_t18_000e1454_ptr3.f_e");
_Static_assert(offsetof(GenObj_t18_000e1454_ptr3, f_10) == 0x10, "GenObj_t18_000e1454_ptr3.f_10");
_Static_assert(offsetof(GenObj_t18_000e1454_ptr3, f_13) == 0x13, "GenObj_t18_000e1454_ptr3.f_13");
_Static_assert(offsetof(GenObj_t18_000e1454_ptr3, f_14) == 0x14, "GenObj_t18_000e1454_ptr3.f_14");
_Static_assert(offsetof(GenObj_t18_000e1454_ptr3, f_18) == 0x18, "GenObj_t18_000e1454_ptr3.f_18");
_Static_assert(offsetof(GenObj_t18_000e1454_ptr3, f_19) == 0x19, "GenObj_t18_000e1454_ptr3.f_19");
_Static_assert(offsetof(GenObj_t18_000e1454_ptr3, f_1a) == 0x1a, "GenObj_t18_000e1454_ptr3.f_1a");
_Static_assert(offsetof(GenObj_t18_000e1454_ptr3, f_1b) == 0x1b, "GenObj_t18_000e1454_ptr3.f_1b");
_Static_assert(offsetof(GenObj_t18_000e1454_ptr3, f_20) == 0x20, "GenObj_t18_000e1454_ptr3.f_20");
_Static_assert(offsetof(GenObj_t18_000e1454_ptr3, f_24) == 0x24, "GenObj_t18_000e1454_ptr3.f_24");
_Static_assert(offsetof(GenObj_t18_000e1454_ptr3, f_28) == 0x28, "GenObj_t18_000e1454_ptr3.f_28");
_Static_assert(offsetof(GenObj_t18_000e1454_ptr3, f_2c) == 0x2c, "GenObj_t18_000e1454_ptr3.f_2c");
_Static_assert(offsetof(GenObj_t18_000e1454_ptr3, f_30) == 0x30, "GenObj_t18_000e1454_ptr3.f_30");
_Static_assert(offsetof(GenObj_t18_000e1454_ptr3, f_34) == 0x34, "GenObj_t18_000e1454_ptr3.f_34");
_Static_assert(offsetof(GenObj_t18_000e1454_ptr3, f_38) == 0x38, "GenObj_t18_000e1454_ptr3.f_38");
_Static_assert(offsetof(GenObj_t18_000e1454_ptr3, f_3c) == 0x3c, "GenObj_t18_000e1454_ptr3.f_3c");
_Static_assert(offsetof(GenObj_t18_000e1454_ptr3, f_40) == 0x40, "GenObj_t18_000e1454_ptr3.f_40");
_Static_assert(offsetof(GenObj_t18_000e1454_ptr3, f_44) == 0x44, "GenObj_t18_000e1454_ptr3.f_44");
_Static_assert(offsetof(GenObj_t18_000e1454_ptr3, f_48) == 0x48, "GenObj_t18_000e1454_ptr3.f_48");
_Static_assert(offsetof(GenObj_t18_000e1454_ptr3, f_4c) == 0x4c, "GenObj_t18_000e1454_ptr3.f_4c");
_Static_assert(offsetof(GenObj_t18_000e1454_ptr3, f_50) == 0x50, "GenObj_t18_000e1454_ptr3.f_50");
_Static_assert(offsetof(GenObj_t18_000e1454_ptr3, f_54) == 0x54, "GenObj_t18_000e1454_ptr3.f_54");
_Static_assert(offsetof(GenObj_t18_000e1454_ptr3, f_58) == 0x58, "GenObj_t18_000e1454_ptr3.f_58");
#endif
struct GenObj_t18_000e1454_ptr2 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
};
_Static_assert(offsetof(GenObj_t18_000e1454_ptr2, f_0) == 0x0, "GenObj_t18_000e1454_ptr2.f_0");
_Static_assert(offsetof(GenObj_t18_000e1454_ptr2, f_4) == 0x4, "GenObj_t18_000e1454_ptr2.f_4");
_Static_assert(offsetof(GenObj_t18_000e1454_ptr2, f_8) == 0x8, "GenObj_t18_000e1454_ptr2.f_8");
_Static_assert(offsetof(GenObj_t18_000e1454_ptr2, f_c) == 0xc, "GenObj_t18_000e1454_ptr2.f_c");
struct GenObj_t18_GenObjNest_000e1454_1 {
    u8 pad_0[276];
    s32 f_114;
    u8 pad_118[4];
    s32 f_11c;
    u8 pad_120[1012];
    u8 f_514;
    u8 pad_515[17];
    u8 f_526;
};
_Static_assert(offsetof(GenObj_t18_GenObjNest_000e1454_1, f_114) == 0x114, "GenObj_t18_GenObjNest_000e1454_1.f_114");
_Static_assert(offsetof(GenObj_t18_GenObjNest_000e1454_1, f_11c) == 0x11c, "GenObj_t18_GenObjNest_000e1454_1.f_11c");
_Static_assert(offsetof(GenObj_t18_GenObjNest_000e1454_1, f_514) == 0x514, "GenObj_t18_GenObjNest_000e1454_1.f_514");
_Static_assert(offsetof(GenObj_t18_GenObjNest_000e1454_1, f_526) == 0x526, "GenObj_t18_GenObjNest_000e1454_1.f_526");
struct GenObj_t18_arg0_0ccf56 {
    u8 pad_0[4];
    union __attribute__((packed)) {
        s32 f_4;
        GT_PTR32(void) f_4_ptr;
    };
    s16 f_8;
    u8 pad_a[26];
    GT_PTR32(GenObj_t18_GenObjNest_000efbc4_1) f_24;
    s32 f_28;
    float f_2c;
    float f_30;
    u8 pad_34[8];
    s32 f_3c;
    u8 pad_40[368];
    union __attribute__((packed)) {
        u32 f_1b0;
        GT_PTR32(u8) f_1b0_ptr1;
        GT_PTR32(void) f_1b0_ptr2;
        GT_PTR32(void) f_1b0_ptr3;
    };
    u32 f_1b4;
    float f_1b8;
    float f_1bc;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t18_arg0_0ccf56, f_4) == 0x4, "GenObj_t18_arg0_0ccf56.f_4");
_Static_assert(offsetof(GenObj_t18_arg0_0ccf56, f_8) == 0x8, "GenObj_t18_arg0_0ccf56.f_8");
_Static_assert(offsetof(GenObj_t18_arg0_0ccf56, f_24) == 0x24, "GenObj_t18_arg0_0ccf56.f_24");
_Static_assert(offsetof(GenObj_t18_arg0_0ccf56, f_28) == 0x28, "GenObj_t18_arg0_0ccf56.f_28");
_Static_assert(offsetof(GenObj_t18_arg0_0ccf56, f_2c) == 0x2c, "GenObj_t18_arg0_0ccf56.f_2c");
_Static_assert(offsetof(GenObj_t18_arg0_0ccf56, f_30) == 0x30, "GenObj_t18_arg0_0ccf56.f_30");
_Static_assert(offsetof(GenObj_t18_arg0_0ccf56, f_3c) == 0x3c, "GenObj_t18_arg0_0ccf56.f_3c");
_Static_assert(offsetof(GenObj_t18_arg0_0ccf56, f_1b0) == 0x1b0, "GenObj_t18_arg0_0ccf56.f_1b0");
_Static_assert(offsetof(GenObj_t18_arg0_0ccf56, f_1b4) == 0x1b4, "GenObj_t18_arg0_0ccf56.f_1b4");
_Static_assert(offsetof(GenObj_t18_arg0_0ccf56, f_1b8) == 0x1b8, "GenObj_t18_arg0_0ccf56.f_1b8");
_Static_assert(offsetof(GenObj_t18_arg0_0ccf56, f_1bc) == 0x1bc, "GenObj_t18_arg0_0ccf56.f_1bc");
#endif
struct GenObj_t18_000efbc4_fval3 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
_Static_assert(offsetof(GenObj_t18_000efbc4_fval3, f_0) == 0x0, "GenObj_t18_000efbc4_fval3.f_0");
_Static_assert(offsetof(GenObj_t18_000efbc4_fval3, f_4) == 0x4, "GenObj_t18_000efbc4_fval3.f_4");
_Static_assert(offsetof(GenObj_t18_000efbc4_fval3, f_8) == 0x8, "GenObj_t18_000efbc4_fval3.f_8");
_Static_assert(offsetof(GenObj_t18_000efbc4_fval3, f_c) == 0xc, "GenObj_t18_000efbc4_fval3.f_c");
struct GenObj_t18_GenObjNest_000efbc4_1 {
    u8 pad_0[24];
    s32 f_18;
};
_Static_assert(offsetof(GenObj_t18_GenObjNest_000efbc4_1, f_18) == 0x18, "GenObj_t18_GenObjNest_000efbc4_1.f_18");
struct GenObj_t18_arg0_2ca8db {
    u8 f_0;
    u8 f_1;
    u8 f_2;
    u8 pad_3[1];
    float f_4;
    u8 f_8;
    u8 f_9;
    u8 pad_a[2];
    u8 f_c;
    u8 f_d;
    u8 f_e;
    u8 f_f;
    u8 pad_10[4];
    float f_14;
    float f_18;
    float f_1c;
    float f_20;
    float f_24;
    float f_28;
    u8 pad_2c[4];
    float f_30;
    float f_34;
    float f_38;
    float f_3c;
    float f_40;
    float f_44;
    float f_48;
    u8 pad_4c[20];
    float f_60;
    u8 pad_64[20];
    float f_78;
    float f_7c;
    u8 pad_80[4];
    float f_84;
    float f_88;
    float f_8c;
    float f_90;
    float f_94;
    float f_98;
    float f_9c;
    float f_a0;
    float f_a4;
    float f_a8;
    float f_ac;
    float f_b0;
    u8 pad_b4[24];
    float f_cc;
    float f_d0;
    float f_d4;
    float f_d8;
    float f_dc;
    float f_e0;
    u8 pad_e4[24];
    float f_fc;
    float f_100;
    u8 pad_104[44];
    float f_130;
    u8 pad_134[100];
    float f_198;
    float f_19c;
    float f_1a0;
    float f_1a4;
    float f_1a8;
    float f_1ac;
    float f_1b0;
    u8 pad_1b4[20];
    float f_1c8;
    u8 pad_1cc[20];
    float f_1e0;
    u8 pad_1e4[20];
    float f_1f8;
    u8 pad_1fc[20];
    float f_210;
    u8 pad_214[68];
    float f_258;
    float f_25c;
    u8 pad_260[12];
    float f_26c;
    u8 pad_270[24];
    float f_288;
    float f_28c;
    float f_290;
    u8 pad_294[12];
    float f_2a0;
};
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_0) == 0x0, "GenObj_t18_arg0_2ca8db.f_0");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_1) == 0x1, "GenObj_t18_arg0_2ca8db.f_1");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_2) == 0x2, "GenObj_t18_arg0_2ca8db.f_2");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_4) == 0x4, "GenObj_t18_arg0_2ca8db.f_4");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_8) == 0x8, "GenObj_t18_arg0_2ca8db.f_8");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_9) == 0x9, "GenObj_t18_arg0_2ca8db.f_9");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_c) == 0xc, "GenObj_t18_arg0_2ca8db.f_c");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_d) == 0xd, "GenObj_t18_arg0_2ca8db.f_d");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_e) == 0xe, "GenObj_t18_arg0_2ca8db.f_e");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_f) == 0xf, "GenObj_t18_arg0_2ca8db.f_f");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_14) == 0x14, "GenObj_t18_arg0_2ca8db.f_14");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_18) == 0x18, "GenObj_t18_arg0_2ca8db.f_18");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_1c) == 0x1c, "GenObj_t18_arg0_2ca8db.f_1c");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_20) == 0x20, "GenObj_t18_arg0_2ca8db.f_20");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_24) == 0x24, "GenObj_t18_arg0_2ca8db.f_24");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_28) == 0x28, "GenObj_t18_arg0_2ca8db.f_28");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_30) == 0x30, "GenObj_t18_arg0_2ca8db.f_30");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_34) == 0x34, "GenObj_t18_arg0_2ca8db.f_34");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_38) == 0x38, "GenObj_t18_arg0_2ca8db.f_38");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_3c) == 0x3c, "GenObj_t18_arg0_2ca8db.f_3c");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_40) == 0x40, "GenObj_t18_arg0_2ca8db.f_40");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_44) == 0x44, "GenObj_t18_arg0_2ca8db.f_44");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_48) == 0x48, "GenObj_t18_arg0_2ca8db.f_48");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_60) == 0x60, "GenObj_t18_arg0_2ca8db.f_60");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_78) == 0x78, "GenObj_t18_arg0_2ca8db.f_78");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_7c) == 0x7c, "GenObj_t18_arg0_2ca8db.f_7c");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_84) == 0x84, "GenObj_t18_arg0_2ca8db.f_84");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_88) == 0x88, "GenObj_t18_arg0_2ca8db.f_88");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_8c) == 0x8c, "GenObj_t18_arg0_2ca8db.f_8c");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_90) == 0x90, "GenObj_t18_arg0_2ca8db.f_90");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_94) == 0x94, "GenObj_t18_arg0_2ca8db.f_94");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_98) == 0x98, "GenObj_t18_arg0_2ca8db.f_98");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_9c) == 0x9c, "GenObj_t18_arg0_2ca8db.f_9c");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_a0) == 0xa0, "GenObj_t18_arg0_2ca8db.f_a0");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_a4) == 0xa4, "GenObj_t18_arg0_2ca8db.f_a4");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_a8) == 0xa8, "GenObj_t18_arg0_2ca8db.f_a8");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_ac) == 0xac, "GenObj_t18_arg0_2ca8db.f_ac");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_b0) == 0xb0, "GenObj_t18_arg0_2ca8db.f_b0");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_cc) == 0xcc, "GenObj_t18_arg0_2ca8db.f_cc");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_d0) == 0xd0, "GenObj_t18_arg0_2ca8db.f_d0");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_d4) == 0xd4, "GenObj_t18_arg0_2ca8db.f_d4");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_d8) == 0xd8, "GenObj_t18_arg0_2ca8db.f_d8");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_dc) == 0xdc, "GenObj_t18_arg0_2ca8db.f_dc");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_e0) == 0xe0, "GenObj_t18_arg0_2ca8db.f_e0");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_fc) == 0xfc, "GenObj_t18_arg0_2ca8db.f_fc");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_100) == 0x100, "GenObj_t18_arg0_2ca8db.f_100");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_130) == 0x130, "GenObj_t18_arg0_2ca8db.f_130");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_198) == 0x198, "GenObj_t18_arg0_2ca8db.f_198");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_19c) == 0x19c, "GenObj_t18_arg0_2ca8db.f_19c");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_1a0) == 0x1a0, "GenObj_t18_arg0_2ca8db.f_1a0");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_1a4) == 0x1a4, "GenObj_t18_arg0_2ca8db.f_1a4");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_1a8) == 0x1a8, "GenObj_t18_arg0_2ca8db.f_1a8");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_1ac) == 0x1ac, "GenObj_t18_arg0_2ca8db.f_1ac");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_1b0) == 0x1b0, "GenObj_t18_arg0_2ca8db.f_1b0");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_1c8) == 0x1c8, "GenObj_t18_arg0_2ca8db.f_1c8");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_1e0) == 0x1e0, "GenObj_t18_arg0_2ca8db.f_1e0");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_1f8) == 0x1f8, "GenObj_t18_arg0_2ca8db.f_1f8");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_210) == 0x210, "GenObj_t18_arg0_2ca8db.f_210");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_258) == 0x258, "GenObj_t18_arg0_2ca8db.f_258");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_25c) == 0x25c, "GenObj_t18_arg0_2ca8db.f_25c");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_26c) == 0x26c, "GenObj_t18_arg0_2ca8db.f_26c");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_288) == 0x288, "GenObj_t18_arg0_2ca8db.f_288");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_28c) == 0x28c, "GenObj_t18_arg0_2ca8db.f_28c");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_290) == 0x290, "GenObj_t18_arg0_2ca8db.f_290");
_Static_assert(offsetof(GenObj_t18_arg0_2ca8db, f_2a0) == 0x2a0, "GenObj_t18_arg0_2ca8db.f_2a0");
struct GenObj_t18_arg1_38add4 {
    u8 f_0;
    u8 f_1;
    u8 f_2;
    u8 f_3;
    u8 pad_4[5];
    u8 f_9;
    u8 f_a;
    u8 f_b;
    u8 f_c;
    u8 f_d;
    u8 f_e;
    u8 pad_f[1];
    u8 f_10;
    u8 f_11;
    u8 f_12;
    u8 f_13;
    u8 f_14;
    u8 f_15;
    u8 f_16;
    u8 pad_17[5];
    u8 f_1c;
    u8 pad_1d[7];
    u8 f_24;
    u8 f_25;
    u8 pad_26[2];
    u8 f_28;
    u8 f_29;
    u8 f_2a;
    u8 f_2b;
    u8 f_2c;
    u8 f_2d;
    u8 f_2e;
    u8 pad_2f[1];
    u8 f_30;
    u8 f_31;
    u8 f_32;
    u8 pad_33[1];
    u8 f_34;
    u8 f_35;
    u8 pad_36[3];
    u8 f_39;
    u8 f_3a;
    u8 f_3b;
    u8 f_3c;
    u8 f_3d;
    u8 f_3e;
    u8 pad_3f[1];
    u8 f_40;
    u8 f_41;
    u8 f_42;
    u8 f_43;
    u8 f_44;
    u8 f_45;
    u8 f_46;
    u8 f_47;
    u8 f_48;
    u8 pad_49[11];
    u8 f_54;
    u8 pad_55[11];
    u8 f_60;
    u8 f_61;
    u8 f_62;
    u8 f_63;
    u8 f_64;
    u8 f_65;
    u8 f_66;
    u8 pad_67[5];
    u8 f_6c;
    u8 pad_6d[5];
    u8 f_72;
    u8 pad_73[5];
    u8 f_78;
    u8 pad_79[5];
    u8 f_7e;
    u8 pad_7f[5];
    u8 f_84;
    u8 pad_85[1];
    u8 f_86;
    u8 f_87;
    u8 f_88;
    u8 pad_89[3];
    u8 f_8c;
    u8 pad_8d[3];
    u8 f_90;
    u8 pad_91[3];
    u8 f_94;
};
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_0) == 0x0, "GenObj_t18_arg1_38add4.f_0");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_1) == 0x1, "GenObj_t18_arg1_38add4.f_1");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_2) == 0x2, "GenObj_t18_arg1_38add4.f_2");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_3) == 0x3, "GenObj_t18_arg1_38add4.f_3");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_9) == 0x9, "GenObj_t18_arg1_38add4.f_9");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_a) == 0xa, "GenObj_t18_arg1_38add4.f_a");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_b) == 0xb, "GenObj_t18_arg1_38add4.f_b");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_c) == 0xc, "GenObj_t18_arg1_38add4.f_c");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_d) == 0xd, "GenObj_t18_arg1_38add4.f_d");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_e) == 0xe, "GenObj_t18_arg1_38add4.f_e");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_10) == 0x10, "GenObj_t18_arg1_38add4.f_10");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_11) == 0x11, "GenObj_t18_arg1_38add4.f_11");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_12) == 0x12, "GenObj_t18_arg1_38add4.f_12");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_13) == 0x13, "GenObj_t18_arg1_38add4.f_13");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_14) == 0x14, "GenObj_t18_arg1_38add4.f_14");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_15) == 0x15, "GenObj_t18_arg1_38add4.f_15");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_16) == 0x16, "GenObj_t18_arg1_38add4.f_16");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_1c) == 0x1c, "GenObj_t18_arg1_38add4.f_1c");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_24) == 0x24, "GenObj_t18_arg1_38add4.f_24");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_25) == 0x25, "GenObj_t18_arg1_38add4.f_25");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_28) == 0x28, "GenObj_t18_arg1_38add4.f_28");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_29) == 0x29, "GenObj_t18_arg1_38add4.f_29");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_2a) == 0x2a, "GenObj_t18_arg1_38add4.f_2a");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_2b) == 0x2b, "GenObj_t18_arg1_38add4.f_2b");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_2c) == 0x2c, "GenObj_t18_arg1_38add4.f_2c");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_2d) == 0x2d, "GenObj_t18_arg1_38add4.f_2d");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_2e) == 0x2e, "GenObj_t18_arg1_38add4.f_2e");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_30) == 0x30, "GenObj_t18_arg1_38add4.f_30");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_31) == 0x31, "GenObj_t18_arg1_38add4.f_31");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_32) == 0x32, "GenObj_t18_arg1_38add4.f_32");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_34) == 0x34, "GenObj_t18_arg1_38add4.f_34");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_35) == 0x35, "GenObj_t18_arg1_38add4.f_35");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_39) == 0x39, "GenObj_t18_arg1_38add4.f_39");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_3a) == 0x3a, "GenObj_t18_arg1_38add4.f_3a");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_3b) == 0x3b, "GenObj_t18_arg1_38add4.f_3b");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_3c) == 0x3c, "GenObj_t18_arg1_38add4.f_3c");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_3d) == 0x3d, "GenObj_t18_arg1_38add4.f_3d");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_3e) == 0x3e, "GenObj_t18_arg1_38add4.f_3e");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_40) == 0x40, "GenObj_t18_arg1_38add4.f_40");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_41) == 0x41, "GenObj_t18_arg1_38add4.f_41");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_42) == 0x42, "GenObj_t18_arg1_38add4.f_42");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_43) == 0x43, "GenObj_t18_arg1_38add4.f_43");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_44) == 0x44, "GenObj_t18_arg1_38add4.f_44");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_45) == 0x45, "GenObj_t18_arg1_38add4.f_45");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_46) == 0x46, "GenObj_t18_arg1_38add4.f_46");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_47) == 0x47, "GenObj_t18_arg1_38add4.f_47");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_48) == 0x48, "GenObj_t18_arg1_38add4.f_48");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_54) == 0x54, "GenObj_t18_arg1_38add4.f_54");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_60) == 0x60, "GenObj_t18_arg1_38add4.f_60");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_61) == 0x61, "GenObj_t18_arg1_38add4.f_61");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_62) == 0x62, "GenObj_t18_arg1_38add4.f_62");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_63) == 0x63, "GenObj_t18_arg1_38add4.f_63");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_64) == 0x64, "GenObj_t18_arg1_38add4.f_64");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_65) == 0x65, "GenObj_t18_arg1_38add4.f_65");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_66) == 0x66, "GenObj_t18_arg1_38add4.f_66");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_6c) == 0x6c, "GenObj_t18_arg1_38add4.f_6c");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_72) == 0x72, "GenObj_t18_arg1_38add4.f_72");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_78) == 0x78, "GenObj_t18_arg1_38add4.f_78");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_7e) == 0x7e, "GenObj_t18_arg1_38add4.f_7e");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_84) == 0x84, "GenObj_t18_arg1_38add4.f_84");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_86) == 0x86, "GenObj_t18_arg1_38add4.f_86");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_87) == 0x87, "GenObj_t18_arg1_38add4.f_87");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_88) == 0x88, "GenObj_t18_arg1_38add4.f_88");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_8c) == 0x8c, "GenObj_t18_arg1_38add4.f_8c");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_90) == 0x90, "GenObj_t18_arg1_38add4.f_90");
_Static_assert(offsetof(GenObj_t18_arg1_38add4, f_94) == 0x94, "GenObj_t18_arg1_38add4.f_94");
struct GenObj_t18_000b6628_ptr2 {
    u8 pad_0[256];
    float f_100;
    u8 pad_104[44];
    float f_130;
    u8 pad_134[124];
    float f_1b0;
    u8 pad_1b4[20];
    float f_1c8;
    u8 pad_1cc[20];
    float f_1e0;
    u8 pad_1e4[20];
    float f_1f8;
    u8 pad_1fc[20];
    float f_210;
    u8 pad_214[72];
    float f_25c;
    u8 pad_260[12];
    float f_26c;
    u8 pad_270[32];
    float f_290;
    u8 pad_294[12];
    float f_2a0;
};
_Static_assert(offsetof(GenObj_t18_000b6628_ptr2, f_100) == 0x100, "GenObj_t18_000b6628_ptr2.f_100");
_Static_assert(offsetof(GenObj_t18_000b6628_ptr2, f_130) == 0x130, "GenObj_t18_000b6628_ptr2.f_130");
_Static_assert(offsetof(GenObj_t18_000b6628_ptr2, f_1b0) == 0x1b0, "GenObj_t18_000b6628_ptr2.f_1b0");
_Static_assert(offsetof(GenObj_t18_000b6628_ptr2, f_1c8) == 0x1c8, "GenObj_t18_000b6628_ptr2.f_1c8");
_Static_assert(offsetof(GenObj_t18_000b6628_ptr2, f_1e0) == 0x1e0, "GenObj_t18_000b6628_ptr2.f_1e0");
_Static_assert(offsetof(GenObj_t18_000b6628_ptr2, f_1f8) == 0x1f8, "GenObj_t18_000b6628_ptr2.f_1f8");
_Static_assert(offsetof(GenObj_t18_000b6628_ptr2, f_210) == 0x210, "GenObj_t18_000b6628_ptr2.f_210");
_Static_assert(offsetof(GenObj_t18_000b6628_ptr2, f_25c) == 0x25c, "GenObj_t18_000b6628_ptr2.f_25c");
_Static_assert(offsetof(GenObj_t18_000b6628_ptr2, f_26c) == 0x26c, "GenObj_t18_000b6628_ptr2.f_26c");
_Static_assert(offsetof(GenObj_t18_000b6628_ptr2, f_290) == 0x290, "GenObj_t18_000b6628_ptr2.f_290");
_Static_assert(offsetof(GenObj_t18_000b6628_ptr2, f_2a0) == 0x2a0, "GenObj_t18_000b6628_ptr2.f_2a0");
struct GenObj_t18_000b6628_ptr3 {
    u8 pad_0[72];
    u8 f_48;
    u8 pad_49[29];
    u8 f_66;
    u8 pad_67[5];
    u8 f_6c;
    u8 pad_6d[5];
    u8 f_72;
    u8 pad_73[5];
    u8 f_78;
    u8 pad_79[15];
    u8 f_88;
};
_Static_assert(offsetof(GenObj_t18_000b6628_ptr3, f_48) == 0x48, "GenObj_t18_000b6628_ptr3.f_48");
_Static_assert(offsetof(GenObj_t18_000b6628_ptr3, f_66) == 0x66, "GenObj_t18_000b6628_ptr3.f_66");
_Static_assert(offsetof(GenObj_t18_000b6628_ptr3, f_6c) == 0x6c, "GenObj_t18_000b6628_ptr3.f_6c");
_Static_assert(offsetof(GenObj_t18_000b6628_ptr3, f_72) == 0x72, "GenObj_t18_000b6628_ptr3.f_72");
_Static_assert(offsetof(GenObj_t18_000b6628_ptr3, f_78) == 0x78, "GenObj_t18_000b6628_ptr3.f_78");
_Static_assert(offsetof(GenObj_t18_000b6628_ptr3, f_88) == 0x88, "GenObj_t18_000b6628_ptr3.f_88");
struct GenObj_t18_arg2_ef3e32 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
    float f_10;
    float f_14;
    float f_18;
    float f_1c;
    float f_20;
    float f_24;
    float f_28;
    float f_2c;
    float f_30;
    float f_34;
    float f_38;
    float f_3c;
    float f_40;
};
_Static_assert(offsetof(GenObj_t18_arg2_ef3e32, f_0) == 0x0, "GenObj_t18_arg2_ef3e32.f_0");
_Static_assert(offsetof(GenObj_t18_arg2_ef3e32, f_4) == 0x4, "GenObj_t18_arg2_ef3e32.f_4");
_Static_assert(offsetof(GenObj_t18_arg2_ef3e32, f_8) == 0x8, "GenObj_t18_arg2_ef3e32.f_8");
_Static_assert(offsetof(GenObj_t18_arg2_ef3e32, f_c) == 0xc, "GenObj_t18_arg2_ef3e32.f_c");
_Static_assert(offsetof(GenObj_t18_arg2_ef3e32, f_10) == 0x10, "GenObj_t18_arg2_ef3e32.f_10");
_Static_assert(offsetof(GenObj_t18_arg2_ef3e32, f_14) == 0x14, "GenObj_t18_arg2_ef3e32.f_14");
_Static_assert(offsetof(GenObj_t18_arg2_ef3e32, f_18) == 0x18, "GenObj_t18_arg2_ef3e32.f_18");
_Static_assert(offsetof(GenObj_t18_arg2_ef3e32, f_1c) == 0x1c, "GenObj_t18_arg2_ef3e32.f_1c");
_Static_assert(offsetof(GenObj_t18_arg2_ef3e32, f_20) == 0x20, "GenObj_t18_arg2_ef3e32.f_20");
_Static_assert(offsetof(GenObj_t18_arg2_ef3e32, f_24) == 0x24, "GenObj_t18_arg2_ef3e32.f_24");
_Static_assert(offsetof(GenObj_t18_arg2_ef3e32, f_28) == 0x28, "GenObj_t18_arg2_ef3e32.f_28");
_Static_assert(offsetof(GenObj_t18_arg2_ef3e32, f_2c) == 0x2c, "GenObj_t18_arg2_ef3e32.f_2c");
_Static_assert(offsetof(GenObj_t18_arg2_ef3e32, f_30) == 0x30, "GenObj_t18_arg2_ef3e32.f_30");
_Static_assert(offsetof(GenObj_t18_arg2_ef3e32, f_34) == 0x34, "GenObj_t18_arg2_ef3e32.f_34");
_Static_assert(offsetof(GenObj_t18_arg2_ef3e32, f_38) == 0x38, "GenObj_t18_arg2_ef3e32.f_38");
_Static_assert(offsetof(GenObj_t18_arg2_ef3e32, f_3c) == 0x3c, "GenObj_t18_arg2_ef3e32.f_3c");
_Static_assert(offsetof(GenObj_t18_arg2_ef3e32, f_40) == 0x40, "GenObj_t18_arg2_ef3e32.f_40");
struct GenObj_t18_arg3_905fb6 {
    float f_0;
    u8 pad_4[4];
    float f_8;
    u8 pad_c[20];
    float f_20;
    u8 pad_24[4];
    float f_28;
};
_Static_assert(offsetof(GenObj_t18_arg3_905fb6, f_0) == 0x0, "GenObj_t18_arg3_905fb6.f_0");
_Static_assert(offsetof(GenObj_t18_arg3_905fb6, f_8) == 0x8, "GenObj_t18_arg3_905fb6.f_8");
_Static_assert(offsetof(GenObj_t18_arg3_905fb6, f_20) == 0x20, "GenObj_t18_arg3_905fb6.f_20");
_Static_assert(offsetof(GenObj_t18_arg3_905fb6, f_28) == 0x28, "GenObj_t18_arg3_905fb6.f_28");
struct GenObj_t18_arg2_d12e4a {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
    float f_10;
    float f_14;
    float f_18;
    float f_1c;
    float f_20;
    float f_24;
    u8 pad_28[4];
    float f_2c;
    u8 pad_30[8];
    float f_38;
};
_Static_assert(offsetof(GenObj_t18_arg2_d12e4a, f_0) == 0x0, "GenObj_t18_arg2_d12e4a.f_0");
_Static_assert(offsetof(GenObj_t18_arg2_d12e4a, f_4) == 0x4, "GenObj_t18_arg2_d12e4a.f_4");
_Static_assert(offsetof(GenObj_t18_arg2_d12e4a, f_8) == 0x8, "GenObj_t18_arg2_d12e4a.f_8");
_Static_assert(offsetof(GenObj_t18_arg2_d12e4a, f_c) == 0xc, "GenObj_t18_arg2_d12e4a.f_c");
_Static_assert(offsetof(GenObj_t18_arg2_d12e4a, f_10) == 0x10, "GenObj_t18_arg2_d12e4a.f_10");
_Static_assert(offsetof(GenObj_t18_arg2_d12e4a, f_14) == 0x14, "GenObj_t18_arg2_d12e4a.f_14");
_Static_assert(offsetof(GenObj_t18_arg2_d12e4a, f_18) == 0x18, "GenObj_t18_arg2_d12e4a.f_18");
_Static_assert(offsetof(GenObj_t18_arg2_d12e4a, f_1c) == 0x1c, "GenObj_t18_arg2_d12e4a.f_1c");
_Static_assert(offsetof(GenObj_t18_arg2_d12e4a, f_20) == 0x20, "GenObj_t18_arg2_d12e4a.f_20");
_Static_assert(offsetof(GenObj_t18_arg2_d12e4a, f_24) == 0x24, "GenObj_t18_arg2_d12e4a.f_24");
_Static_assert(offsetof(GenObj_t18_arg2_d12e4a, f_2c) == 0x2c, "GenObj_t18_arg2_d12e4a.f_2c");
_Static_assert(offsetof(GenObj_t18_arg2_d12e4a, f_38) == 0x38, "GenObj_t18_arg2_d12e4a.f_38");
struct GenObj_t18_000b35d8_fval6 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
_Static_assert(offsetof(GenObj_t18_000b35d8_fval6, f_0) == 0x0, "GenObj_t18_000b35d8_fval6.f_0");
_Static_assert(offsetof(GenObj_t18_000b35d8_fval6, f_4) == 0x4, "GenObj_t18_000b35d8_fval6.f_4");
_Static_assert(offsetof(GenObj_t18_000b35d8_fval6, f_8) == 0x8, "GenObj_t18_000b35d8_fval6.f_8");
_Static_assert(offsetof(GenObj_t18_000b35d8_fval6, f_c) == 0xc, "GenObj_t18_000b35d8_fval6.f_c");
struct GenObj_t18_arg3_9256ca {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
    float f_10;
    float f_14;
    float f_18;
    float f_1c;
    float f_20;
    float f_24;
    float f_28;
    float f_2c;
    float f_30;
    float f_34;
    float f_38;
    float f_3c;
};
_Static_assert(offsetof(GenObj_t18_arg3_9256ca, f_0) == 0x0, "GenObj_t18_arg3_9256ca.f_0");
_Static_assert(offsetof(GenObj_t18_arg3_9256ca, f_4) == 0x4, "GenObj_t18_arg3_9256ca.f_4");
_Static_assert(offsetof(GenObj_t18_arg3_9256ca, f_8) == 0x8, "GenObj_t18_arg3_9256ca.f_8");
_Static_assert(offsetof(GenObj_t18_arg3_9256ca, f_c) == 0xc, "GenObj_t18_arg3_9256ca.f_c");
_Static_assert(offsetof(GenObj_t18_arg3_9256ca, f_10) == 0x10, "GenObj_t18_arg3_9256ca.f_10");
_Static_assert(offsetof(GenObj_t18_arg3_9256ca, f_14) == 0x14, "GenObj_t18_arg3_9256ca.f_14");
_Static_assert(offsetof(GenObj_t18_arg3_9256ca, f_18) == 0x18, "GenObj_t18_arg3_9256ca.f_18");
_Static_assert(offsetof(GenObj_t18_arg3_9256ca, f_1c) == 0x1c, "GenObj_t18_arg3_9256ca.f_1c");
_Static_assert(offsetof(GenObj_t18_arg3_9256ca, f_20) == 0x20, "GenObj_t18_arg3_9256ca.f_20");
_Static_assert(offsetof(GenObj_t18_arg3_9256ca, f_24) == 0x24, "GenObj_t18_arg3_9256ca.f_24");
_Static_assert(offsetof(GenObj_t18_arg3_9256ca, f_28) == 0x28, "GenObj_t18_arg3_9256ca.f_28");
_Static_assert(offsetof(GenObj_t18_arg3_9256ca, f_2c) == 0x2c, "GenObj_t18_arg3_9256ca.f_2c");
_Static_assert(offsetof(GenObj_t18_arg3_9256ca, f_30) == 0x30, "GenObj_t18_arg3_9256ca.f_30");
_Static_assert(offsetof(GenObj_t18_arg3_9256ca, f_34) == 0x34, "GenObj_t18_arg3_9256ca.f_34");
_Static_assert(offsetof(GenObj_t18_arg3_9256ca, f_38) == 0x38, "GenObj_t18_arg3_9256ca.f_38");
_Static_assert(offsetof(GenObj_t18_arg3_9256ca, f_3c) == 0x3c, "GenObj_t18_arg3_9256ca.f_3c");
struct GenObj_t18_arg0_2fd60b {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
    float f_10;
    float f_14;
    float f_18;
    float f_1c;
    u8 pad_20[32];
    float f_40;
};
_Static_assert(offsetof(GenObj_t18_arg0_2fd60b, f_0) == 0x0, "GenObj_t18_arg0_2fd60b.f_0");
_Static_assert(offsetof(GenObj_t18_arg0_2fd60b, f_4) == 0x4, "GenObj_t18_arg0_2fd60b.f_4");
_Static_assert(offsetof(GenObj_t18_arg0_2fd60b, f_8) == 0x8, "GenObj_t18_arg0_2fd60b.f_8");
_Static_assert(offsetof(GenObj_t18_arg0_2fd60b, f_c) == 0xc, "GenObj_t18_arg0_2fd60b.f_c");
_Static_assert(offsetof(GenObj_t18_arg0_2fd60b, f_10) == 0x10, "GenObj_t18_arg0_2fd60b.f_10");
_Static_assert(offsetof(GenObj_t18_arg0_2fd60b, f_14) == 0x14, "GenObj_t18_arg0_2fd60b.f_14");
_Static_assert(offsetof(GenObj_t18_arg0_2fd60b, f_18) == 0x18, "GenObj_t18_arg0_2fd60b.f_18");
_Static_assert(offsetof(GenObj_t18_arg0_2fd60b, f_1c) == 0x1c, "GenObj_t18_arg0_2fd60b.f_1c");
_Static_assert(offsetof(GenObj_t18_arg0_2fd60b, f_40) == 0x40, "GenObj_t18_arg0_2fd60b.f_40");
struct GenObj_t18_000c8114_ptr {
    u32 f_0;
    u32 f_4;
    u32 f_8;
};
_Static_assert(offsetof(GenObj_t18_000c8114_ptr, f_0) == 0x0, "GenObj_t18_000c8114_ptr.f_0");
_Static_assert(offsetof(GenObj_t18_000c8114_ptr, f_4) == 0x4, "GenObj_t18_000c8114_ptr.f_4");
_Static_assert(offsetof(GenObj_t18_000c8114_ptr, f_8) == 0x8, "GenObj_t18_000c8114_ptr.f_8");
struct GenObj_t18_arg0_a2890d {
    u8 pad_0[40];
    u8 f_28;
    u8 pad_29[3];
    union __attribute__((packed)) {
        s32 f_2c;
        u32 f_2c_u32;
    };
    union __attribute__((packed)) {
        s32 f_30;
        u32 f_30_u32;
    };
    u8 pad_34[2844];
    u32 f_b50;
};
_Static_assert(offsetof(GenObj_t18_arg0_a2890d, f_28) == 0x28, "GenObj_t18_arg0_a2890d.f_28");
_Static_assert(offsetof(GenObj_t18_arg0_a2890d, f_2c) == 0x2c, "GenObj_t18_arg0_a2890d.f_2c");
_Static_assert(offsetof(GenObj_t18_arg0_a2890d, f_30) == 0x30, "GenObj_t18_arg0_a2890d.f_30");
_Static_assert(offsetof(GenObj_t18_arg0_a2890d, f_b50) == 0xb50, "GenObj_t18_arg0_a2890d.f_b50");
struct GenObj_t18_000c8114_ptr3 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u8 pad_c[12];
    u32 f_18;
    float f_1c;
    u32 f_20;
};
_Static_assert(offsetof(GenObj_t18_000c8114_ptr3, f_0) == 0x0, "GenObj_t18_000c8114_ptr3.f_0");
_Static_assert(offsetof(GenObj_t18_000c8114_ptr3, f_4) == 0x4, "GenObj_t18_000c8114_ptr3.f_4");
_Static_assert(offsetof(GenObj_t18_000c8114_ptr3, f_8) == 0x8, "GenObj_t18_000c8114_ptr3.f_8");
_Static_assert(offsetof(GenObj_t18_000c8114_ptr3, f_18) == 0x18, "GenObj_t18_000c8114_ptr3.f_18");
_Static_assert(offsetof(GenObj_t18_000c8114_ptr3, f_1c) == 0x1c, "GenObj_t18_000c8114_ptr3.f_1c");
_Static_assert(offsetof(GenObj_t18_000c8114_ptr3, f_20) == 0x20, "GenObj_t18_000c8114_ptr3.f_20");
struct GenObj_t18_000c8114_ptr2 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u8 pad_10[8];
    u32 f_18;
    float f_1c;
    u32 f_20;
};
_Static_assert(offsetof(GenObj_t18_000c8114_ptr2, f_0) == 0x0, "GenObj_t18_000c8114_ptr2.f_0");
_Static_assert(offsetof(GenObj_t18_000c8114_ptr2, f_4) == 0x4, "GenObj_t18_000c8114_ptr2.f_4");
_Static_assert(offsetof(GenObj_t18_000c8114_ptr2, f_8) == 0x8, "GenObj_t18_000c8114_ptr2.f_8");
_Static_assert(offsetof(GenObj_t18_000c8114_ptr2, f_c) == 0xc, "GenObj_t18_000c8114_ptr2.f_c");
_Static_assert(offsetof(GenObj_t18_000c8114_ptr2, f_18) == 0x18, "GenObj_t18_000c8114_ptr2.f_18");
_Static_assert(offsetof(GenObj_t18_000c8114_ptr2, f_1c) == 0x1c, "GenObj_t18_000c8114_ptr2.f_1c");
_Static_assert(offsetof(GenObj_t18_000c8114_ptr2, f_20) == 0x20, "GenObj_t18_000c8114_ptr2.f_20");
struct GenObj_t18_GenObjNest_000c8114_1 {
    u32 f_0;
};
_Static_assert(offsetof(GenObj_t18_GenObjNest_000c8114_1, f_0) == 0x0, "GenObj_t18_GenObjNest_000c8114_1.f_0");
extern u32 r2_fn_000c753c(float *object);
extern u32 r2_fn_000bb978(u32 value, u32 value2_word, void *object3);
extern u32 r2_fn_003510e0(s32 value);
extern u32 r2_fn_a_000bb978(void *object, u32 value2_word, void *object3);
extern u8 r2_fn_00142734(void *object, u32 value2, void *object3, void *object4, u32 value5, u32 value6);
extern s32 r2_fn_s_000c0a08(void *ctx);
extern void * r2_fn_000c0a08(void *object);
extern void * r2_fn_a_000ae9fc(u32 value, u32 value2);
extern s32 r2_fn_s_000b7a00(u32 a, void *ctx);
extern void * r2_fn_000b7a00(u32 value, void *object2);
extern void r2_fn_003527f4(u32 value);
extern void r2_fn_000c58f0(u32 *object, u32 *object2);
extern void r2_fn_000ef60c(void *object, void *object2, s32 value3, s32 value4);
extern void r2_fn_00353104(u32 value, u32 value2, u32 value3, u32 value4);
extern void r2_fn_000c7910(void *object, u32 *object2, u32 *object3);
extern void r2_fn_000c8058(void *object, u32 *object2, void *object3);
extern void r2_fn_003466a0(float fvalue, float *object2);
extern void r2_fn_00346890(float *object, float *object2, void *object3);
extern void r2_fn_003523c0(void);
extern void r2_fn_000ef140(void *object, float *object2);
extern void r2_fn_b_000c7910(void *object, void *object2, void *object3);
extern void r2_fn_a_000c7910(void *object, u32 *object2, void *object3);
extern void r2_fn_0035675c(void *object, u32 value2);
extern void r2_fn_p_0035675c(void *object, void *value2);
extern void r2_fn_a_003527f4(void *object);
extern void r2_fn_00352434(void);
extern void r2_fn_003530fc(u32 value, u32 value2, u32 value3, u32 value4);
extern void r2_fn_a_003515f8(u32 value);
extern void r2_fn_000eb2c4(u32 value, void *object2);
extern void r2_fn_a_000eb2c4(void *, void *);
extern void r2_fn_000b1ed4(float fvalue, float fvalue2, void *object3, void *object4);
extern void r2_fn_000ef81c(void *object, void *object2);
extern void r2_fn_003547a8(u32 value);

typedef struct GenObj_t17_arg0_4ef0cf GenObj_t17_arg0_4ef0cf;
typedef struct GenObj_t17_000d3b04_tmp GenObj_t17_000d3b04_tmp;
typedef struct GenObj_t17_000d3b04_tmp2 GenObj_t17_000d3b04_tmp2;
typedef struct GenObj_t17_arg1_e71ead GenObj_t17_arg1_e71ead;
typedef struct GenObj_t17_arg0_53e5b5 GenObj_t17_arg0_53e5b5;
typedef struct GenObj_t17_000b33d0_fval3 GenObj_t17_000b33d0_fval3;
typedef struct GenObj_t17_arg1_4af5a0 GenObj_t17_arg1_4af5a0;
typedef struct GenObj_t17_000c3d50_ptr GenObj_t17_000c3d50_ptr;
typedef struct GenObj_t17_arg0_feefd5 GenObj_t17_arg0_feefd5;
typedef struct GenObj_t17_000c5f48_tmp GenObj_t17_000c5f48_tmp;
typedef struct GenObj_t17_GenObjNest_000c5f48_1 GenObj_t17_GenObjNest_000c5f48_1;
typedef struct GenObj_t17_arg0_09a557 GenObj_t17_arg0_09a557;
typedef struct GenObj_t17_000e0c28_tmp2 GenObj_t17_000e0c28_tmp2;
typedef struct GenObj_t17_000e0c28_ptr3 GenObj_t17_000e0c28_ptr3;
typedef struct GenObj_t17_000e0c28_ptr GenObj_t17_000e0c28_ptr;
typedef struct GenObj_t17_000e0c28_tmp3 GenObj_t17_000e0c28_tmp3;
typedef struct GenObj_t17_000e0c28_ptr2 GenObj_t17_000e0c28_ptr2;
typedef struct GenObj_t17_GenObjNest_000e0c28_1 GenObj_t17_GenObjNest_000e0c28_1;
typedef struct GenObj_t17_arg0_2c0ef4 GenObj_t17_arg0_2c0ef4;
typedef struct GenObj_t17_000d2fd4_tmp GenObj_t17_000d2fd4_tmp;
typedef struct GenObj_t17_000d2fd4_tmp2 GenObj_t17_000d2fd4_tmp2;
typedef struct GenObj_t17_GenObjNest_000d2fd4_1 GenObj_t17_GenObjNest_000d2fd4_1;
typedef struct GenObj_t17_arg0_7c904d GenObj_t17_arg0_7c904d;
typedef struct GenObj_t17_000c79b0_tmp3 GenObj_t17_000c79b0_tmp3;
typedef struct GenObj_t17_000c79b0_tmp GenObj_t17_000c79b0_tmp;
typedef struct GenObj_t17_arg0_682b06 GenObj_t17_arg0_682b06;
typedef struct GenObj_t17_000d17a0_ptr GenObj_t17_000d17a0_ptr;
typedef struct GenObj_t17_000d17a0_ptr2 GenObj_t17_000d17a0_ptr2;
typedef struct GenObj_t17_arg2_40ac7e GenObj_t17_arg2_40ac7e;
typedef struct GenObj_t17_arg3_fb038d GenObj_t17_arg3_fb038d;
typedef struct GenObj_t17_000b9288_tmp2 GenObj_t17_000b9288_tmp2;
typedef struct GenObj_t17_000b9288_tmp GenObj_t17_000b9288_tmp;
typedef struct GenObj_t17_arg5_92cdaf GenObj_t17_arg5_92cdaf;
typedef struct GenObj_t17_arg4_dc4913 GenObj_t17_arg4_dc4913;
typedef struct GenObj_t17_GenObjNest_000b9288_1 GenObj_t17_GenObjNest_000b9288_1;
typedef struct GenObj_t17_arg0_c61867 GenObj_t17_arg0_c61867;
typedef struct GenObj_t17_000e9560_ptr GenObj_t17_000e9560_ptr;
typedef struct GenObj_t17_000d13fc_ptr3 GenObj_t17_000d13fc_ptr3;
typedef struct GenObj_t17_000d13fc_ptr GenObj_t17_000d13fc_ptr;
typedef struct GenObj_t17_000d13fc_ptr2 GenObj_t17_000d13fc_ptr2;
typedef struct GenObj_t17_arg0_ce1273 GenObj_t17_arg0_ce1273;
typedef struct GenObj_t17_000d7c40_tmp2 GenObj_t17_000d7c40_tmp2;
typedef struct GenObj_t17_000d7c40_tmp8 GenObj_t17_000d7c40_tmp8;
typedef struct GenObj_t17_000a8d24_tmp4 GenObj_t17_000a8d24_tmp4;
typedef struct GenObj_t17_000a8d24_tmp2 GenObj_t17_000a8d24_tmp2;
typedef struct GenObj_t17_arg0_d3ce56 GenObj_t17_arg0_d3ce56;
typedef struct GenObj_t17_arg0_9f7665 GenObj_t17_arg0_9f7665;
typedef struct GenObj_t17_000d1afc_ptr GenObj_t17_000d1afc_ptr;
typedef struct GenObj_t17_000d1afc_ptr3 GenObj_t17_000d1afc_ptr3;
typedef struct GenObj_t17_GenObjNest_000d8974_1 GenObj_t17_GenObjNest_000d8974_1;
typedef struct GenObj_t17_arg0_5994b1 GenObj_t17_arg0_5994b1;
typedef struct GenObj_t17_000d3214_tmp2 GenObj_t17_000d3214_tmp2;
typedef struct GenObj_t17_000d1588_ptr GenObj_t17_000d1588_ptr;
typedef struct GenObj_t17_000d1588_ptr2 GenObj_t17_000d1588_ptr2;
typedef struct GenObj_t17_arg0_429c0f GenObj_t17_arg0_429c0f;
typedef struct GenObj_t17_arg1_757d41 GenObj_t17_arg1_757d41;
typedef struct GenObj_t17_000ce098_ptr2 GenObj_t17_000ce098_ptr2;
typedef struct GenObj_t17_000ce320_ptr2 GenObj_t17_000ce320_ptr2;
typedef struct GenObj_t17_arg0_a71a82 GenObj_t17_arg0_a71a82;
typedef struct GenObj_t17_000dd808_tmp5 GenObj_t17_000dd808_tmp5;
typedef struct GenObj_t17_000dd808_ptr GenObj_t17_000dd808_ptr;
typedef struct GenFrame_000b33d0 GenFrame_000b33d0;
typedef struct GenFrame_000c3d50 GenFrame_000c3d50;
typedef struct GenFrame_000d7c40 GenFrame_000d7c40;
typedef struct GenFrame_000a8d24 GenFrame_000a8d24;
typedef struct GenFrame_000d8974 GenFrame_000d8974;
typedef struct GenFrame_000dd808 GenFrame_000dd808;
struct GenFrame_000b33d0 {
    float f_30;
    float f_2c;
    float f_28;
    float f_24;
    float f_20;
    u8 pad_end[12];
};
_Static_assert(offsetof(GenFrame_000b33d0, f_30) == 0x0, "GenFrame_000b33d0.f_30");
_Static_assert(offsetof(GenFrame_000b33d0, f_2c) == 0x4, "GenFrame_000b33d0.f_2c");
_Static_assert(offsetof(GenFrame_000b33d0, f_28) == 0x8, "GenFrame_000b33d0.f_28");
_Static_assert(offsetof(GenFrame_000b33d0, f_24) == 0xc, "GenFrame_000b33d0.f_24");
_Static_assert(offsetof(GenFrame_000b33d0, f_20) == 0x10, "GenFrame_000b33d0.f_20");
struct GenFrame_000c3d50 {
    u32 f_60;
    u32 f_5c;
    u32 f_58;
    u8 pad_c[4];
    u32 f_50;
    u32 f_4c;
    GT_PTR32(GenObj_t17_000c3d50_ptr) f_48;
    u8 frame_end[0x4];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenFrame_000c3d50, f_60) == 0x0, "GenFrame_000c3d50.f_60");
_Static_assert(offsetof(GenFrame_000c3d50, f_5c) == 0x4, "GenFrame_000c3d50.f_5c");
_Static_assert(offsetof(GenFrame_000c3d50, f_58) == 0x8, "GenFrame_000c3d50.f_58");
_Static_assert(offsetof(GenFrame_000c3d50, f_50) == 0x10, "GenFrame_000c3d50.f_50");
_Static_assert(offsetof(GenFrame_000c3d50, f_4c) == 0x14, "GenFrame_000c3d50.f_4c");
_Static_assert(offsetof(GenFrame_000c3d50, f_48) == 0x18, "GenFrame_000c3d50.f_48");
#endif
struct GenFrame_000d7c40 {
    s8 f_40[16];
} __attribute__((aligned(16)));
_Static_assert(offsetof(GenFrame_000d7c40, f_40) == 0x0, "GenFrame_000d7c40.f_40");
struct GenFrame_000a8d24 {
    u32 f_70;
    u32 f_6c;
    u32 f_68;
    u32 f_64;
    u32 f_60;
    u32 f_5c;
    float f_58;
    float f_54;
    u32 f_50;
    u32 f_4c;
    u8 pad_end[8];
};
_Static_assert(offsetof(GenFrame_000a8d24, f_70) == 0x0, "GenFrame_000a8d24.f_70");
_Static_assert(offsetof(GenFrame_000a8d24, f_6c) == 0x4, "GenFrame_000a8d24.f_6c");
_Static_assert(offsetof(GenFrame_000a8d24, f_68) == 0x8, "GenFrame_000a8d24.f_68");
_Static_assert(offsetof(GenFrame_000a8d24, f_64) == 0xc, "GenFrame_000a8d24.f_64");
_Static_assert(offsetof(GenFrame_000a8d24, f_60) == 0x10, "GenFrame_000a8d24.f_60");
_Static_assert(offsetof(GenFrame_000a8d24, f_5c) == 0x14, "GenFrame_000a8d24.f_5c");
_Static_assert(offsetof(GenFrame_000a8d24, f_58) == 0x18, "GenFrame_000a8d24.f_58");
_Static_assert(offsetof(GenFrame_000a8d24, f_54) == 0x1c, "GenFrame_000a8d24.f_54");
_Static_assert(offsetof(GenFrame_000a8d24, f_50) == 0x20, "GenFrame_000a8d24.f_50");
_Static_assert(offsetof(GenFrame_000a8d24, f_4c) == 0x24, "GenFrame_000a8d24.f_4c");
struct GenFrame_000d8974 {
    s16 f_50[4];
    u16 f_48[4];
    GT_PTR32(GenObj_t17_GenObjNest_000d8974_1) f_40;
    u32 f_3c;
    u8 frame_end[0x8];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenFrame_000d8974, f_50) == 0x0, "GenFrame_000d8974.f_50");
_Static_assert(offsetof(GenFrame_000d8974, f_48) == 0x8, "GenFrame_000d8974.f_48");
_Static_assert(offsetof(GenFrame_000d8974, f_40) == 0x10, "GenFrame_000d8974.f_40");
_Static_assert(offsetof(GenFrame_000d8974, f_3c) == 0x14, "GenFrame_000d8974.f_3c");
#endif
struct GenFrame_000dd808 {
    s32 f_30[4];
} __attribute__((aligned(16)));
_Static_assert(offsetof(GenFrame_000dd808, f_30) == 0x0, "GenFrame_000dd808.f_30");
struct GenObj_t17_arg0_4ef0cf {
    u8 pad_0[88];
    u32 f_58;
    u32 f_5c;
    u8 pad_60[96];
    union __attribute__((packed)) {
        u32 f_c0;
        GT_PTR32(void) f_c0_ptr;
    };
    u8 pad_c4[1364];
    union __attribute__((packed)) {
        u32 f_618;
        GT_PTR32(void) f_618_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t17_arg0_4ef0cf, f_58) == 0x58, "GenObj_t17_arg0_4ef0cf.f_58");
_Static_assert(offsetof(GenObj_t17_arg0_4ef0cf, f_5c) == 0x5c, "GenObj_t17_arg0_4ef0cf.f_5c");
_Static_assert(offsetof(GenObj_t17_arg0_4ef0cf, f_c0) == 0xc0, "GenObj_t17_arg0_4ef0cf.f_c0");
_Static_assert(offsetof(GenObj_t17_arg0_4ef0cf, f_618) == 0x618, "GenObj_t17_arg0_4ef0cf.f_618");
#endif
struct GenObj_t17_000d3b04_tmp {
    u8 pad_0[4];
    s32 f_4;
    u8 pad_8[20];
    s32 f_1c;
};
_Static_assert(offsetof(GenObj_t17_000d3b04_tmp, f_4) == 0x4, "GenObj_t17_000d3b04_tmp.f_4");
_Static_assert(offsetof(GenObj_t17_000d3b04_tmp, f_1c) == 0x1c, "GenObj_t17_000d3b04_tmp.f_1c");
struct GenObj_t17_000d3b04_tmp2 {
    u8 pad_0[88];
    s32 f_58;
    s32 f_5c;
};
_Static_assert(offsetof(GenObj_t17_000d3b04_tmp2, f_58) == 0x58, "GenObj_t17_000d3b04_tmp2.f_58");
_Static_assert(offsetof(GenObj_t17_000d3b04_tmp2, f_5c) == 0x5c, "GenObj_t17_000d3b04_tmp2.f_5c");
struct GenObj_t17_arg1_e71ead {
    u8 pad_0[4];
    float f_4;
    float f_8;
    float f_c;
    float f_10;
    u8 pad_14[12];
    float f_20;
    float f_24;
    u8 pad_28[60];
    float f_64;
    float f_68;
    float f_6c;
};
_Static_assert(offsetof(GenObj_t17_arg1_e71ead, f_4) == 0x4, "GenObj_t17_arg1_e71ead.f_4");
_Static_assert(offsetof(GenObj_t17_arg1_e71ead, f_8) == 0x8, "GenObj_t17_arg1_e71ead.f_8");
_Static_assert(offsetof(GenObj_t17_arg1_e71ead, f_c) == 0xc, "GenObj_t17_arg1_e71ead.f_c");
_Static_assert(offsetof(GenObj_t17_arg1_e71ead, f_10) == 0x10, "GenObj_t17_arg1_e71ead.f_10");
_Static_assert(offsetof(GenObj_t17_arg1_e71ead, f_20) == 0x20, "GenObj_t17_arg1_e71ead.f_20");
_Static_assert(offsetof(GenObj_t17_arg1_e71ead, f_24) == 0x24, "GenObj_t17_arg1_e71ead.f_24");
_Static_assert(offsetof(GenObj_t17_arg1_e71ead, f_64) == 0x64, "GenObj_t17_arg1_e71ead.f_64");
_Static_assert(offsetof(GenObj_t17_arg1_e71ead, f_68) == 0x68, "GenObj_t17_arg1_e71ead.f_68");
_Static_assert(offsetof(GenObj_t17_arg1_e71ead, f_6c) == 0x6c, "GenObj_t17_arg1_e71ead.f_6c");
struct GenObj_t17_arg0_53e5b5 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
    float f_10;
    float f_14;
    float f_18;
    float f_1c;
    float f_20;
    float f_24;
    float f_28;
    float f_2c;
    float f_30;
    float f_34;
    float f_38;
    float f_3c;
    float f_40;
    float f_44;
    float f_48;
    float f_4c;
    float f_50;
    float f_54;
    float f_58;
    float f_5c;
    float f_60;
    float f_64;
    float f_68;
    float f_6c;
    float f_70;
    float f_74;
    float f_78;
    float f_7c;
    float f_80;
    float f_84;
    u8 pad_88[256];
    float f_188;
};
_Static_assert(offsetof(GenObj_t17_arg0_53e5b5, f_0) == 0x0, "GenObj_t17_arg0_53e5b5.f_0");
_Static_assert(offsetof(GenObj_t17_arg0_53e5b5, f_4) == 0x4, "GenObj_t17_arg0_53e5b5.f_4");
_Static_assert(offsetof(GenObj_t17_arg0_53e5b5, f_8) == 0x8, "GenObj_t17_arg0_53e5b5.f_8");
_Static_assert(offsetof(GenObj_t17_arg0_53e5b5, f_c) == 0xc, "GenObj_t17_arg0_53e5b5.f_c");
_Static_assert(offsetof(GenObj_t17_arg0_53e5b5, f_10) == 0x10, "GenObj_t17_arg0_53e5b5.f_10");
_Static_assert(offsetof(GenObj_t17_arg0_53e5b5, f_14) == 0x14, "GenObj_t17_arg0_53e5b5.f_14");
_Static_assert(offsetof(GenObj_t17_arg0_53e5b5, f_18) == 0x18, "GenObj_t17_arg0_53e5b5.f_18");
_Static_assert(offsetof(GenObj_t17_arg0_53e5b5, f_1c) == 0x1c, "GenObj_t17_arg0_53e5b5.f_1c");
_Static_assert(offsetof(GenObj_t17_arg0_53e5b5, f_20) == 0x20, "GenObj_t17_arg0_53e5b5.f_20");
_Static_assert(offsetof(GenObj_t17_arg0_53e5b5, f_24) == 0x24, "GenObj_t17_arg0_53e5b5.f_24");
_Static_assert(offsetof(GenObj_t17_arg0_53e5b5, f_28) == 0x28, "GenObj_t17_arg0_53e5b5.f_28");
_Static_assert(offsetof(GenObj_t17_arg0_53e5b5, f_2c) == 0x2c, "GenObj_t17_arg0_53e5b5.f_2c");
_Static_assert(offsetof(GenObj_t17_arg0_53e5b5, f_30) == 0x30, "GenObj_t17_arg0_53e5b5.f_30");
_Static_assert(offsetof(GenObj_t17_arg0_53e5b5, f_34) == 0x34, "GenObj_t17_arg0_53e5b5.f_34");
_Static_assert(offsetof(GenObj_t17_arg0_53e5b5, f_38) == 0x38, "GenObj_t17_arg0_53e5b5.f_38");
_Static_assert(offsetof(GenObj_t17_arg0_53e5b5, f_3c) == 0x3c, "GenObj_t17_arg0_53e5b5.f_3c");
_Static_assert(offsetof(GenObj_t17_arg0_53e5b5, f_40) == 0x40, "GenObj_t17_arg0_53e5b5.f_40");
_Static_assert(offsetof(GenObj_t17_arg0_53e5b5, f_44) == 0x44, "GenObj_t17_arg0_53e5b5.f_44");
_Static_assert(offsetof(GenObj_t17_arg0_53e5b5, f_48) == 0x48, "GenObj_t17_arg0_53e5b5.f_48");
_Static_assert(offsetof(GenObj_t17_arg0_53e5b5, f_4c) == 0x4c, "GenObj_t17_arg0_53e5b5.f_4c");
_Static_assert(offsetof(GenObj_t17_arg0_53e5b5, f_50) == 0x50, "GenObj_t17_arg0_53e5b5.f_50");
_Static_assert(offsetof(GenObj_t17_arg0_53e5b5, f_54) == 0x54, "GenObj_t17_arg0_53e5b5.f_54");
_Static_assert(offsetof(GenObj_t17_arg0_53e5b5, f_58) == 0x58, "GenObj_t17_arg0_53e5b5.f_58");
_Static_assert(offsetof(GenObj_t17_arg0_53e5b5, f_5c) == 0x5c, "GenObj_t17_arg0_53e5b5.f_5c");
_Static_assert(offsetof(GenObj_t17_arg0_53e5b5, f_60) == 0x60, "GenObj_t17_arg0_53e5b5.f_60");
_Static_assert(offsetof(GenObj_t17_arg0_53e5b5, f_64) == 0x64, "GenObj_t17_arg0_53e5b5.f_64");
_Static_assert(offsetof(GenObj_t17_arg0_53e5b5, f_68) == 0x68, "GenObj_t17_arg0_53e5b5.f_68");
_Static_assert(offsetof(GenObj_t17_arg0_53e5b5, f_6c) == 0x6c, "GenObj_t17_arg0_53e5b5.f_6c");
_Static_assert(offsetof(GenObj_t17_arg0_53e5b5, f_70) == 0x70, "GenObj_t17_arg0_53e5b5.f_70");
_Static_assert(offsetof(GenObj_t17_arg0_53e5b5, f_74) == 0x74, "GenObj_t17_arg0_53e5b5.f_74");
_Static_assert(offsetof(GenObj_t17_arg0_53e5b5, f_78) == 0x78, "GenObj_t17_arg0_53e5b5.f_78");
_Static_assert(offsetof(GenObj_t17_arg0_53e5b5, f_7c) == 0x7c, "GenObj_t17_arg0_53e5b5.f_7c");
_Static_assert(offsetof(GenObj_t17_arg0_53e5b5, f_80) == 0x80, "GenObj_t17_arg0_53e5b5.f_80");
_Static_assert(offsetof(GenObj_t17_arg0_53e5b5, f_84) == 0x84, "GenObj_t17_arg0_53e5b5.f_84");
_Static_assert(offsetof(GenObj_t17_arg0_53e5b5, f_188) == 0x188, "GenObj_t17_arg0_53e5b5.f_188");
struct GenObj_t17_000b33d0_fval3 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
_Static_assert(offsetof(GenObj_t17_000b33d0_fval3, f_0) == 0x0, "GenObj_t17_000b33d0_fval3.f_0");
_Static_assert(offsetof(GenObj_t17_000b33d0_fval3, f_4) == 0x4, "GenObj_t17_000b33d0_fval3.f_4");
_Static_assert(offsetof(GenObj_t17_000b33d0_fval3, f_8) == 0x8, "GenObj_t17_000b33d0_fval3.f_8");
_Static_assert(offsetof(GenObj_t17_000b33d0_fval3, f_c) == 0xc, "GenObj_t17_000b33d0_fval3.f_c");
struct GenObj_t17_arg1_4af5a0 {
    u8 pad_0[2756];
    s32 f_ac4;
    u8 pad_ac8[4];
    s32 f_acc;
};
_Static_assert(offsetof(GenObj_t17_arg1_4af5a0, f_ac4) == 0xac4, "GenObj_t17_arg1_4af5a0.f_ac4");
_Static_assert(offsetof(GenObj_t17_arg1_4af5a0, f_acc) == 0xacc, "GenObj_t17_arg1_4af5a0.f_acc");
struct GenObj_t17_000c3d50_ptr {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
};
_Static_assert(offsetof(GenObj_t17_000c3d50_ptr, f_0) == 0x0, "GenObj_t17_000c3d50_ptr.f_0");
_Static_assert(offsetof(GenObj_t17_000c3d50_ptr, f_4) == 0x4, "GenObj_t17_000c3d50_ptr.f_4");
_Static_assert(offsetof(GenObj_t17_000c3d50_ptr, f_8) == 0x8, "GenObj_t17_000c3d50_ptr.f_8");
_Static_assert(offsetof(GenObj_t17_000c3d50_ptr, f_c) == 0xc, "GenObj_t17_000c3d50_ptr.f_c");
struct GenObj_t17_arg0_feefd5 {
    u8 pad_0[12];
    union __attribute__((packed)) {
        s32 f_c;
        u32 f_c_u32;
    };
    union __attribute__((packed)) {
        s32 f_10;
        u32 f_10_u32;
    };
    union __attribute__((packed)) {
        s32 f_14;
        u32 f_14_u32;
    };
    GT_PTR32(GenObj_t17_GenObjNest_000c5f48_1) f_18;
    union __attribute__((packed)) {
        s32 f_1c;
        u32 f_1c_u32;
    };
    union __attribute__((packed)) {
        s32 f_20;
        u32 f_20_u32;
    };
    union __attribute__((packed)) {
        u32 f_24;
        GT_PTR32(void) f_24_ptr;
    };
    union __attribute__((packed)) {
        s32 f_28;
        u32 f_28_u32;
    };
    u8 pad_2c[308];
    float f_160;
    float f_164;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t17_arg0_feefd5, f_c) == 0xc, "GenObj_t17_arg0_feefd5.f_c");
_Static_assert(offsetof(GenObj_t17_arg0_feefd5, f_10) == 0x10, "GenObj_t17_arg0_feefd5.f_10");
_Static_assert(offsetof(GenObj_t17_arg0_feefd5, f_14) == 0x14, "GenObj_t17_arg0_feefd5.f_14");
_Static_assert(offsetof(GenObj_t17_arg0_feefd5, f_18) == 0x18, "GenObj_t17_arg0_feefd5.f_18");
_Static_assert(offsetof(GenObj_t17_arg0_feefd5, f_1c) == 0x1c, "GenObj_t17_arg0_feefd5.f_1c");
_Static_assert(offsetof(GenObj_t17_arg0_feefd5, f_20) == 0x20, "GenObj_t17_arg0_feefd5.f_20");
_Static_assert(offsetof(GenObj_t17_arg0_feefd5, f_24) == 0x24, "GenObj_t17_arg0_feefd5.f_24");
_Static_assert(offsetof(GenObj_t17_arg0_feefd5, f_28) == 0x28, "GenObj_t17_arg0_feefd5.f_28");
_Static_assert(offsetof(GenObj_t17_arg0_feefd5, f_160) == 0x160, "GenObj_t17_arg0_feefd5.f_160");
_Static_assert(offsetof(GenObj_t17_arg0_feefd5, f_164) == 0x164, "GenObj_t17_arg0_feefd5.f_164");
#endif
struct GenObj_t17_000c5f48_tmp {
    u8 pad_0[352];
    u32 f_160;
    u32 f_164;
};
_Static_assert(offsetof(GenObj_t17_000c5f48_tmp, f_160) == 0x160, "GenObj_t17_000c5f48_tmp.f_160");
_Static_assert(offsetof(GenObj_t17_000c5f48_tmp, f_164) == 0x164, "GenObj_t17_000c5f48_tmp.f_164");
struct GenObj_t17_GenObjNest_000c5f48_1 {
    u8 pad_0[24];
    s32 f_18;
};
_Static_assert(offsetof(GenObj_t17_GenObjNest_000c5f48_1, f_18) == 0x18, "GenObj_t17_GenObjNest_000c5f48_1.f_18");
struct GenObj_t17_arg0_09a557 {
    GT_PTR32(GenObj_t17_000e0c28_tmp3) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t17_arg0_09a557, f_0) == 0x0, "GenObj_t17_arg0_09a557.f_0");
#endif
struct GenObj_t17_000e0c28_tmp2 {
    u8 pad_0[296];
    s16 f_128;
    s16 f_12a;
    u32 f_12c;
    u32 f_130;
    u32 f_134;
    u8 pad_138[64];
    s16 f_178;
    u8 pad_17a[6];
    u32 f_180;
    u32 f_184;
    u8 pad_188[930];
    s8 f_52a;
};
_Static_assert(offsetof(GenObj_t17_000e0c28_tmp2, f_128) == 0x128, "GenObj_t17_000e0c28_tmp2.f_128");
_Static_assert(offsetof(GenObj_t17_000e0c28_tmp2, f_12a) == 0x12a, "GenObj_t17_000e0c28_tmp2.f_12a");
_Static_assert(offsetof(GenObj_t17_000e0c28_tmp2, f_12c) == 0x12c, "GenObj_t17_000e0c28_tmp2.f_12c");
_Static_assert(offsetof(GenObj_t17_000e0c28_tmp2, f_130) == 0x130, "GenObj_t17_000e0c28_tmp2.f_130");
_Static_assert(offsetof(GenObj_t17_000e0c28_tmp2, f_134) == 0x134, "GenObj_t17_000e0c28_tmp2.f_134");
_Static_assert(offsetof(GenObj_t17_000e0c28_tmp2, f_178) == 0x178, "GenObj_t17_000e0c28_tmp2.f_178");
_Static_assert(offsetof(GenObj_t17_000e0c28_tmp2, f_180) == 0x180, "GenObj_t17_000e0c28_tmp2.f_180");
_Static_assert(offsetof(GenObj_t17_000e0c28_tmp2, f_184) == 0x184, "GenObj_t17_000e0c28_tmp2.f_184");
_Static_assert(offsetof(GenObj_t17_000e0c28_tmp2, f_52a) == 0x52a, "GenObj_t17_000e0c28_tmp2.f_52a");
struct GenObj_t17_000e0c28_ptr3 {
    union __attribute__((packed)) {
        u16 f_0;
        u32 f_0_u32;
    };
    u32 f_4;
    u32 f_8;
    u32 f_c;
};
_Static_assert(offsetof(GenObj_t17_000e0c28_ptr3, f_0) == 0x0, "GenObj_t17_000e0c28_ptr3.f_0");
_Static_assert(offsetof(GenObj_t17_000e0c28_ptr3, f_4) == 0x4, "GenObj_t17_000e0c28_ptr3.f_4");
_Static_assert(offsetof(GenObj_t17_000e0c28_ptr3, f_8) == 0x8, "GenObj_t17_000e0c28_ptr3.f_8");
_Static_assert(offsetof(GenObj_t17_000e0c28_ptr3, f_c) == 0xc, "GenObj_t17_000e0c28_ptr3.f_c");
struct GenObj_t17_000e0c28_ptr {
    u8 pad_0[16];
    u32 f_10;
};
_Static_assert(offsetof(GenObj_t17_000e0c28_ptr, f_10) == 0x10, "GenObj_t17_000e0c28_ptr.f_10");
struct __attribute__((packed)) GenObj_t17_000e0c28_tmp3 {
    u8 pad_0[1320];
    union __attribute__((packed)) {
        union {
            u32 f_528;
            u8 f_528_u8;
        };
        struct { u8 pad_alias_529_f_529[1]; union { u32 f_529; u8 f_529_u8; }; } __attribute__((packed));
        struct { u8 pad_alias_52a_f_52a[2]; s8 f_52a; } __attribute__((packed));
    };
};
_Static_assert(offsetof(GenObj_t17_000e0c28_tmp3, f_528) == 0x528, "GenObj_t17_000e0c28_tmp3.f_528");
_Static_assert(offsetof(GenObj_t17_000e0c28_tmp3, f_529) == 0x529, "GenObj_t17_000e0c28_tmp3.f_529");
_Static_assert(offsetof(GenObj_t17_000e0c28_tmp3, f_52a) == 0x52a, "GenObj_t17_000e0c28_tmp3.f_52a");
struct GenObj_t17_000e0c28_ptr2 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
};
_Static_assert(offsetof(GenObj_t17_000e0c28_ptr2, f_0) == 0x0, "GenObj_t17_000e0c28_ptr2.f_0");
_Static_assert(offsetof(GenObj_t17_000e0c28_ptr2, f_4) == 0x4, "GenObj_t17_000e0c28_ptr2.f_4");
_Static_assert(offsetof(GenObj_t17_000e0c28_ptr2, f_8) == 0x8, "GenObj_t17_000e0c28_ptr2.f_8");
_Static_assert(offsetof(GenObj_t17_000e0c28_ptr2, f_c) == 0xc, "GenObj_t17_000e0c28_ptr2.f_c");
struct GenObj_t17_GenObjNest_000e0c28_1 {
    u8 pad_0[1320];
    u8 f_528;
    u8 f_529;
    u8 f_52a;
};
_Static_assert(offsetof(GenObj_t17_GenObjNest_000e0c28_1, f_528) == 0x528, "GenObj_t17_GenObjNest_000e0c28_1.f_528");
_Static_assert(offsetof(GenObj_t17_GenObjNest_000e0c28_1, f_529) == 0x529, "GenObj_t17_GenObjNest_000e0c28_1.f_529");
_Static_assert(offsetof(GenObj_t17_GenObjNest_000e0c28_1, f_52a) == 0x52a, "GenObj_t17_GenObjNest_000e0c28_1.f_52a");
struct GenObj_t17_arg0_2c0ef4 {
    u8 pad_0[38];
    u8 f_26;
    u8 pad_27[5];
    u32 f_2c;
    u8 pad_30[256];
    GT_PTR32(GenObj_t17_000d2fd4_tmp2) f_130;
    u8 pad_134[1157];
    u8 f_5b9;
    u8 pad_5ba[134];
    GT_PTR32(GenObj_t17_000d2fd4_tmp) f_640;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t17_arg0_2c0ef4, f_26) == 0x26, "GenObj_t17_arg0_2c0ef4.f_26");
_Static_assert(offsetof(GenObj_t17_arg0_2c0ef4, f_2c) == 0x2c, "GenObj_t17_arg0_2c0ef4.f_2c");
_Static_assert(offsetof(GenObj_t17_arg0_2c0ef4, f_130) == 0x130, "GenObj_t17_arg0_2c0ef4.f_130");
_Static_assert(offsetof(GenObj_t17_arg0_2c0ef4, f_5b9) == 0x5b9, "GenObj_t17_arg0_2c0ef4.f_5b9");
_Static_assert(offsetof(GenObj_t17_arg0_2c0ef4, f_640) == 0x640, "GenObj_t17_arg0_2c0ef4.f_640");
#endif
struct GenObj_t17_000d2fd4_tmp {
    u8 pad_0[56];
    union __attribute__((packed)) {
        s32 f_38;
        u32 f_38_u32;
    };
    union __attribute__((packed)) {
        s32 f_3c;
        u32 f_3c_u32;
    };
    u32 f_40;
    u32 f_44;
};
_Static_assert(offsetof(GenObj_t17_000d2fd4_tmp, f_38) == 0x38, "GenObj_t17_000d2fd4_tmp.f_38");
_Static_assert(offsetof(GenObj_t17_000d2fd4_tmp, f_3c) == 0x3c, "GenObj_t17_000d2fd4_tmp.f_3c");
_Static_assert(offsetof(GenObj_t17_000d2fd4_tmp, f_40) == 0x40, "GenObj_t17_000d2fd4_tmp.f_40");
_Static_assert(offsetof(GenObj_t17_000d2fd4_tmp, f_44) == 0x44, "GenObj_t17_000d2fd4_tmp.f_44");
struct GenObj_t17_000d2fd4_tmp2 {
    u8 pad_0[19];
    s8 f_13;
    u8 pad_14[44];
    u32 f_40;
    u32 f_44;
};
_Static_assert(offsetof(GenObj_t17_000d2fd4_tmp2, f_13) == 0x13, "GenObj_t17_000d2fd4_tmp2.f_13");
_Static_assert(offsetof(GenObj_t17_000d2fd4_tmp2, f_40) == 0x40, "GenObj_t17_000d2fd4_tmp2.f_40");
_Static_assert(offsetof(GenObj_t17_000d2fd4_tmp2, f_44) == 0x44, "GenObj_t17_000d2fd4_tmp2.f_44");
struct GenObj_t17_GenObjNest_000d2fd4_1 {
    u8 pad_0[19];
    u8 f_13;
    u8 pad_14[44];
    u32 f_40;
    u32 f_44;
};
_Static_assert(offsetof(GenObj_t17_GenObjNest_000d2fd4_1, f_13) == 0x13, "GenObj_t17_GenObjNest_000d2fd4_1.f_13");
_Static_assert(offsetof(GenObj_t17_GenObjNest_000d2fd4_1, f_40) == 0x40, "GenObj_t17_GenObjNest_000d2fd4_1.f_40");
_Static_assert(offsetof(GenObj_t17_GenObjNest_000d2fd4_1, f_44) == 0x44, "GenObj_t17_GenObjNest_000d2fd4_1.f_44");
struct GenObj_t17_arg0_7c904d {
    u8 pad_0[1536];
    s32 f_600;
    u8 pad_604[1356];
    s32 f_b50;
    float f_b54;
    float f_b58;
};
_Static_assert(offsetof(GenObj_t17_arg0_7c904d, f_600) == 0x600, "GenObj_t17_arg0_7c904d.f_600");
_Static_assert(offsetof(GenObj_t17_arg0_7c904d, f_b50) == 0xb50, "GenObj_t17_arg0_7c904d.f_b50");
_Static_assert(offsetof(GenObj_t17_arg0_7c904d, f_b54) == 0xb54, "GenObj_t17_arg0_7c904d.f_b54");
_Static_assert(offsetof(GenObj_t17_arg0_7c904d, f_b58) == 0xb58, "GenObj_t17_arg0_7c904d.f_b58");
struct GenObj_t17_000c79b0_tmp3 {
    u8 pad_0[24];
    float f_18;
    float f_1c;
    float f_20;
};
_Static_assert(offsetof(GenObj_t17_000c79b0_tmp3, f_18) == 0x18, "GenObj_t17_000c79b0_tmp3.f_18");
_Static_assert(offsetof(GenObj_t17_000c79b0_tmp3, f_1c) == 0x1c, "GenObj_t17_000c79b0_tmp3.f_1c");
_Static_assert(offsetof(GenObj_t17_000c79b0_tmp3, f_20) == 0x20, "GenObj_t17_000c79b0_tmp3.f_20");
struct GenObj_t17_000c79b0_tmp {
    u8 pad_0[24];
    float f_18;
    float f_1c;
};
_Static_assert(offsetof(GenObj_t17_000c79b0_tmp, f_18) == 0x18, "GenObj_t17_000c79b0_tmp.f_18");
_Static_assert(offsetof(GenObj_t17_000c79b0_tmp, f_1c) == 0x1c, "GenObj_t17_000c79b0_tmp.f_1c");
struct GenObj_t17_arg0_682b06 {
    union __attribute__((packed)) {
        s32 f_0;
        GT_PTR32(void) f_0_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t17_arg0_682b06, f_0) == 0x0, "GenObj_t17_arg0_682b06.f_0");
#endif
struct GenObj_t17_000d17a0_ptr {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
};
_Static_assert(offsetof(GenObj_t17_000d17a0_ptr, f_0) == 0x0, "GenObj_t17_000d17a0_ptr.f_0");
_Static_assert(offsetof(GenObj_t17_000d17a0_ptr, f_4) == 0x4, "GenObj_t17_000d17a0_ptr.f_4");
_Static_assert(offsetof(GenObj_t17_000d17a0_ptr, f_8) == 0x8, "GenObj_t17_000d17a0_ptr.f_8");
_Static_assert(offsetof(GenObj_t17_000d17a0_ptr, f_c) == 0xc, "GenObj_t17_000d17a0_ptr.f_c");
struct GenObj_t17_000d17a0_ptr2 {
    union __attribute__((packed)) {
        union {
            u32 f_0;
            u8 f_0_u8;
        };
        struct { u8 pad_alias_1_f_1[1]; u8 f_1; } __attribute__((packed));
    };
    u32 f_4;
    u32 f_8;
    u32 f_c;
};
_Static_assert(offsetof(GenObj_t17_000d17a0_ptr2, f_0) == 0x0, "GenObj_t17_000d17a0_ptr2.f_0");
_Static_assert(offsetof(GenObj_t17_000d17a0_ptr2, f_1) == 0x1, "GenObj_t17_000d17a0_ptr2.f_1");
_Static_assert(offsetof(GenObj_t17_000d17a0_ptr2, f_4) == 0x4, "GenObj_t17_000d17a0_ptr2.f_4");
_Static_assert(offsetof(GenObj_t17_000d17a0_ptr2, f_8) == 0x8, "GenObj_t17_000d17a0_ptr2.f_8");
_Static_assert(offsetof(GenObj_t17_000d17a0_ptr2, f_c) == 0xc, "GenObj_t17_000d17a0_ptr2.f_c");
struct GenObj_t17_arg2_40ac7e {
    u8 pad_0[18];
    s8 f_12;
    u8 pad_13[9];
    u32 f_1c;
    u8 pad_20[8];
    s8 f_28;
    u8 pad_29[27];
    float f_44;
    float f_48;
};
_Static_assert(offsetof(GenObj_t17_arg2_40ac7e, f_12) == 0x12, "GenObj_t17_arg2_40ac7e.f_12");
_Static_assert(offsetof(GenObj_t17_arg2_40ac7e, f_1c) == 0x1c, "GenObj_t17_arg2_40ac7e.f_1c");
_Static_assert(offsetof(GenObj_t17_arg2_40ac7e, f_28) == 0x28, "GenObj_t17_arg2_40ac7e.f_28");
_Static_assert(offsetof(GenObj_t17_arg2_40ac7e, f_44) == 0x44, "GenObj_t17_arg2_40ac7e.f_44");
_Static_assert(offsetof(GenObj_t17_arg2_40ac7e, f_48) == 0x48, "GenObj_t17_arg2_40ac7e.f_48");
struct GenObj_t17_arg3_fb038d {
    GT_PTR32(GenObj_t17_000b9288_tmp) f_0;
    GT_PTR32(void) f_4;
    s32 f_8;
    s32 f_c;
    u8 pad_10[408];
    float f_1a8;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t17_arg3_fb038d, f_0) == 0x0, "GenObj_t17_arg3_fb038d.f_0");
_Static_assert(offsetof(GenObj_t17_arg3_fb038d, f_4) == 0x4, "GenObj_t17_arg3_fb038d.f_4");
_Static_assert(offsetof(GenObj_t17_arg3_fb038d, f_8) == 0x8, "GenObj_t17_arg3_fb038d.f_8");
_Static_assert(offsetof(GenObj_t17_arg3_fb038d, f_c) == 0xc, "GenObj_t17_arg3_fb038d.f_c");
_Static_assert(offsetof(GenObj_t17_arg3_fb038d, f_1a8) == 0x1a8, "GenObj_t17_arg3_fb038d.f_1a8");
#endif
struct GenObj_t17_000b9288_tmp2 {
    u8 pad_0[808];
    float f_328;
};
_Static_assert(offsetof(GenObj_t17_000b9288_tmp2, f_328) == 0x328, "GenObj_t17_000b9288_tmp2.f_328");
struct GenObj_t17_000b9288_tmp {
    u8 pad_0[84];
    s32 f_54;
    u8 pad_58[276];
    float f_16c;
    u8 pad_170[4576];
    union __attribute__((packed)) {
        float f_1350;
        u32 f_1350_u32;
    };
    u8 pad_1354[12];
    float f_1360;
    u8 pad_1364[24];
    union __attribute__((packed)) {
        float f_137c;
        u32 f_137c_u32;
    };
    u8 pad_1380[44];
    float f_13ac;
    u8 pad_13b0[48];
    s16 f_13e0;
};
_Static_assert(offsetof(GenObj_t17_000b9288_tmp, f_54) == 0x54, "GenObj_t17_000b9288_tmp.f_54");
_Static_assert(offsetof(GenObj_t17_000b9288_tmp, f_16c) == 0x16c, "GenObj_t17_000b9288_tmp.f_16c");
_Static_assert(offsetof(GenObj_t17_000b9288_tmp, f_1350) == 0x1350, "GenObj_t17_000b9288_tmp.f_1350");
_Static_assert(offsetof(GenObj_t17_000b9288_tmp, f_1360) == 0x1360, "GenObj_t17_000b9288_tmp.f_1360");
_Static_assert(offsetof(GenObj_t17_000b9288_tmp, f_137c) == 0x137c, "GenObj_t17_000b9288_tmp.f_137c");
_Static_assert(offsetof(GenObj_t17_000b9288_tmp, f_13ac) == 0x13ac, "GenObj_t17_000b9288_tmp.f_13ac");
_Static_assert(offsetof(GenObj_t17_000b9288_tmp, f_13e0) == 0x13e0, "GenObj_t17_000b9288_tmp.f_13e0");
struct GenObj_t17_arg5_92cdaf {
    u8 pad_0[4];
    float f_4;
    u8 pad_8[416];
    float f_1a8;
};
_Static_assert(offsetof(GenObj_t17_arg5_92cdaf, f_4) == 0x4, "GenObj_t17_arg5_92cdaf.f_4");
_Static_assert(offsetof(GenObj_t17_arg5_92cdaf, f_1a8) == 0x1a8, "GenObj_t17_arg5_92cdaf.f_1a8");
struct GenObj_t17_arg4_dc4913 {
    u8 pad_0[68];
    float f_44;
    float f_48;
};
_Static_assert(offsetof(GenObj_t17_arg4_dc4913, f_44) == 0x44, "GenObj_t17_arg4_dc4913.f_44");
_Static_assert(offsetof(GenObj_t17_arg4_dc4913, f_48) == 0x48, "GenObj_t17_arg4_dc4913.f_48");
struct GenObj_t17_GenObjNest_000b9288_1 {
    u8 pad_0[4944];
    float f_1350;
    u8 pad_1354[40];
    float f_137c;
};
_Static_assert(offsetof(GenObj_t17_GenObjNest_000b9288_1, f_1350) == 0x1350, "GenObj_t17_GenObjNest_000b9288_1.f_1350");
_Static_assert(offsetof(GenObj_t17_GenObjNest_000b9288_1, f_137c) == 0x137c, "GenObj_t17_GenObjNest_000b9288_1.f_137c");
struct GenObj_t17_arg0_c61867 {
    u8 pad_0[172];
    u32 f_ac;
    u8 pad_b0[104];
    GT_PTR32(u32) f_118;
    u8 pad_11c[8];
    u32 f_124;
    u16 f_128;
    u16 f_12a;
    u32 f_12c;
    u32 f_130;
    u32 f_134;
    u8 pad_138[64];
    u16 f_178;
    u16 f_17a;
    u32 f_17c;
    u32 f_180;
    u32 f_184;
    u8 pad_188[120];
    u32 f_200;
    u8 pad_204[4];
    u32 f_208;
    u32 f_20c;
    u8 pad_210[720];
    u32 f_4e0;
    u32 f_4e4;
    u32 f_4e8;
    u32 f_4ec;
    u32 f_4f0;
    u8 pad_4f4[12];
    u32 f_500;
    u32 f_504;
    u8 pad_508[8];
    u32 f_510;
    u8 f_514;
    u8 pad_515[3];
    u32 f_518;
    u32 f_51c;
    u8 f_520;
    u8 pad_521[1];
    u8 f_522;
    u8 f_523;
    u8 f_524;
    u8 f_525;
    u8 f_526;
    u8 f_527;
    u8 f_528;
    u8 f_529;
    u8 f_52a;
    u8 f_52b;
    u8 f_52c;
    u8 f_52d;
    u8 f_52e;
    u8 f_52f;
    u32 f_530;
    u8 pad_534[8];
    u32 f_53c;
    u32 f_540;
    u8 pad_544[4];
    u32 f_548;
    u32 f_54c;
    u32 f_550;
    u8 f_554;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_ac) == 0xac, "GenObj_t17_arg0_c61867.f_ac");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_118) == 0x118, "GenObj_t17_arg0_c61867.f_118");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_124) == 0x124, "GenObj_t17_arg0_c61867.f_124");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_128) == 0x128, "GenObj_t17_arg0_c61867.f_128");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_12a) == 0x12a, "GenObj_t17_arg0_c61867.f_12a");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_12c) == 0x12c, "GenObj_t17_arg0_c61867.f_12c");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_130) == 0x130, "GenObj_t17_arg0_c61867.f_130");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_134) == 0x134, "GenObj_t17_arg0_c61867.f_134");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_178) == 0x178, "GenObj_t17_arg0_c61867.f_178");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_17a) == 0x17a, "GenObj_t17_arg0_c61867.f_17a");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_17c) == 0x17c, "GenObj_t17_arg0_c61867.f_17c");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_180) == 0x180, "GenObj_t17_arg0_c61867.f_180");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_184) == 0x184, "GenObj_t17_arg0_c61867.f_184");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_200) == 0x200, "GenObj_t17_arg0_c61867.f_200");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_208) == 0x208, "GenObj_t17_arg0_c61867.f_208");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_20c) == 0x20c, "GenObj_t17_arg0_c61867.f_20c");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_4e0) == 0x4e0, "GenObj_t17_arg0_c61867.f_4e0");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_4e4) == 0x4e4, "GenObj_t17_arg0_c61867.f_4e4");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_4e8) == 0x4e8, "GenObj_t17_arg0_c61867.f_4e8");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_4ec) == 0x4ec, "GenObj_t17_arg0_c61867.f_4ec");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_4f0) == 0x4f0, "GenObj_t17_arg0_c61867.f_4f0");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_500) == 0x500, "GenObj_t17_arg0_c61867.f_500");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_504) == 0x504, "GenObj_t17_arg0_c61867.f_504");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_510) == 0x510, "GenObj_t17_arg0_c61867.f_510");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_514) == 0x514, "GenObj_t17_arg0_c61867.f_514");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_518) == 0x518, "GenObj_t17_arg0_c61867.f_518");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_51c) == 0x51c, "GenObj_t17_arg0_c61867.f_51c");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_520) == 0x520, "GenObj_t17_arg0_c61867.f_520");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_522) == 0x522, "GenObj_t17_arg0_c61867.f_522");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_523) == 0x523, "GenObj_t17_arg0_c61867.f_523");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_524) == 0x524, "GenObj_t17_arg0_c61867.f_524");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_525) == 0x525, "GenObj_t17_arg0_c61867.f_525");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_526) == 0x526, "GenObj_t17_arg0_c61867.f_526");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_527) == 0x527, "GenObj_t17_arg0_c61867.f_527");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_528) == 0x528, "GenObj_t17_arg0_c61867.f_528");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_529) == 0x529, "GenObj_t17_arg0_c61867.f_529");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_52a) == 0x52a, "GenObj_t17_arg0_c61867.f_52a");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_52b) == 0x52b, "GenObj_t17_arg0_c61867.f_52b");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_52c) == 0x52c, "GenObj_t17_arg0_c61867.f_52c");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_52d) == 0x52d, "GenObj_t17_arg0_c61867.f_52d");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_52e) == 0x52e, "GenObj_t17_arg0_c61867.f_52e");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_52f) == 0x52f, "GenObj_t17_arg0_c61867.f_52f");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_530) == 0x530, "GenObj_t17_arg0_c61867.f_530");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_53c) == 0x53c, "GenObj_t17_arg0_c61867.f_53c");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_540) == 0x540, "GenObj_t17_arg0_c61867.f_540");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_548) == 0x548, "GenObj_t17_arg0_c61867.f_548");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_54c) == 0x54c, "GenObj_t17_arg0_c61867.f_54c");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_550) == 0x550, "GenObj_t17_arg0_c61867.f_550");
_Static_assert(offsetof(GenObj_t17_arg0_c61867, f_554) == 0x554, "GenObj_t17_arg0_c61867.f_554");
#endif
struct GenObj_t17_000e9560_ptr {
    u8 pad_0[1128];
    u32 f_468;
    u32 f_46c;
    u8 pad_470[24];
    u32 f_488;
    u32 f_48c;
};
_Static_assert(offsetof(GenObj_t17_000e9560_ptr, f_468) == 0x468, "GenObj_t17_000e9560_ptr.f_468");
_Static_assert(offsetof(GenObj_t17_000e9560_ptr, f_46c) == 0x46c, "GenObj_t17_000e9560_ptr.f_46c");
_Static_assert(offsetof(GenObj_t17_000e9560_ptr, f_488) == 0x488, "GenObj_t17_000e9560_ptr.f_488");
_Static_assert(offsetof(GenObj_t17_000e9560_ptr, f_48c) == 0x48c, "GenObj_t17_000e9560_ptr.f_48c");
struct GenObj_t17_000d13fc_ptr3 {
    union __attribute__((packed)) {
        union {
            u32 f_0;
            u8 f_0_u8;
        };
        struct { u8 pad_alias_1_f_1[1]; u8 f_1; } __attribute__((packed));
    };
    u32 f_4;
    u32 f_8;
    u32 f_c;
};
_Static_assert(offsetof(GenObj_t17_000d13fc_ptr3, f_0) == 0x0, "GenObj_t17_000d13fc_ptr3.f_0");
_Static_assert(offsetof(GenObj_t17_000d13fc_ptr3, f_1) == 0x1, "GenObj_t17_000d13fc_ptr3.f_1");
_Static_assert(offsetof(GenObj_t17_000d13fc_ptr3, f_4) == 0x4, "GenObj_t17_000d13fc_ptr3.f_4");
_Static_assert(offsetof(GenObj_t17_000d13fc_ptr3, f_8) == 0x8, "GenObj_t17_000d13fc_ptr3.f_8");
_Static_assert(offsetof(GenObj_t17_000d13fc_ptr3, f_c) == 0xc, "GenObj_t17_000d13fc_ptr3.f_c");
struct GenObj_t17_000d13fc_ptr {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
};
_Static_assert(offsetof(GenObj_t17_000d13fc_ptr, f_0) == 0x0, "GenObj_t17_000d13fc_ptr.f_0");
_Static_assert(offsetof(GenObj_t17_000d13fc_ptr, f_4) == 0x4, "GenObj_t17_000d13fc_ptr.f_4");
_Static_assert(offsetof(GenObj_t17_000d13fc_ptr, f_8) == 0x8, "GenObj_t17_000d13fc_ptr.f_8");
_Static_assert(offsetof(GenObj_t17_000d13fc_ptr, f_c) == 0xc, "GenObj_t17_000d13fc_ptr.f_c");
struct GenObj_t17_000d13fc_ptr2 {
    u8 f_0;
    u8 f_1;
};
_Static_assert(offsetof(GenObj_t17_000d13fc_ptr2, f_0) == 0x0, "GenObj_t17_000d13fc_ptr2.f_0");
_Static_assert(offsetof(GenObj_t17_000d13fc_ptr2, f_1) == 0x1, "GenObj_t17_000d13fc_ptr2.f_1");
struct GenObj_t17_arg0_ce1273 {
    u8 pad_0[192];
    s32 f_c0;
    u8 pad_c4[108];
    GT_PTR32(GenObj_t17_000d7c40_tmp8) f_130;
    u8 pad_134[1292];
    GT_PTR32(s32) f_640;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t17_arg0_ce1273, f_c0) == 0xc0, "GenObj_t17_arg0_ce1273.f_c0");
_Static_assert(offsetof(GenObj_t17_arg0_ce1273, f_130) == 0x130, "GenObj_t17_arg0_ce1273.f_130");
_Static_assert(offsetof(GenObj_t17_arg0_ce1273, f_640) == 0x640, "GenObj_t17_arg0_ce1273.f_640");
#endif
struct GenObj_t17_000d7c40_tmp2 {
    u8 pad_0[88];
    union __attribute__((packed)) {
        s64 f_58;
        u64 f_58_u64;
    };
};
_Static_assert(offsetof(GenObj_t17_000d7c40_tmp2, f_58) == 0x58, "GenObj_t17_000d7c40_tmp2.f_58");
struct GenObj_t17_000d7c40_tmp8 {
    u8 pad_0[80];
    s8 f_50;
};
_Static_assert(offsetof(GenObj_t17_000d7c40_tmp8, f_50) == 0x50, "GenObj_t17_000d7c40_tmp8.f_50");
struct GenObj_t17_000a8d24_tmp4 {
    u8 pad_0[20];
    u32 f_14;
    u32 f_18;
    u8 pad_1c[8];
    u32 f_24;
    u8 pad_28[24];
    GT_PTR32(void) f_40;
    GT_PTR32(GenObj_t17_000a8d24_tmp2) f_44;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t17_000a8d24_tmp4, f_14) == 0x14, "GenObj_t17_000a8d24_tmp4.f_14");
_Static_assert(offsetof(GenObj_t17_000a8d24_tmp4, f_18) == 0x18, "GenObj_t17_000a8d24_tmp4.f_18");
_Static_assert(offsetof(GenObj_t17_000a8d24_tmp4, f_24) == 0x24, "GenObj_t17_000a8d24_tmp4.f_24");
_Static_assert(offsetof(GenObj_t17_000a8d24_tmp4, f_40) == 0x40, "GenObj_t17_000a8d24_tmp4.f_40");
_Static_assert(offsetof(GenObj_t17_000a8d24_tmp4, f_44) == 0x44, "GenObj_t17_000a8d24_tmp4.f_44");
#endif
struct GenObj_t17_000a8d24_tmp2 {
    u8 pad_0[4];
    u32 f_4;
    u32 f_8;
};
_Static_assert(offsetof(GenObj_t17_000a8d24_tmp2, f_4) == 0x4, "GenObj_t17_000a8d24_tmp2.f_4");
_Static_assert(offsetof(GenObj_t17_000a8d24_tmp2, f_8) == 0x8, "GenObj_t17_000a8d24_tmp2.f_8");
struct GenObj_t17_arg0_d3ce56 {
    u8 pad_0[60];
    float f_3c;
    float f_40;
    u8 pad_44[48];
    float f_74;
    float f_78;
};
_Static_assert(offsetof(GenObj_t17_arg0_d3ce56, f_3c) == 0x3c, "GenObj_t17_arg0_d3ce56.f_3c");
_Static_assert(offsetof(GenObj_t17_arg0_d3ce56, f_40) == 0x40, "GenObj_t17_arg0_d3ce56.f_40");
_Static_assert(offsetof(GenObj_t17_arg0_d3ce56, f_74) == 0x74, "GenObj_t17_arg0_d3ce56.f_74");
_Static_assert(offsetof(GenObj_t17_arg0_d3ce56, f_78) == 0x78, "GenObj_t17_arg0_d3ce56.f_78");
struct GenObj_t17_arg0_9f7665 {
    union __attribute__((packed)) {
        u32 f_0;
        GT_PTR32(void) f_0_ptr;
    };
    u16 f_4;
    u16 f_6;
    u16 f_8;
    u16 f_a;
    u16 f_c;
    u16 f_e;
    u32 f_10;
    u32 f_14;
    u16 f_18;
    u16 f_1a;
    u32 f_1c;
    u32 f_20;
    u8 f_24;
    u8 f_25;
    u8 f_26;
    u8 f_27;
    u32 f_28;
    u32 f_2c;
    u16 f_30;
    u16 f_32;
    u16 f_34;
    u16 f_36;
    u32 f_38;
    u32 f_3c;
    u8 pad_40[8];
    u8 f_48;
    u8 f_49;
    u8 f_4a;
    u8 f_4b;
    u8 f_4c;
    u8 f_4d;
    u8 f_4e;
    u8 f_4f;
    u8 f_50;
    u8 f_51;
    u8 f_52;
    u8 f_53;
    u8 f_54;
    u8 f_55;
    u8 f_56;
    u8 f_57;
    u8 pad_58[8];
    u8 f_60;
    u8 pad_61[13];
    u8 f_6e;
    u8 f_6f;
    u8 f_70;
    u8 f_71;
    u8 f_72;
    u8 f_73;
    u8 f_74;
    u8 f_75;
    u8 f_76;
    u8 f_77;
    u8 f_78;
    u8 f_79;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_0) == 0x0, "GenObj_t17_arg0_9f7665.f_0");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_4) == 0x4, "GenObj_t17_arg0_9f7665.f_4");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_6) == 0x6, "GenObj_t17_arg0_9f7665.f_6");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_8) == 0x8, "GenObj_t17_arg0_9f7665.f_8");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_a) == 0xa, "GenObj_t17_arg0_9f7665.f_a");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_c) == 0xc, "GenObj_t17_arg0_9f7665.f_c");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_e) == 0xe, "GenObj_t17_arg0_9f7665.f_e");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_10) == 0x10, "GenObj_t17_arg0_9f7665.f_10");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_14) == 0x14, "GenObj_t17_arg0_9f7665.f_14");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_18) == 0x18, "GenObj_t17_arg0_9f7665.f_18");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_1a) == 0x1a, "GenObj_t17_arg0_9f7665.f_1a");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_1c) == 0x1c, "GenObj_t17_arg0_9f7665.f_1c");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_20) == 0x20, "GenObj_t17_arg0_9f7665.f_20");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_24) == 0x24, "GenObj_t17_arg0_9f7665.f_24");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_25) == 0x25, "GenObj_t17_arg0_9f7665.f_25");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_26) == 0x26, "GenObj_t17_arg0_9f7665.f_26");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_27) == 0x27, "GenObj_t17_arg0_9f7665.f_27");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_28) == 0x28, "GenObj_t17_arg0_9f7665.f_28");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_2c) == 0x2c, "GenObj_t17_arg0_9f7665.f_2c");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_30) == 0x30, "GenObj_t17_arg0_9f7665.f_30");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_32) == 0x32, "GenObj_t17_arg0_9f7665.f_32");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_34) == 0x34, "GenObj_t17_arg0_9f7665.f_34");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_36) == 0x36, "GenObj_t17_arg0_9f7665.f_36");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_38) == 0x38, "GenObj_t17_arg0_9f7665.f_38");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_3c) == 0x3c, "GenObj_t17_arg0_9f7665.f_3c");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_48) == 0x48, "GenObj_t17_arg0_9f7665.f_48");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_49) == 0x49, "GenObj_t17_arg0_9f7665.f_49");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_4a) == 0x4a, "GenObj_t17_arg0_9f7665.f_4a");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_4b) == 0x4b, "GenObj_t17_arg0_9f7665.f_4b");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_4c) == 0x4c, "GenObj_t17_arg0_9f7665.f_4c");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_4d) == 0x4d, "GenObj_t17_arg0_9f7665.f_4d");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_4e) == 0x4e, "GenObj_t17_arg0_9f7665.f_4e");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_4f) == 0x4f, "GenObj_t17_arg0_9f7665.f_4f");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_50) == 0x50, "GenObj_t17_arg0_9f7665.f_50");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_51) == 0x51, "GenObj_t17_arg0_9f7665.f_51");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_52) == 0x52, "GenObj_t17_arg0_9f7665.f_52");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_53) == 0x53, "GenObj_t17_arg0_9f7665.f_53");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_54) == 0x54, "GenObj_t17_arg0_9f7665.f_54");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_55) == 0x55, "GenObj_t17_arg0_9f7665.f_55");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_56) == 0x56, "GenObj_t17_arg0_9f7665.f_56");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_57) == 0x57, "GenObj_t17_arg0_9f7665.f_57");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_60) == 0x60, "GenObj_t17_arg0_9f7665.f_60");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_6e) == 0x6e, "GenObj_t17_arg0_9f7665.f_6e");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_6f) == 0x6f, "GenObj_t17_arg0_9f7665.f_6f");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_70) == 0x70, "GenObj_t17_arg0_9f7665.f_70");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_71) == 0x71, "GenObj_t17_arg0_9f7665.f_71");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_72) == 0x72, "GenObj_t17_arg0_9f7665.f_72");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_73) == 0x73, "GenObj_t17_arg0_9f7665.f_73");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_74) == 0x74, "GenObj_t17_arg0_9f7665.f_74");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_75) == 0x75, "GenObj_t17_arg0_9f7665.f_75");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_76) == 0x76, "GenObj_t17_arg0_9f7665.f_76");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_77) == 0x77, "GenObj_t17_arg0_9f7665.f_77");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_78) == 0x78, "GenObj_t17_arg0_9f7665.f_78");
_Static_assert(offsetof(GenObj_t17_arg0_9f7665, f_79) == 0x79, "GenObj_t17_arg0_9f7665.f_79");
#endif
struct GenObj_t17_000d1afc_ptr {
    u16 f_0;
};
_Static_assert(offsetof(GenObj_t17_000d1afc_ptr, f_0) == 0x0, "GenObj_t17_000d1afc_ptr.f_0");
struct GenObj_t17_000d1afc_ptr3 {
    u8 pad_0[88];
    u8 f_58;
    u8 pad_59[8];
    u8 f_61;
};
_Static_assert(offsetof(GenObj_t17_000d1afc_ptr3, f_58) == 0x58, "GenObj_t17_000d1afc_ptr3.f_58");
_Static_assert(offsetof(GenObj_t17_000d1afc_ptr3, f_61) == 0x61, "GenObj_t17_000d1afc_ptr3.f_61");
struct GenObj_t17_GenObjNest_000d8974_1 {
    s16 f_0;
    u8 pad_2[2];
};
_Static_assert(offsetof(GenObj_t17_GenObjNest_000d8974_1, f_0) == 0x0, "GenObj_t17_GenObjNest_000d8974_1.f_0");
struct GenObj_t17_arg0_5994b1 {
    u8 pad_0[128];
    u32 f_80;
    u32 f_84;
    u8 pad_88[56];
    union __attribute__((packed)) {
        u32 f_c0;
        GT_PTR32(void) f_c0_ptr;
    };
    u8 pad_c4[88];
    u32 f_11c;
    u8 pad_120[20];
    u32 f_134;
    u8 pad_138[1124];
    u32 f_59c;
    u8 pad_5a0[21];
    u8 f_5b5;
    u8 pad_5b6[6];
    u8 f_5bc;
    u8 pad_5bd[3];
    u8 f_5c0;
    u8 pad_5c1[15];
    union __attribute__((packed)) {
        u32 f_5d0;
        GT_PTR32(void) f_5d0_ptr;
    };
    u8 pad_5d4[68];
    u32 f_618;
    u8 pad_61c[12];
    union __attribute__((packed)) {
        s32 f_628;
        u32 f_628_u32;
    };
    u8 pad_62c[4];
    union __attribute__((packed)) {
        s32 f_630;
        u32 f_630_u32;
    };
    u8 pad_634[12];
    union __attribute__((packed)) {
        s32 f_640;
        u32 f_640_u32;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t17_arg0_5994b1, f_80) == 0x80, "GenObj_t17_arg0_5994b1.f_80");
_Static_assert(offsetof(GenObj_t17_arg0_5994b1, f_84) == 0x84, "GenObj_t17_arg0_5994b1.f_84");
_Static_assert(offsetof(GenObj_t17_arg0_5994b1, f_c0) == 0xc0, "GenObj_t17_arg0_5994b1.f_c0");
_Static_assert(offsetof(GenObj_t17_arg0_5994b1, f_11c) == 0x11c, "GenObj_t17_arg0_5994b1.f_11c");
_Static_assert(offsetof(GenObj_t17_arg0_5994b1, f_134) == 0x134, "GenObj_t17_arg0_5994b1.f_134");
_Static_assert(offsetof(GenObj_t17_arg0_5994b1, f_59c) == 0x59c, "GenObj_t17_arg0_5994b1.f_59c");
_Static_assert(offsetof(GenObj_t17_arg0_5994b1, f_5b5) == 0x5b5, "GenObj_t17_arg0_5994b1.f_5b5");
_Static_assert(offsetof(GenObj_t17_arg0_5994b1, f_5bc) == 0x5bc, "GenObj_t17_arg0_5994b1.f_5bc");
_Static_assert(offsetof(GenObj_t17_arg0_5994b1, f_5c0) == 0x5c0, "GenObj_t17_arg0_5994b1.f_5c0");
_Static_assert(offsetof(GenObj_t17_arg0_5994b1, f_5d0) == 0x5d0, "GenObj_t17_arg0_5994b1.f_5d0");
_Static_assert(offsetof(GenObj_t17_arg0_5994b1, f_618) == 0x618, "GenObj_t17_arg0_5994b1.f_618");
_Static_assert(offsetof(GenObj_t17_arg0_5994b1, f_628) == 0x628, "GenObj_t17_arg0_5994b1.f_628");
_Static_assert(offsetof(GenObj_t17_arg0_5994b1, f_630) == 0x630, "GenObj_t17_arg0_5994b1.f_630");
_Static_assert(offsetof(GenObj_t17_arg0_5994b1, f_640) == 0x640, "GenObj_t17_arg0_5994b1.f_640");
#endif
struct GenObj_t17_000d3214_tmp2 {
    u8 pad_0[4];
    s32 f_4;
};
_Static_assert(offsetof(GenObj_t17_000d3214_tmp2, f_4) == 0x4, "GenObj_t17_000d3214_tmp2.f_4");
struct GenObj_t17_000d1588_ptr {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
};
_Static_assert(offsetof(GenObj_t17_000d1588_ptr, f_0) == 0x0, "GenObj_t17_000d1588_ptr.f_0");
_Static_assert(offsetof(GenObj_t17_000d1588_ptr, f_4) == 0x4, "GenObj_t17_000d1588_ptr.f_4");
_Static_assert(offsetof(GenObj_t17_000d1588_ptr, f_8) == 0x8, "GenObj_t17_000d1588_ptr.f_8");
_Static_assert(offsetof(GenObj_t17_000d1588_ptr, f_c) == 0xc, "GenObj_t17_000d1588_ptr.f_c");
struct GenObj_t17_000d1588_ptr2 {
    union __attribute__((packed)) {
        union {
            u32 f_0;
            u8 f_0_u8;
        };
        struct { u8 pad_alias_1_f_1[1]; u8 f_1; } __attribute__((packed));
    };
    u32 f_4;
    u32 f_8;
    u32 f_c;
};
_Static_assert(offsetof(GenObj_t17_000d1588_ptr2, f_0) == 0x0, "GenObj_t17_000d1588_ptr2.f_0");
_Static_assert(offsetof(GenObj_t17_000d1588_ptr2, f_1) == 0x1, "GenObj_t17_000d1588_ptr2.f_1");
_Static_assert(offsetof(GenObj_t17_000d1588_ptr2, f_4) == 0x4, "GenObj_t17_000d1588_ptr2.f_4");
_Static_assert(offsetof(GenObj_t17_000d1588_ptr2, f_8) == 0x8, "GenObj_t17_000d1588_ptr2.f_8");
_Static_assert(offsetof(GenObj_t17_000d1588_ptr2, f_c) == 0xc, "GenObj_t17_000d1588_ptr2.f_c");
struct GenObj_t17_arg0_429c0f {
    u8 f_0;
    u8 pad_1[3];
    u32 f_4;
    u32 f_8;
    u8 pad_c[512];
    u32 f_20c;
    u32 f_210;
    u32 f_214;
    u32 f_218;
    u8 pad_21c[4];
    u32 f_220;
    u32 f_224;
    u32 f_228;
    u8 pad_22c[216];
    u32 f_304;
    u32 f_308;
    u32 f_30c;
    u32 f_310;
};
_Static_assert(offsetof(GenObj_t17_arg0_429c0f, f_0) == 0x0, "GenObj_t17_arg0_429c0f.f_0");
_Static_assert(offsetof(GenObj_t17_arg0_429c0f, f_4) == 0x4, "GenObj_t17_arg0_429c0f.f_4");
_Static_assert(offsetof(GenObj_t17_arg0_429c0f, f_8) == 0x8, "GenObj_t17_arg0_429c0f.f_8");
_Static_assert(offsetof(GenObj_t17_arg0_429c0f, f_20c) == 0x20c, "GenObj_t17_arg0_429c0f.f_20c");
_Static_assert(offsetof(GenObj_t17_arg0_429c0f, f_210) == 0x210, "GenObj_t17_arg0_429c0f.f_210");
_Static_assert(offsetof(GenObj_t17_arg0_429c0f, f_214) == 0x214, "GenObj_t17_arg0_429c0f.f_214");
_Static_assert(offsetof(GenObj_t17_arg0_429c0f, f_218) == 0x218, "GenObj_t17_arg0_429c0f.f_218");
_Static_assert(offsetof(GenObj_t17_arg0_429c0f, f_220) == 0x220, "GenObj_t17_arg0_429c0f.f_220");
_Static_assert(offsetof(GenObj_t17_arg0_429c0f, f_224) == 0x224, "GenObj_t17_arg0_429c0f.f_224");
_Static_assert(offsetof(GenObj_t17_arg0_429c0f, f_228) == 0x228, "GenObj_t17_arg0_429c0f.f_228");
_Static_assert(offsetof(GenObj_t17_arg0_429c0f, f_304) == 0x304, "GenObj_t17_arg0_429c0f.f_304");
_Static_assert(offsetof(GenObj_t17_arg0_429c0f, f_308) == 0x308, "GenObj_t17_arg0_429c0f.f_308");
_Static_assert(offsetof(GenObj_t17_arg0_429c0f, f_30c) == 0x30c, "GenObj_t17_arg0_429c0f.f_30c");
_Static_assert(offsetof(GenObj_t17_arg0_429c0f, f_310) == 0x310, "GenObj_t17_arg0_429c0f.f_310");
struct __attribute__((packed)) GenObj_t17_arg1_757d41 {
    u8 f_0;
    u32 f_1;
    u32 f_5;
    u8 pad_9[448];
    u32 f_1c9;
    u32 f_1cd;
    u32 f_1d1;
    u32 f_1d5;
    u32 f_1d9;
    u32 f_1dd;
    u32 f_1e1;
    u32 f_1e5;
    u32 f_1e9;
    u32 f_1ed;
    u32 f_1f1;
};
_Static_assert(offsetof(GenObj_t17_arg1_757d41, f_0) == 0x0, "GenObj_t17_arg1_757d41.f_0");
_Static_assert(offsetof(GenObj_t17_arg1_757d41, f_1) == 0x1, "GenObj_t17_arg1_757d41.f_1");
_Static_assert(offsetof(GenObj_t17_arg1_757d41, f_5) == 0x5, "GenObj_t17_arg1_757d41.f_5");
_Static_assert(offsetof(GenObj_t17_arg1_757d41, f_1c9) == 0x1c9, "GenObj_t17_arg1_757d41.f_1c9");
_Static_assert(offsetof(GenObj_t17_arg1_757d41, f_1cd) == 0x1cd, "GenObj_t17_arg1_757d41.f_1cd");
_Static_assert(offsetof(GenObj_t17_arg1_757d41, f_1d1) == 0x1d1, "GenObj_t17_arg1_757d41.f_1d1");
_Static_assert(offsetof(GenObj_t17_arg1_757d41, f_1d5) == 0x1d5, "GenObj_t17_arg1_757d41.f_1d5");
_Static_assert(offsetof(GenObj_t17_arg1_757d41, f_1d9) == 0x1d9, "GenObj_t17_arg1_757d41.f_1d9");
_Static_assert(offsetof(GenObj_t17_arg1_757d41, f_1dd) == 0x1dd, "GenObj_t17_arg1_757d41.f_1dd");
_Static_assert(offsetof(GenObj_t17_arg1_757d41, f_1e1) == 0x1e1, "GenObj_t17_arg1_757d41.f_1e1");
_Static_assert(offsetof(GenObj_t17_arg1_757d41, f_1e5) == 0x1e5, "GenObj_t17_arg1_757d41.f_1e5");
_Static_assert(offsetof(GenObj_t17_arg1_757d41, f_1e9) == 0x1e9, "GenObj_t17_arg1_757d41.f_1e9");
_Static_assert(offsetof(GenObj_t17_arg1_757d41, f_1ed) == 0x1ed, "GenObj_t17_arg1_757d41.f_1ed");
_Static_assert(offsetof(GenObj_t17_arg1_757d41, f_1f1) == 0x1f1, "GenObj_t17_arg1_757d41.f_1f1");
struct GenObj_t17_000ce098_ptr2 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
};
_Static_assert(offsetof(GenObj_t17_000ce098_ptr2, f_0) == 0x0, "GenObj_t17_000ce098_ptr2.f_0");
_Static_assert(offsetof(GenObj_t17_000ce098_ptr2, f_4) == 0x4, "GenObj_t17_000ce098_ptr2.f_4");
_Static_assert(offsetof(GenObj_t17_000ce098_ptr2, f_8) == 0x8, "GenObj_t17_000ce098_ptr2.f_8");
_Static_assert(offsetof(GenObj_t17_000ce098_ptr2, f_c) == 0xc, "GenObj_t17_000ce098_ptr2.f_c");
struct GenObj_t17_000ce320_ptr2 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
};
_Static_assert(offsetof(GenObj_t17_000ce320_ptr2, f_0) == 0x0, "GenObj_t17_000ce320_ptr2.f_0");
_Static_assert(offsetof(GenObj_t17_000ce320_ptr2, f_4) == 0x4, "GenObj_t17_000ce320_ptr2.f_4");
_Static_assert(offsetof(GenObj_t17_000ce320_ptr2, f_8) == 0x8, "GenObj_t17_000ce320_ptr2.f_8");
_Static_assert(offsetof(GenObj_t17_000ce320_ptr2, f_c) == 0xc, "GenObj_t17_000ce320_ptr2.f_c");
struct GenObj_t17_arg0_a71a82 {
    u8 pad_0[192];
    GT_PTR32(GenObj_t17_000dd808_tmp5) f_c0;
    u8 pad_c4[84];
    GT_PTR32(void) f_118;
    u8 pad_11c[8];
    u32 f_124;
    u8 pad_128[36];
    u32 f_14c;
    u8 pad_150[1125];
    u8 f_5b5;
    u8 pad_5b6[138];
    union __attribute__((packed)) {
        s32 f_640;
        GT_PTR32(void) f_640_ptr;
    };
    u8 pad_644[24];
    s32 f_65c;
    s32 f_660;
    u8 pad_664[280];
    GT_PTR32(GenObj_t17_000dd808_ptr) f_77c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t17_arg0_a71a82, f_c0) == 0xc0, "GenObj_t17_arg0_a71a82.f_c0");
_Static_assert(offsetof(GenObj_t17_arg0_a71a82, f_118) == 0x118, "GenObj_t17_arg0_a71a82.f_118");
_Static_assert(offsetof(GenObj_t17_arg0_a71a82, f_124) == 0x124, "GenObj_t17_arg0_a71a82.f_124");
_Static_assert(offsetof(GenObj_t17_arg0_a71a82, f_14c) == 0x14c, "GenObj_t17_arg0_a71a82.f_14c");
_Static_assert(offsetof(GenObj_t17_arg0_a71a82, f_5b5) == 0x5b5, "GenObj_t17_arg0_a71a82.f_5b5");
_Static_assert(offsetof(GenObj_t17_arg0_a71a82, f_640) == 0x640, "GenObj_t17_arg0_a71a82.f_640");
_Static_assert(offsetof(GenObj_t17_arg0_a71a82, f_65c) == 0x65c, "GenObj_t17_arg0_a71a82.f_65c");
_Static_assert(offsetof(GenObj_t17_arg0_a71a82, f_660) == 0x660, "GenObj_t17_arg0_a71a82.f_660");
_Static_assert(offsetof(GenObj_t17_arg0_a71a82, f_77c) == 0x77c, "GenObj_t17_arg0_a71a82.f_77c");
#endif
struct GenObj_t17_000dd808_tmp5 {
    u8 pad_0[4];
    s32 f_4;
    u8 pad_8[4];
    s32 f_c;
    u8 pad_10[9];
    u8 f_19;
    u8 pad_1a[2];
    union __attribute__((packed)) {
        s32 f_1c;
        u32 f_1c_u32;
    };
    u8 pad_20[4];
    u32 f_24;
    u32 f_28;
    GT_PTR32(void) f_2c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t17_000dd808_tmp5, f_4) == 0x4, "GenObj_t17_000dd808_tmp5.f_4");
_Static_assert(offsetof(GenObj_t17_000dd808_tmp5, f_c) == 0xc, "GenObj_t17_000dd808_tmp5.f_c");
_Static_assert(offsetof(GenObj_t17_000dd808_tmp5, f_19) == 0x19, "GenObj_t17_000dd808_tmp5.f_19");
_Static_assert(offsetof(GenObj_t17_000dd808_tmp5, f_1c) == 0x1c, "GenObj_t17_000dd808_tmp5.f_1c");
_Static_assert(offsetof(GenObj_t17_000dd808_tmp5, f_24) == 0x24, "GenObj_t17_000dd808_tmp5.f_24");
_Static_assert(offsetof(GenObj_t17_000dd808_tmp5, f_28) == 0x28, "GenObj_t17_000dd808_tmp5.f_28");
_Static_assert(offsetof(GenObj_t17_000dd808_tmp5, f_2c) == 0x2c, "GenObj_t17_000dd808_tmp5.f_2c");
#endif
struct GenObj_t17_000dd808_ptr {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    union __attribute__((packed)) {
        GT_PTR32(void) f_14;
        GT_PTR32(void) f_14_ptr1;
    };
    u8 f_18;
    u8 pad_19[3];
    union __attribute__((packed)) {
        GT_PTR32(GenObj_t17_000dd808_tmp5) f_1c;
        GT_PTR32(GenObj_t17_000dd808_tmp5) f_1c_ptr1;
    };
    u32 f_20;
    union __attribute__((packed)) {
        GT_PTR32(void) f_24;
        GT_PTR32(void) f_24_ptr1;
    };
    union __attribute__((packed)) {
        GT_PTR32(GenObj_t17_arg0_a71a82) f_28;
        GT_PTR32(GenObj_t17_arg0_a71a82) f_28_ptr1;
    };
    u8 f_2c;
    u8 pad_2d[3];
    u32 f_30;
    u32 f_34;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t17_000dd808_ptr, f_0) == 0x0, "GenObj_t17_000dd808_ptr.f_0");
_Static_assert(offsetof(GenObj_t17_000dd808_ptr, f_4) == 0x4, "GenObj_t17_000dd808_ptr.f_4");
_Static_assert(offsetof(GenObj_t17_000dd808_ptr, f_8) == 0x8, "GenObj_t17_000dd808_ptr.f_8");
_Static_assert(offsetof(GenObj_t17_000dd808_ptr, f_c) == 0xc, "GenObj_t17_000dd808_ptr.f_c");
_Static_assert(offsetof(GenObj_t17_000dd808_ptr, f_10) == 0x10, "GenObj_t17_000dd808_ptr.f_10");
_Static_assert(offsetof(GenObj_t17_000dd808_ptr, f_14) == 0x14, "GenObj_t17_000dd808_ptr.f_14");
_Static_assert(offsetof(GenObj_t17_000dd808_ptr, f_18) == 0x18, "GenObj_t17_000dd808_ptr.f_18");
_Static_assert(offsetof(GenObj_t17_000dd808_ptr, f_1c) == 0x1c, "GenObj_t17_000dd808_ptr.f_1c");
_Static_assert(offsetof(GenObj_t17_000dd808_ptr, f_20) == 0x20, "GenObj_t17_000dd808_ptr.f_20");
_Static_assert(offsetof(GenObj_t17_000dd808_ptr, f_24) == 0x24, "GenObj_t17_000dd808_ptr.f_24");
_Static_assert(offsetof(GenObj_t17_000dd808_ptr, f_28) == 0x28, "GenObj_t17_000dd808_ptr.f_28");
_Static_assert(offsetof(GenObj_t17_000dd808_ptr, f_2c) == 0x2c, "GenObj_t17_000dd808_ptr.f_2c");
_Static_assert(offsetof(GenObj_t17_000dd808_ptr, f_30) == 0x30, "GenObj_t17_000dd808_ptr.f_30");
_Static_assert(offsetof(GenObj_t17_000dd808_ptr, f_34) == 0x34, "GenObj_t17_000dd808_ptr.f_34");
#endif
extern float r2_fn_00345cc8(float value);
extern void r2_fn_000d2e9c(void *object);
extern float r2_fn_000e9494(u8 *object);
extern s32 r2_fn_000e0754(s32 *object, s32 value2);
extern s32 r2_fn_000e07b4(s32 *object, s32 value2);
extern s32 r2_fn_000d0d14(s32 *object, s32 value2);
extern s32 r2_fn_000d2fd4(void *object, u32 value2, u32 value3_word, u32 value4);
extern s8 r2_fn_000d2ecc(void *object, s32 value2);
extern u32 r2_fn_002ee6f0(u32 value);
extern u32 r2_fn_0033057c(void *object);
extern u32 r2_fn_000d6a64(s32 value, s32 value2);
extern u32 r2_fn_000e4394(void *object, s32 *object2);
extern u32 r2_fn_000d0800(void);
extern u32 r2_fn_000d890c(s32 value, s32 value2);
extern u32 r2_fn_000d6168(void *object);
extern u32 r2_fn_000eaeb0(u32 *object);
extern u32 r2_fn_00316844(void);
extern u64 r2_fn_000e072c(void *, s32);
extern u64 r2_fn_000e0860(void *object, s32 value2);
extern u8 r2_fn_002f2d14(void *object);
extern u8 r2_fn_000e1b9c(void *object);
extern s32 r2_fn_s_000d0800(void);
extern void * r2_fn_a_000d0800(void);
extern void * r2_fn_a_000e4a84(void *object, s32 value2);
extern void * r2_fn_000c7fd4(void);
extern void * r2_fn_000d64c8(void *object, u32 value2);
extern void * r2_fn_000e0744(s32 *object, s32 value2);
extern void * r2_fn_b_000e3f14(void *object);
extern s32 r2_fn_s_000d07ec(void);
extern void * r2_fn_000d07ec(void);
extern void r2_fn_a_000e3ebc(s32 value, void *object2);
extern void r2_fn_000d9714(void *object, s32 value2, void *object3);
extern void r2_fn_000e1234(void *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6);
extern void r2_fn_000e49a4(void *object);
extern void r2_fn_000d81b8(void *object, s32 value2);
extern void r2_fn_000c3920(u32 *object, u32 *object2);
extern void r2_fn_000d1ed0(void *object, u32, u32, u32, u32);
extern void r2_fn_000d1afc(void *object);
extern void r2_fn_000d0d24(void *object);
extern void r2_fn_000d0d48(s32 *object, u16 *object2);
extern void r2_fn_a_00332018(void *object, u32 value2, u32 value3);
extern void r2_fn_000cde78(u32 value);
extern void r2_fn_000eb51c(s32 value);
extern void r2_fn_000d8784(void *object, s32 value2);
extern void r2_fn_00346c30(float *object, float *object2, void *object3);
extern void r2_fn_000eb408(u32 value);
extern void r2_fn_000c5918(void *object, void *object2, u32 value3);
extern void r2_fn_000e44b0(void *object, u32 value2);
extern void r2_fn_000c73a4(void *object);
extern void r2_fn_000c5c08(void *object, u32 value2);
extern void r2_fn_000e8b0c(void *object, u32 value2);
extern void r2_fn_000f4a84(u32 value, s32 value2, u32 value3_word);
extern void r2_fn_000e0804(void *object, s32 value2);
extern void r2_fn_a_000cdfbc(void *object, u32 value2, u32 value3_word);
extern void r2_fn_003003d8(void *object);
extern void r2_fn_b_000e3ebc(void *object, u32 value2);
extern void r2_fn_000dcc50(void *object);
extern void r2_fn_a_00346c0c(float *object, float *object2, void *object3);
extern void r2_fn_000b2758(void *object, float *object2);
extern void r2_fn_a_00346c30(void *object, void *object2, float *object3);

typedef struct GenObj_t16_arg0_07409f GenObj_t16_arg0_07409f;
typedef struct GenObj_t16_GenObjNest_000c4330_1 GenObj_t16_GenObjNest_000c4330_1;
typedef struct GenObj_t16_arg0_1332f9 GenObj_t16_arg0_1332f9;
typedef struct GenObj_t16_000cc6ac_ptr3 GenObj_t16_000cc6ac_ptr3;
typedef struct GenObj_t16_000cc6ac_ptr4 GenObj_t16_000cc6ac_ptr4;
typedef struct GenObj_t16_arg0_f2c9c9 GenObj_t16_arg0_f2c9c9;
typedef struct GenObj_t16_arg0_2e2108 GenObj_t16_arg0_2e2108;
typedef struct GenObj_t16_arg1_dcc0bc GenObj_t16_arg1_dcc0bc;
typedef struct GenObj_t16_arg0_a20174 GenObj_t16_arg0_a20174;
typedef struct GenObj_t16_000d3794_tmp GenObj_t16_000d3794_tmp;
typedef struct GenObj_t16_arg1_dcf78a GenObj_t16_arg1_dcf78a;
typedef struct GenObj_t16_arg2_dcc0bc GenObj_t16_arg2_dcc0bc;
typedef struct GenObj_t16_arg3_c76783 GenObj_t16_arg3_c76783;
typedef struct GenObj_t16_arg0_c0fa4d GenObj_t16_arg0_c0fa4d;
typedef struct GenObj_t16_000c2b34_tmp GenObj_t16_000c2b34_tmp;
typedef struct GenObj_t16_arg3_ddcd27 GenObj_t16_arg3_ddcd27;
typedef struct GenObj_t16_000b30dc_tmp3 GenObj_t16_000b30dc_tmp3;
typedef struct GenObj_t16_arg3_0e669a GenObj_t16_arg3_0e669a;
typedef struct GenObj_t16_arg3_75694b GenObj_t16_arg3_75694b;
typedef struct GenObj_t16_arg4_0b142c GenObj_t16_arg4_0b142c;
typedef struct GenObj_t16_arg0_ffbdc4 GenObj_t16_arg0_ffbdc4;
typedef struct GenObj_t16_arg2_c13b66 GenObj_t16_arg2_c13b66;
typedef struct GenObj_t16_arg1_683bba GenObj_t16_arg1_683bba;
typedef struct GenObj_t16_arg1_537845 GenObj_t16_arg1_537845;
typedef struct GenObj_t16_arg2_4ccce6 GenObj_t16_arg2_4ccce6;
typedef struct GenObj_t16_arg0_e39733 GenObj_t16_arg0_e39733;
typedef struct GenObj_t16_arg3_d3c893 GenObj_t16_arg3_d3c893;
typedef struct GenObj_t16_GenObjNest_000b96bc_1 GenObj_t16_GenObjNest_000b96bc_1;
typedef struct GenObj_t16_GenObjNest_000b96bc_2 GenObj_t16_GenObjNest_000b96bc_2;
typedef struct GenObj_t16_arg0_54b71e GenObj_t16_arg0_54b71e;
typedef struct GenObj_t16_000db3cc_tmp GenObj_t16_000db3cc_tmp;
typedef struct GenObj_t16_000db3cc_tmp3 GenObj_t16_000db3cc_tmp3;
typedef struct GenObj_t16_GenObjNest_000db3cc_1 GenObj_t16_GenObjNest_000db3cc_1;
typedef struct GenObj_t16_arg0_e3618a GenObj_t16_arg0_e3618a;
typedef struct GenObj_t16_000ec064_tmp4 GenObj_t16_000ec064_tmp4;
typedef struct GenObj_t16_GenObjNest_000ec064_1 GenObj_t16_GenObjNest_000ec064_1;
typedef struct GenObj_t16_arg0_04a80d GenObj_t16_arg0_04a80d;
typedef struct GenObj_t16_arg2_78d518 GenObj_t16_arg2_78d518;
typedef struct GenObj_t16_arg2_99836e GenObj_t16_arg2_99836e;
typedef struct GenObj_t16_arg2_0fe2ac GenObj_t16_arg2_0fe2ac;
typedef struct GenObj_t16_000c10d4_tmp3 GenObj_t16_000c10d4_tmp3;
typedef struct GenObj_t16_arg0_7ac249 GenObj_t16_arg0_7ac249;
typedef struct GenObj_t16_000c4130_ptr GenObj_t16_000c4130_ptr;
typedef struct GenObj_t16_000c4130_ptr2 GenObj_t16_000c4130_ptr2;
typedef struct GenFrame_000d3dfc GenFrame_000d3dfc;
typedef struct GenFrame_000cd858 GenFrame_000cd858;
typedef struct GenFrame_000c24ac GenFrame_000c24ac;
typedef struct GenFrame_000b96bc GenFrame_000b96bc;
typedef struct GenFrame_000ec064 GenFrame_000ec064;
typedef struct GenFrame_000b2c1c GenFrame_000b2c1c;
typedef struct GenFrame_000c4130 GenFrame_000c4130;
struct GenFrame_000d3dfc {
    u8 f_30[8];
    u16 f_28[4];
};
_Static_assert(offsetof(GenFrame_000d3dfc, f_30) == 0x0, "GenFrame_000d3dfc.f_30");
_Static_assert(offsetof(GenFrame_000d3dfc, f_28) == 0x8, "GenFrame_000d3dfc.f_28");
struct GenFrame_000cd858 {
    float f_50;
    float f_4c;
    float f_48;
    float f_44;
    float f_40;
    float f_3c;
    float f_38;
    float f_34;
};
_Static_assert(offsetof(GenFrame_000cd858, f_50) == 0x0, "GenFrame_000cd858.f_50");
_Static_assert(offsetof(GenFrame_000cd858, f_4c) == 0x4, "GenFrame_000cd858.f_4c");
_Static_assert(offsetof(GenFrame_000cd858, f_48) == 0x8, "GenFrame_000cd858.f_48");
_Static_assert(offsetof(GenFrame_000cd858, f_44) == 0xc, "GenFrame_000cd858.f_44");
_Static_assert(offsetof(GenFrame_000cd858, f_40) == 0x10, "GenFrame_000cd858.f_40");
_Static_assert(offsetof(GenFrame_000cd858, f_3c) == 0x14, "GenFrame_000cd858.f_3c");
_Static_assert(offsetof(GenFrame_000cd858, f_38) == 0x18, "GenFrame_000cd858.f_38");
_Static_assert(offsetof(GenFrame_000cd858, f_34) == 0x1c, "GenFrame_000cd858.f_34");
struct GenFrame_000c24ac {
    float f_60;
    float f_5c;
    float f_58;
    float f_54;
};
_Static_assert(offsetof(GenFrame_000c24ac, f_60) == 0x0, "GenFrame_000c24ac.f_60");
_Static_assert(offsetof(GenFrame_000c24ac, f_5c) == 0x4, "GenFrame_000c24ac.f_5c");
_Static_assert(offsetof(GenFrame_000c24ac, f_58) == 0x8, "GenFrame_000c24ac.f_58");
_Static_assert(offsetof(GenFrame_000c24ac, f_54) == 0xc, "GenFrame_000c24ac.f_54");
struct GenFrame_000b96bc {
    float f_40;
    float f_3c[3];
};
_Static_assert(offsetof(GenFrame_000b96bc, f_40) == 0x0, "GenFrame_000b96bc.f_40");
_Static_assert(offsetof(GenFrame_000b96bc, f_3c) == 0x4, "GenFrame_000b96bc.f_3c");
struct GenFrame_000ec064 {
    u8 f_80[4];
    u32 f_7c;
    u32 f_78;
    u8 f_74[84];
} __attribute__((aligned(16)));
_Static_assert(offsetof(GenFrame_000ec064, f_80) == 0x0, "GenFrame_000ec064.f_80");
_Static_assert(offsetof(GenFrame_000ec064, f_7c) == 0x4, "GenFrame_000ec064.f_7c");
_Static_assert(offsetof(GenFrame_000ec064, f_78) == 0x8, "GenFrame_000ec064.f_78");
_Static_assert(offsetof(GenFrame_000ec064, f_74) == 0xc, "GenFrame_000ec064.f_74");
struct GenFrame_000b2c1c {
    u8 f_60;
    u8 f_5f;
    u16 f_5e;
    u8 f_5c;
    u8 f_5b;
    u16 f_5a;
    u8 f_58;
    u8 f_57;
    u16 f_56;
    u8 f_54;
    u8 f_53;
    u16 f_52;
    u8 f_50;
    u8 f_4f;
    u16 f_4e;
    u8 f_4c;
    u8 f_4b;
    u16 f_4a;
    u8 pad_end[8];
} __attribute__((packed));
_Static_assert(offsetof(GenFrame_000b2c1c, f_60) == 0x0, "GenFrame_000b2c1c.f_60");
_Static_assert(offsetof(GenFrame_000b2c1c, f_5f) == 0x1, "GenFrame_000b2c1c.f_5f");
_Static_assert(offsetof(GenFrame_000b2c1c, f_5e) == 0x2, "GenFrame_000b2c1c.f_5e");
_Static_assert(offsetof(GenFrame_000b2c1c, f_5c) == 0x4, "GenFrame_000b2c1c.f_5c");
_Static_assert(offsetof(GenFrame_000b2c1c, f_5b) == 0x5, "GenFrame_000b2c1c.f_5b");
_Static_assert(offsetof(GenFrame_000b2c1c, f_5a) == 0x6, "GenFrame_000b2c1c.f_5a");
_Static_assert(offsetof(GenFrame_000b2c1c, f_58) == 0x8, "GenFrame_000b2c1c.f_58");
_Static_assert(offsetof(GenFrame_000b2c1c, f_57) == 0x9, "GenFrame_000b2c1c.f_57");
_Static_assert(offsetof(GenFrame_000b2c1c, f_56) == 0xa, "GenFrame_000b2c1c.f_56");
_Static_assert(offsetof(GenFrame_000b2c1c, f_54) == 0xc, "GenFrame_000b2c1c.f_54");
_Static_assert(offsetof(GenFrame_000b2c1c, f_53) == 0xd, "GenFrame_000b2c1c.f_53");
_Static_assert(offsetof(GenFrame_000b2c1c, f_52) == 0xe, "GenFrame_000b2c1c.f_52");
_Static_assert(offsetof(GenFrame_000b2c1c, f_50) == 0x10, "GenFrame_000b2c1c.f_50");
_Static_assert(offsetof(GenFrame_000b2c1c, f_4f) == 0x11, "GenFrame_000b2c1c.f_4f");
_Static_assert(offsetof(GenFrame_000b2c1c, f_4e) == 0x12, "GenFrame_000b2c1c.f_4e");
_Static_assert(offsetof(GenFrame_000b2c1c, f_4c) == 0x14, "GenFrame_000b2c1c.f_4c");
_Static_assert(offsetof(GenFrame_000b2c1c, f_4b) == 0x15, "GenFrame_000b2c1c.f_4b");
_Static_assert(offsetof(GenFrame_000b2c1c, f_4a) == 0x16, "GenFrame_000b2c1c.f_4a");
struct GenFrame_000c4130 {
    u32 f_70;
    u32 f_6c;
    u32 f_68;
    u32 f_64;
    u8 f_60[16];
    u32 f_50;
    u32 f_4c;
    u32 f_48;
    u8 pad_2c[4];
    s32 f_40;
    u32 f_3c;
    GT_PTR32(u32) f_38;
} __attribute__((aligned(16)));
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenFrame_000c4130, f_70) == 0x0, "GenFrame_000c4130.f_70");
_Static_assert(offsetof(GenFrame_000c4130, f_6c) == 0x4, "GenFrame_000c4130.f_6c");
_Static_assert(offsetof(GenFrame_000c4130, f_68) == 0x8, "GenFrame_000c4130.f_68");
_Static_assert(offsetof(GenFrame_000c4130, f_64) == 0xc, "GenFrame_000c4130.f_64");
_Static_assert(offsetof(GenFrame_000c4130, f_60) == 0x10, "GenFrame_000c4130.f_60");
_Static_assert(offsetof(GenFrame_000c4130, f_50) == 0x20, "GenFrame_000c4130.f_50");
_Static_assert(offsetof(GenFrame_000c4130, f_4c) == 0x24, "GenFrame_000c4130.f_4c");
_Static_assert(offsetof(GenFrame_000c4130, f_48) == 0x28, "GenFrame_000c4130.f_48");
_Static_assert(offsetof(GenFrame_000c4130, f_40) == 0x30, "GenFrame_000c4130.f_40");
_Static_assert(offsetof(GenFrame_000c4130, f_3c) == 0x34, "GenFrame_000c4130.f_3c");
_Static_assert(offsetof(GenFrame_000c4130, f_38) == 0x38, "GenFrame_000c4130.f_38");
#endif
struct GenObj_t16_arg0_07409f {
    GT_PTR32(GenObj_t16_GenObjNest_000c4330_1) f_0;
    s32 f_4;
    u8 f_8;
    u8 pad_9[3];
    s32 f_c;
    u8 pad_10[180];
    float f_c4;
    u8 pad_c8[128];
    float f_148;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t16_arg0_07409f, f_0) == 0x0, "GenObj_t16_arg0_07409f.f_0");
_Static_assert(offsetof(GenObj_t16_arg0_07409f, f_4) == 0x4, "GenObj_t16_arg0_07409f.f_4");
_Static_assert(offsetof(GenObj_t16_arg0_07409f, f_8) == 0x8, "GenObj_t16_arg0_07409f.f_8");
_Static_assert(offsetof(GenObj_t16_arg0_07409f, f_c) == 0xc, "GenObj_t16_arg0_07409f.f_c");
_Static_assert(offsetof(GenObj_t16_arg0_07409f, f_c4) == 0xc4, "GenObj_t16_arg0_07409f.f_c4");
_Static_assert(offsetof(GenObj_t16_arg0_07409f, f_148) == 0x148, "GenObj_t16_arg0_07409f.f_148");
#endif
struct GenObj_t16_GenObjNest_000c4330_1 {
    u8 pad_0[24];
    s32 f_18;
};
_Static_assert(offsetof(GenObj_t16_GenObjNest_000c4330_1, f_18) == 0x18, "GenObj_t16_GenObjNest_000c4330_1.f_18");
struct GenObj_t16_arg0_1332f9 {
    u8 pad_0[304];
    union __attribute__((packed)) {
        u32 f_130;
        GT_PTR32(void) f_130_ptr;
    };
    u8 pad_134[1292];
    union __attribute__((packed)) {
        s32 f_640;
        u32 f_640_u32;
        GT_PTR32(void) f_640_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t16_arg0_1332f9, f_130) == 0x130, "GenObj_t16_arg0_1332f9.f_130");
_Static_assert(offsetof(GenObj_t16_arg0_1332f9, f_640) == 0x640, "GenObj_t16_arg0_1332f9.f_640");
#endif
struct GenObj_t16_000cc6ac_ptr3 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u8 pad_10[4];
    u32 f_14;
    u32 f_18;
};
_Static_assert(offsetof(GenObj_t16_000cc6ac_ptr3, f_0) == 0x0, "GenObj_t16_000cc6ac_ptr3.f_0");
_Static_assert(offsetof(GenObj_t16_000cc6ac_ptr3, f_4) == 0x4, "GenObj_t16_000cc6ac_ptr3.f_4");
_Static_assert(offsetof(GenObj_t16_000cc6ac_ptr3, f_8) == 0x8, "GenObj_t16_000cc6ac_ptr3.f_8");
_Static_assert(offsetof(GenObj_t16_000cc6ac_ptr3, f_c) == 0xc, "GenObj_t16_000cc6ac_ptr3.f_c");
_Static_assert(offsetof(GenObj_t16_000cc6ac_ptr3, f_14) == 0x14, "GenObj_t16_000cc6ac_ptr3.f_14");
_Static_assert(offsetof(GenObj_t16_000cc6ac_ptr3, f_18) == 0x18, "GenObj_t16_000cc6ac_ptr3.f_18");
struct GenObj_t16_000cc6ac_ptr4 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
};
_Static_assert(offsetof(GenObj_t16_000cc6ac_ptr4, f_0) == 0x0, "GenObj_t16_000cc6ac_ptr4.f_0");
_Static_assert(offsetof(GenObj_t16_000cc6ac_ptr4, f_4) == 0x4, "GenObj_t16_000cc6ac_ptr4.f_4");
_Static_assert(offsetof(GenObj_t16_000cc6ac_ptr4, f_8) == 0x8, "GenObj_t16_000cc6ac_ptr4.f_8");
_Static_assert(offsetof(GenObj_t16_000cc6ac_ptr4, f_c) == 0xc, "GenObj_t16_000cc6ac_ptr4.f_c");
_Static_assert(offsetof(GenObj_t16_000cc6ac_ptr4, f_10) == 0x10, "GenObj_t16_000cc6ac_ptr4.f_10");
_Static_assert(offsetof(GenObj_t16_000cc6ac_ptr4, f_14) == 0x14, "GenObj_t16_000cc6ac_ptr4.f_14");
_Static_assert(offsetof(GenObj_t16_000cc6ac_ptr4, f_18) == 0x18, "GenObj_t16_000cc6ac_ptr4.f_18");
struct GenObj_t16_arg0_f2c9c9 {
    u8 pad_0[16];
    u32 f_10;
    u32 f_14;
    u32 f_18;
    u8 pad_1c[92];
    u32 f_78;
};
_Static_assert(offsetof(GenObj_t16_arg0_f2c9c9, f_10) == 0x10, "GenObj_t16_arg0_f2c9c9.f_10");
_Static_assert(offsetof(GenObj_t16_arg0_f2c9c9, f_14) == 0x14, "GenObj_t16_arg0_f2c9c9.f_14");
_Static_assert(offsetof(GenObj_t16_arg0_f2c9c9, f_18) == 0x18, "GenObj_t16_arg0_f2c9c9.f_18");
_Static_assert(offsetof(GenObj_t16_arg0_f2c9c9, f_78) == 0x78, "GenObj_t16_arg0_f2c9c9.f_78");
struct GenObj_t16_arg0_2e2108 {
    float f_0;
    float f_4;
    u8 pad_8[8];
    u32 f_10;
    u32 f_14;
    u8 pad_18[12];
    u8 f_24;
    u8 f_25;
    u8 pad_26[1];
    u8 f_27;
    u32 f_28;
    u32 f_2c;
    u8 pad_30[4];
    u8 f_34;
    u8 pad_35[37];
    u8 f_5a;
    u8 f_5b;
    u32 f_5c;
    u8 pad_60[316];
    float f_19c;
    float f_1a0;
    float f_1a4;
    float f_1a8;
    float f_1ac;
    float f_1b0;
    float f_1b4;
    float f_1b8;
    float f_1bc;
    float f_1c0;
    float f_1c4;
    float f_1c8;
};
_Static_assert(offsetof(GenObj_t16_arg0_2e2108, f_0) == 0x0, "GenObj_t16_arg0_2e2108.f_0");
_Static_assert(offsetof(GenObj_t16_arg0_2e2108, f_4) == 0x4, "GenObj_t16_arg0_2e2108.f_4");
_Static_assert(offsetof(GenObj_t16_arg0_2e2108, f_10) == 0x10, "GenObj_t16_arg0_2e2108.f_10");
_Static_assert(offsetof(GenObj_t16_arg0_2e2108, f_14) == 0x14, "GenObj_t16_arg0_2e2108.f_14");
_Static_assert(offsetof(GenObj_t16_arg0_2e2108, f_24) == 0x24, "GenObj_t16_arg0_2e2108.f_24");
_Static_assert(offsetof(GenObj_t16_arg0_2e2108, f_25) == 0x25, "GenObj_t16_arg0_2e2108.f_25");
_Static_assert(offsetof(GenObj_t16_arg0_2e2108, f_27) == 0x27, "GenObj_t16_arg0_2e2108.f_27");
_Static_assert(offsetof(GenObj_t16_arg0_2e2108, f_28) == 0x28, "GenObj_t16_arg0_2e2108.f_28");
_Static_assert(offsetof(GenObj_t16_arg0_2e2108, f_2c) == 0x2c, "GenObj_t16_arg0_2e2108.f_2c");
_Static_assert(offsetof(GenObj_t16_arg0_2e2108, f_34) == 0x34, "GenObj_t16_arg0_2e2108.f_34");
_Static_assert(offsetof(GenObj_t16_arg0_2e2108, f_5a) == 0x5a, "GenObj_t16_arg0_2e2108.f_5a");
_Static_assert(offsetof(GenObj_t16_arg0_2e2108, f_5b) == 0x5b, "GenObj_t16_arg0_2e2108.f_5b");
_Static_assert(offsetof(GenObj_t16_arg0_2e2108, f_5c) == 0x5c, "GenObj_t16_arg0_2e2108.f_5c");
_Static_assert(offsetof(GenObj_t16_arg0_2e2108, f_19c) == 0x19c, "GenObj_t16_arg0_2e2108.f_19c");
_Static_assert(offsetof(GenObj_t16_arg0_2e2108, f_1a0) == 0x1a0, "GenObj_t16_arg0_2e2108.f_1a0");
_Static_assert(offsetof(GenObj_t16_arg0_2e2108, f_1a4) == 0x1a4, "GenObj_t16_arg0_2e2108.f_1a4");
_Static_assert(offsetof(GenObj_t16_arg0_2e2108, f_1a8) == 0x1a8, "GenObj_t16_arg0_2e2108.f_1a8");
_Static_assert(offsetof(GenObj_t16_arg0_2e2108, f_1ac) == 0x1ac, "GenObj_t16_arg0_2e2108.f_1ac");
_Static_assert(offsetof(GenObj_t16_arg0_2e2108, f_1b0) == 0x1b0, "GenObj_t16_arg0_2e2108.f_1b0");
_Static_assert(offsetof(GenObj_t16_arg0_2e2108, f_1b4) == 0x1b4, "GenObj_t16_arg0_2e2108.f_1b4");
_Static_assert(offsetof(GenObj_t16_arg0_2e2108, f_1b8) == 0x1b8, "GenObj_t16_arg0_2e2108.f_1b8");
_Static_assert(offsetof(GenObj_t16_arg0_2e2108, f_1bc) == 0x1bc, "GenObj_t16_arg0_2e2108.f_1bc");
_Static_assert(offsetof(GenObj_t16_arg0_2e2108, f_1c0) == 0x1c0, "GenObj_t16_arg0_2e2108.f_1c0");
_Static_assert(offsetof(GenObj_t16_arg0_2e2108, f_1c4) == 0x1c4, "GenObj_t16_arg0_2e2108.f_1c4");
_Static_assert(offsetof(GenObj_t16_arg0_2e2108, f_1c8) == 0x1c8, "GenObj_t16_arg0_2e2108.f_1c8");
struct GenObj_t16_arg1_dcc0bc {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
_Static_assert(offsetof(GenObj_t16_arg1_dcc0bc, f_0) == 0x0, "GenObj_t16_arg1_dcc0bc.f_0");
_Static_assert(offsetof(GenObj_t16_arg1_dcc0bc, f_4) == 0x4, "GenObj_t16_arg1_dcc0bc.f_4");
_Static_assert(offsetof(GenObj_t16_arg1_dcc0bc, f_8) == 0x8, "GenObj_t16_arg1_dcc0bc.f_8");
_Static_assert(offsetof(GenObj_t16_arg1_dcc0bc, f_c) == 0xc, "GenObj_t16_arg1_dcc0bc.f_c");
struct GenObj_t16_arg0_a20174 {
    u8 pad_0[29];
    u8 f_1d;
    u8 pad_1e[274];
    union __attribute__((packed)) {
        u32 f_130;
        GT_PTR32(void) f_130_ptr;
    };
    u8 pad_134[1260];
    u32 f_620;
    u8 pad_624[28];
    union __attribute__((packed)) {
        s32 f_640;
        u32 f_640_u32;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t16_arg0_a20174, f_1d) == 0x1d, "GenObj_t16_arg0_a20174.f_1d");
_Static_assert(offsetof(GenObj_t16_arg0_a20174, f_130) == 0x130, "GenObj_t16_arg0_a20174.f_130");
_Static_assert(offsetof(GenObj_t16_arg0_a20174, f_620) == 0x620, "GenObj_t16_arg0_a20174.f_620");
_Static_assert(offsetof(GenObj_t16_arg0_a20174, f_640) == 0x640, "GenObj_t16_arg0_a20174.f_640");
#endif
struct GenObj_t16_000d3794_tmp {
    u8 pad_0[10];
    u16 f_a;
    u8 pad_c[44];
    u32 f_38;
    u32 f_3c;
    u32 f_40;
    u32 f_44;
};
_Static_assert(offsetof(GenObj_t16_000d3794_tmp, f_a) == 0xa, "GenObj_t16_000d3794_tmp.f_a");
_Static_assert(offsetof(GenObj_t16_000d3794_tmp, f_38) == 0x38, "GenObj_t16_000d3794_tmp.f_38");
_Static_assert(offsetof(GenObj_t16_000d3794_tmp, f_3c) == 0x3c, "GenObj_t16_000d3794_tmp.f_3c");
_Static_assert(offsetof(GenObj_t16_000d3794_tmp, f_40) == 0x40, "GenObj_t16_000d3794_tmp.f_40");
_Static_assert(offsetof(GenObj_t16_000d3794_tmp, f_44) == 0x44, "GenObj_t16_000d3794_tmp.f_44");
struct GenObj_t16_arg1_dcf78a {
    s8 f_0;
    u8 pad_1[3];
    float f_4;
    float f_8;
    float f_c;
    u8 pad_10[8];
    float f_18;
    u8 pad_1c[8];
    float f_24;
    u8 pad_28[4];
    float f_2c;
};
_Static_assert(offsetof(GenObj_t16_arg1_dcf78a, f_0) == 0x0, "GenObj_t16_arg1_dcf78a.f_0");
_Static_assert(offsetof(GenObj_t16_arg1_dcf78a, f_4) == 0x4, "GenObj_t16_arg1_dcf78a.f_4");
_Static_assert(offsetof(GenObj_t16_arg1_dcf78a, f_8) == 0x8, "GenObj_t16_arg1_dcf78a.f_8");
_Static_assert(offsetof(GenObj_t16_arg1_dcf78a, f_c) == 0xc, "GenObj_t16_arg1_dcf78a.f_c");
_Static_assert(offsetof(GenObj_t16_arg1_dcf78a, f_18) == 0x18, "GenObj_t16_arg1_dcf78a.f_18");
_Static_assert(offsetof(GenObj_t16_arg1_dcf78a, f_24) == 0x24, "GenObj_t16_arg1_dcf78a.f_24");
_Static_assert(offsetof(GenObj_t16_arg1_dcf78a, f_2c) == 0x2c, "GenObj_t16_arg1_dcf78a.f_2c");
struct GenObj_t16_arg2_dcc0bc {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
_Static_assert(offsetof(GenObj_t16_arg2_dcc0bc, f_0) == 0x0, "GenObj_t16_arg2_dcc0bc.f_0");
_Static_assert(offsetof(GenObj_t16_arg2_dcc0bc, f_4) == 0x4, "GenObj_t16_arg2_dcc0bc.f_4");
_Static_assert(offsetof(GenObj_t16_arg2_dcc0bc, f_8) == 0x8, "GenObj_t16_arg2_dcc0bc.f_8");
_Static_assert(offsetof(GenObj_t16_arg2_dcc0bc, f_c) == 0xc, "GenObj_t16_arg2_dcc0bc.f_c");
struct GenObj_t16_arg3_c76783 {
    float f_0;
    float f_4;
    float f_8;
};
_Static_assert(offsetof(GenObj_t16_arg3_c76783, f_0) == 0x0, "GenObj_t16_arg3_c76783.f_0");
_Static_assert(offsetof(GenObj_t16_arg3_c76783, f_4) == 0x4, "GenObj_t16_arg3_c76783.f_4");
_Static_assert(offsetof(GenObj_t16_arg3_c76783, f_8) == 0x8, "GenObj_t16_arg3_c76783.f_8");
struct GenObj_t16_arg0_c0fa4d {
    u8 pad_0[16];
    union __attribute__((packed)) {
        s32 f_10;
        u32 f_10_u32;
    };
    union __attribute__((packed)) {
        s32 f_14;
        u32 f_14_u32;
    };
    u8 pad_18[12];
    u8 f_24;
    u8 pad_25[3];
    float f_28;
    union __attribute__((packed)) {
        s32 f_2c;
        u32 f_2c_u32;
    };
    u8 pad_30[4];
    u8 f_34;
    u8 pad_35[59];
    u32 f_70;
    u32 f_74;
    union __attribute__((packed)) {
        s32 f_78;
        u32 f_78_u32;
    };
    u32 f_7c;
    u32 f_80;
    u32 f_84;
    u8 pad_88[56];
    u32 f_c0;
    u32 f_c4;
    u8 pad_c8[120];
    u32 f_140;
    u8 pad_144[80];
    union __attribute__((packed)) {
        s32 f_194;
        u32 f_194_u32;
    };
    u8 f_198;
};
_Static_assert(offsetof(GenObj_t16_arg0_c0fa4d, f_10) == 0x10, "GenObj_t16_arg0_c0fa4d.f_10");
_Static_assert(offsetof(GenObj_t16_arg0_c0fa4d, f_14) == 0x14, "GenObj_t16_arg0_c0fa4d.f_14");
_Static_assert(offsetof(GenObj_t16_arg0_c0fa4d, f_24) == 0x24, "GenObj_t16_arg0_c0fa4d.f_24");
_Static_assert(offsetof(GenObj_t16_arg0_c0fa4d, f_28) == 0x28, "GenObj_t16_arg0_c0fa4d.f_28");
_Static_assert(offsetof(GenObj_t16_arg0_c0fa4d, f_2c) == 0x2c, "GenObj_t16_arg0_c0fa4d.f_2c");
_Static_assert(offsetof(GenObj_t16_arg0_c0fa4d, f_34) == 0x34, "GenObj_t16_arg0_c0fa4d.f_34");
_Static_assert(offsetof(GenObj_t16_arg0_c0fa4d, f_70) == 0x70, "GenObj_t16_arg0_c0fa4d.f_70");
_Static_assert(offsetof(GenObj_t16_arg0_c0fa4d, f_74) == 0x74, "GenObj_t16_arg0_c0fa4d.f_74");
_Static_assert(offsetof(GenObj_t16_arg0_c0fa4d, f_78) == 0x78, "GenObj_t16_arg0_c0fa4d.f_78");
_Static_assert(offsetof(GenObj_t16_arg0_c0fa4d, f_7c) == 0x7c, "GenObj_t16_arg0_c0fa4d.f_7c");
_Static_assert(offsetof(GenObj_t16_arg0_c0fa4d, f_80) == 0x80, "GenObj_t16_arg0_c0fa4d.f_80");
_Static_assert(offsetof(GenObj_t16_arg0_c0fa4d, f_84) == 0x84, "GenObj_t16_arg0_c0fa4d.f_84");
_Static_assert(offsetof(GenObj_t16_arg0_c0fa4d, f_c0) == 0xc0, "GenObj_t16_arg0_c0fa4d.f_c0");
_Static_assert(offsetof(GenObj_t16_arg0_c0fa4d, f_c4) == 0xc4, "GenObj_t16_arg0_c0fa4d.f_c4");
_Static_assert(offsetof(GenObj_t16_arg0_c0fa4d, f_140) == 0x140, "GenObj_t16_arg0_c0fa4d.f_140");
_Static_assert(offsetof(GenObj_t16_arg0_c0fa4d, f_194) == 0x194, "GenObj_t16_arg0_c0fa4d.f_194");
_Static_assert(offsetof(GenObj_t16_arg0_c0fa4d, f_198) == 0x198, "GenObj_t16_arg0_c0fa4d.f_198");
struct GenObj_t16_000c2b34_tmp {
    u8 pad_0[20];
    float f_14;
};
_Static_assert(offsetof(GenObj_t16_000c2b34_tmp, f_14) == 0x14, "GenObj_t16_000c2b34_tmp.f_14");
struct GenObj_t16_arg3_ddcd27 {
    union __attribute__((packed)) {
        GT_PTR32(GenObj_t16_000c2b34_tmp) f_0;
        s32 f_0_s32;
        GT_PTR32(void) f_0_ptr2;
        GT_PTR32(void) f_0_ptr3;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t16_arg3_ddcd27, f_0) == 0x0, "GenObj_t16_arg3_ddcd27.f_0");
#endif
struct GenObj_t16_000b30dc_tmp3 {
    u8 pad_0[64];
    u32 f_40;
};
_Static_assert(offsetof(GenObj_t16_000b30dc_tmp3, f_40) == 0x40, "GenObj_t16_000b30dc_tmp3.f_40");
struct GenObj_t16_arg3_0e669a {
    float f_0;
    float f_4;
};
_Static_assert(offsetof(GenObj_t16_arg3_0e669a, f_0) == 0x0, "GenObj_t16_arg3_0e669a.f_0");
_Static_assert(offsetof(GenObj_t16_arg3_0e669a, f_4) == 0x4, "GenObj_t16_arg3_0e669a.f_4");
struct GenObj_t16_arg3_75694b {
    u8 pad_0[12];
    union __attribute__((packed)) {
        s32 f_c;
        u32 f_c_u32;
    };
};
_Static_assert(offsetof(GenObj_t16_arg3_75694b, f_c) == 0xc, "GenObj_t16_arg3_75694b.f_c");
struct GenObj_t16_arg4_0b142c {
    u8 pad_0[14];
    s8 f_e;
    s8 f_f;
};
_Static_assert(offsetof(GenObj_t16_arg4_0b142c, f_e) == 0xe, "GenObj_t16_arg4_0b142c.f_e");
_Static_assert(offsetof(GenObj_t16_arg4_0b142c, f_f) == 0xf, "GenObj_t16_arg4_0b142c.f_f");
struct GenObj_t16_arg0_ffbdc4 {
    u8 pad_0[4];
    float f_4;
    u8 pad_8[4];
    float f_c;
    float f_10;
    float f_14;
    u8 pad_18[126];
    u8 f_96;
    union __attribute__((packed)) {
        s8 f_97;
        u8 f_97_u8;
    };
    u8 f_98;
    u8 f_99;
};
_Static_assert(offsetof(GenObj_t16_arg0_ffbdc4, f_4) == 0x4, "GenObj_t16_arg0_ffbdc4.f_4");
_Static_assert(offsetof(GenObj_t16_arg0_ffbdc4, f_c) == 0xc, "GenObj_t16_arg0_ffbdc4.f_c");
_Static_assert(offsetof(GenObj_t16_arg0_ffbdc4, f_10) == 0x10, "GenObj_t16_arg0_ffbdc4.f_10");
_Static_assert(offsetof(GenObj_t16_arg0_ffbdc4, f_14) == 0x14, "GenObj_t16_arg0_ffbdc4.f_14");
_Static_assert(offsetof(GenObj_t16_arg0_ffbdc4, f_96) == 0x96, "GenObj_t16_arg0_ffbdc4.f_96");
_Static_assert(offsetof(GenObj_t16_arg0_ffbdc4, f_97) == 0x97, "GenObj_t16_arg0_ffbdc4.f_97");
_Static_assert(offsetof(GenObj_t16_arg0_ffbdc4, f_98) == 0x98, "GenObj_t16_arg0_ffbdc4.f_98");
_Static_assert(offsetof(GenObj_t16_arg0_ffbdc4, f_99) == 0x99, "GenObj_t16_arg0_ffbdc4.f_99");
struct GenObj_t16_arg2_c13b66 {
    u8 pad_0[2];
    u8 f_2;
    u8 f_3;
};
_Static_assert(offsetof(GenObj_t16_arg2_c13b66, f_2) == 0x2, "GenObj_t16_arg2_c13b66.f_2");
_Static_assert(offsetof(GenObj_t16_arg2_c13b66, f_3) == 0x3, "GenObj_t16_arg2_c13b66.f_3");
struct GenObj_t16_arg1_683bba {
    u8 pad_0[8];
    u8 f_8;
    u8 f_9;
    u8 f_a;
    u8 f_b;
};
_Static_assert(offsetof(GenObj_t16_arg1_683bba, f_8) == 0x8, "GenObj_t16_arg1_683bba.f_8");
_Static_assert(offsetof(GenObj_t16_arg1_683bba, f_9) == 0x9, "GenObj_t16_arg1_683bba.f_9");
_Static_assert(offsetof(GenObj_t16_arg1_683bba, f_a) == 0xa, "GenObj_t16_arg1_683bba.f_a");
_Static_assert(offsetof(GenObj_t16_arg1_683bba, f_b) == 0xb, "GenObj_t16_arg1_683bba.f_b");
struct GenObj_t16_arg1_537845 {
    u8 pad_0[44];
    float f_2c;
};
_Static_assert(offsetof(GenObj_t16_arg1_537845, f_2c) == 0x2c, "GenObj_t16_arg1_537845.f_2c");
struct GenObj_t16_arg2_4ccce6 {
    GT_PTR32(GenObj_t16_GenObjNest_000b96bc_2) f_0;
    GT_PTR32(GenObj_t16_GenObjNest_000b96bc_1) f_4;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t16_arg2_4ccce6, f_0) == 0x0, "GenObj_t16_arg2_4ccce6.f_0");
_Static_assert(offsetof(GenObj_t16_arg2_4ccce6, f_4) == 0x4, "GenObj_t16_arg2_4ccce6.f_4");
#endif
struct GenObj_t16_arg0_e39733 {
    u8 pad_0[18];
    s8 f_12;
    u8 pad_13[5];
    float f_18;
    u8 pad_1c[4];
    float f_20;
};
_Static_assert(offsetof(GenObj_t16_arg0_e39733, f_12) == 0x12, "GenObj_t16_arg0_e39733.f_12");
_Static_assert(offsetof(GenObj_t16_arg0_e39733, f_18) == 0x18, "GenObj_t16_arg0_e39733.f_18");
_Static_assert(offsetof(GenObj_t16_arg0_e39733, f_20) == 0x20, "GenObj_t16_arg0_e39733.f_20");
struct GenObj_t16_arg3_d3c893 {
    u8 pad_0[428];
    float f_1ac;
};
_Static_assert(offsetof(GenObj_t16_arg3_d3c893, f_1ac) == 0x1ac, "GenObj_t16_arg3_d3c893.f_1ac");
struct GenObj_t16_GenObjNest_000b96bc_1 {
    float f_0;
    u8 pad_4[1396];
    s8 f_578;
};
_Static_assert(offsetof(GenObj_t16_GenObjNest_000b96bc_1, f_0) == 0x0, "GenObj_t16_GenObjNest_000b96bc_1.f_0");
_Static_assert(offsetof(GenObj_t16_GenObjNest_000b96bc_1, f_578) == 0x578, "GenObj_t16_GenObjNest_000b96bc_1.f_578");
struct GenObj_t16_GenObjNest_000b96bc_2 {
    u8 pad_0[4944];
    float f_1350;
    u8 pad_1354[142];
    s8 f_13e2;
};
_Static_assert(offsetof(GenObj_t16_GenObjNest_000b96bc_2, f_1350) == 0x1350, "GenObj_t16_GenObjNest_000b96bc_2.f_1350");
_Static_assert(offsetof(GenObj_t16_GenObjNest_000b96bc_2, f_13e2) == 0x13e2, "GenObj_t16_GenObjNest_000b96bc_2.f_13e2");
struct GenObj_t16_arg0_54b71e {
    u8 pad_0[192];
    union __attribute__((packed)) {
        u32 f_c0;
        GT_PTR32(void) f_c0_ptr;
    };
    u8 pad_c4[108];
    GT_PTR32(GenObj_t16_000db3cc_tmp) f_130;
    u8 pad_134[1161];
    u8 f_5bd;
    u8 pad_5be[130];
    union __attribute__((packed)) {
        s32 f_640;
        u32 f_640_u32;
        GT_PTR32(void) f_640_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t16_arg0_54b71e, f_c0) == 0xc0, "GenObj_t16_arg0_54b71e.f_c0");
_Static_assert(offsetof(GenObj_t16_arg0_54b71e, f_130) == 0x130, "GenObj_t16_arg0_54b71e.f_130");
_Static_assert(offsetof(GenObj_t16_arg0_54b71e, f_5bd) == 0x5bd, "GenObj_t16_arg0_54b71e.f_5bd");
_Static_assert(offsetof(GenObj_t16_arg0_54b71e, f_640) == 0x640, "GenObj_t16_arg0_54b71e.f_640");
#endif
struct __attribute__((packed)) GenObj_t16_000db3cc_tmp {
    u8 pad_0[1];
    union __attribute__((packed)) {
        union {
            s8 f_1;
            u32 f_1_u32;
        };
        struct { u8 pad_alias_4_f_4[3]; u16 f_4; } __attribute__((packed));
    };
    u8 pad_6[4];
    u16 f_a;
};
_Static_assert(offsetof(GenObj_t16_000db3cc_tmp, f_1) == 0x1, "GenObj_t16_000db3cc_tmp.f_1");
_Static_assert(offsetof(GenObj_t16_000db3cc_tmp, f_4) == 0x4, "GenObj_t16_000db3cc_tmp.f_4");
_Static_assert(offsetof(GenObj_t16_000db3cc_tmp, f_a) == 0xa, "GenObj_t16_000db3cc_tmp.f_a");
struct GenObj_t16_000db3cc_tmp3 {
    u8 pad_0[4];
    s32 f_4;
    u8 pad_8[8];
    s8 f_10;
};
_Static_assert(offsetof(GenObj_t16_000db3cc_tmp3, f_4) == 0x4, "GenObj_t16_000db3cc_tmp3.f_4");
_Static_assert(offsetof(GenObj_t16_000db3cc_tmp3, f_10) == 0x10, "GenObj_t16_000db3cc_tmp3.f_10");
struct GenObj_t16_GenObjNest_000db3cc_1 {
    u8 pad_0[1];
    u8 f_1;
    u8 pad_2[2];
    u16 f_4;
    u8 pad_6[4];
    u16 f_a;
};
_Static_assert(offsetof(GenObj_t16_GenObjNest_000db3cc_1, f_1) == 0x1, "GenObj_t16_GenObjNest_000db3cc_1.f_1");
_Static_assert(offsetof(GenObj_t16_GenObjNest_000db3cc_1, f_4) == 0x4, "GenObj_t16_GenObjNest_000db3cc_1.f_4");
_Static_assert(offsetof(GenObj_t16_GenObjNest_000db3cc_1, f_a) == 0xa, "GenObj_t16_GenObjNest_000db3cc_1.f_a");
struct GenObj_t16_arg0_e3618a {
    u8 pad_0[183];
    u8 f_b7;
    u8 pad_b8[17];
    u8 f_c9;
    u8 pad_ca[2];
    GT_PTR32(GenObj_t16_000ec064_tmp4) f_cc;
    u8 pad_d0[4];
    union __attribute__((packed)) {
        s32 f_d4;
        u32 f_d4_u32;
    };
    u32 f_d8;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t16_arg0_e3618a, f_b7) == 0xb7, "GenObj_t16_arg0_e3618a.f_b7");
_Static_assert(offsetof(GenObj_t16_arg0_e3618a, f_c9) == 0xc9, "GenObj_t16_arg0_e3618a.f_c9");
_Static_assert(offsetof(GenObj_t16_arg0_e3618a, f_cc) == 0xcc, "GenObj_t16_arg0_e3618a.f_cc");
_Static_assert(offsetof(GenObj_t16_arg0_e3618a, f_d4) == 0xd4, "GenObj_t16_arg0_e3618a.f_d4");
_Static_assert(offsetof(GenObj_t16_arg0_e3618a, f_d8) == 0xd8, "GenObj_t16_arg0_e3618a.f_d8");
#endif
struct GenObj_t16_000ec064_tmp4 {
    u32 f_0;
    u8 pad_4[4];
    s32 f_8;
    u32 f_c;
};
_Static_assert(offsetof(GenObj_t16_000ec064_tmp4, f_0) == 0x0, "GenObj_t16_000ec064_tmp4.f_0");
_Static_assert(offsetof(GenObj_t16_000ec064_tmp4, f_8) == 0x8, "GenObj_t16_000ec064_tmp4.f_8");
_Static_assert(offsetof(GenObj_t16_000ec064_tmp4, f_c) == 0xc, "GenObj_t16_000ec064_tmp4.f_c");
struct GenObj_t16_GenObjNest_000ec064_1 {
    u32 f_0;
};
_Static_assert(offsetof(GenObj_t16_GenObjNest_000ec064_1, f_0) == 0x0, "GenObj_t16_GenObjNest_000ec064_1.f_0");
struct GenObj_t16_arg0_04a80d {
    u8 pad_0[4];
    s32 f_4;
    u8 pad_8[4];
    union __attribute__((packed)) {
        s32 f_c;
        GT_PTR32(s32) f_c_ptr;
    };
    u8 pad_10[32];
    float f_30;
    u8 pad_34[20];
    s32 f_48;
    u8 pad_4c[96];
    u32 f_ac;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t16_arg0_04a80d, f_4) == 0x4, "GenObj_t16_arg0_04a80d.f_4");
_Static_assert(offsetof(GenObj_t16_arg0_04a80d, f_c) == 0xc, "GenObj_t16_arg0_04a80d.f_c");
_Static_assert(offsetof(GenObj_t16_arg0_04a80d, f_30) == 0x30, "GenObj_t16_arg0_04a80d.f_30");
_Static_assert(offsetof(GenObj_t16_arg0_04a80d, f_48) == 0x48, "GenObj_t16_arg0_04a80d.f_48");
_Static_assert(offsetof(GenObj_t16_arg0_04a80d, f_ac) == 0xac, "GenObj_t16_arg0_04a80d.f_ac");
#endif
struct GenObj_t16_arg2_78d518 {
    u8 pad_0[4];
    s32 f_4;
    u8 pad_8[4];
    s32 f_c;
    u8 pad_10[32];
    float f_30;
    u8 pad_34[20];
    s32 f_48;
    u8 pad_4c[96];
    u32 f_ac;
};
_Static_assert(offsetof(GenObj_t16_arg2_78d518, f_4) == 0x4, "GenObj_t16_arg2_78d518.f_4");
_Static_assert(offsetof(GenObj_t16_arg2_78d518, f_c) == 0xc, "GenObj_t16_arg2_78d518.f_c");
_Static_assert(offsetof(GenObj_t16_arg2_78d518, f_30) == 0x30, "GenObj_t16_arg2_78d518.f_30");
_Static_assert(offsetof(GenObj_t16_arg2_78d518, f_48) == 0x48, "GenObj_t16_arg2_78d518.f_48");
_Static_assert(offsetof(GenObj_t16_arg2_78d518, f_ac) == 0xac, "GenObj_t16_arg2_78d518.f_ac");
struct GenObj_t16_arg2_99836e {
    u8 f_0;
    u8 f_1;
    u16 f_2;
};
_Static_assert(offsetof(GenObj_t16_arg2_99836e, f_0) == 0x0, "GenObj_t16_arg2_99836e.f_0");
_Static_assert(offsetof(GenObj_t16_arg2_99836e, f_1) == 0x1, "GenObj_t16_arg2_99836e.f_1");
_Static_assert(offsetof(GenObj_t16_arg2_99836e, f_2) == 0x2, "GenObj_t16_arg2_99836e.f_2");
struct GenObj_t16_arg2_0fe2ac {
    union { GT_PTR32(GenObj_t16_000c10d4_tmp3) f_0; s32 f_0_s32; };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t16_arg2_0fe2ac, f_0) == 0x0, "GenObj_t16_arg2_0fe2ac.f_0");
#endif
struct GenObj_t16_000c10d4_tmp3 {
    u8 pad_0[20];
    float f_14;
};
_Static_assert(offsetof(GenObj_t16_000c10d4_tmp3, f_14) == 0x14, "GenObj_t16_000c10d4_tmp3.f_14");
struct GenObj_t16_arg0_7ac249 {
    u8 pad_0[732];
    union __attribute__((packed)) {
        s32 f_2dc;
        GT_PTR32(void) f_2dc_ptr;
        u32 f_2dc_u32;
    };
    u8 pad_2e0[48];
    union { u32 f_310; GT_PTR32(void) f_310_ptr; };
    u8 pad_314[12];
    u16 f_320;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t16_arg0_7ac249, f_2dc) == 0x2dc, "GenObj_t16_arg0_7ac249.f_2dc");
_Static_assert(offsetof(GenObj_t16_arg0_7ac249, f_310) == 0x310, "GenObj_t16_arg0_7ac249.f_310");
_Static_assert(offsetof(GenObj_t16_arg0_7ac249, f_320) == 0x320, "GenObj_t16_arg0_7ac249.f_320");
#endif
struct GenObj_t16_000c4130_ptr {
    u32 f_0;
    u32 f_4;
    u32 f_8;
};
_Static_assert(offsetof(GenObj_t16_000c4130_ptr, f_0) == 0x0, "GenObj_t16_000c4130_ptr.f_0");
_Static_assert(offsetof(GenObj_t16_000c4130_ptr, f_4) == 0x4, "GenObj_t16_000c4130_ptr.f_4");
_Static_assert(offsetof(GenObj_t16_000c4130_ptr, f_8) == 0x8, "GenObj_t16_000c4130_ptr.f_8");
struct GenObj_t16_000c4130_ptr2 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
};
_Static_assert(offsetof(GenObj_t16_000c4130_ptr2, f_0) == 0x0, "GenObj_t16_000c4130_ptr2.f_0");
_Static_assert(offsetof(GenObj_t16_000c4130_ptr2, f_4) == 0x4, "GenObj_t16_000c4130_ptr2.f_4");
_Static_assert(offsetof(GenObj_t16_000c4130_ptr2, f_8) == 0x8, "GenObj_t16_000c4130_ptr2.f_8");
_Static_assert(offsetof(GenObj_t16_000c4130_ptr2, f_c) == 0xc, "GenObj_t16_000c4130_ptr2.f_c");
extern void r2_fn_a_000ecfac(void *object, void *object2);
extern float r2_fn_00346430(float fvalue, float fvalue2);
extern float r2_fn_000b74b8(float fvalue, s32 value2, void *object3, s32 value4);
extern float r2_fn_001428c0(float fvalue, void *object2);
extern void r2_fn_a_000ed278(void *object, void *object2);
extern void r2_fn_000ecfac(u32 value, void *object2);
extern void r2_fn_000ed278(void *object, void *object2);
extern void r2_fn_000d271c(void *object, void *object2);
extern void r2_fn_000d87c0(void *object, s32 value2);
extern s32 r2_fn_a_000a195c(u32 value);
extern s32 r2_fn_000ce01c(void *object);
extern s32 r2_fn_000a195c(s32 *object);
extern s32 r2_fn_000cc974(void *object, s32 value2, s32 value3);
extern s32 r2_fn_b_000d2218(u32 value, s32 value2);
extern s32 r2_fn_000d2358(void *object);
extern s32 r2_fn_a_000d1028(void *object, u32 *object2);
extern s32 r2_fn_a_000ccc80(float fvalue, void *object2, void *object3);
extern s32 r2_fn_000d22fc(u32 value);
extern u32 r2_fn_000e25e0(void *object, u32 value2_word, void *object3);
extern u32 r2_fn_a_000cc9cc(void *object);
extern u32 r2_fn_000e0aa8(u32);
extern u32 r2_fn_000d376c(void *object, u32 value2_word);
extern u32 r2_fn_a_003b4b98(void *object, void *object2);
extern u32 r2_fn_a_000e1300(void *object);
extern u32 r2_fn_000e1300(u32);
extern u32 r2_fn_000d1e70(void *object);
extern u32 r2_fn_a_00350fb8(u32 value, u32 value2);
extern u32 r2_fn_003b4b40(u32 value, void *object2);
extern u32 r2_fn_000ccab4(void *object);
extern u32 r2_fn_00350fb8(u32 value);
extern u32 r2_fn_003b4b98(void *object, u32 value2);
extern u32 r2_fn_000cea74(u32 value, s32 value2);
extern u32 r2_fn_000cdf88(void *object, u32 value2);
extern u32 r2_fn_000e0a58(void *object);
extern u32 r2_fn_000e0a80(void *object);
extern u32 r2_fn_a_003b4b40(void *object, void *object2);
extern u32 r2_fn_003b4b6c(void *object, void *object2);
extern u8 r2_fn_000e10f4(void *object);
extern u8 r2_fn_000d6ac4(void *object);
extern u8 r2_fn_000d90e4(void * value, s32 value2);
extern void * r2_fn_000b2600(s32 value, u8 *object2);
extern void * r2_fn_000b2698(s32 value, u8 *object2);
extern void * r2_fn_000b26e8(s32 value, u8 *object2);
extern void * r2_fn_0013e68c(void *object, s32 value2, s32 value3);
extern void * r2_fn_a_002ee6f0(u32 value);
extern void * r2_fn_a_000c10c4(float fvalue, float fvalue2);
extern void r2_fn_000b076c(s32 value, s32 value2);
extern void r2_fn_p_000b076c(void *a, void *b);
extern void r2_fn_000ecef4(void *object, void *object2);
extern void r2_fn_00352510(void);
extern void r2_fn_000cd0e4(void *object, s8 *object2, s32 value3, u32 value4, s32 value5);
extern void r2_fn_003529a0(void);
extern void r2_fn_000ccad8(void *object);
extern void r2_fn_002f2ce0(u32 value, u32 value2);
extern void r2_fn_000cd2ac(void *object, s32 value2, u32 value3, u32 value4);
extern void r2_fn_00351b90(void);
extern void r2_fn_a_003458ac(void *object, void *object2, float);
extern void r2_fn_00352a00(u32 value);
extern void r2_fn_000cca14(void *object, u32 value2);
extern void r2_fn_a_000d0d48(void *object, u16 *object2);
extern void r2_fn_002f7ef4(void);
extern void r2_fn_000ccccc(void *object, u32 value2, u32 value3);
extern void r2_fn_003567f0(void *object, void *object2);
extern void r2_fn_000c4130(void *object, u32 value2);
extern void r2_fn_00352940(void);
extern void r2_fn_b_003515f8(void *object);
extern void r2_fn_000cca60(void *object, u32 value2);
extern void r2_fn_000b05bc(s32 value);
extern void r2_fn_p_000b05bc(void *p);
extern void r2_fn_000c3948(void *object, void *object2, u32 value3_word);
extern void r2_fn_000ccdc4(void *object, u32 value2, s32 value3, s8 *object4, u32 value5);
extern void r2_fn_00354ad0(u32 value_word, u32 value2_word, u32 value3_word, u32 value4_word);
extern void r2_fn_b_000d0988(void *object, void *object2);
extern void r2_fn_003544d0(u32 value, u32 value2, u32 value3);
extern void r2_fn_000d70ac(s32 value, s32 value2);
extern void r2_fn_00354874(u32 value);
extern void r2_fn_000b2f80(void);
extern void r2_fn_000ccb0c(void *object, void *object2, u32 value3);
extern void r2_fn_000c4070(u32 *object, void *object2);
extern void r2_fn_000b0740(s32 value);
extern void r2_fn_p_000b0740(void *p);
extern void r2_fn_00351aac(u32 value, u32 value2);
extern void r2_fn_00354a74(s8 value);
extern void r2_fn_000cd034(void *object, s8 *object2, u32 value3, u32 value4);
extern void r2_fn_000cd3e0(void *object, u32 value2, s32 value3, u32 value4);
extern void r2_fn_003458ac(float fvalue, void *object2, void *object3);
extern void r2_fn_000d1cf0(void *object);
extern void r2_fn_000afde8(s32 *object, void *object2);
extern void r2_fn_p_000afde8(GT_PTR32(void) *object, void *object2);
extern void r2_fn_a_000c3920(void *object, void *object2);
extern void r2_fn_0035477c(float fvalue, u32 value2);
extern void r2_fn_000ccd78(void *object, u32 value2, u32 value3);
extern void r2_fn_003468d4(void *object, void *object2, float *object3);
extern void r2_fn_a_000d0988(void *object, s32 *object2);
extern void r2_fn_000ed310(void *object, void *object2);
extern void r2_fn_000c3d50(float fvalue, void *object2, u32 value3);
extern void r2_fn_0035311c(u32 value);
extern void r2_fn_a_000cc934(void *object, s32 value2, s32 value3);
extern void r2_fn_000e12cc(u32 value, u32 value2);

typedef struct GenObj_t15_arg0_253d30 GenObj_t15_arg0_253d30;
typedef struct GenObj_t15_000c35c4_ptr GenObj_t15_000c35c4_ptr;
typedef struct GenObj_t15_000c35c4_ptr2 GenObj_t15_000c35c4_ptr2;
typedef struct GenObj_t15_arg1_7cdaae GenObj_t15_arg1_7cdaae;
typedef struct GenObj_t15_arg0_a89b85 GenObj_t15_arg0_a89b85;
typedef struct GenObj_t15_000d9a18_ptr GenObj_t15_000d9a18_ptr;
typedef struct GenObj_t15_GenObjNest_000d9a18_1 GenObj_t15_GenObjNest_000d9a18_1;
typedef struct GenObj_t15_arg0_e3d84b GenObj_t15_arg0_e3d84b;
typedef struct GenObj_t15_arg0_9ae06e GenObj_t15_arg0_9ae06e;
typedef struct GenObj_t15_000e5a6c_tmp2 GenObj_t15_000e5a6c_tmp2;
typedef struct GenObj_t15_arg2_6910d8 GenObj_t15_arg2_6910d8;
typedef struct GenObj_t15_arg3_9135bc GenObj_t15_arg3_9135bc;
typedef struct GenObj_t15_arg1_a510b8 GenObj_t15_arg1_a510b8;
typedef struct GenObj_t15_arg0_27f637 GenObj_t15_arg0_27f637;
typedef struct GenObj_t15_000b6424_ptr GenObj_t15_000b6424_ptr;
typedef struct GenObj_t15_GenObjNest_000b6424_1 GenObj_t15_GenObjNest_000b6424_1;
typedef struct GenObj_t15_arg0_1c974c GenObj_t15_arg0_1c974c;
typedef struct GenObj_t15_arg2_7ccd7f GenObj_t15_arg2_7ccd7f;
typedef struct GenObj_t15_arg0_e53c01 GenObj_t15_arg0_e53c01;
typedef struct GenObj_t15_000ed8cc_ptr GenObj_t15_000ed8cc_ptr;
typedef struct GenObj_t15_GenObjNest_000ed8cc_1 GenObj_t15_GenObjNest_000ed8cc_1;
typedef struct GenObj_t15_arg1_613451 GenObj_t15_arg1_613451;
typedef struct GenObj_t15_000b90c4_tmp2 GenObj_t15_000b90c4_tmp2;
typedef struct GenObj_t15_GenObjNest_000b90c4_1 GenObj_t15_GenObjNest_000b90c4_1;
typedef struct GenObj_t15_arg0_390f3b GenObj_t15_arg0_390f3b;
typedef struct GenObj_t15_000dbda0_tmp5 GenObj_t15_000dbda0_tmp5;
typedef struct GenObj_t15_000dbda0_tmp3 GenObj_t15_000dbda0_tmp3;
typedef struct GenObj_t15_arg0_4c95cb GenObj_t15_arg0_4c95cb;
typedef struct GenObj_t15_000b821c_tmp GenObj_t15_000b821c_tmp;
typedef struct GenObj_t15_000b821c_ptr GenObj_t15_000b821c_ptr;
typedef struct GenObj_t15_GenObjNest_000b821c_1 GenObj_t15_GenObjNest_000b821c_1;
typedef struct GenObj_t15_000cd76c_ptr4 GenObj_t15_000cd76c_ptr4;
typedef struct GenObj_t15_000cd76c_ptr2 GenObj_t15_000cd76c_ptr2;
typedef struct GenObj_t15_arg0_18d811 GenObj_t15_arg0_18d811;
typedef struct GenObj_t15_000a9340_tmp GenObj_t15_000a9340_tmp;
typedef struct GenObj_t15_GenObjNest_000a9340_1 GenObj_t15_GenObjNest_000a9340_1;
typedef struct GenObj_t15_arg0_ac5d8f GenObj_t15_arg0_ac5d8f;
typedef struct GenObj_t15_000b8a94_tmp GenObj_t15_000b8a94_tmp;
typedef struct GenObj_t15_GenObjNest_000b8a94_1 GenObj_t15_GenObjNest_000b8a94_1;
typedef struct GenObj_t15_GenObjNest_000b8a94_2 GenObj_t15_GenObjNest_000b8a94_2;
typedef struct GenObj_t15_arg0_bd7058 GenObj_t15_arg0_bd7058;
typedef struct GenObj_t15_000b8c9c_tmp3 GenObj_t15_000b8c9c_tmp3;
typedef struct GenObj_t15_000b8c9c_tmp GenObj_t15_000b8c9c_tmp;
typedef struct GenObj_t15_GenObjNest_000b8c9c_2 GenObj_t15_GenObjNest_000b8c9c_2;
typedef struct GenObj_t15_arg1_122478 GenObj_t15_arg1_122478;
typedef struct GenObj_t15_000b323c_tmp7 GenObj_t15_000b323c_tmp7;
typedef struct GenObj_t15_arg0_39920e GenObj_t15_arg0_39920e;
typedef struct GenObj_t15_arg1_39920e GenObj_t15_arg1_39920e;
typedef struct GenObj_t15_000d0988_tmp2 GenObj_t15_000d0988_tmp2;
typedef struct GenObj_t15_GenObjNest_000d0988_1 GenObj_t15_GenObjNest_000d0988_1;
typedef struct GenObj_t15_GenObjNest_000d0988_2 GenObj_t15_GenObjNest_000d0988_2;
typedef struct GenObj_t15_arg0_5ab7cb GenObj_t15_arg0_5ab7cb;
typedef struct GenObj_t15_000d7f0c_tmp GenObj_t15_000d7f0c_tmp;
typedef struct GenObj_t15_GenObjNest_000d7f0c_1 GenObj_t15_GenObjNest_000d7f0c_1;
typedef struct GenObj_t15_arg0_a2445f GenObj_t15_arg0_a2445f;
typedef struct GenObj_t15_000ec5bc_ptr2 GenObj_t15_000ec5bc_ptr2;
typedef struct GenObj_t15_000ec5bc_ptr3 GenObj_t15_000ec5bc_ptr3;
typedef struct GenObj_t15_GenObjNest_000ec5bc_1 GenObj_t15_GenObjNest_000ec5bc_1;
typedef struct GenFrame_000d9a18 GenFrame_000d9a18;
typedef struct GenFrame_000dbda0 GenFrame_000dbda0;
typedef struct GenFrame_000a9340 GenFrame_000a9340;
typedef struct GenFrame_000b323c GenFrame_000b323c;
struct GenFrame_000d9a18 {
    u16 f_20;
    u16 f_1e;
    u16 f_1c[6];
} __attribute__((packed));
_Static_assert(offsetof(GenFrame_000d9a18, f_20) == 0x0, "GenFrame_000d9a18.f_20");
_Static_assert(offsetof(GenFrame_000d9a18, f_1e) == 0x2, "GenFrame_000d9a18.f_1e");
_Static_assert(offsetof(GenFrame_000d9a18, f_1c) == 0x4, "GenFrame_000d9a18.f_1c");
struct GenFrame_000dbda0 {
    u8 f_50[64];
} __attribute__((aligned(16)));
_Static_assert(offsetof(GenFrame_000dbda0, f_50) == 0x0, "GenFrame_000dbda0.f_50");
struct GenFrame_000a9340 {
    u32 f_60;
    float f_5c;
    u32 f_58;
    float f_54;
    u32 f_50;
    float f_4c;
    u32 f_48;
    float f_44;
    u32 f_40;
    u32 f_3c;
    u32 f_38;
    u32 f_34;
    u32 f_30;
    float f_2c;
    u8 pad_end[8];
};
_Static_assert(offsetof(GenFrame_000a9340, f_60) == 0x0, "GenFrame_000a9340.f_60");
_Static_assert(offsetof(GenFrame_000a9340, f_5c) == 0x4, "GenFrame_000a9340.f_5c");
_Static_assert(offsetof(GenFrame_000a9340, f_58) == 0x8, "GenFrame_000a9340.f_58");
_Static_assert(offsetof(GenFrame_000a9340, f_54) == 0xc, "GenFrame_000a9340.f_54");
_Static_assert(offsetof(GenFrame_000a9340, f_50) == 0x10, "GenFrame_000a9340.f_50");
_Static_assert(offsetof(GenFrame_000a9340, f_4c) == 0x14, "GenFrame_000a9340.f_4c");
_Static_assert(offsetof(GenFrame_000a9340, f_48) == 0x18, "GenFrame_000a9340.f_48");
_Static_assert(offsetof(GenFrame_000a9340, f_44) == 0x1c, "GenFrame_000a9340.f_44");
_Static_assert(offsetof(GenFrame_000a9340, f_40) == 0x20, "GenFrame_000a9340.f_40");
_Static_assert(offsetof(GenFrame_000a9340, f_3c) == 0x24, "GenFrame_000a9340.f_3c");
_Static_assert(offsetof(GenFrame_000a9340, f_38) == 0x28, "GenFrame_000a9340.f_38");
_Static_assert(offsetof(GenFrame_000a9340, f_34) == 0x2c, "GenFrame_000a9340.f_34");
_Static_assert(offsetof(GenFrame_000a9340, f_30) == 0x30, "GenFrame_000a9340.f_30");
_Static_assert(offsetof(GenFrame_000a9340, f_2c) == 0x34, "GenFrame_000a9340.f_2c");
struct GenFrame_000b323c {
    u8 f_80[64];
    u32 f_40;
    u32 f_3c;
} __attribute__((aligned(16)));
_Static_assert(offsetof(GenFrame_000b323c, f_80) == 0x0, "GenFrame_000b323c.f_80");
_Static_assert(offsetof(GenFrame_000b323c, f_40) == 0x40, "GenFrame_000b323c.f_40");
_Static_assert(offsetof(GenFrame_000b323c, f_3c) == 0x44, "GenFrame_000b323c.f_3c");
struct GenObj_t15_arg0_253d30 {
    u8 pad_0[4];
    union __attribute__((packed)) {
        GT_PTR32(GenObj_t15_000c35c4_ptr2) f_4;
        GT_PTR32(GenObj_t15_arg1_7cdaae) f_4_ptr1;
        GT_PTR32(void) f_4_ptr2;
    };
    u8 pad_8[12];
    u32 f_14;
    union __attribute__((packed)) {
        GT_PTR32(GenObj_t15_000c35c4_ptr) f_18;
        u32 f_18_u32;
        GT_PTR32(void) f_18_ptr2;
        GT_PTR32(void) f_18_ptr3;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t15_arg0_253d30, f_4) == 0x4, "GenObj_t15_arg0_253d30.f_4");
_Static_assert(offsetof(GenObj_t15_arg0_253d30, f_14) == 0x14, "GenObj_t15_arg0_253d30.f_14");
_Static_assert(offsetof(GenObj_t15_arg0_253d30, f_18) == 0x18, "GenObj_t15_arg0_253d30.f_18");
#endif
struct GenObj_t15_000c35c4_ptr {
    union __attribute__((packed)) {
        s32 f_0;
        GT_PTR32(void) f_0_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t15_000c35c4_ptr, f_0) == 0x0, "GenObj_t15_000c35c4_ptr.f_0");
#endif
struct GenObj_t15_000c35c4_ptr2 {
    s32 f_0;
    u8 pad_4[64];
    float f_44;
    float f_48;
    u8 pad_4c[24];
    float f_64;
};
_Static_assert(offsetof(GenObj_t15_000c35c4_ptr2, f_0) == 0x0, "GenObj_t15_000c35c4_ptr2.f_0");
_Static_assert(offsetof(GenObj_t15_000c35c4_ptr2, f_44) == 0x44, "GenObj_t15_000c35c4_ptr2.f_44");
_Static_assert(offsetof(GenObj_t15_000c35c4_ptr2, f_48) == 0x48, "GenObj_t15_000c35c4_ptr2.f_48");
_Static_assert(offsetof(GenObj_t15_000c35c4_ptr2, f_64) == 0x64, "GenObj_t15_000c35c4_ptr2.f_64");
struct GenObj_t15_arg1_7cdaae {
    u32 f_0;
    GT_PTR32(void) f_4;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t15_arg1_7cdaae, f_0) == 0x0, "GenObj_t15_arg1_7cdaae.f_0");
_Static_assert(offsetof(GenObj_t15_arg1_7cdaae, f_4) == 0x4, "GenObj_t15_arg1_7cdaae.f_4");
#endif
struct GenObj_t15_arg0_a89b85 {
    u8 pad_0[304];
    GT_PTR32(GenObj_t15_GenObjNest_000d9a18_1) f_130;
    u8 pad_134[1164];
    u8 f_5c0;
    u8 pad_5c1[127];
    union __attribute__((packed)) {
        u32 f_640;
        GT_PTR32(void) f_640_ptr;
    };
    union __attribute__((packed)) {
        u32 f_644;
        GT_PTR32(void) f_644_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t15_arg0_a89b85, f_130) == 0x130, "GenObj_t15_arg0_a89b85.f_130");
_Static_assert(offsetof(GenObj_t15_arg0_a89b85, f_5c0) == 0x5c0, "GenObj_t15_arg0_a89b85.f_5c0");
_Static_assert(offsetof(GenObj_t15_arg0_a89b85, f_640) == 0x640, "GenObj_t15_arg0_a89b85.f_640");
_Static_assert(offsetof(GenObj_t15_arg0_a89b85, f_644) == 0x644, "GenObj_t15_arg0_a89b85.f_644");
#endif
struct GenObj_t15_000d9a18_ptr {
    s32 f_0;
    u8 pad_4[4];
    s32 f_8;
    u8 pad_c[4];
    s32 f_10;
};
_Static_assert(offsetof(GenObj_t15_000d9a18_ptr, f_0) == 0x0, "GenObj_t15_000d9a18_ptr.f_0");
_Static_assert(offsetof(GenObj_t15_000d9a18_ptr, f_8) == 0x8, "GenObj_t15_000d9a18_ptr.f_8");
_Static_assert(offsetof(GenObj_t15_000d9a18_ptr, f_10) == 0x10, "GenObj_t15_000d9a18_ptr.f_10");
struct GenObj_t15_GenObjNest_000d9a18_1 {
    u8 pad_0[15];
    union __attribute__((packed)) {
        s8 f_f;
        u8 f_f_u8;
    };
    u8 pad_10[2];
    u8 f_12;
};
_Static_assert(offsetof(GenObj_t15_GenObjNest_000d9a18_1, f_f) == 0xf, "GenObj_t15_GenObjNest_000d9a18_1.f_f");
_Static_assert(offsetof(GenObj_t15_GenObjNest_000d9a18_1, f_12) == 0x12, "GenObj_t15_GenObjNest_000d9a18_1.f_12");
struct GenObj_t15_arg0_e3d84b {
    u8 pad_0[1460];
    u8 f_5b4;
    u8 pad_5b5[139];
    union __attribute__((packed)) {
        s32 f_640;
        u32 f_640_u32;
    };
};
_Static_assert(offsetof(GenObj_t15_arg0_e3d84b, f_5b4) == 0x5b4, "GenObj_t15_arg0_e3d84b.f_5b4");
_Static_assert(offsetof(GenObj_t15_arg0_e3d84b, f_640) == 0x640, "GenObj_t15_arg0_e3d84b.f_640");
struct GenObj_t15_arg0_9ae06e {
    u8 pad_0[192];
    GT_PTR32(GenObj_t15_000e5a6c_tmp2) f_c0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t15_arg0_9ae06e, f_c0) == 0xc0, "GenObj_t15_arg0_9ae06e.f_c0");
#endif
struct GenObj_t15_000e5a6c_tmp2 {
    u8 pad_0[4];
    s32 f_4;
    u8 pad_8[4];
    s32 f_c;
};
_Static_assert(offsetof(GenObj_t15_000e5a6c_tmp2, f_4) == 0x4, "GenObj_t15_000e5a6c_tmp2.f_4");
_Static_assert(offsetof(GenObj_t15_000e5a6c_tmp2, f_c) == 0xc, "GenObj_t15_000e5a6c_tmp2.f_c");
struct GenObj_t15_arg2_6910d8 {
    u8 pad_0[24];
    float f_18;
    float f_1c;
    float f_20;
    u8 pad_24[16328];
    float f_3fec;
    float f_3ff0;
    u8 pad_3ff4[4];
    float f_3ff8;
    float f_3ffc;
};
_Static_assert(offsetof(GenObj_t15_arg2_6910d8, f_18) == 0x18, "GenObj_t15_arg2_6910d8.f_18");
_Static_assert(offsetof(GenObj_t15_arg2_6910d8, f_1c) == 0x1c, "GenObj_t15_arg2_6910d8.f_1c");
_Static_assert(offsetof(GenObj_t15_arg2_6910d8, f_20) == 0x20, "GenObj_t15_arg2_6910d8.f_20");
_Static_assert(offsetof(GenObj_t15_arg2_6910d8, f_3fec) == 0x3fec, "GenObj_t15_arg2_6910d8.f_3fec");
_Static_assert(offsetof(GenObj_t15_arg2_6910d8, f_3ff0) == 0x3ff0, "GenObj_t15_arg2_6910d8.f_3ff0");
_Static_assert(offsetof(GenObj_t15_arg2_6910d8, f_3ff8) == 0x3ff8, "GenObj_t15_arg2_6910d8.f_3ff8");
_Static_assert(offsetof(GenObj_t15_arg2_6910d8, f_3ffc) == 0x3ffc, "GenObj_t15_arg2_6910d8.f_3ffc");
struct GenObj_t15_arg3_9135bc {
    u8 pad_0[16];
    float f_10;
    float f_14;
    u8 pad_18[16344];
    float f_3ff0;
    float f_3ff4;
    float f_3ff8;
    float f_3ffc;
};
_Static_assert(offsetof(GenObj_t15_arg3_9135bc, f_10) == 0x10, "GenObj_t15_arg3_9135bc.f_10");
_Static_assert(offsetof(GenObj_t15_arg3_9135bc, f_14) == 0x14, "GenObj_t15_arg3_9135bc.f_14");
_Static_assert(offsetof(GenObj_t15_arg3_9135bc, f_3ff0) == 0x3ff0, "GenObj_t15_arg3_9135bc.f_3ff0");
_Static_assert(offsetof(GenObj_t15_arg3_9135bc, f_3ff4) == 0x3ff4, "GenObj_t15_arg3_9135bc.f_3ff4");
_Static_assert(offsetof(GenObj_t15_arg3_9135bc, f_3ff8) == 0x3ff8, "GenObj_t15_arg3_9135bc.f_3ff8");
_Static_assert(offsetof(GenObj_t15_arg3_9135bc, f_3ffc) == 0x3ffc, "GenObj_t15_arg3_9135bc.f_3ffc");
struct GenObj_t15_arg1_a510b8 {
    union __attribute__((packed)) {
        u16 f_0;
        GT_PTR32(void) f_0_ptr;
    };
    u32 f_4;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t15_arg1_a510b8, f_0) == 0x0, "GenObj_t15_arg1_a510b8.f_0");
_Static_assert(offsetof(GenObj_t15_arg1_a510b8, f_4) == 0x4, "GenObj_t15_arg1_a510b8.f_4");
#endif
struct GenObj_t15_arg0_27f637 {
    union __attribute__((packed)) {
        GT_PTR32(GenObj_t15_000b6424_ptr) f_0;
        GT_PTR32(void) f_0_ptr1;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t15_arg0_27f637, f_0) == 0x0, "GenObj_t15_arg0_27f637.f_0");
#endif
struct GenObj_t15_000b6424_ptr {
    union __attribute__((packed)) {
        union {
            u8 f_0;
            GT_PTR32(void) f_0_ptr;
        };
        struct { u8 pad_alias_1_f_1[1]; u8 f_1; } __attribute__((packed));
        struct { u8 pad_alias_2_f_2[2]; u8 f_2; } __attribute__((packed));
        struct { u8 pad_alias_3_f_3[3]; u8 f_3; } __attribute__((packed));
    };
    u8 f_4;
    u8 f_5;
    u8 f_6;
    u8 f_7;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t15_000b6424_ptr, f_0) == 0x0, "GenObj_t15_000b6424_ptr.f_0");
_Static_assert(offsetof(GenObj_t15_000b6424_ptr, f_1) == 0x1, "GenObj_t15_000b6424_ptr.f_1");
_Static_assert(offsetof(GenObj_t15_000b6424_ptr, f_2) == 0x2, "GenObj_t15_000b6424_ptr.f_2");
_Static_assert(offsetof(GenObj_t15_000b6424_ptr, f_3) == 0x3, "GenObj_t15_000b6424_ptr.f_3");
_Static_assert(offsetof(GenObj_t15_000b6424_ptr, f_4) == 0x4, "GenObj_t15_000b6424_ptr.f_4");
_Static_assert(offsetof(GenObj_t15_000b6424_ptr, f_5) == 0x5, "GenObj_t15_000b6424_ptr.f_5");
_Static_assert(offsetof(GenObj_t15_000b6424_ptr, f_6) == 0x6, "GenObj_t15_000b6424_ptr.f_6");
_Static_assert(offsetof(GenObj_t15_000b6424_ptr, f_7) == 0x7, "GenObj_t15_000b6424_ptr.f_7");
#endif
struct GenObj_t15_GenObjNest_000b6424_1 {
    GT_PTR32(void) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t15_GenObjNest_000b6424_1, f_0) == 0x0, "GenObj_t15_GenObjNest_000b6424_1.f_0");
#endif
struct GenObj_t15_arg0_1c974c {
    u8 pad_0[4];
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
    u32 f_1c;
    u32 f_20;
    u32 f_24;
    union __attribute__((packed)) {
        s32 f_28;
        u32 f_28_u32;
    };
    u8 pad_2c[1212];
    union __attribute__((packed)) {
        s32 f_4e8;
        u32 f_4e8_u32;
    };
    u8 pad_4ec[4];
    union __attribute__((packed)) {
        s32 f_4f0;
        u32 f_4f0_u32;
    };
};
_Static_assert(offsetof(GenObj_t15_arg0_1c974c, f_4) == 0x4, "GenObj_t15_arg0_1c974c.f_4");
_Static_assert(offsetof(GenObj_t15_arg0_1c974c, f_8) == 0x8, "GenObj_t15_arg0_1c974c.f_8");
_Static_assert(offsetof(GenObj_t15_arg0_1c974c, f_c) == 0xc, "GenObj_t15_arg0_1c974c.f_c");
_Static_assert(offsetof(GenObj_t15_arg0_1c974c, f_10) == 0x10, "GenObj_t15_arg0_1c974c.f_10");
_Static_assert(offsetof(GenObj_t15_arg0_1c974c, f_14) == 0x14, "GenObj_t15_arg0_1c974c.f_14");
_Static_assert(offsetof(GenObj_t15_arg0_1c974c, f_18) == 0x18, "GenObj_t15_arg0_1c974c.f_18");
_Static_assert(offsetof(GenObj_t15_arg0_1c974c, f_1c) == 0x1c, "GenObj_t15_arg0_1c974c.f_1c");
_Static_assert(offsetof(GenObj_t15_arg0_1c974c, f_20) == 0x20, "GenObj_t15_arg0_1c974c.f_20");
_Static_assert(offsetof(GenObj_t15_arg0_1c974c, f_24) == 0x24, "GenObj_t15_arg0_1c974c.f_24");
_Static_assert(offsetof(GenObj_t15_arg0_1c974c, f_28) == 0x28, "GenObj_t15_arg0_1c974c.f_28");
_Static_assert(offsetof(GenObj_t15_arg0_1c974c, f_4e8) == 0x4e8, "GenObj_t15_arg0_1c974c.f_4e8");
_Static_assert(offsetof(GenObj_t15_arg0_1c974c, f_4f0) == 0x4f0, "GenObj_t15_arg0_1c974c.f_4f0");
struct GenObj_t15_arg2_7ccd7f {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
};
_Static_assert(offsetof(GenObj_t15_arg2_7ccd7f, f_0) == 0x0, "GenObj_t15_arg2_7ccd7f.f_0");
_Static_assert(offsetof(GenObj_t15_arg2_7ccd7f, f_4) == 0x4, "GenObj_t15_arg2_7ccd7f.f_4");
_Static_assert(offsetof(GenObj_t15_arg2_7ccd7f, f_8) == 0x8, "GenObj_t15_arg2_7ccd7f.f_8");
_Static_assert(offsetof(GenObj_t15_arg2_7ccd7f, f_c) == 0xc, "GenObj_t15_arg2_7ccd7f.f_c");
_Static_assert(offsetof(GenObj_t15_arg2_7ccd7f, f_10) == 0x10, "GenObj_t15_arg2_7ccd7f.f_10");
_Static_assert(offsetof(GenObj_t15_arg2_7ccd7f, f_14) == 0x14, "GenObj_t15_arg2_7ccd7f.f_14");
_Static_assert(offsetof(GenObj_t15_arg2_7ccd7f, f_18) == 0x18, "GenObj_t15_arg2_7ccd7f.f_18");
struct GenObj_t15_arg0_e53c01 {
    union __attribute__((packed)) {
        GT_PTR32(GenObj_t15_000ed8cc_ptr) f_0;
        GT_PTR32(void) f_0_ptr1;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t15_arg0_e53c01, f_0) == 0x0, "GenObj_t15_arg0_e53c01.f_0");
#endif
struct GenObj_t15_000ed8cc_ptr {
    union __attribute__((packed)) {
        union {
            u8 f_0;
            GT_PTR32(void) f_0_ptr;
        };
        struct { u8 pad_alias_1_f_1[1]; u8 f_1; } __attribute__((packed));
        struct { u8 pad_alias_2_f_2[2]; u8 f_2; } __attribute__((packed));
        struct { u8 pad_alias_3_f_3[3]; u8 f_3; } __attribute__((packed));
    };
    u8 f_4;
    u8 f_5;
    u8 f_6;
    u8 f_7;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t15_000ed8cc_ptr, f_0) == 0x0, "GenObj_t15_000ed8cc_ptr.f_0");
_Static_assert(offsetof(GenObj_t15_000ed8cc_ptr, f_1) == 0x1, "GenObj_t15_000ed8cc_ptr.f_1");
_Static_assert(offsetof(GenObj_t15_000ed8cc_ptr, f_2) == 0x2, "GenObj_t15_000ed8cc_ptr.f_2");
_Static_assert(offsetof(GenObj_t15_000ed8cc_ptr, f_3) == 0x3, "GenObj_t15_000ed8cc_ptr.f_3");
_Static_assert(offsetof(GenObj_t15_000ed8cc_ptr, f_4) == 0x4, "GenObj_t15_000ed8cc_ptr.f_4");
_Static_assert(offsetof(GenObj_t15_000ed8cc_ptr, f_5) == 0x5, "GenObj_t15_000ed8cc_ptr.f_5");
_Static_assert(offsetof(GenObj_t15_000ed8cc_ptr, f_6) == 0x6, "GenObj_t15_000ed8cc_ptr.f_6");
_Static_assert(offsetof(GenObj_t15_000ed8cc_ptr, f_7) == 0x7, "GenObj_t15_000ed8cc_ptr.f_7");
#endif
struct GenObj_t15_GenObjNest_000ed8cc_1 {
    GT_PTR32(void) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t15_GenObjNest_000ed8cc_1, f_0) == 0x0, "GenObj_t15_GenObjNest_000ed8cc_1.f_0");
#endif
struct GenObj_t15_arg1_613451 {
    u8 pad_0[8];
    GT_PTR32(GenObj_t15_GenObjNest_000b90c4_1) f_8;
    u8 pad_c[24];
    GT_PTR32(GenObj_t15_000b90c4_tmp2) f_24;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t15_arg1_613451, f_8) == 0x8, "GenObj_t15_arg1_613451.f_8");
_Static_assert(offsetof(GenObj_t15_arg1_613451, f_24) == 0x24, "GenObj_t15_arg1_613451.f_24");
#endif
struct GenObj_t15_000b90c4_tmp2 {
    u8 pad_0[2];
    u16 f_2;
    u8 pad_4[36];
    float f_28;
    float f_2c;
    u8 pad_30[34];
    union __attribute__((packed)) {
        s8 f_52;
        u8 f_52_u8;
    };
    u8 pad_53[28];
    s8 f_6f;
    u8 pad_70[53];
    s8 f_a5;
};
_Static_assert(offsetof(GenObj_t15_000b90c4_tmp2, f_2) == 0x2, "GenObj_t15_000b90c4_tmp2.f_2");
_Static_assert(offsetof(GenObj_t15_000b90c4_tmp2, f_28) == 0x28, "GenObj_t15_000b90c4_tmp2.f_28");
_Static_assert(offsetof(GenObj_t15_000b90c4_tmp2, f_2c) == 0x2c, "GenObj_t15_000b90c4_tmp2.f_2c");
_Static_assert(offsetof(GenObj_t15_000b90c4_tmp2, f_52) == 0x52, "GenObj_t15_000b90c4_tmp2.f_52");
_Static_assert(offsetof(GenObj_t15_000b90c4_tmp2, f_6f) == 0x6f, "GenObj_t15_000b90c4_tmp2.f_6f");
_Static_assert(offsetof(GenObj_t15_000b90c4_tmp2, f_a5) == 0xa5, "GenObj_t15_000b90c4_tmp2.f_a5");
struct GenObj_t15_GenObjNest_000b90c4_1 {
    u8 pad_0[1732];
    float f_6c4;
};
_Static_assert(offsetof(GenObj_t15_GenObjNest_000b90c4_1, f_6c4) == 0x6c4, "GenObj_t15_GenObjNest_000b90c4_1.f_6c4");
struct GenObj_t15_arg0_390f3b {
    u8 pad_0[20];
    u32 f_14;
    u8 pad_18[15];
    u8 f_27;
    u8 pad_28[152];
    union __attribute__((packed)) {
        u32 f_c0;
        GT_PTR32(void) f_c0_ptr;
    };
    u8 pad_c4[116];
    u32 f_138;
    u8 pad_13c[1244];
    union __attribute__((packed)) {
        u32 f_618;
        GT_PTR32(void) f_618_ptr;
    };
    u8 pad_61c[36];
    union __attribute__((packed)) {
        u32 f_640;
        GT_PTR32(void) f_640_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t15_arg0_390f3b, f_14) == 0x14, "GenObj_t15_arg0_390f3b.f_14");
_Static_assert(offsetof(GenObj_t15_arg0_390f3b, f_27) == 0x27, "GenObj_t15_arg0_390f3b.f_27");
_Static_assert(offsetof(GenObj_t15_arg0_390f3b, f_c0) == 0xc0, "GenObj_t15_arg0_390f3b.f_c0");
_Static_assert(offsetof(GenObj_t15_arg0_390f3b, f_138) == 0x138, "GenObj_t15_arg0_390f3b.f_138");
_Static_assert(offsetof(GenObj_t15_arg0_390f3b, f_618) == 0x618, "GenObj_t15_arg0_390f3b.f_618");
_Static_assert(offsetof(GenObj_t15_arg0_390f3b, f_640) == 0x640, "GenObj_t15_arg0_390f3b.f_640");
#endif
struct GenObj_t15_000dbda0_tmp5 {
    u8 pad_0[556];
    u32 f_22c;
    u32 f_230;
    u32 f_234;
};
_Static_assert(offsetof(GenObj_t15_000dbda0_tmp5, f_22c) == 0x22c, "GenObj_t15_000dbda0_tmp5.f_22c");
_Static_assert(offsetof(GenObj_t15_000dbda0_tmp5, f_230) == 0x230, "GenObj_t15_000dbda0_tmp5.f_230");
_Static_assert(offsetof(GenObj_t15_000dbda0_tmp5, f_234) == 0x234, "GenObj_t15_000dbda0_tmp5.f_234");
struct GenObj_t15_000dbda0_tmp3 {
    u8 pad_0[12];
    s32 f_c;
    s8 f_10;
};
_Static_assert(offsetof(GenObj_t15_000dbda0_tmp3, f_c) == 0xc, "GenObj_t15_000dbda0_tmp3.f_c");
_Static_assert(offsetof(GenObj_t15_000dbda0_tmp3, f_10) == 0x10, "GenObj_t15_000dbda0_tmp3.f_10");
struct GenObj_t15_arg0_4c95cb {
    u8 pad_0[8];
    GT_PTR32(GenObj_t15_GenObjNest_000b821c_1) f_8;
    u8 pad_c[24];
    GT_PTR32(GenObj_t15_000b821c_tmp) f_24;
    u8 pad_28[4];
    GT_PTR32(GenObj_t15_000b821c_ptr) f_2c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t15_arg0_4c95cb, f_8) == 0x8, "GenObj_t15_arg0_4c95cb.f_8");
_Static_assert(offsetof(GenObj_t15_arg0_4c95cb, f_24) == 0x24, "GenObj_t15_arg0_4c95cb.f_24");
_Static_assert(offsetof(GenObj_t15_arg0_4c95cb, f_2c) == 0x2c, "GenObj_t15_arg0_4c95cb.f_2c");
#endif
struct GenObj_t15_000b821c_tmp {
    u8 pad_0[15];
    s8 f_f;
    u8 pad_10[93];
    s8 f_6d;
    u8 f_6e;
    u8 pad_6f[52];
    union __attribute__((packed)) {
        s8 f_a3;
        u8 f_a3_u8;
    };
};
_Static_assert(offsetof(GenObj_t15_000b821c_tmp, f_f) == 0xf, "GenObj_t15_000b821c_tmp.f_f");
_Static_assert(offsetof(GenObj_t15_000b821c_tmp, f_6d) == 0x6d, "GenObj_t15_000b821c_tmp.f_6d");
_Static_assert(offsetof(GenObj_t15_000b821c_tmp, f_6e) == 0x6e, "GenObj_t15_000b821c_tmp.f_6e");
_Static_assert(offsetof(GenObj_t15_000b821c_tmp, f_a3) == 0xa3, "GenObj_t15_000b821c_tmp.f_a3");
struct GenObj_t15_000b821c_ptr {
    u32 f_0;
    u8 pad_4[16];
    float f_14;
    u8 pad_18[4];
    float f_1c;
};
_Static_assert(offsetof(GenObj_t15_000b821c_ptr, f_0) == 0x0, "GenObj_t15_000b821c_ptr.f_0");
_Static_assert(offsetof(GenObj_t15_000b821c_ptr, f_14) == 0x14, "GenObj_t15_000b821c_ptr.f_14");
_Static_assert(offsetof(GenObj_t15_000b821c_ptr, f_1c) == 0x1c, "GenObj_t15_000b821c_ptr.f_1c");
struct GenObj_t15_GenObjNest_000b821c_1 {
    u8 pad_0[16];
    float f_10;
    float f_14;
};
_Static_assert(offsetof(GenObj_t15_GenObjNest_000b821c_1, f_10) == 0x10, "GenObj_t15_GenObjNest_000b821c_1.f_10");
_Static_assert(offsetof(GenObj_t15_GenObjNest_000b821c_1, f_14) == 0x14, "GenObj_t15_GenObjNest_000b821c_1.f_14");
struct GenObj_t15_000cd76c_ptr4 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u8 pad_10[4];
    u32 f_14;
    u32 f_18;
};
_Static_assert(offsetof(GenObj_t15_000cd76c_ptr4, f_0) == 0x0, "GenObj_t15_000cd76c_ptr4.f_0");
_Static_assert(offsetof(GenObj_t15_000cd76c_ptr4, f_4) == 0x4, "GenObj_t15_000cd76c_ptr4.f_4");
_Static_assert(offsetof(GenObj_t15_000cd76c_ptr4, f_8) == 0x8, "GenObj_t15_000cd76c_ptr4.f_8");
_Static_assert(offsetof(GenObj_t15_000cd76c_ptr4, f_c) == 0xc, "GenObj_t15_000cd76c_ptr4.f_c");
_Static_assert(offsetof(GenObj_t15_000cd76c_ptr4, f_14) == 0x14, "GenObj_t15_000cd76c_ptr4.f_14");
_Static_assert(offsetof(GenObj_t15_000cd76c_ptr4, f_18) == 0x18, "GenObj_t15_000cd76c_ptr4.f_18");
struct GenObj_t15_000cd76c_ptr2 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
};
_Static_assert(offsetof(GenObj_t15_000cd76c_ptr2, f_0) == 0x0, "GenObj_t15_000cd76c_ptr2.f_0");
_Static_assert(offsetof(GenObj_t15_000cd76c_ptr2, f_4) == 0x4, "GenObj_t15_000cd76c_ptr2.f_4");
_Static_assert(offsetof(GenObj_t15_000cd76c_ptr2, f_8) == 0x8, "GenObj_t15_000cd76c_ptr2.f_8");
_Static_assert(offsetof(GenObj_t15_000cd76c_ptr2, f_c) == 0xc, "GenObj_t15_000cd76c_ptr2.f_c");
_Static_assert(offsetof(GenObj_t15_000cd76c_ptr2, f_10) == 0x10, "GenObj_t15_000cd76c_ptr2.f_10");
_Static_assert(offsetof(GenObj_t15_000cd76c_ptr2, f_14) == 0x14, "GenObj_t15_000cd76c_ptr2.f_14");
_Static_assert(offsetof(GenObj_t15_000cd76c_ptr2, f_18) == 0x18, "GenObj_t15_000cd76c_ptr2.f_18");
struct GenObj_t15_arg0_18d811 {
    u8 pad_0[992];
    float f_3e0;
    float f_3e4;
    union __attribute__((packed)) {
        s32 f_3e8;
        u32 f_3e8_u32;
    };
    GT_PTR32(GenObj_t15_GenObjNest_000a9340_1) f_3ec;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t15_arg0_18d811, f_3e0) == 0x3e0, "GenObj_t15_arg0_18d811.f_3e0");
_Static_assert(offsetof(GenObj_t15_arg0_18d811, f_3e4) == 0x3e4, "GenObj_t15_arg0_18d811.f_3e4");
_Static_assert(offsetof(GenObj_t15_arg0_18d811, f_3e8) == 0x3e8, "GenObj_t15_arg0_18d811.f_3e8");
_Static_assert(offsetof(GenObj_t15_arg0_18d811, f_3ec) == 0x3ec, "GenObj_t15_arg0_18d811.f_3ec");
#endif
struct GenObj_t15_000a9340_tmp {
    u8 pad_0[4];
    u32 f_4;
    u32 f_8;
};
_Static_assert(offsetof(GenObj_t15_000a9340_tmp, f_4) == 0x4, "GenObj_t15_000a9340_tmp.f_4");
_Static_assert(offsetof(GenObj_t15_000a9340_tmp, f_8) == 0x8, "GenObj_t15_000a9340_tmp.f_8");
struct GenObj_t15_GenObjNest_000a9340_1 {
    union __attribute__((packed)) {
        float f_0;
        u32 f_0_u32;
    };
    u8 pad_4[4];
    float f_8;
};
_Static_assert(offsetof(GenObj_t15_GenObjNest_000a9340_1, f_0) == 0x0, "GenObj_t15_GenObjNest_000a9340_1.f_0");
_Static_assert(offsetof(GenObj_t15_GenObjNest_000a9340_1, f_8) == 0x8, "GenObj_t15_GenObjNest_000a9340_1.f_8");
struct GenObj_t15_arg0_ac5d8f {
    u8 pad_0[8];
    GT_PTR32(GenObj_t15_GenObjNest_000b8a94_1) f_8;
    u8 pad_c[8];
    GT_PTR32(GenObj_t15_GenObjNest_000b8a94_2) f_14;
    u8 pad_18[12];
    GT_PTR32(GenObj_t15_000b8a94_tmp) f_24;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t15_arg0_ac5d8f, f_8) == 0x8, "GenObj_t15_arg0_ac5d8f.f_8");
_Static_assert(offsetof(GenObj_t15_arg0_ac5d8f, f_14) == 0x14, "GenObj_t15_arg0_ac5d8f.f_14");
_Static_assert(offsetof(GenObj_t15_arg0_ac5d8f, f_24) == 0x24, "GenObj_t15_arg0_ac5d8f.f_24");
#endif
struct GenObj_t15_000b8a94_tmp {
    u8 pad_0[2];
    u16 f_2;
    u8 pad_4[14];
    s8 f_12;
    u8 pad_13[21];
    float f_28;
    u8 pad_2c[4];
    u32 f_30;
    u8 pad_34[4];
    s16 f_38;
    u8 pad_3a[92];
    s8 f_96;
};
_Static_assert(offsetof(GenObj_t15_000b8a94_tmp, f_2) == 0x2, "GenObj_t15_000b8a94_tmp.f_2");
_Static_assert(offsetof(GenObj_t15_000b8a94_tmp, f_12) == 0x12, "GenObj_t15_000b8a94_tmp.f_12");
_Static_assert(offsetof(GenObj_t15_000b8a94_tmp, f_28) == 0x28, "GenObj_t15_000b8a94_tmp.f_28");
_Static_assert(offsetof(GenObj_t15_000b8a94_tmp, f_30) == 0x30, "GenObj_t15_000b8a94_tmp.f_30");
_Static_assert(offsetof(GenObj_t15_000b8a94_tmp, f_38) == 0x38, "GenObj_t15_000b8a94_tmp.f_38");
_Static_assert(offsetof(GenObj_t15_000b8a94_tmp, f_96) == 0x96, "GenObj_t15_000b8a94_tmp.f_96");
struct GenObj_t15_GenObjNest_000b8a94_1 {
    u8 pad_0[1268];
    float f_4f4;
    u8 pad_4f8[56];
    float f_530;
};
_Static_assert(offsetof(GenObj_t15_GenObjNest_000b8a94_1, f_4f4) == 0x4f4, "GenObj_t15_GenObjNest_000b8a94_1.f_4f4");
_Static_assert(offsetof(GenObj_t15_GenObjNest_000b8a94_1, f_530) == 0x530, "GenObj_t15_GenObjNest_000b8a94_1.f_530");
struct GenObj_t15_GenObjNest_000b8a94_2 {
    union __attribute__((packed)) {
        u8 f_0;
        u8 pad_1[4];
        u8 f_0_u8;
    };
};
_Static_assert(offsetof(GenObj_t15_GenObjNest_000b8a94_2, f_0) == 0x0, "GenObj_t15_GenObjNest_000b8a94_2.f_0");
struct GenObj_t15_arg0_bd7058 {
    u8 pad_0[4];
    GT_PTR32(GenObj_t15_GenObjNest_000b8c9c_2) f_4;
    GT_PTR32(GenObj_t15_000b8c9c_tmp) f_8;
    u32 f_c;
    u32 f_10;
    u8 pad_14[16];
    GT_PTR32(GenObj_t15_000b8c9c_tmp3) f_24;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t15_arg0_bd7058, f_4) == 0x4, "GenObj_t15_arg0_bd7058.f_4");
_Static_assert(offsetof(GenObj_t15_arg0_bd7058, f_8) == 0x8, "GenObj_t15_arg0_bd7058.f_8");
_Static_assert(offsetof(GenObj_t15_arg0_bd7058, f_c) == 0xc, "GenObj_t15_arg0_bd7058.f_c");
_Static_assert(offsetof(GenObj_t15_arg0_bd7058, f_10) == 0x10, "GenObj_t15_arg0_bd7058.f_10");
_Static_assert(offsetof(GenObj_t15_arg0_bd7058, f_24) == 0x24, "GenObj_t15_arg0_bd7058.f_24");
#endif
struct GenObj_t15_000b8c9c_tmp3 {
    u8 pad_0[8];
    s32 f_8;
    u8 pad_c[28];
    float f_28;
    u8 pad_2c[15];
    union __attribute__((packed)) {
        s8 f_3b;
        u8 f_3b_u8;
    };
};
_Static_assert(offsetof(GenObj_t15_000b8c9c_tmp3, f_8) == 0x8, "GenObj_t15_000b8c9c_tmp3.f_8");
_Static_assert(offsetof(GenObj_t15_000b8c9c_tmp3, f_28) == 0x28, "GenObj_t15_000b8c9c_tmp3.f_28");
_Static_assert(offsetof(GenObj_t15_000b8c9c_tmp3, f_3b) == 0x3b, "GenObj_t15_000b8c9c_tmp3.f_3b");
struct GenObj_t15_000b8c9c_tmp {
    u8 pad_0[1268];
    float f_4f4;
    u8 pad_4f8[150];
    s16 f_58e;
};
_Static_assert(offsetof(GenObj_t15_000b8c9c_tmp, f_4f4) == 0x4f4, "GenObj_t15_000b8c9c_tmp.f_4f4");
_Static_assert(offsetof(GenObj_t15_000b8c9c_tmp, f_58e) == 0x58e, "GenObj_t15_000b8c9c_tmp.f_58e");
struct GenObj_t15_GenObjNest_000b8c9c_2 {
    u8 pad_0[572];
    u16 f_23c;
    u8 pad_23e[104];
    u16 f_2a6;
};
_Static_assert(offsetof(GenObj_t15_GenObjNest_000b8c9c_2, f_23c) == 0x23c, "GenObj_t15_GenObjNest_000b8c9c_2.f_23c");
_Static_assert(offsetof(GenObj_t15_GenObjNest_000b8c9c_2, f_2a6) == 0x2a6, "GenObj_t15_GenObjNest_000b8c9c_2.f_2a6");
struct GenObj_t15_arg1_122478 {
    u8 pad_0[380];
    u32 f_17c;
    u8 pad_180[4];
    union __attribute__((packed)) {
        u32 f_184;
        GT_PTR32(void) f_184_ptr;
    };
    union __attribute__((packed)) {
        GT_PTR32(GenObj_t15_000b323c_tmp7) f_188;
        GT_PTR32(void) f_188_ptr1;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t15_arg1_122478, f_17c) == 0x17c, "GenObj_t15_arg1_122478.f_17c");
_Static_assert(offsetof(GenObj_t15_arg1_122478, f_184) == 0x184, "GenObj_t15_arg1_122478.f_184");
_Static_assert(offsetof(GenObj_t15_arg1_122478, f_188) == 0x188, "GenObj_t15_arg1_122478.f_188");
#endif
struct GenObj_t15_000b323c_tmp7 {
    u8 pad_0[68];
    u32 f_44;
};
_Static_assert(offsetof(GenObj_t15_000b323c_tmp7, f_44) == 0x44, "GenObj_t15_000b323c_tmp7.f_44");
struct GenObj_t15_arg0_39920e {
    GT_PTR32(GenObj_t15_000d0988_tmp2) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t15_arg0_39920e, f_0) == 0x0, "GenObj_t15_arg0_39920e.f_0");
#endif
struct GenObj_t15_arg1_39920e {
    GT_PTR32(GenObj_t15_000d0988_tmp2) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t15_arg1_39920e, f_0) == 0x0, "GenObj_t15_arg1_39920e.f_0");
#endif
struct __attribute__((packed)) GenObj_t15_000d0988_tmp2 {
    u8 pad_0[4];
    union __attribute__((packed)) {
        union {
            u16 f_4;
            u32 f_4_u32;
        };
        struct { u8 pad_alias_6_f_6[2]; union { u16 f_6; u32 f_6_u32; }; } __attribute__((packed));
    };
    u8 pad_a[26];
    union __attribute__((packed)) {
        union {
            u32 f_24;
            u8 f_24_u8;
        };
        struct { u8 pad_alias_25_f_25[1]; union { u32 f_25; u8 f_25_u8; }; } __attribute__((packed));
    };
    u8 pad_29[47];
    u8 f_58;
    u8 pad_59[8];
    u8 f_61;
};
_Static_assert(offsetof(GenObj_t15_000d0988_tmp2, f_4) == 0x4, "GenObj_t15_000d0988_tmp2.f_4");
_Static_assert(offsetof(GenObj_t15_000d0988_tmp2, f_6) == 0x6, "GenObj_t15_000d0988_tmp2.f_6");
_Static_assert(offsetof(GenObj_t15_000d0988_tmp2, f_24) == 0x24, "GenObj_t15_000d0988_tmp2.f_24");
_Static_assert(offsetof(GenObj_t15_000d0988_tmp2, f_25) == 0x25, "GenObj_t15_000d0988_tmp2.f_25");
_Static_assert(offsetof(GenObj_t15_000d0988_tmp2, f_58) == 0x58, "GenObj_t15_000d0988_tmp2.f_58");
_Static_assert(offsetof(GenObj_t15_000d0988_tmp2, f_61) == 0x61, "GenObj_t15_000d0988_tmp2.f_61");
struct GenObj_t15_GenObjNest_000d0988_1 {
    u8 pad_0[4];
    u16 f_4;
    u16 f_6;
    u8 pad_8[28];
    u8 f_24;
    u8 f_25;
};
_Static_assert(offsetof(GenObj_t15_GenObjNest_000d0988_1, f_4) == 0x4, "GenObj_t15_GenObjNest_000d0988_1.f_4");
_Static_assert(offsetof(GenObj_t15_GenObjNest_000d0988_1, f_6) == 0x6, "GenObj_t15_GenObjNest_000d0988_1.f_6");
_Static_assert(offsetof(GenObj_t15_GenObjNest_000d0988_1, f_24) == 0x24, "GenObj_t15_GenObjNest_000d0988_1.f_24");
_Static_assert(offsetof(GenObj_t15_GenObjNest_000d0988_1, f_25) == 0x25, "GenObj_t15_GenObjNest_000d0988_1.f_25");
struct GenObj_t15_GenObjNest_000d0988_2 {
    u8 pad_0[4];
    u16 f_4;
    u16 f_6;
    u16 f_8;
    u16 f_a;
    u16 f_c;
    u16 f_e;
    u8 pad_10[20];
    u8 f_24;
    u8 f_25;
    u8 pad_26[34];
    u8 f_48;
    u8 pad_49[1];
    u8 f_4a;
    u8 f_4b;
    u8 pad_4c[1];
    u8 f_4d;
    u8 f_4e;
    u8 pad_4f[1];
    u8 f_50;
    u8 pad_51[4];
    u8 f_55;
    u8 pad_56[10];
    u8 f_60;
    u8 pad_61[13];
    u8 f_6e;
    u8 f_6f;
    u8 f_70;
    u8 f_71;
    u8 f_72;
    u8 f_73;
    u8 f_74;
    u8 pad_75[1];
    u8 f_76;
    u8 f_77;
};
_Static_assert(offsetof(GenObj_t15_GenObjNest_000d0988_2, f_4) == 0x4, "GenObj_t15_GenObjNest_000d0988_2.f_4");
_Static_assert(offsetof(GenObj_t15_GenObjNest_000d0988_2, f_6) == 0x6, "GenObj_t15_GenObjNest_000d0988_2.f_6");
_Static_assert(offsetof(GenObj_t15_GenObjNest_000d0988_2, f_8) == 0x8, "GenObj_t15_GenObjNest_000d0988_2.f_8");
_Static_assert(offsetof(GenObj_t15_GenObjNest_000d0988_2, f_a) == 0xa, "GenObj_t15_GenObjNest_000d0988_2.f_a");
_Static_assert(offsetof(GenObj_t15_GenObjNest_000d0988_2, f_c) == 0xc, "GenObj_t15_GenObjNest_000d0988_2.f_c");
_Static_assert(offsetof(GenObj_t15_GenObjNest_000d0988_2, f_e) == 0xe, "GenObj_t15_GenObjNest_000d0988_2.f_e");
_Static_assert(offsetof(GenObj_t15_GenObjNest_000d0988_2, f_24) == 0x24, "GenObj_t15_GenObjNest_000d0988_2.f_24");
_Static_assert(offsetof(GenObj_t15_GenObjNest_000d0988_2, f_25) == 0x25, "GenObj_t15_GenObjNest_000d0988_2.f_25");
_Static_assert(offsetof(GenObj_t15_GenObjNest_000d0988_2, f_48) == 0x48, "GenObj_t15_GenObjNest_000d0988_2.f_48");
_Static_assert(offsetof(GenObj_t15_GenObjNest_000d0988_2, f_4a) == 0x4a, "GenObj_t15_GenObjNest_000d0988_2.f_4a");
_Static_assert(offsetof(GenObj_t15_GenObjNest_000d0988_2, f_4b) == 0x4b, "GenObj_t15_GenObjNest_000d0988_2.f_4b");
_Static_assert(offsetof(GenObj_t15_GenObjNest_000d0988_2, f_4d) == 0x4d, "GenObj_t15_GenObjNest_000d0988_2.f_4d");
_Static_assert(offsetof(GenObj_t15_GenObjNest_000d0988_2, f_4e) == 0x4e, "GenObj_t15_GenObjNest_000d0988_2.f_4e");
_Static_assert(offsetof(GenObj_t15_GenObjNest_000d0988_2, f_50) == 0x50, "GenObj_t15_GenObjNest_000d0988_2.f_50");
_Static_assert(offsetof(GenObj_t15_GenObjNest_000d0988_2, f_55) == 0x55, "GenObj_t15_GenObjNest_000d0988_2.f_55");
_Static_assert(offsetof(GenObj_t15_GenObjNest_000d0988_2, f_60) == 0x60, "GenObj_t15_GenObjNest_000d0988_2.f_60");
_Static_assert(offsetof(GenObj_t15_GenObjNest_000d0988_2, f_6e) == 0x6e, "GenObj_t15_GenObjNest_000d0988_2.f_6e");
_Static_assert(offsetof(GenObj_t15_GenObjNest_000d0988_2, f_6f) == 0x6f, "GenObj_t15_GenObjNest_000d0988_2.f_6f");
_Static_assert(offsetof(GenObj_t15_GenObjNest_000d0988_2, f_70) == 0x70, "GenObj_t15_GenObjNest_000d0988_2.f_70");
_Static_assert(offsetof(GenObj_t15_GenObjNest_000d0988_2, f_71) == 0x71, "GenObj_t15_GenObjNest_000d0988_2.f_71");
_Static_assert(offsetof(GenObj_t15_GenObjNest_000d0988_2, f_72) == 0x72, "GenObj_t15_GenObjNest_000d0988_2.f_72");
_Static_assert(offsetof(GenObj_t15_GenObjNest_000d0988_2, f_73) == 0x73, "GenObj_t15_GenObjNest_000d0988_2.f_73");
_Static_assert(offsetof(GenObj_t15_GenObjNest_000d0988_2, f_74) == 0x74, "GenObj_t15_GenObjNest_000d0988_2.f_74");
_Static_assert(offsetof(GenObj_t15_GenObjNest_000d0988_2, f_76) == 0x76, "GenObj_t15_GenObjNest_000d0988_2.f_76");
_Static_assert(offsetof(GenObj_t15_GenObjNest_000d0988_2, f_77) == 0x77, "GenObj_t15_GenObjNest_000d0988_2.f_77");
struct GenObj_t15_arg0_5ab7cb {
    u8 pad_0[304];
    GT_PTR32(GenObj_t15_000d7f0c_tmp) f_130;
    u8 pad_134[1163];
    u8 f_5bf;
    u8 pad_5c0[4];
    u32 f_5c4;
    u8 pad_5c8[120];
    GT_PTR32(GenObj_t15_000d7f0c_tmp) f_640;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t15_arg0_5ab7cb, f_130) == 0x130, "GenObj_t15_arg0_5ab7cb.f_130");
_Static_assert(offsetof(GenObj_t15_arg0_5ab7cb, f_5bf) == 0x5bf, "GenObj_t15_arg0_5ab7cb.f_5bf");
_Static_assert(offsetof(GenObj_t15_arg0_5ab7cb, f_5c4) == 0x5c4, "GenObj_t15_arg0_5ab7cb.f_5c4");
_Static_assert(offsetof(GenObj_t15_arg0_5ab7cb, f_640) == 0x640, "GenObj_t15_arg0_5ab7cb.f_640");
#endif
struct __attribute__((packed)) GenObj_t15_000d7f0c_tmp {
    u8 pad_0[19];
    union __attribute__((packed)) {
        u32 f_13;
        u8 f_13_u8;
    };
    u8 pad_17[1];
    union __attribute__((packed)) {
        union {
            u32 f_18;
            u8 f_18_u8;
        };
        struct { u8 pad_alias_19_f_19[1]; union { s8 f_19; u32 f_19_u32; }; } __attribute__((packed));
        struct { u8 pad_alias_1a_f_1a[2]; s8 f_1a; } __attribute__((packed));
    };
    u8 pad_1d[11];
    union __attribute__((packed)) {
        union {
            s64 f_28;
            u32 f_28_u32;
        };
        struct { u8 pad_alias_2c_f_2c[4]; u32 f_2c; } __attribute__((packed));
    };
};
_Static_assert(offsetof(GenObj_t15_000d7f0c_tmp, f_13) == 0x13, "GenObj_t15_000d7f0c_tmp.f_13");
_Static_assert(offsetof(GenObj_t15_000d7f0c_tmp, f_18) == 0x18, "GenObj_t15_000d7f0c_tmp.f_18");
_Static_assert(offsetof(GenObj_t15_000d7f0c_tmp, f_19) == 0x19, "GenObj_t15_000d7f0c_tmp.f_19");
_Static_assert(offsetof(GenObj_t15_000d7f0c_tmp, f_1a) == 0x1a, "GenObj_t15_000d7f0c_tmp.f_1a");
_Static_assert(offsetof(GenObj_t15_000d7f0c_tmp, f_28) == 0x28, "GenObj_t15_000d7f0c_tmp.f_28");
_Static_assert(offsetof(GenObj_t15_000d7f0c_tmp, f_2c) == 0x2c, "GenObj_t15_000d7f0c_tmp.f_2c");
struct GenObj_t15_GenObjNest_000d7f0c_1 {
    u8 pad_0[19];
    u8 f_13;
    u8 pad_14[4];
    u8 f_18;
    u8 f_19;
    u8 f_1a;
};
_Static_assert(offsetof(GenObj_t15_GenObjNest_000d7f0c_1, f_13) == 0x13, "GenObj_t15_GenObjNest_000d7f0c_1.f_13");
_Static_assert(offsetof(GenObj_t15_GenObjNest_000d7f0c_1, f_18) == 0x18, "GenObj_t15_GenObjNest_000d7f0c_1.f_18");
_Static_assert(offsetof(GenObj_t15_GenObjNest_000d7f0c_1, f_19) == 0x19, "GenObj_t15_GenObjNest_000d7f0c_1.f_19");
_Static_assert(offsetof(GenObj_t15_GenObjNest_000d7f0c_1, f_1a) == 0x1a, "GenObj_t15_GenObjNest_000d7f0c_1.f_1a");
struct GenObj_t15_arg0_a2445f {
    u8 pad_0[4];
    union __attribute__((packed)) {
        s32 f_4;
        u32 f_4_u32;
    };
    union __attribute__((packed)) {
        s32 f_8;
        u32 f_8_u32;
    };
    union __attribute__((packed)) {
        s32 f_c;
        u32 f_c_u32;
    };
    union __attribute__((packed)) {
        s32 f_10;
        u32 f_10_u32;
    };
    union __attribute__((packed)) {
        s32 f_14;
        u32 f_14_u32;
    };
    union __attribute__((packed)) {
        s32 f_18;
        u32 f_18_u32;
    };
    union __attribute__((packed)) {
        s32 f_1c;
        u32 f_1c_u32;
    };
    u8 pad_20[4];
    u8 f_24;
    u8 pad_25[167];
    GT_PTR32(GenObj_t15_000ec5bc_ptr2) f_cc;
    u8 pad_d0[4];
    union __attribute__((packed)) {
        u32 f_d4;
        GT_PTR32(void) f_d4_ptr;
    };
    u8 pad_d8[4];
    union __attribute__((packed)) {
        u32 f_dc;
        GT_PTR32(void) f_dc_ptr;
    };
    u8 pad_e0[4];
    union __attribute__((packed)) {
        u32 f_e4;
        GT_PTR32(void) f_e4_ptr;
    };
    union __attribute__((packed)) {
        s32 f_e8;
        u32 f_e8_u32;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t15_arg0_a2445f, f_4) == 0x4, "GenObj_t15_arg0_a2445f.f_4");
_Static_assert(offsetof(GenObj_t15_arg0_a2445f, f_8) == 0x8, "GenObj_t15_arg0_a2445f.f_8");
_Static_assert(offsetof(GenObj_t15_arg0_a2445f, f_c) == 0xc, "GenObj_t15_arg0_a2445f.f_c");
_Static_assert(offsetof(GenObj_t15_arg0_a2445f, f_10) == 0x10, "GenObj_t15_arg0_a2445f.f_10");
_Static_assert(offsetof(GenObj_t15_arg0_a2445f, f_14) == 0x14, "GenObj_t15_arg0_a2445f.f_14");
_Static_assert(offsetof(GenObj_t15_arg0_a2445f, f_18) == 0x18, "GenObj_t15_arg0_a2445f.f_18");
_Static_assert(offsetof(GenObj_t15_arg0_a2445f, f_1c) == 0x1c, "GenObj_t15_arg0_a2445f.f_1c");
_Static_assert(offsetof(GenObj_t15_arg0_a2445f, f_24) == 0x24, "GenObj_t15_arg0_a2445f.f_24");
_Static_assert(offsetof(GenObj_t15_arg0_a2445f, f_cc) == 0xcc, "GenObj_t15_arg0_a2445f.f_cc");
_Static_assert(offsetof(GenObj_t15_arg0_a2445f, f_d4) == 0xd4, "GenObj_t15_arg0_a2445f.f_d4");
_Static_assert(offsetof(GenObj_t15_arg0_a2445f, f_dc) == 0xdc, "GenObj_t15_arg0_a2445f.f_dc");
_Static_assert(offsetof(GenObj_t15_arg0_a2445f, f_e4) == 0xe4, "GenObj_t15_arg0_a2445f.f_e4");
_Static_assert(offsetof(GenObj_t15_arg0_a2445f, f_e8) == 0xe8, "GenObj_t15_arg0_a2445f.f_e8");
#endif
struct GenObj_t15_000ec5bc_ptr2 {
    union __attribute__((packed)) {
        GT_PTR32(GenObj_t15_000ec5bc_ptr3) f_0;
        u32 f_0_u32;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t15_000ec5bc_ptr2, f_0) == 0x0, "GenObj_t15_000ec5bc_ptr2.f_0");
#endif
struct GenObj_t15_000ec5bc_ptr3 {
    u32 f_0;
    u32 f_4;
};
_Static_assert(offsetof(GenObj_t15_000ec5bc_ptr3, f_0) == 0x0, "GenObj_t15_000ec5bc_ptr3.f_0");
_Static_assert(offsetof(GenObj_t15_000ec5bc_ptr3, f_4) == 0x4, "GenObj_t15_000ec5bc_ptr3.f_4");
struct GenObj_t15_GenObjNest_000ec5bc_1 {
    u32 f_0;
};
_Static_assert(offsetof(GenObj_t15_GenObjNest_000ec5bc_1, f_0) == 0x0, "GenObj_t15_GenObjNest_000ec5bc_1.f_0");
extern float r2_fn_000d74a8(void *object, u32 value2_word);
extern float r2_fn_000b8b80(float fvalue, void *object2, u32 value3);
extern float r2_fn_00346bec(void *object, void *object2);
extern float r2_fn_00346bcc(void *object, void *object2);
extern float r2_fn_00346708(void *object);
extern s32 r2_fn_000d9984(void *object, s32 value2);
extern s32 r2_fn_000e2f94(void *object, u32 value2);
extern s32 r2_fn_000e0b80(void *object, u32 value2);
extern s32 r2_fn_a_000ed3a4(void *object, void *object2, u32 value3, s32 value4);
extern s32 r2_fn_000ed3a4(u32, void *, u32, s32);
extern s8 r2_fn_b_000e45e8(void);
extern void r2_fn_000e0380(void *object);
extern u32 r2_fn_000b89a8(void *object);
extern u32 r2_fn_a_000e0aa8(void *object);
extern u32 r2_fn_000e012c(u32 value_word);
extern u32 r2_fn_000d8858(void *object, u32 value2);
extern u32 r2_fn_000cc6a4(void);
extern void r2_fn_000b75a0(void *object);
extern u32 r2_fn_000e0a30(void *object);
extern u32 r2_fn_b_000d72c8(void *object, u32 value2);
extern u32 r2_fn_000d3158(void *object, u32 value2_word);
extern u32 r2_fn_000d6170(void *object, s32 value2);
extern u64 r2_fn_000e08e8(void *object);
extern u8 r2_fn_0033053c(void *object);
extern void * r2_fn_000e08a4(void *object);
extern void * r2_fn_000d38ec(void *object, s32 value2, s32 value3);
extern void * r2_fn_a_000d6160(void *object);
extern void * r2_fn_p_000b1d38(void *a, void *b);
extern void * r2_fn_a_000b1d38(void *object, s32 value2);
extern void * r2_fn_000d63ec(void *object);
extern void * r2_fn_b_000d60bc(void *object);
extern void r2_fn_000e2b84(void *object);
extern void r2_fn_000b8000(float fvalue, void *object2);
extern void r2_fn_000e2b0c(void *object);
extern void r2_fn_a_003ada00(void *object, s32 value2, u32 value3, u32 value4, void *object5);
extern void r2_fn_000e5838(void *object, s32 value2, s32 value3);
extern void r2_fn_000e0c28(void *object, u32 value2, u32 value3, u32 value4, u32 value5, void *object6);
extern void r2_fn_000d1d54(void *object, u16 *object2, u16 *object3, u16 *object4);
extern void r2_fn_000e2864(void *object, s32 value2);
extern void r2_fn_000e28f8(void *object, s32 value2);
extern void r2_fn_000e1148(s32 *object, u32 value2, void *object3);
extern void r2_fn_a_003ad91c(void *object, u32 value2, s32 value3, u32 value4, void *object5);
extern void r2_fn_000b8a5c(void *object);
extern void r2_fn_b_00346c30(void *object, void *object2, void *object3);
extern void r2_fn_000ed87c(u32 value, void *object2, s32 value3);
extern void r2_fn_000e298c(s32 *object, void *object2);
extern void r2_fn_c_003ada00(void *object, u32 value2, void *object3, u32 value4, void *object5);
extern void r2_fn_000ce674(void *object, void *object2);
extern void r2_fn_000e2a14(s32 *object, s32 value2);
extern void r2_fn_000b1d38(void);

typedef struct GenObj_t14_arg0_8ac362 GenObj_t14_arg0_8ac362;
typedef struct GenObj_t14_arg1_31e67e GenObj_t14_arg1_31e67e;
typedef struct GenObj_t14_000ec24c_ptr GenObj_t14_000ec24c_ptr;
typedef struct GenObj_t14_000ec24c_ptr2 GenObj_t14_000ec24c_ptr2;
typedef struct GenObj_t14_GenObjNest_000ec24c_1 GenObj_t14_GenObjNest_000ec24c_1;
typedef struct GenObj_t14_arg2_0e669a GenObj_t14_arg2_0e669a;
typedef struct GenObj_t14_000eef90_ptr3 GenObj_t14_000eef90_ptr3;
typedef struct GenObj_t14_arg1_c76783 GenObj_t14_arg1_c76783;
typedef struct GenObj_t14_arg1_99836e GenObj_t14_arg1_99836e;
typedef struct GenObj_t14_arg0_99836e GenObj_t14_arg0_99836e;
typedef struct GenObj_t14_000b2e08_fval GenObj_t14_000b2e08_fval;
typedef struct GenObj_t14_arg2_6be036 GenObj_t14_arg2_6be036;
typedef struct GenObj_t14_arg1_bcf820 GenObj_t14_arg1_bcf820;
typedef struct GenObj_t14_000b8000_tmp GenObj_t14_000b8000_tmp;
typedef struct GenObj_t14_GenObjNest_000b8000_1 GenObj_t14_GenObjNest_000b8000_1;
typedef struct GenObj_t14_GenObjNest_000b8000_2 GenObj_t14_GenObjNest_000b8000_2;
typedef struct GenObj_t14_arg0_29cd3d GenObj_t14_arg0_29cd3d;
typedef struct GenObj_t14_000c0bb0_tmp2 GenObj_t14_000c0bb0_tmp2;
typedef struct GenObj_t14_GenObjNest_000c0bb0_1 GenObj_t14_GenObjNest_000c0bb0_1;
typedef struct GenObj_t14_arg0_3a417b GenObj_t14_arg0_3a417b;
typedef struct GenObj_t14_000dca58_tmp GenObj_t14_000dca58_tmp;
typedef struct GenObj_t14_000dca58_tmp3 GenObj_t14_000dca58_tmp3;
typedef struct GenObj_t14_arg0_bcaa53 GenObj_t14_arg0_bcaa53;
typedef struct GenObj_t14_000e4394_ptr2 GenObj_t14_000e4394_ptr2;
typedef struct GenObj_t14_000e4394_ptr GenObj_t14_000e4394_ptr;
typedef struct GenObj_t14_GenObjNest_000e4394_1 GenObj_t14_GenObjNest_000e4394_1;
typedef struct GenObj_t14_arg0_5c6b12 GenObj_t14_arg0_5c6b12;
typedef struct GenObj_t14_000d1ed0_tmp GenObj_t14_000d1ed0_tmp;
typedef struct GenObj_t14_GenObjNest_000d1ed0_1 GenObj_t14_GenObjNest_000d1ed0_1;
typedef struct GenObj_t14_arg1_621fe1 GenObj_t14_arg1_621fe1;
typedef struct GenObj_t14_arg0_fc5cb8 GenObj_t14_arg0_fc5cb8;
typedef struct GenObj_t14_arg0_2ec340 GenObj_t14_arg0_2ec340;
typedef struct GenObj_t14_000d1028_ptr GenObj_t14_000d1028_ptr;
typedef struct GenObj_t14_arg1_dcc0bc GenObj_t14_arg1_dcc0bc;
typedef struct GenObj_t14_000ef140_tmp2 GenObj_t14_000ef140_tmp2;
typedef struct GenObj_t14_arg0_dcc0bc GenObj_t14_arg0_dcc0bc;
typedef struct GenObj_t14_arg0_c5bb50 GenObj_t14_arg0_c5bb50;
typedef struct GenObj_t14_arg0_d57e98 GenObj_t14_arg0_d57e98;
typedef struct GenObj_t14_000ead18_ptr GenObj_t14_000ead18_ptr;
typedef struct GenObj_t14_arg0_a6681d GenObj_t14_arg0_a6681d;
typedef struct GenObj_t14_000eadd8_ptr GenObj_t14_000eadd8_ptr;
typedef struct GenObj_t14_arg0_d3fe8f GenObj_t14_arg0_d3fe8f;
typedef struct GenObj_t14_000eb344_ptr GenObj_t14_000eb344_ptr;
typedef struct GenObj_t14_arg0_c543c4 GenObj_t14_arg0_c543c4;
typedef struct GenObj_t14_arg0_005ba1 GenObj_t14_arg0_005ba1;
typedef struct GenObj_t14_000bb82c_tmp4 GenObj_t14_000bb82c_tmp4;
typedef struct GenObj_t14_000bb82c_tmp GenObj_t14_000bb82c_tmp;
typedef struct GenObj_t14_GenObjNest_000bb82c_1 GenObj_t14_GenObjNest_000bb82c_1;
typedef struct GenFrame_000ce594 GenFrame_000ce594;
typedef struct GenFrame_000b2e08 GenFrame_000b2e08;
typedef struct GenFrame_000aafd4 GenFrame_000aafd4;
typedef struct GenFrame_000ef140 GenFrame_000ef140;
typedef struct GenFrame_000bb82c GenFrame_000bb82c;
struct GenFrame_000ce594 {
    u32 f_40;
    u32 f_3c;
    u32 f_38;
    u32 f_34;
    u32 f_30;
    u32 f_2c;
};
_Static_assert(offsetof(GenFrame_000ce594, f_40) == 0x0, "GenFrame_000ce594.f_40");
_Static_assert(offsetof(GenFrame_000ce594, f_3c) == 0x4, "GenFrame_000ce594.f_3c");
_Static_assert(offsetof(GenFrame_000ce594, f_38) == 0x8, "GenFrame_000ce594.f_38");
_Static_assert(offsetof(GenFrame_000ce594, f_34) == 0xc, "GenFrame_000ce594.f_34");
_Static_assert(offsetof(GenFrame_000ce594, f_30) == 0x10, "GenFrame_000ce594.f_30");
_Static_assert(offsetof(GenFrame_000ce594, f_2c) == 0x14, "GenFrame_000ce594.f_2c");
struct GenFrame_000b2e08 {
    u8 f_30;
    u8 f_2f;
    u16 f_2e;
    u8 f_2c;
    u8 f_2b;
    u16 f_2a;
    float f_28;
    float f_24;
} __attribute__((packed));
_Static_assert(offsetof(GenFrame_000b2e08, f_30) == 0x0, "GenFrame_000b2e08.f_30");
_Static_assert(offsetof(GenFrame_000b2e08, f_2f) == 0x1, "GenFrame_000b2e08.f_2f");
_Static_assert(offsetof(GenFrame_000b2e08, f_2e) == 0x2, "GenFrame_000b2e08.f_2e");
_Static_assert(offsetof(GenFrame_000b2e08, f_2c) == 0x4, "GenFrame_000b2e08.f_2c");
_Static_assert(offsetof(GenFrame_000b2e08, f_2b) == 0x5, "GenFrame_000b2e08.f_2b");
_Static_assert(offsetof(GenFrame_000b2e08, f_2a) == 0x6, "GenFrame_000b2e08.f_2a");
_Static_assert(offsetof(GenFrame_000b2e08, f_28) == 0x8, "GenFrame_000b2e08.f_28");
_Static_assert(offsetof(GenFrame_000b2e08, f_24) == 0xc, "GenFrame_000b2e08.f_24");
struct GenFrame_000aafd4 {
    float f_60;
    float f_5c;
    float f_58;
    u8 f_54[4];
    u32 f_50;
    u8 pad_14[4];
    u8 f_48;
    u8 pad_19[3];
    u8 f_44;
    u8 pad_1d[3];
    u32 f_40;
    u32 f_3c;
    u32 f_38;
    u32 f_34;
    u32 f_30;
    u32 f_2c;
    u8 pad_38[4];
    u32 f_24;
    u32 f_20;
    u8 pad_end[12];
};
_Static_assert(offsetof(GenFrame_000aafd4, f_60) == 0x0, "GenFrame_000aafd4.f_60");
_Static_assert(offsetof(GenFrame_000aafd4, f_5c) == 0x4, "GenFrame_000aafd4.f_5c");
_Static_assert(offsetof(GenFrame_000aafd4, f_58) == 0x8, "GenFrame_000aafd4.f_58");
_Static_assert(offsetof(GenFrame_000aafd4, f_54) == 0xc, "GenFrame_000aafd4.f_54");
_Static_assert(offsetof(GenFrame_000aafd4, f_50) == 0x10, "GenFrame_000aafd4.f_50");
_Static_assert(offsetof(GenFrame_000aafd4, f_48) == 0x18, "GenFrame_000aafd4.f_48");
_Static_assert(offsetof(GenFrame_000aafd4, f_44) == 0x1c, "GenFrame_000aafd4.f_44");
_Static_assert(offsetof(GenFrame_000aafd4, f_40) == 0x20, "GenFrame_000aafd4.f_40");
_Static_assert(offsetof(GenFrame_000aafd4, f_3c) == 0x24, "GenFrame_000aafd4.f_3c");
_Static_assert(offsetof(GenFrame_000aafd4, f_38) == 0x28, "GenFrame_000aafd4.f_38");
_Static_assert(offsetof(GenFrame_000aafd4, f_34) == 0x2c, "GenFrame_000aafd4.f_34");
_Static_assert(offsetof(GenFrame_000aafd4, f_30) == 0x30, "GenFrame_000aafd4.f_30");
_Static_assert(offsetof(GenFrame_000aafd4, f_2c) == 0x34, "GenFrame_000aafd4.f_2c");
_Static_assert(offsetof(GenFrame_000aafd4, f_24) == 0x3c, "GenFrame_000aafd4.f_24");
_Static_assert(offsetof(GenFrame_000aafd4, f_20) == 0x40, "GenFrame_000aafd4.f_20");
struct GenFrame_000ef140 {
    float f_60;
    float f_5c;
    float f_58;
    float f_54;
    float f_50;
    float f_4c;
    float f_48;
    float f_44;
    float f_40;
    float f_3c;
    float f_38;
    float f_34;
    float f_30;
    float f_2c;
    u8 pad_end[8];
};
_Static_assert(offsetof(GenFrame_000ef140, f_60) == 0x0, "GenFrame_000ef140.f_60");
_Static_assert(offsetof(GenFrame_000ef140, f_5c) == 0x4, "GenFrame_000ef140.f_5c");
_Static_assert(offsetof(GenFrame_000ef140, f_58) == 0x8, "GenFrame_000ef140.f_58");
_Static_assert(offsetof(GenFrame_000ef140, f_54) == 0xc, "GenFrame_000ef140.f_54");
_Static_assert(offsetof(GenFrame_000ef140, f_50) == 0x10, "GenFrame_000ef140.f_50");
_Static_assert(offsetof(GenFrame_000ef140, f_4c) == 0x14, "GenFrame_000ef140.f_4c");
_Static_assert(offsetof(GenFrame_000ef140, f_48) == 0x18, "GenFrame_000ef140.f_48");
_Static_assert(offsetof(GenFrame_000ef140, f_44) == 0x1c, "GenFrame_000ef140.f_44");
_Static_assert(offsetof(GenFrame_000ef140, f_40) == 0x20, "GenFrame_000ef140.f_40");
_Static_assert(offsetof(GenFrame_000ef140, f_3c) == 0x24, "GenFrame_000ef140.f_3c");
_Static_assert(offsetof(GenFrame_000ef140, f_38) == 0x28, "GenFrame_000ef140.f_38");
_Static_assert(offsetof(GenFrame_000ef140, f_34) == 0x2c, "GenFrame_000ef140.f_34");
_Static_assert(offsetof(GenFrame_000ef140, f_30) == 0x30, "GenFrame_000ef140.f_30");
_Static_assert(offsetof(GenFrame_000ef140, f_2c) == 0x34, "GenFrame_000ef140.f_2c");
struct GenFrame_000bb82c {
    s32 f_40[4];
} __attribute__((aligned(16)));
_Static_assert(offsetof(GenFrame_000bb82c, f_40) == 0x0, "GenFrame_000bb82c.f_40");
struct GenObj_t14_arg0_8ac362 {
    u8 pad_0[4];
    union __attribute__((packed)) {
        s32 f_4;
        u32 f_4_u32;
    };
    union __attribute__((packed)) {
        s32 f_8;
        u32 f_8_u32;
    };
    union __attribute__((packed)) {
        s32 f_c;
        u32 f_c_u32;
    };
    union __attribute__((packed)) {
        s32 f_10;
        u32 f_10_u32;
    };
    union __attribute__((packed)) {
        s32 f_14;
        u32 f_14_u32;
    };
    union __attribute__((packed)) {
        s32 f_18;
        u32 f_18_u32;
    };
    union __attribute__((packed)) {
        s32 f_1c;
        u32 f_1c_u32;
    };
    u8 pad_20[4];
    u8 f_24;
    u8 pad_25[167];
    GT_PTR32(GenObj_t14_000ec24c_ptr) f_cc;
    u8 pad_d0[4];
    union __attribute__((packed)) {
        u32 f_d4;
        GT_PTR32(void) f_d4_ptr;
    };
    u8 pad_d8[16];
    union __attribute__((packed)) {
        s32 f_e8;
        u32 f_e8_u32;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t14_arg0_8ac362, f_4) == 0x4, "GenObj_t14_arg0_8ac362.f_4");
_Static_assert(offsetof(GenObj_t14_arg0_8ac362, f_8) == 0x8, "GenObj_t14_arg0_8ac362.f_8");
_Static_assert(offsetof(GenObj_t14_arg0_8ac362, f_c) == 0xc, "GenObj_t14_arg0_8ac362.f_c");
_Static_assert(offsetof(GenObj_t14_arg0_8ac362, f_10) == 0x10, "GenObj_t14_arg0_8ac362.f_10");
_Static_assert(offsetof(GenObj_t14_arg0_8ac362, f_14) == 0x14, "GenObj_t14_arg0_8ac362.f_14");
_Static_assert(offsetof(GenObj_t14_arg0_8ac362, f_18) == 0x18, "GenObj_t14_arg0_8ac362.f_18");
_Static_assert(offsetof(GenObj_t14_arg0_8ac362, f_1c) == 0x1c, "GenObj_t14_arg0_8ac362.f_1c");
_Static_assert(offsetof(GenObj_t14_arg0_8ac362, f_24) == 0x24, "GenObj_t14_arg0_8ac362.f_24");
_Static_assert(offsetof(GenObj_t14_arg0_8ac362, f_cc) == 0xcc, "GenObj_t14_arg0_8ac362.f_cc");
_Static_assert(offsetof(GenObj_t14_arg0_8ac362, f_d4) == 0xd4, "GenObj_t14_arg0_8ac362.f_d4");
_Static_assert(offsetof(GenObj_t14_arg0_8ac362, f_e8) == 0xe8, "GenObj_t14_arg0_8ac362.f_e8");
#endif
struct GenObj_t14_arg1_31e67e {
    s32 f_0;
    s32 f_4;
};
_Static_assert(offsetof(GenObj_t14_arg1_31e67e, f_0) == 0x0, "GenObj_t14_arg1_31e67e.f_0");
_Static_assert(offsetof(GenObj_t14_arg1_31e67e, f_4) == 0x4, "GenObj_t14_arg1_31e67e.f_4");
struct GenObj_t14_000ec24c_ptr {
    union __attribute__((packed)) {
        GT_PTR32(GenObj_t14_000ec24c_ptr2) f_0;
        u32 f_0_u32;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t14_000ec24c_ptr, f_0) == 0x0, "GenObj_t14_000ec24c_ptr.f_0");
#endif
struct GenObj_t14_000ec24c_ptr2 {
    u32 f_0;
    u32 f_4;
};
_Static_assert(offsetof(GenObj_t14_000ec24c_ptr2, f_0) == 0x0, "GenObj_t14_000ec24c_ptr2.f_0");
_Static_assert(offsetof(GenObj_t14_000ec24c_ptr2, f_4) == 0x4, "GenObj_t14_000ec24c_ptr2.f_4");
struct GenObj_t14_GenObjNest_000ec24c_1 {
    u32 f_0;
};
_Static_assert(offsetof(GenObj_t14_GenObjNest_000ec24c_1, f_0) == 0x0, "GenObj_t14_GenObjNest_000ec24c_1.f_0");
struct GenObj_t14_arg2_0e669a {
    float f_0;
    float f_4;
};
_Static_assert(offsetof(GenObj_t14_arg2_0e669a, f_0) == 0x0, "GenObj_t14_arg2_0e669a.f_0");
_Static_assert(offsetof(GenObj_t14_arg2_0e669a, f_4) == 0x4, "GenObj_t14_arg2_0e669a.f_4");
struct GenObj_t14_000eef90_ptr3 {
    float f_0;
    float f_4;
    u32 f_8;
    float f_c;
    float f_10;
    u32 f_14;
};
_Static_assert(offsetof(GenObj_t14_000eef90_ptr3, f_0) == 0x0, "GenObj_t14_000eef90_ptr3.f_0");
_Static_assert(offsetof(GenObj_t14_000eef90_ptr3, f_4) == 0x4, "GenObj_t14_000eef90_ptr3.f_4");
_Static_assert(offsetof(GenObj_t14_000eef90_ptr3, f_8) == 0x8, "GenObj_t14_000eef90_ptr3.f_8");
_Static_assert(offsetof(GenObj_t14_000eef90_ptr3, f_c) == 0xc, "GenObj_t14_000eef90_ptr3.f_c");
_Static_assert(offsetof(GenObj_t14_000eef90_ptr3, f_10) == 0x10, "GenObj_t14_000eef90_ptr3.f_10");
_Static_assert(offsetof(GenObj_t14_000eef90_ptr3, f_14) == 0x14, "GenObj_t14_000eef90_ptr3.f_14");
struct GenObj_t14_arg1_c76783 {
    float f_0;
    float f_4;
    float f_8;
};
_Static_assert(offsetof(GenObj_t14_arg1_c76783, f_0) == 0x0, "GenObj_t14_arg1_c76783.f_0");
_Static_assert(offsetof(GenObj_t14_arg1_c76783, f_4) == 0x4, "GenObj_t14_arg1_c76783.f_4");
_Static_assert(offsetof(GenObj_t14_arg1_c76783, f_8) == 0x8, "GenObj_t14_arg1_c76783.f_8");
struct GenObj_t14_arg1_99836e {
    u8 f_0;
    u8 f_1;
    u16 f_2;
};
_Static_assert(offsetof(GenObj_t14_arg1_99836e, f_0) == 0x0, "GenObj_t14_arg1_99836e.f_0");
_Static_assert(offsetof(GenObj_t14_arg1_99836e, f_1) == 0x1, "GenObj_t14_arg1_99836e.f_1");
_Static_assert(offsetof(GenObj_t14_arg1_99836e, f_2) == 0x2, "GenObj_t14_arg1_99836e.f_2");
struct GenObj_t14_arg0_99836e {
    u8 f_0;
    u8 f_1;
    u16 f_2;
};
_Static_assert(offsetof(GenObj_t14_arg0_99836e, f_0) == 0x0, "GenObj_t14_arg0_99836e.f_0");
_Static_assert(offsetof(GenObj_t14_arg0_99836e, f_1) == 0x1, "GenObj_t14_arg0_99836e.f_1");
_Static_assert(offsetof(GenObj_t14_arg0_99836e, f_2) == 0x2, "GenObj_t14_arg0_99836e.f_2");
struct GenObj_t14_000b2e08_fval {
    float f_0;
    float f_4;
};
_Static_assert(offsetof(GenObj_t14_000b2e08_fval, f_0) == 0x0, "GenObj_t14_000b2e08_fval.f_0");
_Static_assert(offsetof(GenObj_t14_000b2e08_fval, f_4) == 0x4, "GenObj_t14_000b2e08_fval.f_4");
struct GenObj_t14_arg2_6be036 {
    u8 pad_0[128];
    float f_80;
    float f_84;
};
_Static_assert(offsetof(GenObj_t14_arg2_6be036, f_80) == 0x80, "GenObj_t14_arg2_6be036.f_80");
_Static_assert(offsetof(GenObj_t14_arg2_6be036, f_84) == 0x84, "GenObj_t14_arg2_6be036.f_84");
struct GenObj_t14_arg1_bcf820 {
    u8 pad_0[8];
    GT_PTR32(GenObj_t14_GenObjNest_000b8000_1) f_8;
    u8 pad_c[12];
    GT_PTR32(GenObj_t14_GenObjNest_000b8000_2) f_18;
    u8 pad_1c[8];
    GT_PTR32(GenObj_t14_000b8000_tmp) f_24;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t14_arg1_bcf820, f_8) == 0x8, "GenObj_t14_arg1_bcf820.f_8");
_Static_assert(offsetof(GenObj_t14_arg1_bcf820, f_18) == 0x18, "GenObj_t14_arg1_bcf820.f_18");
_Static_assert(offsetof(GenObj_t14_arg1_bcf820, f_24) == 0x24, "GenObj_t14_arg1_bcf820.f_24");
#endif
struct GenObj_t14_000b8000_tmp {
    u8 pad_0[4];
    float f_4;
    u8 pad_8[28];
    float f_24;
    u8 pad_28[12];
    float f_34;
};
_Static_assert(offsetof(GenObj_t14_000b8000_tmp, f_4) == 0x4, "GenObj_t14_000b8000_tmp.f_4");
_Static_assert(offsetof(GenObj_t14_000b8000_tmp, f_24) == 0x24, "GenObj_t14_000b8000_tmp.f_24");
_Static_assert(offsetof(GenObj_t14_000b8000_tmp, f_34) == 0x34, "GenObj_t14_000b8000_tmp.f_34");
struct GenObj_t14_GenObjNest_000b8000_1 {
    u8 pad_0[1268];
    float f_4f4;
};
_Static_assert(offsetof(GenObj_t14_GenObjNest_000b8000_1, f_4f4) == 0x4f4, "GenObj_t14_GenObjNest_000b8000_1.f_4f4");
struct GenObj_t14_GenObjNest_000b8000_2 {
    u8 pad_0[52];
    float f_34;
};
_Static_assert(offsetof(GenObj_t14_GenObjNest_000b8000_2, f_34) == 0x34, "GenObj_t14_GenObjNest_000b8000_2.f_34");
struct GenObj_t14_arg0_29cd3d {
    u8 pad_0[8];
    GT_PTR32(GenObj_t14_GenObjNest_000c0bb0_1) f_8;
    u8 pad_c[24];
    GT_PTR32(GenObj_t14_000c0bb0_tmp2) f_24;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t14_arg0_29cd3d, f_8) == 0x8, "GenObj_t14_arg0_29cd3d.f_8");
_Static_assert(offsetof(GenObj_t14_arg0_29cd3d, f_24) == 0x24, "GenObj_t14_arg0_29cd3d.f_24");
#endif
struct GenObj_t14_000c0bb0_tmp2 {
    u8 pad_0[15];
    s8 f_f;
    u8 pad_10[56];
    u16 f_48;
    u8 pad_4a[35];
    s8 f_6d;
};
_Static_assert(offsetof(GenObj_t14_000c0bb0_tmp2, f_f) == 0xf, "GenObj_t14_000c0bb0_tmp2.f_f");
_Static_assert(offsetof(GenObj_t14_000c0bb0_tmp2, f_48) == 0x48, "GenObj_t14_000c0bb0_tmp2.f_48");
_Static_assert(offsetof(GenObj_t14_000c0bb0_tmp2, f_6d) == 0x6d, "GenObj_t14_000c0bb0_tmp2.f_6d");
struct GenObj_t14_GenObjNest_000c0bb0_1 {
    u8 pad_0[16];
    float f_10;
    float f_14;
};
_Static_assert(offsetof(GenObj_t14_GenObjNest_000c0bb0_1, f_10) == 0x10, "GenObj_t14_GenObjNest_000c0bb0_1.f_10");
_Static_assert(offsetof(GenObj_t14_GenObjNest_000c0bb0_1, f_14) == 0x14, "GenObj_t14_GenObjNest_000c0bb0_1.f_14");
struct GenObj_t14_arg0_3a417b {
    u8 pad_0[20];
    union __attribute__((packed)) {
        u32 f_14;
        GT_PTR32(void) f_14_ptr;
    };
    u8 pad_18[1464];
    union __attribute__((packed)) {
        s32 f_5d0;
        u32 f_5d0_u32;
    };
    union __attribute__((packed)) {
        s32 f_5d4;
        u32 f_5d4_u32;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t14_arg0_3a417b, f_14) == 0x14, "GenObj_t14_arg0_3a417b.f_14");
_Static_assert(offsetof(GenObj_t14_arg0_3a417b, f_5d0) == 0x5d0, "GenObj_t14_arg0_3a417b.f_5d0");
_Static_assert(offsetof(GenObj_t14_arg0_3a417b, f_5d4) == 0x5d4, "GenObj_t14_arg0_3a417b.f_5d4");
#endif
struct GenObj_t14_000dca58_tmp {
    u8 pad_0[16];
    union __attribute__((packed)) {
        s32 f_10;
        GT_PTR32(void) f_10_ptr;
    };
    GT_PTR32(GenObj_t14_000dca58_tmp3) f_14;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t14_000dca58_tmp, f_10) == 0x10, "GenObj_t14_000dca58_tmp.f_10");
_Static_assert(offsetof(GenObj_t14_000dca58_tmp, f_14) == 0x14, "GenObj_t14_000dca58_tmp.f_14");
#endif
struct GenObj_t14_000dca58_tmp3 {
    u8 pad_0[4];
    u32 f_4;
    s32 f_8;
    s32 f_c;
};
_Static_assert(offsetof(GenObj_t14_000dca58_tmp3, f_4) == 0x4, "GenObj_t14_000dca58_tmp3.f_4");
_Static_assert(offsetof(GenObj_t14_000dca58_tmp3, f_8) == 0x8, "GenObj_t14_000dca58_tmp3.f_8");
_Static_assert(offsetof(GenObj_t14_000dca58_tmp3, f_c) == 0xc, "GenObj_t14_000dca58_tmp3.f_c");
struct GenObj_t14_arg0_bcaa53 {
    u8 pad_0[4];
    union __attribute__((packed)) {
        s32 f_4;
        u32 f_4_u32;
    };
    u8 pad_8[732];
    GT_PTR32(GenObj_t14_000e4394_ptr2) f_2e4;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t14_arg0_bcaa53, f_4) == 0x4, "GenObj_t14_arg0_bcaa53.f_4");
_Static_assert(offsetof(GenObj_t14_arg0_bcaa53, f_2e4) == 0x2e4, "GenObj_t14_arg0_bcaa53.f_2e4");
#endif
struct __attribute__((packed)) GenObj_t14_000e4394_ptr2 {
    s8 f_0;
    u8 pad_1[19];
    s32 f_14;
    u8 pad_18[31];
    s8 f_37;
    u8 pad_38[7];
    union __attribute__((packed)) {
        s8 f_3f;
        u32 f_3f_u32;
    };
};
_Static_assert(offsetof(GenObj_t14_000e4394_ptr2, f_0) == 0x0, "GenObj_t14_000e4394_ptr2.f_0");
_Static_assert(offsetof(GenObj_t14_000e4394_ptr2, f_14) == 0x14, "GenObj_t14_000e4394_ptr2.f_14");
_Static_assert(offsetof(GenObj_t14_000e4394_ptr2, f_37) == 0x37, "GenObj_t14_000e4394_ptr2.f_37");
_Static_assert(offsetof(GenObj_t14_000e4394_ptr2, f_3f) == 0x3f, "GenObj_t14_000e4394_ptr2.f_3f");
struct GenObj_t14_000e4394_ptr {
    s32 f_0;
    u8 f_4;
    s8 f_5;
};
_Static_assert(offsetof(GenObj_t14_000e4394_ptr, f_0) == 0x0, "GenObj_t14_000e4394_ptr.f_0");
_Static_assert(offsetof(GenObj_t14_000e4394_ptr, f_4) == 0x4, "GenObj_t14_000e4394_ptr.f_4");
_Static_assert(offsetof(GenObj_t14_000e4394_ptr, f_5) == 0x5, "GenObj_t14_000e4394_ptr.f_5");
struct GenObj_t14_GenObjNest_000e4394_1 {
    u8 pad_0[63];
    s8 f_3f;
};
_Static_assert(offsetof(GenObj_t14_GenObjNest_000e4394_1, f_3f) == 0x3f, "GenObj_t14_GenObjNest_000e4394_1.f_3f");
struct GenObj_t14_arg0_5c6b12 {
    GT_PTR32(GenObj_t14_000d1ed0_tmp) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t14_arg0_5c6b12, f_0) == 0x0, "GenObj_t14_arg0_5c6b12.f_0");
#endif
struct GenObj_t14_000d1ed0_tmp {
    u8 pad_0[26];
    union __attribute__((packed)) {
        s16 f_1a;
        u16 f_1a_u16;
    };
    u8 pad_1c[12];
    u32 f_28;
    u32 f_2c;
};
_Static_assert(offsetof(GenObj_t14_000d1ed0_tmp, f_1a) == 0x1a, "GenObj_t14_000d1ed0_tmp.f_1a");
_Static_assert(offsetof(GenObj_t14_000d1ed0_tmp, f_28) == 0x28, "GenObj_t14_000d1ed0_tmp.f_28");
_Static_assert(offsetof(GenObj_t14_000d1ed0_tmp, f_2c) == 0x2c, "GenObj_t14_000d1ed0_tmp.f_2c");
struct GenObj_t14_GenObjNest_000d1ed0_1 {
    u8 pad_0[26];
    u16 f_1a;
};
_Static_assert(offsetof(GenObj_t14_GenObjNest_000d1ed0_1, f_1a) == 0x1a, "GenObj_t14_GenObjNest_000d1ed0_1.f_1a");
struct GenObj_t14_arg1_621fe1 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
    float f_10;
    float f_14;
    float f_18;
    float f_1c;
    float f_20;
    float f_24;
    u8 pad_28[4];
    u8 f_2c;
    u8 f_2d;
    u8 pad_2e[1];
    u8 f_2f;
    u32 f_30;
    u32 f_34;
};
_Static_assert(offsetof(GenObj_t14_arg1_621fe1, f_0) == 0x0, "GenObj_t14_arg1_621fe1.f_0");
_Static_assert(offsetof(GenObj_t14_arg1_621fe1, f_4) == 0x4, "GenObj_t14_arg1_621fe1.f_4");
_Static_assert(offsetof(GenObj_t14_arg1_621fe1, f_8) == 0x8, "GenObj_t14_arg1_621fe1.f_8");
_Static_assert(offsetof(GenObj_t14_arg1_621fe1, f_c) == 0xc, "GenObj_t14_arg1_621fe1.f_c");
_Static_assert(offsetof(GenObj_t14_arg1_621fe1, f_10) == 0x10, "GenObj_t14_arg1_621fe1.f_10");
_Static_assert(offsetof(GenObj_t14_arg1_621fe1, f_14) == 0x14, "GenObj_t14_arg1_621fe1.f_14");
_Static_assert(offsetof(GenObj_t14_arg1_621fe1, f_18) == 0x18, "GenObj_t14_arg1_621fe1.f_18");
_Static_assert(offsetof(GenObj_t14_arg1_621fe1, f_1c) == 0x1c, "GenObj_t14_arg1_621fe1.f_1c");
_Static_assert(offsetof(GenObj_t14_arg1_621fe1, f_20) == 0x20, "GenObj_t14_arg1_621fe1.f_20");
_Static_assert(offsetof(GenObj_t14_arg1_621fe1, f_24) == 0x24, "GenObj_t14_arg1_621fe1.f_24");
_Static_assert(offsetof(GenObj_t14_arg1_621fe1, f_2c) == 0x2c, "GenObj_t14_arg1_621fe1.f_2c");
_Static_assert(offsetof(GenObj_t14_arg1_621fe1, f_2d) == 0x2d, "GenObj_t14_arg1_621fe1.f_2d");
_Static_assert(offsetof(GenObj_t14_arg1_621fe1, f_2f) == 0x2f, "GenObj_t14_arg1_621fe1.f_2f");
_Static_assert(offsetof(GenObj_t14_arg1_621fe1, f_30) == 0x30, "GenObj_t14_arg1_621fe1.f_30");
_Static_assert(offsetof(GenObj_t14_arg1_621fe1, f_34) == 0x34, "GenObj_t14_arg1_621fe1.f_34");
struct GenObj_t14_arg0_fc5cb8 {
    u8 pad_0[4];
    union __attribute__((packed)) {
        u32 f_4;
        GT_PTR32(void) f_4_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t14_arg0_fc5cb8, f_4) == 0x4, "GenObj_t14_arg0_fc5cb8.f_4");
#endif
struct GenObj_t14_arg0_2ec340 {
    union __attribute__((packed)) {
        u32 f_0;
        GT_PTR32(void) f_0_ptr;
    };
    u32 f_4;
    u32 f_8;
    u32 f_c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t14_arg0_2ec340, f_0) == 0x0, "GenObj_t14_arg0_2ec340.f_0");
_Static_assert(offsetof(GenObj_t14_arg0_2ec340, f_4) == 0x4, "GenObj_t14_arg0_2ec340.f_4");
_Static_assert(offsetof(GenObj_t14_arg0_2ec340, f_8) == 0x8, "GenObj_t14_arg0_2ec340.f_8");
_Static_assert(offsetof(GenObj_t14_arg0_2ec340, f_c) == 0xc, "GenObj_t14_arg0_2ec340.f_c");
#endif
struct GenObj_t14_000d1028_ptr {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
};
_Static_assert(offsetof(GenObj_t14_000d1028_ptr, f_0) == 0x0, "GenObj_t14_000d1028_ptr.f_0");
_Static_assert(offsetof(GenObj_t14_000d1028_ptr, f_4) == 0x4, "GenObj_t14_000d1028_ptr.f_4");
_Static_assert(offsetof(GenObj_t14_000d1028_ptr, f_8) == 0x8, "GenObj_t14_000d1028_ptr.f_8");
_Static_assert(offsetof(GenObj_t14_000d1028_ptr, f_c) == 0xc, "GenObj_t14_000d1028_ptr.f_c");
struct GenObj_t14_arg1_dcc0bc {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
_Static_assert(offsetof(GenObj_t14_arg1_dcc0bc, f_0) == 0x0, "GenObj_t14_arg1_dcc0bc.f_0");
_Static_assert(offsetof(GenObj_t14_arg1_dcc0bc, f_4) == 0x4, "GenObj_t14_arg1_dcc0bc.f_4");
_Static_assert(offsetof(GenObj_t14_arg1_dcc0bc, f_8) == 0x8, "GenObj_t14_arg1_dcc0bc.f_8");
_Static_assert(offsetof(GenObj_t14_arg1_dcc0bc, f_c) == 0xc, "GenObj_t14_arg1_dcc0bc.f_c");
struct GenObj_t14_000ef140_tmp2 {
    u8 pad_0[2];
    u8 f_2;
    u8 pad_3[5];
    float f_8;
    u8 pad_c[8];
    u32 f_14;
};
_Static_assert(offsetof(GenObj_t14_000ef140_tmp2, f_2) == 0x2, "GenObj_t14_000ef140_tmp2.f_2");
_Static_assert(offsetof(GenObj_t14_000ef140_tmp2, f_8) == 0x8, "GenObj_t14_000ef140_tmp2.f_8");
_Static_assert(offsetof(GenObj_t14_000ef140_tmp2, f_14) == 0x14, "GenObj_t14_000ef140_tmp2.f_14");
struct GenObj_t14_arg0_dcc0bc {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
_Static_assert(offsetof(GenObj_t14_arg0_dcc0bc, f_0) == 0x0, "GenObj_t14_arg0_dcc0bc.f_0");
_Static_assert(offsetof(GenObj_t14_arg0_dcc0bc, f_4) == 0x4, "GenObj_t14_arg0_dcc0bc.f_4");
_Static_assert(offsetof(GenObj_t14_arg0_dcc0bc, f_8) == 0x8, "GenObj_t14_arg0_dcc0bc.f_8");
_Static_assert(offsetof(GenObj_t14_arg0_dcc0bc, f_c) == 0xc, "GenObj_t14_arg0_dcc0bc.f_c");
struct GenObj_t14_arg0_c5bb50 {
    u8 pad_0[12];
    union __attribute__((packed)) {
        u32 f_c;
        GT_PTR32(void) f_c_ptr;
    };
    u8 pad_10[132];
    u8 f_94;
    u8 f_95;
    u8 pad_96[78];
    u32 f_e4;
    u8 pad_e8[60];
    union __attribute__((packed)) {
        s32 f_124;
        u32 f_124_u32;
        GT_PTR32(void) f_124_ptr;
    };
    union __attribute__((packed)) {
        u32 f_128;
        GT_PTR32(void) f_128_ptr1;
        GT_PTR32(void) f_128_ptr2;
    };
    union __attribute__((packed)) {
        s32 f_12c;
        u32 f_12c_u32;
    };
    u8 pad_130[8];
    float f_138;
    float f_13c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t14_arg0_c5bb50, f_c) == 0xc, "GenObj_t14_arg0_c5bb50.f_c");
_Static_assert(offsetof(GenObj_t14_arg0_c5bb50, f_94) == 0x94, "GenObj_t14_arg0_c5bb50.f_94");
_Static_assert(offsetof(GenObj_t14_arg0_c5bb50, f_95) == 0x95, "GenObj_t14_arg0_c5bb50.f_95");
_Static_assert(offsetof(GenObj_t14_arg0_c5bb50, f_e4) == 0xe4, "GenObj_t14_arg0_c5bb50.f_e4");
_Static_assert(offsetof(GenObj_t14_arg0_c5bb50, f_124) == 0x124, "GenObj_t14_arg0_c5bb50.f_124");
_Static_assert(offsetof(GenObj_t14_arg0_c5bb50, f_128) == 0x128, "GenObj_t14_arg0_c5bb50.f_128");
_Static_assert(offsetof(GenObj_t14_arg0_c5bb50, f_12c) == 0x12c, "GenObj_t14_arg0_c5bb50.f_12c");
_Static_assert(offsetof(GenObj_t14_arg0_c5bb50, f_138) == 0x138, "GenObj_t14_arg0_c5bb50.f_138");
_Static_assert(offsetof(GenObj_t14_arg0_c5bb50, f_13c) == 0x13c, "GenObj_t14_arg0_c5bb50.f_13c");
#endif
struct GenObj_t14_arg0_d57e98 {
    s32 f_0;
    u8 pad_4[132];
    u8 f_88;
};
_Static_assert(offsetof(GenObj_t14_arg0_d57e98, f_0) == 0x0, "GenObj_t14_arg0_d57e98.f_0");
_Static_assert(offsetof(GenObj_t14_arg0_d57e98, f_88) == 0x88, "GenObj_t14_arg0_d57e98.f_88");
struct GenObj_t14_000ead18_ptr {
    s32 f_0;
    s32 f_4;
    s32 f_8;
    s32 f_c;
};
_Static_assert(offsetof(GenObj_t14_000ead18_ptr, f_0) == 0x0, "GenObj_t14_000ead18_ptr.f_0");
_Static_assert(offsetof(GenObj_t14_000ead18_ptr, f_4) == 0x4, "GenObj_t14_000ead18_ptr.f_4");
_Static_assert(offsetof(GenObj_t14_000ead18_ptr, f_8) == 0x8, "GenObj_t14_000ead18_ptr.f_8");
_Static_assert(offsetof(GenObj_t14_000ead18_ptr, f_c) == 0xc, "GenObj_t14_000ead18_ptr.f_c");
struct GenObj_t14_arg0_a6681d {
    GT_PTR32(GenObj_t14_000eadd8_ptr) f_0;
    u8 pad_4[132];
    u8 f_88;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t14_arg0_a6681d, f_0) == 0x0, "GenObj_t14_arg0_a6681d.f_0");
_Static_assert(offsetof(GenObj_t14_arg0_a6681d, f_88) == 0x88, "GenObj_t14_arg0_a6681d.f_88");
#endif
struct GenObj_t14_000eadd8_ptr {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
};
_Static_assert(offsetof(GenObj_t14_000eadd8_ptr, f_0) == 0x0, "GenObj_t14_000eadd8_ptr.f_0");
_Static_assert(offsetof(GenObj_t14_000eadd8_ptr, f_4) == 0x4, "GenObj_t14_000eadd8_ptr.f_4");
_Static_assert(offsetof(GenObj_t14_000eadd8_ptr, f_8) == 0x8, "GenObj_t14_000eadd8_ptr.f_8");
_Static_assert(offsetof(GenObj_t14_000eadd8_ptr, f_c) == 0xc, "GenObj_t14_000eadd8_ptr.f_c");
struct GenObj_t14_arg0_d3fe8f {
    u8 pad_0[56];
    union __attribute__((packed)) {
        u32 f_38;
        GT_PTR32(void) f_38_ptr;
    };
    u8 pad_3c[4];
    u32 f_40;
    u32 f_44;
    u32 f_48;
    u32 f_4c;
    u32 f_50;
    u32 f_54;
    u32 f_58;
    u32 f_5c;
    u8 pad_60[256];
    u32 f_160;
    u32 f_164;
    u32 f_168;
    u32 f_16c;
    u32 f_170;
    u32 f_174;
    u32 f_178;
    u32 f_17c;
    u8 pad_180[256];
    u8 f_280;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t14_arg0_d3fe8f, f_38) == 0x38, "GenObj_t14_arg0_d3fe8f.f_38");
_Static_assert(offsetof(GenObj_t14_arg0_d3fe8f, f_40) == 0x40, "GenObj_t14_arg0_d3fe8f.f_40");
_Static_assert(offsetof(GenObj_t14_arg0_d3fe8f, f_44) == 0x44, "GenObj_t14_arg0_d3fe8f.f_44");
_Static_assert(offsetof(GenObj_t14_arg0_d3fe8f, f_48) == 0x48, "GenObj_t14_arg0_d3fe8f.f_48");
_Static_assert(offsetof(GenObj_t14_arg0_d3fe8f, f_4c) == 0x4c, "GenObj_t14_arg0_d3fe8f.f_4c");
_Static_assert(offsetof(GenObj_t14_arg0_d3fe8f, f_50) == 0x50, "GenObj_t14_arg0_d3fe8f.f_50");
_Static_assert(offsetof(GenObj_t14_arg0_d3fe8f, f_54) == 0x54, "GenObj_t14_arg0_d3fe8f.f_54");
_Static_assert(offsetof(GenObj_t14_arg0_d3fe8f, f_58) == 0x58, "GenObj_t14_arg0_d3fe8f.f_58");
_Static_assert(offsetof(GenObj_t14_arg0_d3fe8f, f_5c) == 0x5c, "GenObj_t14_arg0_d3fe8f.f_5c");
_Static_assert(offsetof(GenObj_t14_arg0_d3fe8f, f_160) == 0x160, "GenObj_t14_arg0_d3fe8f.f_160");
_Static_assert(offsetof(GenObj_t14_arg0_d3fe8f, f_164) == 0x164, "GenObj_t14_arg0_d3fe8f.f_164");
_Static_assert(offsetof(GenObj_t14_arg0_d3fe8f, f_168) == 0x168, "GenObj_t14_arg0_d3fe8f.f_168");
_Static_assert(offsetof(GenObj_t14_arg0_d3fe8f, f_16c) == 0x16c, "GenObj_t14_arg0_d3fe8f.f_16c");
_Static_assert(offsetof(GenObj_t14_arg0_d3fe8f, f_170) == 0x170, "GenObj_t14_arg0_d3fe8f.f_170");
_Static_assert(offsetof(GenObj_t14_arg0_d3fe8f, f_174) == 0x174, "GenObj_t14_arg0_d3fe8f.f_174");
_Static_assert(offsetof(GenObj_t14_arg0_d3fe8f, f_178) == 0x178, "GenObj_t14_arg0_d3fe8f.f_178");
_Static_assert(offsetof(GenObj_t14_arg0_d3fe8f, f_17c) == 0x17c, "GenObj_t14_arg0_d3fe8f.f_17c");
_Static_assert(offsetof(GenObj_t14_arg0_d3fe8f, f_280) == 0x280, "GenObj_t14_arg0_d3fe8f.f_280");
#endif
struct GenObj_t14_000eb344_ptr {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
};
_Static_assert(offsetof(GenObj_t14_000eb344_ptr, f_0) == 0x0, "GenObj_t14_000eb344_ptr.f_0");
_Static_assert(offsetof(GenObj_t14_000eb344_ptr, f_4) == 0x4, "GenObj_t14_000eb344_ptr.f_4");
_Static_assert(offsetof(GenObj_t14_000eb344_ptr, f_8) == 0x8, "GenObj_t14_000eb344_ptr.f_8");
_Static_assert(offsetof(GenObj_t14_000eb344_ptr, f_c) == 0xc, "GenObj_t14_000eb344_ptr.f_c");
struct GenObj_t14_arg0_c543c4 {
    u8 pad_0[4];
    float f_4;
    float f_8;
    float f_c;
    float f_10;
    float f_14;
    float f_18;
    float f_1c;
    float f_20;
    float f_24;
    float f_28;
    float f_2c;
    float f_30;
    float f_34;
    float f_38;
    float f_3c;
    float f_40;
    float f_44;
    float f_48;
    float f_4c;
    float f_50;
    float f_54;
    float f_58;
    float f_5c;
    float f_60;
    u8 pad_64[864];
    float f_3c4;
    u8 pad_3c8[108];
    float f_434;
    u8 pad_438[1];
    u8 f_439;
    u8 f_43a;
    u8 f_43b;
};
_Static_assert(offsetof(GenObj_t14_arg0_c543c4, f_4) == 0x4, "GenObj_t14_arg0_c543c4.f_4");
_Static_assert(offsetof(GenObj_t14_arg0_c543c4, f_8) == 0x8, "GenObj_t14_arg0_c543c4.f_8");
_Static_assert(offsetof(GenObj_t14_arg0_c543c4, f_c) == 0xc, "GenObj_t14_arg0_c543c4.f_c");
_Static_assert(offsetof(GenObj_t14_arg0_c543c4, f_10) == 0x10, "GenObj_t14_arg0_c543c4.f_10");
_Static_assert(offsetof(GenObj_t14_arg0_c543c4, f_14) == 0x14, "GenObj_t14_arg0_c543c4.f_14");
_Static_assert(offsetof(GenObj_t14_arg0_c543c4, f_18) == 0x18, "GenObj_t14_arg0_c543c4.f_18");
_Static_assert(offsetof(GenObj_t14_arg0_c543c4, f_1c) == 0x1c, "GenObj_t14_arg0_c543c4.f_1c");
_Static_assert(offsetof(GenObj_t14_arg0_c543c4, f_20) == 0x20, "GenObj_t14_arg0_c543c4.f_20");
_Static_assert(offsetof(GenObj_t14_arg0_c543c4, f_24) == 0x24, "GenObj_t14_arg0_c543c4.f_24");
_Static_assert(offsetof(GenObj_t14_arg0_c543c4, f_28) == 0x28, "GenObj_t14_arg0_c543c4.f_28");
_Static_assert(offsetof(GenObj_t14_arg0_c543c4, f_2c) == 0x2c, "GenObj_t14_arg0_c543c4.f_2c");
_Static_assert(offsetof(GenObj_t14_arg0_c543c4, f_30) == 0x30, "GenObj_t14_arg0_c543c4.f_30");
_Static_assert(offsetof(GenObj_t14_arg0_c543c4, f_34) == 0x34, "GenObj_t14_arg0_c543c4.f_34");
_Static_assert(offsetof(GenObj_t14_arg0_c543c4, f_38) == 0x38, "GenObj_t14_arg0_c543c4.f_38");
_Static_assert(offsetof(GenObj_t14_arg0_c543c4, f_3c) == 0x3c, "GenObj_t14_arg0_c543c4.f_3c");
_Static_assert(offsetof(GenObj_t14_arg0_c543c4, f_40) == 0x40, "GenObj_t14_arg0_c543c4.f_40");
_Static_assert(offsetof(GenObj_t14_arg0_c543c4, f_44) == 0x44, "GenObj_t14_arg0_c543c4.f_44");
_Static_assert(offsetof(GenObj_t14_arg0_c543c4, f_48) == 0x48, "GenObj_t14_arg0_c543c4.f_48");
_Static_assert(offsetof(GenObj_t14_arg0_c543c4, f_4c) == 0x4c, "GenObj_t14_arg0_c543c4.f_4c");
_Static_assert(offsetof(GenObj_t14_arg0_c543c4, f_50) == 0x50, "GenObj_t14_arg0_c543c4.f_50");
_Static_assert(offsetof(GenObj_t14_arg0_c543c4, f_54) == 0x54, "GenObj_t14_arg0_c543c4.f_54");
_Static_assert(offsetof(GenObj_t14_arg0_c543c4, f_58) == 0x58, "GenObj_t14_arg0_c543c4.f_58");
_Static_assert(offsetof(GenObj_t14_arg0_c543c4, f_5c) == 0x5c, "GenObj_t14_arg0_c543c4.f_5c");
_Static_assert(offsetof(GenObj_t14_arg0_c543c4, f_60) == 0x60, "GenObj_t14_arg0_c543c4.f_60");
_Static_assert(offsetof(GenObj_t14_arg0_c543c4, f_3c4) == 0x3c4, "GenObj_t14_arg0_c543c4.f_3c4");
_Static_assert(offsetof(GenObj_t14_arg0_c543c4, f_434) == 0x434, "GenObj_t14_arg0_c543c4.f_434");
_Static_assert(offsetof(GenObj_t14_arg0_c543c4, f_439) == 0x439, "GenObj_t14_arg0_c543c4.f_439");
_Static_assert(offsetof(GenObj_t14_arg0_c543c4, f_43a) == 0x43a, "GenObj_t14_arg0_c543c4.f_43a");
_Static_assert(offsetof(GenObj_t14_arg0_c543c4, f_43b) == 0x43b, "GenObj_t14_arg0_c543c4.f_43b");
struct GenObj_t14_arg0_005ba1 {
    u8 pad_0[4];
    GT_PTR32(GenObj_t14_GenObjNest_000bb82c_1) f_4;
    u8 pad_8[4];
    u32 f_c;
    u32 f_10;
    u8 pad_14[8];
    u32 f_1c;
    u8 pad_20[4];
    union __attribute__((packed)) {
        u32 f_24;
        GT_PTR32(void) f_24_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t14_arg0_005ba1, f_4) == 0x4, "GenObj_t14_arg0_005ba1.f_4");
_Static_assert(offsetof(GenObj_t14_arg0_005ba1, f_c) == 0xc, "GenObj_t14_arg0_005ba1.f_c");
_Static_assert(offsetof(GenObj_t14_arg0_005ba1, f_10) == 0x10, "GenObj_t14_arg0_005ba1.f_10");
_Static_assert(offsetof(GenObj_t14_arg0_005ba1, f_1c) == 0x1c, "GenObj_t14_arg0_005ba1.f_1c");
_Static_assert(offsetof(GenObj_t14_arg0_005ba1, f_24) == 0x24, "GenObj_t14_arg0_005ba1.f_24");
#endif
struct GenObj_t14_000bb82c_tmp4 {
    u8 pad_0[16];
    u8 f_10;
    union __attribute__((packed)) {
        s8 f_11;
        u8 f_11_u8;
    };
    u8 pad_12[1];
    s8 f_13;
    u8 pad_14[8];
    float f_1c;
};
_Static_assert(offsetof(GenObj_t14_000bb82c_tmp4, f_10) == 0x10, "GenObj_t14_000bb82c_tmp4.f_10");
_Static_assert(offsetof(GenObj_t14_000bb82c_tmp4, f_11) == 0x11, "GenObj_t14_000bb82c_tmp4.f_11");
_Static_assert(offsetof(GenObj_t14_000bb82c_tmp4, f_13) == 0x13, "GenObj_t14_000bb82c_tmp4.f_13");
_Static_assert(offsetof(GenObj_t14_000bb82c_tmp4, f_1c) == 0x1c, "GenObj_t14_000bb82c_tmp4.f_1c");
struct GenObj_t14_000bb82c_tmp {
    u8 pad_0[20];
    float f_14;
};
_Static_assert(offsetof(GenObj_t14_000bb82c_tmp, f_14) == 0x14, "GenObj_t14_000bb82c_tmp.f_14");
struct GenObj_t14_GenObjNest_000bb82c_1 {
    u8 pad_0[4960];
    union __attribute__((packed)) {
        float f_1360;
        u32 f_1360_u32;
    };
};
_Static_assert(offsetof(GenObj_t14_GenObjNest_000bb82c_1, f_1360) == 0x1360, "GenObj_t14_GenObjNest_000bb82c_1.f_1360");
extern float r2_fn_00345d7c(float fvalue);
extern float r2_fn_a_000b9ee0(void *object, u32 value2);
extern float r2_fn_000c0a90(void *object);
extern float r2_fn_000f9c78(u32 *object, s32 value2);
extern float r2_fn_003459b8(float fvalue);
extern float r2_fn_000f9cf4(void *object, u32 value2);
extern float r2_fn_000f9b9c(u32 *object, u32 value2);
extern float r2_fn_000c0a40(void *object);
extern s32 r2_fn_000b1e24(float *object);
extern s32 r2_fn_000c12a0(void *object, s32 value2);
extern s32 r2_fn_000fa620(u32 value, u32 value2);
extern s32 r2_fn_a_000fa620(void *, u32);
extern u32 r2_fn_000ed2c0(void * value, u32 value2, u32 value3, void *object4, void *object5);
extern void r2_fn_003515f8(void *object);
extern u32 r2_fn_000d5ccc(s32 value);
extern u32 r2_fn_000ef084(void *object, void *object2);
extern u32 r2_fn_000dc984(void *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6);
extern u64 r2_fn_a_000d1e80(void *);
extern u8 r2_fn_0012c67c(u32 value, u32 value2);
extern u8 r2_fn_000d6a84(void * value);
extern u8 r2_fn_000c09fc(void *object);
extern void * r2_fn_a_003510e0(s32 value);
extern void * r2_fn_000fa398(void *object);
extern void * r2_fn_b_000fa2fc(void *object);
extern void * r2_fn_a_000b2698(void *object, u8 *object2);
extern void * r2_fn_b_000c10c4(void *object, s32 value2);
extern void r2_fn_000c0ba4(void *object, u32 value2_word);
extern void r2_fn_000ba160(void *object);
extern void r2_fn_00346c0c(float *object, float *object2, float *object3);
extern void r2_fn_003540f0(float value, void *object2, void *object3);
extern void r2_fn_003516a0(u32 value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6);
extern void r2_fn_00346560(float fvalue, float *object2);
extern void r2_fn_a_000cdd90(u32 value);
extern void r2_fn_00351588(u32 value, u32 value2);
extern void r2_fn_000eef90(void *object, void *object2, u32 value3, u32 value4, u32 value5, s32 value6);
extern void r2_fn_000ebd54(void *object, u32 value2, u32 value3, s32 value4);

typedef struct GenObj_t13_arg0_1147d8 GenObj_t13_arg0_1147d8;
typedef struct GenObj_t13_000da8d4_tmp3 GenObj_t13_000da8d4_tmp3;
typedef struct GenObj_t13_arg0_0eeba2 GenObj_t13_arg0_0eeba2;
typedef struct GenObj_t13_000dd6d4_tmp2 GenObj_t13_000dd6d4_tmp2;
typedef struct GenObj_t13_arg0_ac44da GenObj_t13_arg0_ac44da;
typedef struct GenObj_t13_000bf6e4_tmp2 GenObj_t13_000bf6e4_tmp2;
typedef struct GenObj_t13_000bf6e4_tmp4 GenObj_t13_000bf6e4_tmp4;
typedef struct GenObj_t13_GenObjNest_000bf6e4_1 GenObj_t13_GenObjNest_000bf6e4_1;
typedef struct GenObj_t13_arg0_f9c7b1 GenObj_t13_arg0_f9c7b1;
typedef struct GenObj_t13_000d9984_tmp2 GenObj_t13_000d9984_tmp2;
typedef struct GenObj_t13_GenObjNest_000d9984_1 GenObj_t13_GenObjNest_000d9984_1;
typedef struct GenObj_t13_arg0_ce8734 GenObj_t13_arg0_ce8734;
typedef struct GenObj_t13_arg0_56a47a GenObj_t13_arg0_56a47a;
typedef struct GenObj_t13_000d98e0_tmp2 GenObj_t13_000d98e0_tmp2;
typedef struct GenObj_t13_arg0_e378e8 GenObj_t13_arg0_e378e8;
typedef struct GenObj_t13_000e3fec_tmp2 GenObj_t13_000e3fec_tmp2;
typedef struct GenObj_t13_arg2_c70445 GenObj_t13_arg2_c70445;
typedef struct GenObj_t13_GenObjNest_000e3fec_1 GenObj_t13_GenObjNest_000e3fec_1;
typedef struct GenObj_t13_arg0_2ec340 GenObj_t13_arg0_2ec340;
typedef struct GenObj_t13_000d1108_ptr GenObj_t13_000d1108_ptr;
typedef struct GenObj_t13_arg0_8eb574 GenObj_t13_arg0_8eb574;
typedef struct GenObj_t13_000d3158_tmp GenObj_t13_000d3158_tmp;
typedef struct GenObj_t13_arg0_38f144 GenObj_t13_arg0_38f144;
typedef struct GenObj_t13_arg0_86e5b0 GenObj_t13_arg0_86e5b0;
typedef struct GenObj_t13_000ef304_fval2 GenObj_t13_000ef304_fval2;
typedef struct GenObj_t13_000ef304_fval3 GenObj_t13_000ef304_fval3;
typedef struct GenObj_t13_000ef304_fval4 GenObj_t13_000ef304_fval4;
typedef struct GenObj_t13_arg1_7e298e GenObj_t13_arg1_7e298e;
typedef struct GenObj_t13_arg0_18b17f GenObj_t13_arg0_18b17f;
typedef struct GenObj_t13_000c6b30_tmp GenObj_t13_000c6b30_tmp;
typedef struct GenObj_t13_arg0_8bb710 GenObj_t13_arg0_8bb710;
typedef struct GenObj_t13_000db220_tmp5 GenObj_t13_000db220_tmp5;
typedef struct GenObj_t13_arg0_2a1956 GenObj_t13_arg0_2a1956;
typedef struct GenObj_t13_000eac88_ptr GenObj_t13_000eac88_ptr;
typedef struct GenObj_t13_arg0_38acb9 GenObj_t13_arg0_38acb9;
typedef struct GenObj_t13_arg1_339b7f GenObj_t13_arg1_339b7f;
typedef struct GenObj_t13_000b8b80_tmp GenObj_t13_000b8b80_tmp;
typedef struct GenObj_t13_arg0_b8b7c8 GenObj_t13_arg0_b8b7c8;
typedef struct GenObj_t13_000cbdc8_tmp GenObj_t13_000cbdc8_tmp;
typedef struct GenObj_t13_GenObjNest_000cbdc8_1 GenObj_t13_GenObjNest_000cbdc8_1;
typedef struct GenObj_t13_000d2c00_tmp GenObj_t13_000d2c00_tmp;
typedef struct GenObj_t13_arg0_c70704 GenObj_t13_arg0_c70704;
typedef struct GenObj_t13_arg0_4c9ca2 GenObj_t13_arg0_4c9ca2;
typedef struct GenObj_t13_000e4778_tmp GenObj_t13_000e4778_tmp;
typedef struct GenObj_t13_000e4778_tmp3 GenObj_t13_000e4778_tmp3;
typedef struct GenObj_t13_GenObjNest_000e4778_1 GenObj_t13_GenObjNest_000e4778_1;
struct GenObj_t13_arg0_1147d8 {
    u8 pad_0[144];
    u32 f_90;
    u32 f_94;
    u8 pad_98[40];
    union __attribute__((packed)) {
        u32 f_c0;
        GT_PTR32(void) f_c0_ptr;
    };
    u8 pad_c4[136];
    union __attribute__((packed)) {
        s32 f_14c;
        u32 f_14c_u32;
    };
    u8 pad_150[1264];
    union __attribute__((packed)) {
        s32 f_640;
        u32 f_640_u32;
        GT_PTR32(void) f_640_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t13_arg0_1147d8, f_90) == 0x90, "GenObj_t13_arg0_1147d8.f_90");
_Static_assert(offsetof(GenObj_t13_arg0_1147d8, f_94) == 0x94, "GenObj_t13_arg0_1147d8.f_94");
_Static_assert(offsetof(GenObj_t13_arg0_1147d8, f_c0) == 0xc0, "GenObj_t13_arg0_1147d8.f_c0");
_Static_assert(offsetof(GenObj_t13_arg0_1147d8, f_14c) == 0x14c, "GenObj_t13_arg0_1147d8.f_14c");
_Static_assert(offsetof(GenObj_t13_arg0_1147d8, f_640) == 0x640, "GenObj_t13_arg0_1147d8.f_640");
#endif
struct GenObj_t13_000da8d4_tmp3 {
    u8 pad_0[4];
    s32 f_4;
    u8 pad_8[20];
    s32 f_1c;
    u8 pad_20[660];
    union __attribute__((packed)) {
        s8 f_2b4;
        u8 f_2b4_u8;
    };
    u8 pad_2b5[19];
    u32 f_2c8;
    u8 pad_2cc[4];
    u64 f_2d0;
};
_Static_assert(offsetof(GenObj_t13_000da8d4_tmp3, f_4) == 0x4, "GenObj_t13_000da8d4_tmp3.f_4");
_Static_assert(offsetof(GenObj_t13_000da8d4_tmp3, f_1c) == 0x1c, "GenObj_t13_000da8d4_tmp3.f_1c");
_Static_assert(offsetof(GenObj_t13_000da8d4_tmp3, f_2b4) == 0x2b4, "GenObj_t13_000da8d4_tmp3.f_2b4");
_Static_assert(offsetof(GenObj_t13_000da8d4_tmp3, f_2c8) == 0x2c8, "GenObj_t13_000da8d4_tmp3.f_2c8");
_Static_assert(offsetof(GenObj_t13_000da8d4_tmp3, f_2d0) == 0x2d0, "GenObj_t13_000da8d4_tmp3.f_2d0");
struct GenObj_t13_arg0_0eeba2 {
    u8 pad_0[192];
    GT_PTR32(GenObj_t13_000dd6d4_tmp2) f_c0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t13_arg0_0eeba2, f_c0) == 0xc0, "GenObj_t13_arg0_0eeba2.f_c0");
#endif
struct GenObj_t13_000dd6d4_tmp2 {
    u8 pad_0[4];
    s32 f_4;
    u8 pad_8[4];
    s32 f_c;
};
_Static_assert(offsetof(GenObj_t13_000dd6d4_tmp2, f_4) == 0x4, "GenObj_t13_000dd6d4_tmp2.f_4");
_Static_assert(offsetof(GenObj_t13_000dd6d4_tmp2, f_c) == 0xc, "GenObj_t13_000dd6d4_tmp2.f_c");
struct GenObj_t13_arg0_ac44da {
    u32 f_0;
    u8 pad_4[12];
    u32 f_10;
    u8 pad_14[16];
    GT_PTR32(GenObj_t13_000bf6e4_tmp4) f_24;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t13_arg0_ac44da, f_0) == 0x0, "GenObj_t13_arg0_ac44da.f_0");
_Static_assert(offsetof(GenObj_t13_arg0_ac44da, f_10) == 0x10, "GenObj_t13_arg0_ac44da.f_10");
_Static_assert(offsetof(GenObj_t13_arg0_ac44da, f_24) == 0x24, "GenObj_t13_arg0_ac44da.f_24");
#endif
struct GenObj_t13_000bf6e4_tmp2 {
    u8 pad_0[40];
    GT_PTR32(GenObj_t13_GenObjNest_000bf6e4_1) f_28;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t13_000bf6e4_tmp2, f_28) == 0x28, "GenObj_t13_000bf6e4_tmp2.f_28");
#endif
struct GenObj_t13_000bf6e4_tmp4 {
    u8 pad_0[80];
    s8 f_50;
    u8 pad_51[80];
    s8 f_a1;
    union __attribute__((packed)) {
        s8 f_a2;
        u8 f_a2_u8;
    };
};
_Static_assert(offsetof(GenObj_t13_000bf6e4_tmp4, f_50) == 0x50, "GenObj_t13_000bf6e4_tmp4.f_50");
_Static_assert(offsetof(GenObj_t13_000bf6e4_tmp4, f_a1) == 0xa1, "GenObj_t13_000bf6e4_tmp4.f_a1");
_Static_assert(offsetof(GenObj_t13_000bf6e4_tmp4, f_a2) == 0xa2, "GenObj_t13_000bf6e4_tmp4.f_a2");
struct GenObj_t13_GenObjNest_000bf6e4_1 {
    u8 pad_0[81];
    s8 f_51;
};
_Static_assert(offsetof(GenObj_t13_GenObjNest_000bf6e4_1, f_51) == 0x51, "GenObj_t13_GenObjNest_000bf6e4_1.f_51");
struct GenObj_t13_arg0_f9c7b1 {
    u8 pad_0[192];
    GT_PTR32(GenObj_t13_000d9984_tmp2) f_c0;
    u8 pad_c4[108];
    GT_PTR32(GenObj_t13_GenObjNest_000d9984_1) f_130;
    u8 pad_134[1292];
    s32 f_640;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t13_arg0_f9c7b1, f_c0) == 0xc0, "GenObj_t13_arg0_f9c7b1.f_c0");
_Static_assert(offsetof(GenObj_t13_arg0_f9c7b1, f_130) == 0x130, "GenObj_t13_arg0_f9c7b1.f_130");
_Static_assert(offsetof(GenObj_t13_arg0_f9c7b1, f_640) == 0x640, "GenObj_t13_arg0_f9c7b1.f_640");
#endif
struct GenObj_t13_000d9984_tmp2 {
    u8 pad_0[2];
    s8 f_2;
};
_Static_assert(offsetof(GenObj_t13_000d9984_tmp2, f_2) == 0x2, "GenObj_t13_000d9984_tmp2.f_2");
struct GenObj_t13_GenObjNest_000d9984_1 {
    union __attribute__((packed)) {
        u8 f_0;
        u8 pad_1[4];
        u8 f_0_u8;
    };
};
_Static_assert(offsetof(GenObj_t13_GenObjNest_000d9984_1, f_0) == 0x0, "GenObj_t13_GenObjNest_000d9984_1.f_0");
struct GenObj_t13_arg0_ce8734 {
    u8 pad_0[32];
    union __attribute__((packed)) {
        s16 f_20;
        u16 f_20_u16;
    };
    u8 pad_22[34];
    union __attribute__((packed)) {
        s32 f_44;
        u32 f_44_u32;
    };
    u8 pad_48[60];
    union __attribute__((packed)) {
        s32 f_84;
        u32 f_84_u32;
    };
    u8 pad_88[538];
    u8 f_2a2;
};
_Static_assert(offsetof(GenObj_t13_arg0_ce8734, f_20) == 0x20, "GenObj_t13_arg0_ce8734.f_20");
_Static_assert(offsetof(GenObj_t13_arg0_ce8734, f_44) == 0x44, "GenObj_t13_arg0_ce8734.f_44");
_Static_assert(offsetof(GenObj_t13_arg0_ce8734, f_84) == 0x84, "GenObj_t13_arg0_ce8734.f_84");
_Static_assert(offsetof(GenObj_t13_arg0_ce8734, f_2a2) == 0x2a2, "GenObj_t13_arg0_ce8734.f_2a2");
struct GenObj_t13_arg0_56a47a {
    u8 pad_0[192];
    union __attribute__((packed)) {
        u32 f_c0;
        GT_PTR32(void) f_c0_ptr;
    };
    u8 pad_c4[1244];
    union __attribute__((packed)) {
        s32 f_5a0;
        u32 f_5a0_u32;
    };
    union __attribute__((packed)) {
        s32 f_5a4;
        u32 f_5a4_u32;
    };
    union __attribute__((packed)) {
        s32 f_5a8;
        u32 f_5a8_u32;
    };
    union __attribute__((packed)) {
        s32 f_5ac;
        u32 f_5ac_u32;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t13_arg0_56a47a, f_c0) == 0xc0, "GenObj_t13_arg0_56a47a.f_c0");
_Static_assert(offsetof(GenObj_t13_arg0_56a47a, f_5a0) == 0x5a0, "GenObj_t13_arg0_56a47a.f_5a0");
_Static_assert(offsetof(GenObj_t13_arg0_56a47a, f_5a4) == 0x5a4, "GenObj_t13_arg0_56a47a.f_5a4");
_Static_assert(offsetof(GenObj_t13_arg0_56a47a, f_5a8) == 0x5a8, "GenObj_t13_arg0_56a47a.f_5a8");
_Static_assert(offsetof(GenObj_t13_arg0_56a47a, f_5ac) == 0x5ac, "GenObj_t13_arg0_56a47a.f_5ac");
#endif
struct GenObj_t13_000d98e0_tmp2 {
    u8 pad_0[4];
    s32 f_4;
    u8 pad_8[20];
    s32 f_1c;
};
_Static_assert(offsetof(GenObj_t13_000d98e0_tmp2, f_4) == 0x4, "GenObj_t13_000d98e0_tmp2.f_4");
_Static_assert(offsetof(GenObj_t13_000d98e0_tmp2, f_1c) == 0x1c, "GenObj_t13_000d98e0_tmp2.f_1c");
struct GenObj_t13_arg0_e378e8 {
    u8 pad_0[740];
    GT_PTR32(GenObj_t13_000e3fec_tmp2) f_2e4;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t13_arg0_e378e8, f_2e4) == 0x2e4, "GenObj_t13_arg0_e378e8.f_2e4");
#endif
struct GenObj_t13_000e3fec_tmp2 {
    u8 pad_0[3];
    s8 f_3;
    u8 pad_4[40];
    u32 f_2c;
};
_Static_assert(offsetof(GenObj_t13_000e3fec_tmp2, f_3) == 0x3, "GenObj_t13_000e3fec_tmp2.f_3");
_Static_assert(offsetof(GenObj_t13_000e3fec_tmp2, f_2c) == 0x2c, "GenObj_t13_000e3fec_tmp2.f_2c");
struct GenObj_t13_arg2_c70445 {
    u8 pad_0[4];
    float f_4;
};
_Static_assert(offsetof(GenObj_t13_arg2_c70445, f_4) == 0x4, "GenObj_t13_arg2_c70445.f_4");
struct GenObj_t13_GenObjNest_000e3fec_1 {
    u8 pad_0[44];
    u32 f_2c;
};
_Static_assert(offsetof(GenObj_t13_GenObjNest_000e3fec_1, f_2c) == 0x2c, "GenObj_t13_GenObjNest_000e3fec_1.f_2c");
struct GenObj_t13_arg0_2ec340 {
    union __attribute__((packed)) {
        u32 f_0;
        GT_PTR32(void) f_0_ptr;
    };
    u32 f_4;
    u32 f_8;
    u32 f_c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t13_arg0_2ec340, f_0) == 0x0, "GenObj_t13_arg0_2ec340.f_0");
_Static_assert(offsetof(GenObj_t13_arg0_2ec340, f_4) == 0x4, "GenObj_t13_arg0_2ec340.f_4");
_Static_assert(offsetof(GenObj_t13_arg0_2ec340, f_8) == 0x8, "GenObj_t13_arg0_2ec340.f_8");
_Static_assert(offsetof(GenObj_t13_arg0_2ec340, f_c) == 0xc, "GenObj_t13_arg0_2ec340.f_c");
#endif
struct GenObj_t13_000d1108_ptr {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
};
_Static_assert(offsetof(GenObj_t13_000d1108_ptr, f_0) == 0x0, "GenObj_t13_000d1108_ptr.f_0");
_Static_assert(offsetof(GenObj_t13_000d1108_ptr, f_4) == 0x4, "GenObj_t13_000d1108_ptr.f_4");
_Static_assert(offsetof(GenObj_t13_000d1108_ptr, f_8) == 0x8, "GenObj_t13_000d1108_ptr.f_8");
_Static_assert(offsetof(GenObj_t13_000d1108_ptr, f_c) == 0xc, "GenObj_t13_000d1108_ptr.f_c");
struct GenObj_t13_arg0_8eb574 {
    u8 pad_0[31];
    u8 f_1f;
    u8 pad_20[272];
    union __attribute__((packed)) {
        u32 f_130;
        GT_PTR32(void) f_130_ptr;
    };
    u8 pad_134[1292];
    union __attribute__((packed)) {
        s32 f_640;
        u32 f_640_u32;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t13_arg0_8eb574, f_1f) == 0x1f, "GenObj_t13_arg0_8eb574.f_1f");
_Static_assert(offsetof(GenObj_t13_arg0_8eb574, f_130) == 0x130, "GenObj_t13_arg0_8eb574.f_130");
_Static_assert(offsetof(GenObj_t13_arg0_8eb574, f_640) == 0x640, "GenObj_t13_arg0_8eb574.f_640");
#endif
struct GenObj_t13_000d3158_tmp {
    u8 pad_0[19];
    u8 f_13;
};
_Static_assert(offsetof(GenObj_t13_000d3158_tmp, f_13) == 0x13, "GenObj_t13_000d3158_tmp.f_13");
struct GenObj_t13_arg0_38f144 {
    u8 pad_0[192];
    union __attribute__((packed)) {
        s32 f_c0;
        u32 f_c0_u32;
    };
    u8 pad_c4[116];
    union __attribute__((packed)) {
        u32 f_138;
        GT_PTR32(void) f_138_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t13_arg0_38f144, f_c0) == 0xc0, "GenObj_t13_arg0_38f144.f_c0");
_Static_assert(offsetof(GenObj_t13_arg0_38f144, f_138) == 0x138, "GenObj_t13_arg0_38f144.f_138");
#endif
struct GenObj_t13_arg0_86e5b0 {
    u8 pad_0[420];
    union __attribute__((packed)) {
        u32 f_1a4;
        GT_PTR32(void) f_1a4_ptr;
    };
    union __attribute__((packed)) {
        u32 f_1a8;
        GT_PTR32(void) f_1a8_ptr;
    };
    union __attribute__((packed)) {
        u32 f_1ac;
        GT_PTR32(void) f_1ac_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t13_arg0_86e5b0, f_1a4) == 0x1a4, "GenObj_t13_arg0_86e5b0.f_1a4");
_Static_assert(offsetof(GenObj_t13_arg0_86e5b0, f_1a8) == 0x1a8, "GenObj_t13_arg0_86e5b0.f_1a8");
_Static_assert(offsetof(GenObj_t13_arg0_86e5b0, f_1ac) == 0x1ac, "GenObj_t13_arg0_86e5b0.f_1ac");
#endif
struct GenObj_t13_000ef304_fval2 {
    float f_0;
    float f_4;
    float f_8;
};
_Static_assert(offsetof(GenObj_t13_000ef304_fval2, f_0) == 0x0, "GenObj_t13_000ef304_fval2.f_0");
_Static_assert(offsetof(GenObj_t13_000ef304_fval2, f_4) == 0x4, "GenObj_t13_000ef304_fval2.f_4");
_Static_assert(offsetof(GenObj_t13_000ef304_fval2, f_8) == 0x8, "GenObj_t13_000ef304_fval2.f_8");
struct GenObj_t13_000ef304_fval3 {
    float f_0;
    float f_4;
};
_Static_assert(offsetof(GenObj_t13_000ef304_fval3, f_0) == 0x0, "GenObj_t13_000ef304_fval3.f_0");
_Static_assert(offsetof(GenObj_t13_000ef304_fval3, f_4) == 0x4, "GenObj_t13_000ef304_fval3.f_4");
struct GenObj_t13_000ef304_fval4 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
_Static_assert(offsetof(GenObj_t13_000ef304_fval4, f_0) == 0x0, "GenObj_t13_000ef304_fval4.f_0");
_Static_assert(offsetof(GenObj_t13_000ef304_fval4, f_4) == 0x4, "GenObj_t13_000ef304_fval4.f_4");
_Static_assert(offsetof(GenObj_t13_000ef304_fval4, f_8) == 0x8, "GenObj_t13_000ef304_fval4.f_8");
_Static_assert(offsetof(GenObj_t13_000ef304_fval4, f_c) == 0xc, "GenObj_t13_000ef304_fval4.f_c");
struct GenObj_t13_arg1_7e298e {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
    float f_10;
};
_Static_assert(offsetof(GenObj_t13_arg1_7e298e, f_0) == 0x0, "GenObj_t13_arg1_7e298e.f_0");
_Static_assert(offsetof(GenObj_t13_arg1_7e298e, f_4) == 0x4, "GenObj_t13_arg1_7e298e.f_4");
_Static_assert(offsetof(GenObj_t13_arg1_7e298e, f_8) == 0x8, "GenObj_t13_arg1_7e298e.f_8");
_Static_assert(offsetof(GenObj_t13_arg1_7e298e, f_c) == 0xc, "GenObj_t13_arg1_7e298e.f_c");
_Static_assert(offsetof(GenObj_t13_arg1_7e298e, f_10) == 0x10, "GenObj_t13_arg1_7e298e.f_10");
struct GenObj_t13_arg0_18b17f {
    u8 pad_0[16];
    union __attribute__((packed)) {
        u32 f_10;
        GT_PTR32(void) f_10_ptr;
    };
    u8 pad_14[20];
    union __attribute__((packed)) {
        s32 f_28;
        u32 f_28_u32;
    };
    u8 pad_2c[0x34];
    u32 f_60[16];
    u32 f_a0[16];
    u32 f_e0[16];
    u32 f_120[16];
    float f_160;
    float f_164;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t13_arg0_18b17f, f_10) == 0x10, "GenObj_t13_arg0_18b17f.f_10");
_Static_assert(offsetof(GenObj_t13_arg0_18b17f, f_28) == 0x28, "GenObj_t13_arg0_18b17f.f_28");
_Static_assert(offsetof(GenObj_t13_arg0_18b17f, f_160) == 0x160, "GenObj_t13_arg0_18b17f.f_160");
_Static_assert(offsetof(GenObj_t13_arg0_18b17f, f_164) == 0x164, "GenObj_t13_arg0_18b17f.f_164");
#endif
struct GenObj_t13_000c6b30_tmp {
    u8 pad_0[352];
    float f_160;
    float f_164;
};
_Static_assert(offsetof(GenObj_t13_000c6b30_tmp, f_160) == 0x160, "GenObj_t13_000c6b30_tmp.f_160");
_Static_assert(offsetof(GenObj_t13_000c6b30_tmp, f_164) == 0x164, "GenObj_t13_000c6b30_tmp.f_164");
struct GenObj_t13_arg0_8bb710 {
    u8 pad_0[192];
    union __attribute__((packed)) {
        u32 f_c0;
        GT_PTR32(void) f_c0_ptr;
    };
    u8 pad_c4[1432];
    union __attribute__((packed)) {
        union { s32 f_65c; GT_PTR32(void) f_65c_ptr; };
        u32 f_65c_u32;
    };
    union __attribute__((packed)) {
        u32 f_660;
        GT_PTR32(void) f_660_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t13_arg0_8bb710, f_c0) == 0xc0, "GenObj_t13_arg0_8bb710.f_c0");
_Static_assert(offsetof(GenObj_t13_arg0_8bb710, f_65c) == 0x65c, "GenObj_t13_arg0_8bb710.f_65c");
_Static_assert(offsetof(GenObj_t13_arg0_8bb710, f_660) == 0x660, "GenObj_t13_arg0_8bb710.f_660");
#endif
struct GenObj_t13_000db220_tmp5 {
    u8 pad_0[16];
    s8 f_10;
    s8 f_11;
};
_Static_assert(offsetof(GenObj_t13_000db220_tmp5, f_10) == 0x10, "GenObj_t13_000db220_tmp5.f_10");
_Static_assert(offsetof(GenObj_t13_000db220_tmp5, f_11) == 0x11, "GenObj_t13_000db220_tmp5.f_11");
struct GenObj_t13_arg0_2a1956 {
    u8 pad_0[31];
    u8 f_1f;
    u8 f_20;
    u8 pad_21[1];
    u8 f_22;
    u8 f_23;
    u8 pad_24[12];
    union __attribute__((packed)) {
        s32 f_30;
        u32 f_30_u32;
    };
    u8 pad_34[1548];
    union __attribute__((packed)) {
        s32 f_640;
        u32 f_640_u32;
    };
};
_Static_assert(offsetof(GenObj_t13_arg0_2a1956, f_1f) == 0x1f, "GenObj_t13_arg0_2a1956.f_1f");
_Static_assert(offsetof(GenObj_t13_arg0_2a1956, f_20) == 0x20, "GenObj_t13_arg0_2a1956.f_20");
_Static_assert(offsetof(GenObj_t13_arg0_2a1956, f_22) == 0x22, "GenObj_t13_arg0_2a1956.f_22");
_Static_assert(offsetof(GenObj_t13_arg0_2a1956, f_23) == 0x23, "GenObj_t13_arg0_2a1956.f_23");
_Static_assert(offsetof(GenObj_t13_arg0_2a1956, f_30) == 0x30, "GenObj_t13_arg0_2a1956.f_30");
_Static_assert(offsetof(GenObj_t13_arg0_2a1956, f_640) == 0x640, "GenObj_t13_arg0_2a1956.f_640");
struct GenObj_t13_000eac88_ptr {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
};
_Static_assert(offsetof(GenObj_t13_000eac88_ptr, f_0) == 0x0, "GenObj_t13_000eac88_ptr.f_0");
_Static_assert(offsetof(GenObj_t13_000eac88_ptr, f_4) == 0x4, "GenObj_t13_000eac88_ptr.f_4");
_Static_assert(offsetof(GenObj_t13_000eac88_ptr, f_8) == 0x8, "GenObj_t13_000eac88_ptr.f_8");
_Static_assert(offsetof(GenObj_t13_000eac88_ptr, f_c) == 0xc, "GenObj_t13_000eac88_ptr.f_c");
struct GenObj_t13_arg0_38acb9 {
    union __attribute__((packed)) {
        GT_PTR32(u32) f_0;
        GT_PTR32(void) f_0_ptr1;
    };
    u8 pad_4[132];
    u8 f_88;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t13_arg0_38acb9, f_0) == 0x0, "GenObj_t13_arg0_38acb9.f_0");
_Static_assert(offsetof(GenObj_t13_arg0_38acb9, f_88) == 0x88, "GenObj_t13_arg0_38acb9.f_88");
#endif
struct GenObj_t13_arg1_339b7f {
    GT_PTR32(void) f_0;
    GT_PTR32(GenObj_t13_000b8b80_tmp) f_4;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t13_arg1_339b7f, f_0) == 0x0, "GenObj_t13_arg1_339b7f.f_0");
_Static_assert(offsetof(GenObj_t13_arg1_339b7f, f_4) == 0x4, "GenObj_t13_arg1_339b7f.f_4");
#endif
struct GenObj_t13_000b8b80_tmp {
    u8 pad_0[1404];
    float f_57c;
    float f_580;
    u8 pad_584[116];
    u8 f_5f8;
    u8 pad_5f9[179];
    float f_6ac;
    u8 pad_6b0[20];
    float f_6c4;
};
_Static_assert(offsetof(GenObj_t13_000b8b80_tmp, f_57c) == 0x57c, "GenObj_t13_000b8b80_tmp.f_57c");
_Static_assert(offsetof(GenObj_t13_000b8b80_tmp, f_580) == 0x580, "GenObj_t13_000b8b80_tmp.f_580");
_Static_assert(offsetof(GenObj_t13_000b8b80_tmp, f_5f8) == 0x5f8, "GenObj_t13_000b8b80_tmp.f_5f8");
_Static_assert(offsetof(GenObj_t13_000b8b80_tmp, f_6ac) == 0x6ac, "GenObj_t13_000b8b80_tmp.f_6ac");
_Static_assert(offsetof(GenObj_t13_000b8b80_tmp, f_6c4) == 0x6c4, "GenObj_t13_000b8b80_tmp.f_6c4");
struct GenObj_t13_arg0_b8b7c8 {
    GT_PTR32(GenObj_t13_GenObjNest_000cbdc8_1) f_0;
    u8 pad_4[8];
    GT_PTR32(s32) f_c;
    s32 f_10;
    u8 pad_14[129];
    u8 f_95;
    u8 pad_96[2];
    s32 f_98;
    s32 f_9c;
    s32 f_a0;
    u8 f_a4;
    u8 f_a5;
    u8 pad_a6[126];
    union __attribute__((packed)) {
        s32 f_124;
        GT_PTR32(u8) f_124_ptr1;
        GT_PTR32(void) f_124_ptr2;
        GT_PTR32(void) f_124_ptr3;
    };
    u8 pad_128[24];
    s32 f_140;
    s32 f_144;
    s32 f_148;
    s32 f_14c;
    s32 f_150;
    s32 f_154;
    float f_158;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t13_arg0_b8b7c8, f_0) == 0x0, "GenObj_t13_arg0_b8b7c8.f_0");
_Static_assert(offsetof(GenObj_t13_arg0_b8b7c8, f_c) == 0xc, "GenObj_t13_arg0_b8b7c8.f_c");
_Static_assert(offsetof(GenObj_t13_arg0_b8b7c8, f_10) == 0x10, "GenObj_t13_arg0_b8b7c8.f_10");
_Static_assert(offsetof(GenObj_t13_arg0_b8b7c8, f_95) == 0x95, "GenObj_t13_arg0_b8b7c8.f_95");
_Static_assert(offsetof(GenObj_t13_arg0_b8b7c8, f_98) == 0x98, "GenObj_t13_arg0_b8b7c8.f_98");
_Static_assert(offsetof(GenObj_t13_arg0_b8b7c8, f_9c) == 0x9c, "GenObj_t13_arg0_b8b7c8.f_9c");
_Static_assert(offsetof(GenObj_t13_arg0_b8b7c8, f_a0) == 0xa0, "GenObj_t13_arg0_b8b7c8.f_a0");
_Static_assert(offsetof(GenObj_t13_arg0_b8b7c8, f_a4) == 0xa4, "GenObj_t13_arg0_b8b7c8.f_a4");
_Static_assert(offsetof(GenObj_t13_arg0_b8b7c8, f_a5) == 0xa5, "GenObj_t13_arg0_b8b7c8.f_a5");
_Static_assert(offsetof(GenObj_t13_arg0_b8b7c8, f_124) == 0x124, "GenObj_t13_arg0_b8b7c8.f_124");
_Static_assert(offsetof(GenObj_t13_arg0_b8b7c8, f_140) == 0x140, "GenObj_t13_arg0_b8b7c8.f_140");
_Static_assert(offsetof(GenObj_t13_arg0_b8b7c8, f_144) == 0x144, "GenObj_t13_arg0_b8b7c8.f_144");
_Static_assert(offsetof(GenObj_t13_arg0_b8b7c8, f_148) == 0x148, "GenObj_t13_arg0_b8b7c8.f_148");
_Static_assert(offsetof(GenObj_t13_arg0_b8b7c8, f_14c) == 0x14c, "GenObj_t13_arg0_b8b7c8.f_14c");
_Static_assert(offsetof(GenObj_t13_arg0_b8b7c8, f_150) == 0x150, "GenObj_t13_arg0_b8b7c8.f_150");
_Static_assert(offsetof(GenObj_t13_arg0_b8b7c8, f_154) == 0x154, "GenObj_t13_arg0_b8b7c8.f_154");
_Static_assert(offsetof(GenObj_t13_arg0_b8b7c8, f_158) == 0x158, "GenObj_t13_arg0_b8b7c8.f_158");
#endif
struct GenObj_t13_000cbdc8_tmp {
    u8 pad_0[12];
    s32 f_c;
};
_Static_assert(offsetof(GenObj_t13_000cbdc8_tmp, f_c) == 0xc, "GenObj_t13_000cbdc8_tmp.f_c");
struct GenObj_t13_GenObjNest_000cbdc8_1 {
    u8 pad_0[332];
    u32 f_14c;
};
_Static_assert(offsetof(GenObj_t13_GenObjNest_000cbdc8_1, f_14c) == 0x14c, "GenObj_t13_GenObjNest_000cbdc8_1.f_14c");
struct GenObj_t13_000d2c00_tmp {
    u8 pad_0[88];
    union __attribute__((packed)) {
        s32 f_58;
        u32 f_58_u32;
    };
    union __attribute__((packed)) {
        s32 f_5c;
        u32 f_5c_u32;
    };
};
_Static_assert(offsetof(GenObj_t13_000d2c00_tmp, f_58) == 0x58, "GenObj_t13_000d2c00_tmp.f_58");
_Static_assert(offsetof(GenObj_t13_000d2c00_tmp, f_5c) == 0x5c, "GenObj_t13_000d2c00_tmp.f_5c");
struct GenObj_t13_arg0_c70704 {
    u8 pad_0[88];
    u32 f_58;
    u32 f_5c;
    u8 pad_60[96];
    union __attribute__((packed)) {
        u32 f_c0;
        GT_PTR32(void) f_c0_ptr;
    };
    u8 pad_c4[108];
    union __attribute__((packed)) {
        u32 f_130;
        GT_PTR32(void) f_130_ptr;
    };
    u8 pad_134[1292];
    union __attribute__((packed)) {
        u32 f_640;
        GT_PTR32(void) f_640_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t13_arg0_c70704, f_58) == 0x58, "GenObj_t13_arg0_c70704.f_58");
_Static_assert(offsetof(GenObj_t13_arg0_c70704, f_5c) == 0x5c, "GenObj_t13_arg0_c70704.f_5c");
_Static_assert(offsetof(GenObj_t13_arg0_c70704, f_c0) == 0xc0, "GenObj_t13_arg0_c70704.f_c0");
_Static_assert(offsetof(GenObj_t13_arg0_c70704, f_130) == 0x130, "GenObj_t13_arg0_c70704.f_130");
_Static_assert(offsetof(GenObj_t13_arg0_c70704, f_640) == 0x640, "GenObj_t13_arg0_c70704.f_640");
#endif
struct GenObj_t13_arg0_4c9ca2 {
    u8 pad_0[28];
    union __attribute__((packed)) {
        s32 f_1c;
        u32 f_1c_u32;
    };
    u8 pad_20[640];
    union __attribute__((packed)) {
        s8 f_2a0;
        u8 f_2a0_u8;
    };
    union __attribute__((packed)) {
        s8 f_2a1;
        u8 f_2a1_u8;
    };
    u8 pad_2a2[18];
    u8 f_2b4;
    u8 pad_2b5[7];
    u32 f_2bc;
    union __attribute__((packed)) {
        s32 f_2c0;
        u32 f_2c0_u32;
    };
    u8 pad_2c4[32];
    GT_PTR32(GenObj_t13_000e4778_tmp3) f_2e4;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t13_arg0_4c9ca2, f_1c) == 0x1c, "GenObj_t13_arg0_4c9ca2.f_1c");
_Static_assert(offsetof(GenObj_t13_arg0_4c9ca2, f_2a0) == 0x2a0, "GenObj_t13_arg0_4c9ca2.f_2a0");
_Static_assert(offsetof(GenObj_t13_arg0_4c9ca2, f_2a1) == 0x2a1, "GenObj_t13_arg0_4c9ca2.f_2a1");
_Static_assert(offsetof(GenObj_t13_arg0_4c9ca2, f_2b4) == 0x2b4, "GenObj_t13_arg0_4c9ca2.f_2b4");
_Static_assert(offsetof(GenObj_t13_arg0_4c9ca2, f_2bc) == 0x2bc, "GenObj_t13_arg0_4c9ca2.f_2bc");
_Static_assert(offsetof(GenObj_t13_arg0_4c9ca2, f_2c0) == 0x2c0, "GenObj_t13_arg0_4c9ca2.f_2c0");
_Static_assert(offsetof(GenObj_t13_arg0_4c9ca2, f_2e4) == 0x2e4, "GenObj_t13_arg0_4c9ca2.f_2e4");
#endif
struct GenObj_t13_000e4778_tmp {
    u8 pad_0[5];
    s8 f_5;
};
_Static_assert(offsetof(GenObj_t13_000e4778_tmp, f_5) == 0x5, "GenObj_t13_000e4778_tmp.f_5");
struct __attribute__((packed)) GenObj_t13_000e4778_tmp3 {
    u8 pad_0[61];
    s8 f_3d;
    union __attribute__((packed)) {
        s8 f_3e;
        u32 f_3e_u32;
    };
};
_Static_assert(offsetof(GenObj_t13_000e4778_tmp3, f_3d) == 0x3d, "GenObj_t13_000e4778_tmp3.f_3d");
_Static_assert(offsetof(GenObj_t13_000e4778_tmp3, f_3e) == 0x3e, "GenObj_t13_000e4778_tmp3.f_3e");
struct GenObj_t13_GenObjNest_000e4778_1 {
    u8 pad_0[62];
    s8 f_3e;
};
_Static_assert(offsetof(GenObj_t13_GenObjNest_000e4778_1, f_3e) == 0x3e, "GenObj_t13_GenObjNest_000e4778_1.f_3e");
extern float r2_fn_b_000f9c78(void *object, s32 value2);
extern s32 r2_fn_a_000d2fd4(void *, u32, u32, u32);
extern u32 r2_fn_000d0808(void);
extern u32 r2_fn_a_000e3f14(void *object);
extern u32 r2_fn_000ad6d4(s32 value);
extern u32 r2_fn_000d1d34(void *object);
extern u64 r2_fn_000e455c(void *object, u32 unused, u32 low, u32 high);
extern u8 r2_fn_00093014(s32 *object);
extern u8 r2_fn_000e4108(void *);
extern u8 r2_fn_000e5258(void * value, u32 value2, void * value3);
extern u8 r2_fn_a_000d60bc(void *object);
extern void * r2_fn_000944c4(u32 value, u32 value2, s32 value3);
extern void * r2_fn_a_000fa2fc(s32 *object);
extern void * r2_fn_a_000d6a8c(void *object);
extern void * r2_fn_000ae9fc(s32 value, u32 value2);
extern void * r2_fn_b_000d6a84(void *object);
extern void * r2_fn_000e484c(void *object, u32 value2, u32 value3, void *object4);
extern void * r2_fn_a_000f9a60(void *object);
extern void * r2_fn_b_000d6788(void *object, u32 value2);
extern void r2_fn_c_000e3ebc(void *object, void *object2);
extern void r2_fn_000caa34(void *object);
extern void r2_fn_000d7c40(void *object);
extern void r2_fn_a_000d9b6c(void *object, u32 value2, u32 value3, u32 value4);
extern void r2_fn_000d97d8(void *object);
extern void r2_fn_000cb328(void *object);
extern void r2_fn_000c6740(float fvalue, void *object2, u32 *object3, u32 value4_word);
extern void r2_fn_000db63c(void *object);
extern void r2_fn_000e06bc(void *object, u32 value2);
extern void r2_fn_000f4a20(u32 value, u32 value2);
extern void r2_fn_000d9b6c(void *object);
extern void r2_fn_000d7f0c(void *object);
extern void r2_fn_000caa60(void *object);
extern void r2_fn_000dc6e8(void *object);
extern void r2_fn_000cad68(void *object);
extern void r2_fn_000dccb8(void *object);
extern void r2_fn_000d73cc(void *object, s32 value2);
extern void r2_fn_000e069c(u32 *object, u32 value2);
extern void r2_fn_000e0120(void *);
extern void r2_fn_000d7e80(void *object);

typedef struct GenObj_t12_arg0_24376b GenObj_t12_arg0_24376b;
typedef struct GenObj_t12_000b9574_tmp2 GenObj_t12_000b9574_tmp2;
typedef struct GenObj_t12_GenObjNest_000b9574_1 GenObj_t12_GenObjNest_000b9574_1;
typedef struct GenObj_t12_arg0_5deb4e GenObj_t12_arg0_5deb4e;
typedef struct GenObj_t12_000bc66c_tmp GenObj_t12_000bc66c_tmp;
typedef struct GenObj_t12_GenObjNest_000bc66c_1 GenObj_t12_GenObjNest_000bc66c_1;
typedef struct GenObj_t12_GenObjNest_000bc66c_2 GenObj_t12_GenObjNest_000bc66c_2;
typedef struct GenObj_t12_arg0_06692d GenObj_t12_arg0_06692d;
typedef struct GenObj_t12_000cd2ac_tmp GenObj_t12_000cd2ac_tmp;
typedef struct GenObj_t12_000cd2ac_tmp2 GenObj_t12_000cd2ac_tmp2;
typedef struct GenObj_t12_arg0_ea430b GenObj_t12_arg0_ea430b;
typedef struct GenObj_t12_arg0_bc1886 GenObj_t12_arg0_bc1886;
typedef struct GenObj_t12_arg0_602a0e GenObj_t12_arg0_602a0e;
typedef struct GenObj_t12_000d75d4_tmp GenObj_t12_000d75d4_tmp;
typedef struct GenObj_t12_arg1_41449e GenObj_t12_arg1_41449e;
typedef struct GenObj_t12_arg0_86d5ca GenObj_t12_arg0_86d5ca;
typedef struct GenObj_t12_GenObjNest_000b6534_1 GenObj_t12_GenObjNest_000b6534_1;
typedef struct GenObj_t12_arg0_874d8e GenObj_t12_arg0_874d8e;
typedef struct GenObj_t12_arg0_5c3159 GenObj_t12_arg0_5c3159;
typedef struct GenObj_t12_GenObjNest_000ed9dc_1 GenObj_t12_GenObjNest_000ed9dc_1;
typedef struct GenObj_t12_arg0_4bcdf8 GenObj_t12_arg0_4bcdf8;
typedef struct GenObj_t12_arg2_f09718 GenObj_t12_arg2_f09718;
typedef struct GenObj_t12_arg0_1db263 GenObj_t12_arg0_1db263;
typedef struct GenObj_t12_arg1_83264c GenObj_t12_arg1_83264c;
typedef struct GenObj_t12_arg0_963ca6 GenObj_t12_arg0_963ca6;
typedef struct GenObj_t12_GenObjNest_000cf424_1 GenObj_t12_GenObjNest_000cf424_1;
typedef struct GenObj_t12_arg0_956c27 GenObj_t12_arg0_956c27;
typedef struct GenObj_t12_000e1dc4_tmp3 GenObj_t12_000e1dc4_tmp3;
typedef struct GenObj_t12_arg1_db50ed GenObj_t12_arg1_db50ed;
typedef struct GenObj_t12_arg0_c77ae2 GenObj_t12_arg0_c77ae2;
typedef struct GenObj_t12_000c53c4_tmp2 GenObj_t12_000c53c4_tmp2;
typedef struct GenObj_t12_arg0_56874f GenObj_t12_arg0_56874f;
typedef struct GenObj_t12_arg0_d76d96 GenObj_t12_arg0_d76d96;
typedef struct GenObj_t12_000ca644_tmp GenObj_t12_000ca644_tmp;
typedef struct GenObj_t12_arg0_b6ab65 GenObj_t12_arg0_b6ab65;
typedef struct GenObj_t12_000cbcd4_fval GenObj_t12_000cbcd4_fval;
typedef struct GenObj_t12_arg0_5d9c91 GenObj_t12_arg0_5d9c91;
typedef struct GenFrame_000b9574 GenFrame_000b9574;
typedef struct GenFrame_000bc66c GenFrame_000bc66c;
typedef struct GenFrame_000ce808 GenFrame_000ce808;
typedef struct GenFrame_000cf424 GenFrame_000cf424;
typedef struct GenFrame_000c0dbc GenFrame_000c0dbc;
typedef struct GenFrame_000ca644 GenFrame_000ca644;
struct GenFrame_000b9574 {
    u8 f_40[16];
} __attribute__((aligned(16)));
_Static_assert(offsetof(GenFrame_000b9574, f_40) == 0x0, "GenFrame_000b9574.f_40");
struct GenFrame_000bc66c {
    u8 f_40[32];
} __attribute__((aligned(16)));
_Static_assert(offsetof(GenFrame_000bc66c, f_40) == 0x0, "GenFrame_000bc66c.f_40");
struct GenFrame_000ce808 {
    u32 f_40;
    u32 f_3c;
    u32 f_38;
    u32 f_34;
    u32 f_30;
    u32 f_2c;
    u8 pad_end[8];
};
_Static_assert(offsetof(GenFrame_000ce808, f_40) == 0x0, "GenFrame_000ce808.f_40");
_Static_assert(offsetof(GenFrame_000ce808, f_3c) == 0x4, "GenFrame_000ce808.f_3c");
_Static_assert(offsetof(GenFrame_000ce808, f_38) == 0x8, "GenFrame_000ce808.f_38");
_Static_assert(offsetof(GenFrame_000ce808, f_34) == 0xc, "GenFrame_000ce808.f_34");
_Static_assert(offsetof(GenFrame_000ce808, f_30) == 0x10, "GenFrame_000ce808.f_30");
_Static_assert(offsetof(GenFrame_000ce808, f_2c) == 0x14, "GenFrame_000ce808.f_2c");
struct GenFrame_000cf424 {
    u8 f_60[48];
    u32 f_30;
    u32 f_2c;
} __attribute__((aligned(16)));
_Static_assert(offsetof(GenFrame_000cf424, f_60) == 0x0, "GenFrame_000cf424.f_60");
_Static_assert(offsetof(GenFrame_000cf424, f_30) == 0x30, "GenFrame_000cf424.f_30");
_Static_assert(offsetof(GenFrame_000cf424, f_2c) == 0x34, "GenFrame_000cf424.f_2c");
struct GenFrame_000c0dbc {
    u32 f_60;
    s32 f_5c;
    float f_58;
    float f_54;
    float f_50;
    u8 f_4c[48];
    u32 f_1c;
    s32 f_18;
} __attribute__((aligned(16)));
_Static_assert(offsetof(GenFrame_000c0dbc, f_60) == 0x0, "GenFrame_000c0dbc.f_60");
_Static_assert(offsetof(GenFrame_000c0dbc, f_5c) == 0x4, "GenFrame_000c0dbc.f_5c");
_Static_assert(offsetof(GenFrame_000c0dbc, f_58) == 0x8, "GenFrame_000c0dbc.f_58");
_Static_assert(offsetof(GenFrame_000c0dbc, f_54) == 0xc, "GenFrame_000c0dbc.f_54");
_Static_assert(offsetof(GenFrame_000c0dbc, f_50) == 0x10, "GenFrame_000c0dbc.f_50");
_Static_assert(offsetof(GenFrame_000c0dbc, f_4c) == 0x14, "GenFrame_000c0dbc.f_4c");
_Static_assert(offsetof(GenFrame_000c0dbc, f_1c) == 0x44, "GenFrame_000c0dbc.f_1c");
_Static_assert(offsetof(GenFrame_000c0dbc, f_18) == 0x48, "GenFrame_000c0dbc.f_18");
struct GenFrame_000ca644 {
    u32 f_60;
    u32 f_5c;
    u32 f_58;
    u32 f_54;
    u32 f_50;
    u32 f_4c;
    u32 f_48;
    u32 f_44;
    u32 f_40;
    u8 pad_24[12];
    u32 f_30[4];
} __attribute__((aligned(16)));
_Static_assert(offsetof(GenFrame_000ca644, f_60) == 0x0, "GenFrame_000ca644.f_60");
_Static_assert(offsetof(GenFrame_000ca644, f_5c) == 0x4, "GenFrame_000ca644.f_5c");
_Static_assert(offsetof(GenFrame_000ca644, f_58) == 0x8, "GenFrame_000ca644.f_58");
_Static_assert(offsetof(GenFrame_000ca644, f_54) == 0xc, "GenFrame_000ca644.f_54");
_Static_assert(offsetof(GenFrame_000ca644, f_50) == 0x10, "GenFrame_000ca644.f_50");
_Static_assert(offsetof(GenFrame_000ca644, f_4c) == 0x14, "GenFrame_000ca644.f_4c");
_Static_assert(offsetof(GenFrame_000ca644, f_48) == 0x18, "GenFrame_000ca644.f_48");
_Static_assert(offsetof(GenFrame_000ca644, f_44) == 0x1c, "GenFrame_000ca644.f_44");
_Static_assert(offsetof(GenFrame_000ca644, f_40) == 0x20, "GenFrame_000ca644.f_40");
_Static_assert(offsetof(GenFrame_000ca644, f_30) == 0x30, "GenFrame_000ca644.f_30");
struct GenObj_t12_arg0_24376b {
    u32 f_0;
    u8 pad_4[4];
    GT_PTR32(GenObj_t12_GenObjNest_000b9574_1) f_8;
    u8 pad_c[8];
    u32 f_14;
    u32 f_18;
    u32 f_1c;
    u8 pad_20[4];
    GT_PTR32(GenObj_t12_000b9574_tmp2) f_24;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t12_arg0_24376b, f_0) == 0x0, "GenObj_t12_arg0_24376b.f_0");
_Static_assert(offsetof(GenObj_t12_arg0_24376b, f_8) == 0x8, "GenObj_t12_arg0_24376b.f_8");
_Static_assert(offsetof(GenObj_t12_arg0_24376b, f_14) == 0x14, "GenObj_t12_arg0_24376b.f_14");
_Static_assert(offsetof(GenObj_t12_arg0_24376b, f_18) == 0x18, "GenObj_t12_arg0_24376b.f_18");
_Static_assert(offsetof(GenObj_t12_arg0_24376b, f_1c) == 0x1c, "GenObj_t12_arg0_24376b.f_1c");
_Static_assert(offsetof(GenObj_t12_arg0_24376b, f_24) == 0x24, "GenObj_t12_arg0_24376b.f_24");
#endif
struct GenObj_t12_000b9574_tmp2 {
    u8 pad_0[16];
    u8 f_10;
    u8 pad_11[2];
    s8 f_13;
    u8 pad_14[8];
    float f_1c;
};
_Static_assert(offsetof(GenObj_t12_000b9574_tmp2, f_10) == 0x10, "GenObj_t12_000b9574_tmp2.f_10");
_Static_assert(offsetof(GenObj_t12_000b9574_tmp2, f_13) == 0x13, "GenObj_t12_000b9574_tmp2.f_13");
_Static_assert(offsetof(GenObj_t12_000b9574_tmp2, f_1c) == 0x1c, "GenObj_t12_000b9574_tmp2.f_1c");
struct GenObj_t12_GenObjNest_000b9574_1 {
    u8 pad_0[1732];
    float f_6c4;
};
_Static_assert(offsetof(GenObj_t12_GenObjNest_000b9574_1, f_6c4) == 0x6c4, "GenObj_t12_GenObjNest_000b9574_1.f_6c4");
struct GenObj_t12_arg0_5deb4e {
    u8 pad_0[8];
    GT_PTR32(GenObj_t12_GenObjNest_000bc66c_1) f_8;
    u8 pad_c[24];
    union __attribute__((packed)) {
        u32 f_24;
        GT_PTR32(void) f_24_ptr;
    };
    u8 pad_28[4];
    GT_PTR32(GenObj_t12_GenObjNest_000bc66c_2) f_2c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t12_arg0_5deb4e, f_8) == 0x8, "GenObj_t12_arg0_5deb4e.f_8");
_Static_assert(offsetof(GenObj_t12_arg0_5deb4e, f_24) == 0x24, "GenObj_t12_arg0_5deb4e.f_24");
_Static_assert(offsetof(GenObj_t12_arg0_5deb4e, f_2c) == 0x2c, "GenObj_t12_arg0_5deb4e.f_2c");
#endif
struct GenObj_t12_000bc66c_tmp {
    u8 pad_0[8];
    s32 f_8;
    u8 pad_c[24];
    u32 f_24;
    u32 f_28;
    u8 pad_2c[8];
    u32 f_34;
    u8 pad_38[109];
    s8 f_a5;
};
_Static_assert(offsetof(GenObj_t12_000bc66c_tmp, f_8) == 0x8, "GenObj_t12_000bc66c_tmp.f_8");
_Static_assert(offsetof(GenObj_t12_000bc66c_tmp, f_24) == 0x24, "GenObj_t12_000bc66c_tmp.f_24");
_Static_assert(offsetof(GenObj_t12_000bc66c_tmp, f_28) == 0x28, "GenObj_t12_000bc66c_tmp.f_28");
_Static_assert(offsetof(GenObj_t12_000bc66c_tmp, f_34) == 0x34, "GenObj_t12_000bc66c_tmp.f_34");
_Static_assert(offsetof(GenObj_t12_000bc66c_tmp, f_a5) == 0xa5, "GenObj_t12_000bc66c_tmp.f_a5");
struct GenObj_t12_GenObjNest_000bc66c_1 {
    u8 pad_0[3];
    s8 f_3;
};
_Static_assert(offsetof(GenObj_t12_GenObjNest_000bc66c_1, f_3) == 0x3, "GenObj_t12_GenObjNest_000bc66c_1.f_3");
struct GenObj_t12_GenObjNest_000bc66c_2 {
    u32 f_0;
};
_Static_assert(offsetof(GenObj_t12_GenObjNest_000bc66c_2, f_0) == 0x0, "GenObj_t12_GenObjNest_000bc66c_2.f_0");
struct GenObj_t12_arg0_06692d {
    float f_0;
    u8 pad_4[20];
    u32 f_18;
};
_Static_assert(offsetof(GenObj_t12_arg0_06692d, f_0) == 0x0, "GenObj_t12_arg0_06692d.f_0");
_Static_assert(offsetof(GenObj_t12_arg0_06692d, f_18) == 0x18, "GenObj_t12_arg0_06692d.f_18");
struct GenObj_t12_000cd2ac_tmp {
    u8 pad_0[16];
    float f_10;
};
_Static_assert(offsetof(GenObj_t12_000cd2ac_tmp, f_10) == 0x10, "GenObj_t12_000cd2ac_tmp.f_10");
struct GenObj_t12_000cd2ac_tmp2 {
    u8 pad_0[16];
    u32 f_10;
};
_Static_assert(offsetof(GenObj_t12_000cd2ac_tmp2, f_10) == 0x10, "GenObj_t12_000cd2ac_tmp2.f_10");
struct GenObj_t12_arg0_ea430b {
    u8 pad_0[312];
    GT_PTR32(void) f_138;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t12_arg0_ea430b, f_138) == 0x138, "GenObj_t12_arg0_ea430b.f_138");
#endif
struct GenObj_t12_arg0_bc1886 {
    u8 pad_0[320];
    GT_PTR32(void) f_140;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t12_arg0_bc1886, f_140) == 0x140, "GenObj_t12_arg0_bc1886.f_140");
#endif
struct GenObj_t12_arg0_602a0e {
    u8 pad_0[192];
    union __attribute__((packed)) {
        u32 f_c0;
        GT_PTR32(void) f_c0_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t12_arg0_602a0e, f_c0) == 0xc0, "GenObj_t12_arg0_602a0e.f_c0");
#endif
struct GenObj_t12_000d75d4_tmp {
    u8 pad_0[4];
    s32 f_4;
    u8 pad_8[4];
    s32 f_c;
};
_Static_assert(offsetof(GenObj_t12_000d75d4_tmp, f_4) == 0x4, "GenObj_t12_000d75d4_tmp.f_4");
_Static_assert(offsetof(GenObj_t12_000d75d4_tmp, f_c) == 0xc, "GenObj_t12_000d75d4_tmp.f_c");
struct GenObj_t12_arg1_41449e {
    union __attribute__((packed)) {
        u16 f_0;
        GT_PTR32(void) f_0_ptr1;
        GT_PTR32(void) f_0_ptr2;
    };
    u32 f_4;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t12_arg1_41449e, f_0) == 0x0, "GenObj_t12_arg1_41449e.f_0");
_Static_assert(offsetof(GenObj_t12_arg1_41449e, f_4) == 0x4, "GenObj_t12_arg1_41449e.f_4");
#endif
struct GenObj_t12_arg0_86d5ca {
    union __attribute__((packed)) {
        GT_PTR32(GenObj_t12_GenObjNest_000b6534_1) f_0;
        GT_PTR32(void) f_0_ptr1;
        GT_PTR32(void) f_0_ptr2;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t12_arg0_86d5ca, f_0) == 0x0, "GenObj_t12_arg0_86d5ca.f_0");
#endif
struct GenObj_t12_GenObjNest_000b6534_1 {
    union __attribute__((packed)) {
        GT_PTR32(void) f_0;
        struct { u8 pad_alias_1_f_1[1]; u8 f_1; } __attribute__((packed));
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t12_GenObjNest_000b6534_1, f_0) == 0x0, "GenObj_t12_GenObjNest_000b6534_1.f_0");
_Static_assert(offsetof(GenObj_t12_GenObjNest_000b6534_1, f_1) == 0x1, "GenObj_t12_GenObjNest_000b6534_1.f_1");
#endif
struct GenObj_t12_arg0_874d8e {
    u8 pad_0[312];
    union __attribute__((packed)) {
        u32 f_138;
        GT_PTR32(void) f_138_ptr;
    };
    u8 pad_13c[4];
    union __attribute__((packed)) {
        u32 f_140;
        GT_PTR32(void) f_140_ptr;
    };
    u32 f_144;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t12_arg0_874d8e, f_138) == 0x138, "GenObj_t12_arg0_874d8e.f_138");
_Static_assert(offsetof(GenObj_t12_arg0_874d8e, f_140) == 0x140, "GenObj_t12_arg0_874d8e.f_140");
_Static_assert(offsetof(GenObj_t12_arg0_874d8e, f_144) == 0x144, "GenObj_t12_arg0_874d8e.f_144");
#endif
struct GenObj_t12_arg0_5c3159 {
    union __attribute__((packed)) {
        GT_PTR32(GenObj_t12_GenObjNest_000ed9dc_1) f_0;
        GT_PTR32(void) f_0_ptr1;
        GT_PTR32(void) f_0_ptr2;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t12_arg0_5c3159, f_0) == 0x0, "GenObj_t12_arg0_5c3159.f_0");
#endif
struct GenObj_t12_GenObjNest_000ed9dc_1 {
    union __attribute__((packed)) {
        GT_PTR32(void) f_0;
        struct { u8 pad_alias_1_f_1[1]; u8 f_1; } __attribute__((packed));
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t12_GenObjNest_000ed9dc_1, f_0) == 0x0, "GenObj_t12_GenObjNest_000ed9dc_1.f_0");
_Static_assert(offsetof(GenObj_t12_GenObjNest_000ed9dc_1, f_1) == 0x1, "GenObj_t12_GenObjNest_000ed9dc_1.f_1");
#endif
struct GenObj_t12_arg0_4bcdf8 {
    u8 pad_0[560];
    u32 f_230;
};
_Static_assert(offsetof(GenObj_t12_arg0_4bcdf8, f_230) == 0x230, "GenObj_t12_arg0_4bcdf8.f_230");
struct GenObj_t12_arg2_f09718 {
    u32 f_0;
    u8 pad_4[4];
    u32 f_8;
};
_Static_assert(offsetof(GenObj_t12_arg2_f09718, f_0) == 0x0, "GenObj_t12_arg2_f09718.f_0");
_Static_assert(offsetof(GenObj_t12_arg2_f09718, f_8) == 0x8, "GenObj_t12_arg2_f09718.f_8");
struct GenObj_t12_arg0_1db263 {
    u8 pad_0[8];
    u32 f_8;
};
_Static_assert(offsetof(GenObj_t12_arg0_1db263, f_8) == 0x8, "GenObj_t12_arg0_1db263.f_8");
struct GenObj_t12_arg1_83264c {
    GT_PTR32(GenObj_t12_GenObjNest_000cf424_1) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t12_arg1_83264c, f_0) == 0x0, "GenObj_t12_arg1_83264c.f_0");
#endif
struct GenObj_t12_arg0_963ca6 {
    u8 pad_0[4];
    float f_4;
    u8 pad_8[24];
    u8 f_20;
};
_Static_assert(offsetof(GenObj_t12_arg0_963ca6, f_4) == 0x4, "GenObj_t12_arg0_963ca6.f_4");
_Static_assert(offsetof(GenObj_t12_arg0_963ca6, f_20) == 0x20, "GenObj_t12_arg0_963ca6.f_20");
struct GenObj_t12_GenObjNest_000cf424_1 {
    u8 pad_0[20];
    union __attribute__((packed)) {
        u32 f_14;
        GT_PTR32(void) f_14_ptr;
    };
    u8 pad_18[1540];
    u32 f_61c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t12_GenObjNest_000cf424_1, f_14) == 0x14, "GenObj_t12_GenObjNest_000cf424_1.f_14");
_Static_assert(offsetof(GenObj_t12_GenObjNest_000cf424_1, f_61c) == 0x61c, "GenObj_t12_GenObjNest_000cf424_1.f_61c");
#endif
struct GenObj_t12_arg0_956c27 {
    GT_PTR32(GenObj_t12_000e1dc4_tmp3) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t12_arg0_956c27, f_0) == 0x0, "GenObj_t12_arg0_956c27.f_0");
#endif
struct GenObj_t12_000e1dc4_tmp3 {
    u8 pad_0[1224];
    union __attribute__((packed)) {
        s32 f_4c8;
        u32 f_4c8_u32;
    };
    u32 f_4cc;
};
_Static_assert(offsetof(GenObj_t12_000e1dc4_tmp3, f_4c8) == 0x4c8, "GenObj_t12_000e1dc4_tmp3.f_4c8");
_Static_assert(offsetof(GenObj_t12_000e1dc4_tmp3, f_4cc) == 0x4cc, "GenObj_t12_000e1dc4_tmp3.f_4cc");
struct GenObj_t12_arg1_db50ed {
    u32 f_0;
    u32 f_4;
    float f_8;
    float f_c;
    float f_10;
};
_Static_assert(offsetof(GenObj_t12_arg1_db50ed, f_0) == 0x0, "GenObj_t12_arg1_db50ed.f_0");
_Static_assert(offsetof(GenObj_t12_arg1_db50ed, f_4) == 0x4, "GenObj_t12_arg1_db50ed.f_4");
_Static_assert(offsetof(GenObj_t12_arg1_db50ed, f_8) == 0x8, "GenObj_t12_arg1_db50ed.f_8");
_Static_assert(offsetof(GenObj_t12_arg1_db50ed, f_c) == 0xc, "GenObj_t12_arg1_db50ed.f_c");
_Static_assert(offsetof(GenObj_t12_arg1_db50ed, f_10) == 0x10, "GenObj_t12_arg1_db50ed.f_10");
struct GenObj_t12_arg0_c77ae2 {
    u8 pad_0[16];
    union __attribute__((packed)) {
        u32 f_10;
        GT_PTR32(void) f_10_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t12_arg0_c77ae2, f_10) == 0x10, "GenObj_t12_arg0_c77ae2.f_10");
#endif
struct GenObj_t12_000c53c4_tmp2 {
    u8 pad_0[196];
    float f_c4;
};
_Static_assert(offsetof(GenObj_t12_000c53c4_tmp2, f_c4) == 0xc4, "GenObj_t12_000c53c4_tmp2.f_c4");
struct GenObj_t12_arg0_56874f {
    u8 pad_0[196];
    float f_c4;
};
_Static_assert(offsetof(GenObj_t12_arg0_56874f, f_c4) == 0xc4, "GenObj_t12_arg0_56874f.f_c4");
struct GenObj_t12_arg0_d76d96 {
    u8 pad_0[4];
    union __attribute__((packed)) {
        u32 f_4;
        GT_PTR32(void) f_4_ptr;
    };
    union __attribute__((packed)) {
        u32 f_8;
        GT_PTR32(void) f_8_ptr;
    };
    float f_c;
    float f_10;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t12_arg0_d76d96, f_4) == 0x4, "GenObj_t12_arg0_d76d96.f_4");
_Static_assert(offsetof(GenObj_t12_arg0_d76d96, f_8) == 0x8, "GenObj_t12_arg0_d76d96.f_8");
_Static_assert(offsetof(GenObj_t12_arg0_d76d96, f_c) == 0xc, "GenObj_t12_arg0_d76d96.f_c");
_Static_assert(offsetof(GenObj_t12_arg0_d76d96, f_10) == 0x10, "GenObj_t12_arg0_d76d96.f_10");
#endif
struct GenObj_t12_000ca644_tmp {
    u8 pad_0[20];
    u32 f_14;
    u32 f_18;
    u32 f_1c;
};
_Static_assert(offsetof(GenObj_t12_000ca644_tmp, f_14) == 0x14, "GenObj_t12_000ca644_tmp.f_14");
_Static_assert(offsetof(GenObj_t12_000ca644_tmp, f_18) == 0x18, "GenObj_t12_000ca644_tmp.f_18");
_Static_assert(offsetof(GenObj_t12_000ca644_tmp, f_1c) == 0x1c, "GenObj_t12_000ca644_tmp.f_1c");
struct GenObj_t12_arg0_b6ab65 {
    u32 f_0;
    u8 pad_4[8];
    GT_PTR32(s32) f_c;
    u32 f_10;
    u8 pad_14[129];
    u8 f_95;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t12_arg0_b6ab65, f_0) == 0x0, "GenObj_t12_arg0_b6ab65.f_0");
_Static_assert(offsetof(GenObj_t12_arg0_b6ab65, f_c) == 0xc, "GenObj_t12_arg0_b6ab65.f_c");
_Static_assert(offsetof(GenObj_t12_arg0_b6ab65, f_10) == 0x10, "GenObj_t12_arg0_b6ab65.f_10");
_Static_assert(offsetof(GenObj_t12_arg0_b6ab65, f_95) == 0x95, "GenObj_t12_arg0_b6ab65.f_95");
#endif
struct GenObj_t12_000cbcd4_fval {
    float f_0;
    float f_4;
    u8 pad_8[4];
    float f_c;
    u8 pad_10[4];
    float f_14;
    float f_18;
};
_Static_assert(offsetof(GenObj_t12_000cbcd4_fval, f_0) == 0x0, "GenObj_t12_000cbcd4_fval.f_0");
_Static_assert(offsetof(GenObj_t12_000cbcd4_fval, f_4) == 0x4, "GenObj_t12_000cbcd4_fval.f_4");
_Static_assert(offsetof(GenObj_t12_000cbcd4_fval, f_c) == 0xc, "GenObj_t12_000cbcd4_fval.f_c");
_Static_assert(offsetof(GenObj_t12_000cbcd4_fval, f_14) == 0x14, "GenObj_t12_000cbcd4_fval.f_14");
_Static_assert(offsetof(GenObj_t12_000cbcd4_fval, f_18) == 0x18, "GenObj_t12_000cbcd4_fval.f_18");
struct GenObj_t12_arg0_5d9c91 {
    u8 pad_0[192];
    s32 f_c0;
    s32 f_c4;
    u8 pad_c8[1400];
    union __attribute__((packed)) {
        s32 f_640;
        GT_PTR32(void) f_640_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t12_arg0_5d9c91, f_c0) == 0xc0, "GenObj_t12_arg0_5d9c91.f_c0");
_Static_assert(offsetof(GenObj_t12_arg0_5d9c91, f_c4) == 0xc4, "GenObj_t12_arg0_5d9c91.f_c4");
_Static_assert(offsetof(GenObj_t12_arg0_5d9c91, f_640) == 0x640, "GenObj_t12_arg0_5d9c91.f_640");
#endif
extern float r2_fn_000f7a1c(s32 *object, void *object2, u32 *object3);
extern float r2_fn_000f7100(u32 value, float fvalue2, u32 value3, u32 value4);
extern float r2_fn_000b923c(float fvalue, s32 value2);
extern float r2_fn_000d2218(s32 *object, s32 value2);
extern float r2_fn_000bac3c(void *object);
extern float r2_fn_000f9c18(u32 value);
extern float r2_fn_000b9288(float fvalue, float fvalue2, s32 value3, void *object4, s32 value5, s32 value6, u32 value7);
extern s32 r2_fn_000d6880(s32 value);
extern s32 r2_fn_000db13c(s32 value, s32 value2);
extern s32 r2_fn_a_000d2218(s32 *object, s32 value2);
extern s32 r2_fn_000bbe70(void *object, void *object2);
extern u32 r2_fn_000fa2fc(s32 *object);
extern u32 r2_fn_a_000f7144(float value, float fvalue2, float fvalue3, u32 value4);
extern u32 r2_fn_000d6160(void *object);
extern u32 r2_fn_000fa3c0(u32 *object, s32 value2, void *object3, void *object4);
extern u32 r2_fn_000f7144(float fvalue, float fvalue2, float fvalue3, u32 value4);
extern u32 r2_fn_000e3f6c(s32 value);
extern u32 r2_fn_000e0b48(u32 value, u32 value2);
extern u32 r2_fn_a_000e0b48(void *, u32);
extern u32 r2_fn_000fa388(u32 *object, u32 value2, void *object3, void *object4);
extern u32 r2_fn_000fa470(u32 *object, s32 value2, void *object3, void *object4);
extern u32 r2_fn_000b7db8(void *object);
extern void r2_fn_000d5bbc(void *object, u32 value2_word, u32 value3_word);
extern u32 r2_fn_000f6b84(u32 value, void *object2, void *object3);
extern u32 r2_fn_a_000f6b84(void *, void *, void *);
extern u32 r2_fn_000e4a84(s32 value, s32 value2);
extern void * r2_fn_c_000d5f80(s32 value);
extern void * r2_fn_a_000d2358(u32 value);
extern void * r2_fn_a_000d6588(s32 value, void *object2);
extern void * r2_fn_c_000d72c8(u32 value, u32 value2);
extern s8 r2_fn_c_000e45e8(void *object);
extern void * r2_fn_000d6588(s32 value, s32 value2);
extern void * r2_fn_000ada0c(u32 value);
extern void r2_fn_000c4ae8(float fvalue, float fvalue2, void *object3);
extern void r2_fn_000cddac(u32 *object, u32 *object2);
extern void r2_fn_000b8c9c(void *object);
extern void r2_fn_c_00375a88(void *object, const void *object2, u32 value3);
extern void r2_fn_c_000cddac(void *object, void *object2);
extern void r2_fn_000ced10(u32 value, void *object2, void *object3);
extern void r2_fn_000cdf30(void *object);
extern void r2_fn_a_000b8a5c(void *object);
extern void r2_fn_000b90c4(void *object, float);
extern void r2_fn_000e3f1c(s32 value);
extern void r2_fn_000cef9c(void *object);
extern void r2_fn_000c45e4(float fvalue, void *object2, void *object3, u32 value4_word);
extern void r2_fn_000c5088(float fvalue, void *object2);
extern void r2_fn_000e5614(void *object);

typedef struct GenObj_t11_arg0_c70b4e GenObj_t11_arg0_c70b4e;
typedef struct GenObj_t11_GenObjNest_000dac58_1 GenObj_t11_GenObjNest_000dac58_1;
typedef struct GenObj_t11_arg0_602a0e GenObj_t11_arg0_602a0e;
typedef struct GenObj_t11_000ddb90_tmp2 GenObj_t11_000ddb90_tmp2;
typedef struct GenObj_t11_arg0_682b06 GenObj_t11_arg0_682b06;
typedef struct GenObj_t11_000e0dfc_tmp3 GenObj_t11_000e0dfc_tmp3;
typedef struct GenObj_t11_arg2_cd63f9 GenObj_t11_arg2_cd63f9;
typedef struct GenObj_t11_arg1_b293d0 GenObj_t11_arg1_b293d0;
typedef struct GenObj_t11_arg0_4518ee GenObj_t11_arg0_4518ee;
typedef struct GenObj_t11_arg0_59ef09 GenObj_t11_arg0_59ef09;
typedef struct GenObj_t11_arg0_f8810e GenObj_t11_arg0_f8810e;
typedef struct GenObj_t11_arg0_7351f7 GenObj_t11_arg0_7351f7;
typedef struct GenObj_t11_000d04bc_ptr GenObj_t11_000d04bc_ptr;
typedef struct GenObj_t11_000d04bc_ptr3 GenObj_t11_000d04bc_ptr3;
typedef struct GenObj_t11_arg0_d70e03 GenObj_t11_arg0_d70e03;
typedef struct GenObj_t11_arg0_0a8bc1 GenObj_t11_arg0_0a8bc1;
typedef struct GenObj_t11_000d2ecc_tmp GenObj_t11_000d2ecc_tmp;
typedef struct GenObj_t11_arg0_aa7ee0 GenObj_t11_arg0_aa7ee0;
typedef struct GenObj_t11_000e455c_tmp2 GenObj_t11_000e455c_tmp2;
typedef struct GenObj_t11_arg0_0ea6e3 GenObj_t11_arg0_0ea6e3;
typedef struct GenObj_t11_GenObjNest_000e4920_1 GenObj_t11_GenObjNest_000e4920_1;
typedef struct GenObj_t11_arg0_373954 GenObj_t11_arg0_373954;
typedef struct GenObj_t11_000d6c34_ptr GenObj_t11_000d6c34_ptr;
typedef struct GenObj_t11_GenObjNest_000d6c34_1 GenObj_t11_GenObjNest_000d6c34_1;
typedef struct GenObj_t11_arg0_dfb6d6 GenObj_t11_arg0_dfb6d6;
typedef struct GenObj_t11_000e1b9c_tmp GenObj_t11_000e1b9c_tmp;
typedef struct GenObj_t11_GenObjNest_000e1b9c_1 GenObj_t11_GenObjNest_000e1b9c_1;
typedef struct GenObj_t11_arg2_183d94 GenObj_t11_arg2_183d94;
typedef struct GenObj_t11_000ad6e0_tmp2 GenObj_t11_000ad6e0_tmp2;
typedef struct GenObj_t11_arg0_41c460 GenObj_t11_arg0_41c460;
typedef struct GenObj_t11_arg1_fb118b GenObj_t11_arg1_fb118b;
typedef struct GenObj_t11_arg0_cbe165 GenObj_t11_arg0_cbe165;
typedef struct GenObj_t11_arg1_1f5de6 GenObj_t11_arg1_1f5de6;
typedef struct GenObj_t11_000c0754_tmp GenObj_t11_000c0754_tmp;
typedef struct GenObj_t11_000c1324_tmp GenObj_t11_000c1324_tmp;
typedef struct GenObj_t11_arg0_100bfc GenObj_t11_arg0_100bfc;
typedef struct GenObj_t11_000d3d04_tmp GenObj_t11_000d3d04_tmp;
typedef struct GenObj_t11_000ddadc_tmp2 GenObj_t11_000ddadc_tmp2;
typedef struct GenFrame_000afd38 GenFrame_000afd38;
typedef struct GenFrame_000ad7a8 GenFrame_000ad7a8;
struct GenFrame_000afd38 {
    s32 f_20[4];
} __attribute__((aligned(16)));
_Static_assert(offsetof(GenFrame_000afd38, f_20) == 0x0, "GenFrame_000afd38.f_20");
struct GenFrame_000ad7a8 {
    u32 f_100;
    u32 f_fc;
    u32 f_f8;
    u32 f_f4;
    u8 f_f0[192];
} __attribute__((aligned(16)));
_Static_assert(offsetof(GenFrame_000ad7a8, f_100) == 0x0, "GenFrame_000ad7a8.f_100");
_Static_assert(offsetof(GenFrame_000ad7a8, f_fc) == 0x4, "GenFrame_000ad7a8.f_fc");
_Static_assert(offsetof(GenFrame_000ad7a8, f_f8) == 0x8, "GenFrame_000ad7a8.f_f8");
_Static_assert(offsetof(GenFrame_000ad7a8, f_f4) == 0xc, "GenFrame_000ad7a8.f_f4");
_Static_assert(offsetof(GenFrame_000ad7a8, f_f0) == 0x10, "GenFrame_000ad7a8.f_f0");
struct GenObj_t11_arg0_c70b4e {
    u8 pad_0[304];
    GT_PTR32(GenObj_t11_GenObjNest_000dac58_1) f_130;
    u8 pad_134[1160];
    u8 f_5bc;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t11_arg0_c70b4e, f_130) == 0x130, "GenObj_t11_arg0_c70b4e.f_130");
_Static_assert(offsetof(GenObj_t11_arg0_c70b4e, f_5bc) == 0x5bc, "GenObj_t11_arg0_c70b4e.f_5bc");
#endif
struct GenObj_t11_GenObjNest_000dac58_1 {
    u8 pad_0[4];
    u16 f_4;
};
_Static_assert(offsetof(GenObj_t11_GenObjNest_000dac58_1, f_4) == 0x4, "GenObj_t11_GenObjNest_000dac58_1.f_4");
struct GenObj_t11_arg0_602a0e {
    u8 pad_0[192];
    union __attribute__((packed)) {
        u32 f_c0;
        GT_PTR32(void) f_c0_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t11_arg0_602a0e, f_c0) == 0xc0, "GenObj_t11_arg0_602a0e.f_c0");
#endif
struct GenObj_t11_000ddb90_tmp2 {
    u8 pad_0[20];
    s8 f_14;
    s8 f_15;
    u8 pad_16[486];
    s32 f_1fc;
};
_Static_assert(offsetof(GenObj_t11_000ddb90_tmp2, f_14) == 0x14, "GenObj_t11_000ddb90_tmp2.f_14");
_Static_assert(offsetof(GenObj_t11_000ddb90_tmp2, f_15) == 0x15, "GenObj_t11_000ddb90_tmp2.f_15");
_Static_assert(offsetof(GenObj_t11_000ddb90_tmp2, f_1fc) == 0x1fc, "GenObj_t11_000ddb90_tmp2.f_1fc");
struct GenObj_t11_arg0_682b06 {
    union __attribute__((packed)) {
        s32 f_0;
        GT_PTR32(void) f_0_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t11_arg0_682b06, f_0) == 0x0, "GenObj_t11_arg0_682b06.f_0");
#endif
struct GenObj_t11_000e0dfc_tmp3 {
    u8 pad_0[376];
    s16 f_178;
    s16 f_17a;
    u8 pad_17c[4];
    u32 f_180;
    u32 f_184;
};
_Static_assert(offsetof(GenObj_t11_000e0dfc_tmp3, f_178) == 0x178, "GenObj_t11_000e0dfc_tmp3.f_178");
_Static_assert(offsetof(GenObj_t11_000e0dfc_tmp3, f_17a) == 0x17a, "GenObj_t11_000e0dfc_tmp3.f_17a");
_Static_assert(offsetof(GenObj_t11_000e0dfc_tmp3, f_180) == 0x180, "GenObj_t11_000e0dfc_tmp3.f_180");
_Static_assert(offsetof(GenObj_t11_000e0dfc_tmp3, f_184) == 0x184, "GenObj_t11_000e0dfc_tmp3.f_184");
struct GenObj_t11_arg2_cd63f9 {
    u32 f_0;
    u32 f_4;
};
_Static_assert(offsetof(GenObj_t11_arg2_cd63f9, f_0) == 0x0, "GenObj_t11_arg2_cd63f9.f_0");
_Static_assert(offsetof(GenObj_t11_arg2_cd63f9, f_4) == 0x4, "GenObj_t11_arg2_cd63f9.f_4");
struct GenObj_t11_arg1_b293d0 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
};
_Static_assert(offsetof(GenObj_t11_arg1_b293d0, f_0) == 0x0, "GenObj_t11_arg1_b293d0.f_0");
_Static_assert(offsetof(GenObj_t11_arg1_b293d0, f_4) == 0x4, "GenObj_t11_arg1_b293d0.f_4");
_Static_assert(offsetof(GenObj_t11_arg1_b293d0, f_8) == 0x8, "GenObj_t11_arg1_b293d0.f_8");
_Static_assert(offsetof(GenObj_t11_arg1_b293d0, f_c) == 0xc, "GenObj_t11_arg1_b293d0.f_c");
struct GenObj_t11_arg0_4518ee {
    u8 pad_0[352];
    u32 f_160;
    u32 f_164;
    u32 f_168;
    u32 f_16c;
    u32 f_170;
    u32 f_174;
    u32 f_178;
    u32 f_17c;
    u8 pad_180[256];
    u8 f_280;
};
_Static_assert(offsetof(GenObj_t11_arg0_4518ee, f_160) == 0x160, "GenObj_t11_arg0_4518ee.f_160");
_Static_assert(offsetof(GenObj_t11_arg0_4518ee, f_164) == 0x164, "GenObj_t11_arg0_4518ee.f_164");
_Static_assert(offsetof(GenObj_t11_arg0_4518ee, f_168) == 0x168, "GenObj_t11_arg0_4518ee.f_168");
_Static_assert(offsetof(GenObj_t11_arg0_4518ee, f_16c) == 0x16c, "GenObj_t11_arg0_4518ee.f_16c");
_Static_assert(offsetof(GenObj_t11_arg0_4518ee, f_170) == 0x170, "GenObj_t11_arg0_4518ee.f_170");
_Static_assert(offsetof(GenObj_t11_arg0_4518ee, f_174) == 0x174, "GenObj_t11_arg0_4518ee.f_174");
_Static_assert(offsetof(GenObj_t11_arg0_4518ee, f_178) == 0x178, "GenObj_t11_arg0_4518ee.f_178");
_Static_assert(offsetof(GenObj_t11_arg0_4518ee, f_17c) == 0x17c, "GenObj_t11_arg0_4518ee.f_17c");
_Static_assert(offsetof(GenObj_t11_arg0_4518ee, f_280) == 0x280, "GenObj_t11_arg0_4518ee.f_280");
struct GenObj_t11_arg0_59ef09 {
    s32 f_0;
    s32 f_4;
    GT_PTR32(u32) f_8;
    s32 f_c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t11_arg0_59ef09, f_0) == 0x0, "GenObj_t11_arg0_59ef09.f_0");
_Static_assert(offsetof(GenObj_t11_arg0_59ef09, f_4) == 0x4, "GenObj_t11_arg0_59ef09.f_4");
_Static_assert(offsetof(GenObj_t11_arg0_59ef09, f_8) == 0x8, "GenObj_t11_arg0_59ef09.f_8");
_Static_assert(offsetof(GenObj_t11_arg0_59ef09, f_c) == 0xc, "GenObj_t11_arg0_59ef09.f_c");
#endif
struct GenObj_t11_arg0_f8810e {
    u8 pad_0[236];
    float f_ec;
    float f_f0;
    u8 pad_f4[48];
    union __attribute__((packed)) {
        s32 f_124;
        u32 f_124_u32;
    };
};
_Static_assert(offsetof(GenObj_t11_arg0_f8810e, f_ec) == 0xec, "GenObj_t11_arg0_f8810e.f_ec");
_Static_assert(offsetof(GenObj_t11_arg0_f8810e, f_f0) == 0xf0, "GenObj_t11_arg0_f8810e.f_f0");
_Static_assert(offsetof(GenObj_t11_arg0_f8810e, f_124) == 0x124, "GenObj_t11_arg0_f8810e.f_124");
struct GenObj_t11_arg0_7351f7 {
    u8 pad_0[12];
    union __attribute__((packed)) {
        u32 f_c;
        GT_PTR32(void) f_c_ptr;
    };
    u8 pad_10[156];
    float f_ac;
    u8 pad_b0[44];
    float f_dc;
    u32 f_e0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t11_arg0_7351f7, f_c) == 0xc, "GenObj_t11_arg0_7351f7.f_c");
_Static_assert(offsetof(GenObj_t11_arg0_7351f7, f_ac) == 0xac, "GenObj_t11_arg0_7351f7.f_ac");
_Static_assert(offsetof(GenObj_t11_arg0_7351f7, f_dc) == 0xdc, "GenObj_t11_arg0_7351f7.f_dc");
_Static_assert(offsetof(GenObj_t11_arg0_7351f7, f_e0) == 0xe0, "GenObj_t11_arg0_7351f7.f_e0");
#endif
struct GenObj_t11_000d04bc_ptr {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u8 pad_10[4];
    u32 f_14;
};
_Static_assert(offsetof(GenObj_t11_000d04bc_ptr, f_0) == 0x0, "GenObj_t11_000d04bc_ptr.f_0");
_Static_assert(offsetof(GenObj_t11_000d04bc_ptr, f_4) == 0x4, "GenObj_t11_000d04bc_ptr.f_4");
_Static_assert(offsetof(GenObj_t11_000d04bc_ptr, f_8) == 0x8, "GenObj_t11_000d04bc_ptr.f_8");
_Static_assert(offsetof(GenObj_t11_000d04bc_ptr, f_c) == 0xc, "GenObj_t11_000d04bc_ptr.f_c");
_Static_assert(offsetof(GenObj_t11_000d04bc_ptr, f_14) == 0x14, "GenObj_t11_000d04bc_ptr.f_14");
struct GenObj_t11_000d04bc_ptr3 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
};
_Static_assert(offsetof(GenObj_t11_000d04bc_ptr3, f_0) == 0x0, "GenObj_t11_000d04bc_ptr3.f_0");
_Static_assert(offsetof(GenObj_t11_000d04bc_ptr3, f_4) == 0x4, "GenObj_t11_000d04bc_ptr3.f_4");
_Static_assert(offsetof(GenObj_t11_000d04bc_ptr3, f_8) == 0x8, "GenObj_t11_000d04bc_ptr3.f_8");
_Static_assert(offsetof(GenObj_t11_000d04bc_ptr3, f_c) == 0xc, "GenObj_t11_000d04bc_ptr3.f_c");
_Static_assert(offsetof(GenObj_t11_000d04bc_ptr3, f_10) == 0x10, "GenObj_t11_000d04bc_ptr3.f_10");
_Static_assert(offsetof(GenObj_t11_000d04bc_ptr3, f_14) == 0x14, "GenObj_t11_000d04bc_ptr3.f_14");
struct GenObj_t11_arg0_d70e03 {
    u8 pad_0[312];
    union __attribute__((packed)) {
        u32 f_138;
        GT_PTR32(void) f_138_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t11_arg0_d70e03, f_138) == 0x138, "GenObj_t11_arg0_d70e03.f_138");
#endif
struct GenObj_t11_arg0_0a8bc1 {
    u8 pad_0[144];
    u32 f_90;
    u32 f_94;
    u8 pad_98[40];
    union __attribute__((packed)) {
        u32 f_c0;
        u32 f_c0_ptr;
        GT_PTR32(GenObj_t11_000d2ecc_tmp) f_c0_item;
    };
    u8 pad_c4[1364];
    u32 f_618;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t11_arg0_0a8bc1, f_90) == 0x90, "GenObj_t11_arg0_0a8bc1.f_90");
_Static_assert(offsetof(GenObj_t11_arg0_0a8bc1, f_94) == 0x94, "GenObj_t11_arg0_0a8bc1.f_94");
_Static_assert(offsetof(GenObj_t11_arg0_0a8bc1, f_c0) == 0xc0, "GenObj_t11_arg0_0a8bc1.f_c0");
_Static_assert(offsetof(GenObj_t11_arg0_0a8bc1, f_618) == 0x618, "GenObj_t11_arg0_0a8bc1.f_618");
#endif
struct GenObj_t11_000d2ecc_tmp {
    u8 pad_0[4];
    s32 f_4;
    u8 pad_8[684];
    union __attribute__((packed)) {
        s8 f_2b4;
        u8 f_2b4_u8;
    };
    u8 pad_2b5[19];
    u32 f_2c8;
    u8 pad_2cc[4];
    u64 f_2d0;
    u8 pad_2d8[0x20];
};
_Static_assert(offsetof(GenObj_t11_000d2ecc_tmp, f_4) == 0x4, "GenObj_t11_000d2ecc_tmp.f_4");
_Static_assert(offsetof(GenObj_t11_000d2ecc_tmp, f_2b4) == 0x2b4, "GenObj_t11_000d2ecc_tmp.f_2b4");
_Static_assert(offsetof(GenObj_t11_000d2ecc_tmp, f_2c8) == 0x2c8, "GenObj_t11_000d2ecc_tmp.f_2c8");
_Static_assert(offsetof(GenObj_t11_000d2ecc_tmp, f_2d0) == 0x2d0, "GenObj_t11_000d2ecc_tmp.f_2d0");
struct GenObj_t11_arg0_aa7ee0 {
    u8 pad_0[28];
    s32 f_1c;
    u8 pad_20[696];
    s32 f_2d8;
    s32 f_2dc;
    u8 pad_2e0[4];
    GT_PTR32(GenObj_t11_000e455c_tmp2) f_2e4;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t11_arg0_aa7ee0, f_1c) == 0x1c, "GenObj_t11_arg0_aa7ee0.f_1c");
_Static_assert(offsetof(GenObj_t11_arg0_aa7ee0, f_2d8) == 0x2d8, "GenObj_t11_arg0_aa7ee0.f_2d8");
_Static_assert(offsetof(GenObj_t11_arg0_aa7ee0, f_2dc) == 0x2dc, "GenObj_t11_arg0_aa7ee0.f_2dc");
_Static_assert(offsetof(GenObj_t11_arg0_aa7ee0, f_2e4) == 0x2e4, "GenObj_t11_arg0_aa7ee0.f_2e4");
#endif
struct GenObj_t11_000e455c_tmp2 {
    u8 pad_0[24];
    s32 f_18;
    s32 f_1c;
};
_Static_assert(offsetof(GenObj_t11_000e455c_tmp2, f_18) == 0x18, "GenObj_t11_000e455c_tmp2.f_18");
_Static_assert(offsetof(GenObj_t11_000e455c_tmp2, f_1c) == 0x1c, "GenObj_t11_000e455c_tmp2.f_1c");
struct GenObj_t11_arg0_0ea6e3 {
    u8 pad_0[4];
    s32 f_4;
    u8 pad_8[8];
    u8 f_10;
    u8 pad_11[11];
    s32 f_1c;
    u8 pad_20[660];
    u8 f_2b4;
    u8 pad_2b5[2];
    u8 f_2b7;
    u8 pad_2b8[44];
    GT_PTR32(GenObj_t11_GenObjNest_000e4920_1) f_2e4;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t11_arg0_0ea6e3, f_4) == 0x4, "GenObj_t11_arg0_0ea6e3.f_4");
_Static_assert(offsetof(GenObj_t11_arg0_0ea6e3, f_10) == 0x10, "GenObj_t11_arg0_0ea6e3.f_10");
_Static_assert(offsetof(GenObj_t11_arg0_0ea6e3, f_1c) == 0x1c, "GenObj_t11_arg0_0ea6e3.f_1c");
_Static_assert(offsetof(GenObj_t11_arg0_0ea6e3, f_2b4) == 0x2b4, "GenObj_t11_arg0_0ea6e3.f_2b4");
_Static_assert(offsetof(GenObj_t11_arg0_0ea6e3, f_2b7) == 0x2b7, "GenObj_t11_arg0_0ea6e3.f_2b7");
_Static_assert(offsetof(GenObj_t11_arg0_0ea6e3, f_2e4) == 0x2e4, "GenObj_t11_arg0_0ea6e3.f_2e4");
#endif
struct GenObj_t11_GenObjNest_000e4920_1 {
    u8 pad_0[3];
    s8 f_3;
};
_Static_assert(offsetof(GenObj_t11_GenObjNest_000e4920_1, f_3) == 0x3, "GenObj_t11_GenObjNest_000e4920_1.f_3");
struct GenObj_t11_arg0_373954 {
    u8 pad_0[304];
    GT_PTR32(GenObj_t11_000d6c34_ptr) f_130;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t11_arg0_373954, f_130) == 0x130, "GenObj_t11_arg0_373954.f_130");
#endif
struct GenObj_t11_000d6c34_ptr {
    union __attribute__((packed)) {
        u32 f_0;
        u64 f_0_u64;
    };
    u8 pad_8[52];
    union __attribute__((packed)) {
        s32 f_3c;
        u32 f_3c_u32;
    };
};
_Static_assert(offsetof(GenObj_t11_000d6c34_ptr, f_0) == 0x0, "GenObj_t11_000d6c34_ptr.f_0");
_Static_assert(offsetof(GenObj_t11_000d6c34_ptr, f_3c) == 0x3c, "GenObj_t11_000d6c34_ptr.f_3c");
struct GenObj_t11_GenObjNest_000d6c34_1 {
    u8 pad_0[60];
    s32 f_3c;
};
_Static_assert(offsetof(GenObj_t11_GenObjNest_000d6c34_1, f_3c) == 0x3c, "GenObj_t11_GenObjNest_000d6c34_1.f_3c");
struct GenObj_t11_arg0_dfb6d6 {
    GT_PTR32(GenObj_t11_000e1b9c_tmp) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t11_arg0_dfb6d6, f_0) == 0x0, "GenObj_t11_arg0_dfb6d6.f_0");
#endif
struct GenObj_t11_000e1b9c_tmp {
    u8 pad_0[168];
    GT_PTR32(GenObj_t11_000e1b9c_tmp) f_a8;
    u8 pad_ac[1144];
    union __attribute__((packed)) {
        u32 f_524;
        u8 f_524_u8;
    };
    u8 pad_528[12];
    s32 f_534;
    u8 pad_538[16];
    s32 f_548;
    s32 f_54c;
    s32 f_550;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t11_000e1b9c_tmp, f_a8) == 0xa8, "GenObj_t11_000e1b9c_tmp.f_a8");
_Static_assert(offsetof(GenObj_t11_000e1b9c_tmp, f_524) == 0x524, "GenObj_t11_000e1b9c_tmp.f_524");
_Static_assert(offsetof(GenObj_t11_000e1b9c_tmp, f_534) == 0x534, "GenObj_t11_000e1b9c_tmp.f_534");
_Static_assert(offsetof(GenObj_t11_000e1b9c_tmp, f_548) == 0x548, "GenObj_t11_000e1b9c_tmp.f_548");
_Static_assert(offsetof(GenObj_t11_000e1b9c_tmp, f_54c) == 0x54c, "GenObj_t11_000e1b9c_tmp.f_54c");
_Static_assert(offsetof(GenObj_t11_000e1b9c_tmp, f_550) == 0x550, "GenObj_t11_000e1b9c_tmp.f_550");
#endif
struct GenObj_t11_GenObjNest_000e1b9c_1 {
    u8 pad_0[1316];
    u8 f_524;
};
_Static_assert(offsetof(GenObj_t11_GenObjNest_000e1b9c_1, f_524) == 0x524, "GenObj_t11_GenObjNest_000e1b9c_1.f_524");
struct GenObj_t11_arg2_183d94 {
    u8 f_0;
    u8 f_1;
    u8 f_2;
    u8 f_3;
    u8 pad_4[1];
    u8 f_5;
    u8 pad_6[2];
    u8 f_8;
    u8 f_9;
    u8 f_a;
    u8 pad_b[1];
    u8 f_c;
    u8 f_d;
    u8 f_e;
};
_Static_assert(offsetof(GenObj_t11_arg2_183d94, f_0) == 0x0, "GenObj_t11_arg2_183d94.f_0");
_Static_assert(offsetof(GenObj_t11_arg2_183d94, f_1) == 0x1, "GenObj_t11_arg2_183d94.f_1");
_Static_assert(offsetof(GenObj_t11_arg2_183d94, f_2) == 0x2, "GenObj_t11_arg2_183d94.f_2");
_Static_assert(offsetof(GenObj_t11_arg2_183d94, f_3) == 0x3, "GenObj_t11_arg2_183d94.f_3");
_Static_assert(offsetof(GenObj_t11_arg2_183d94, f_5) == 0x5, "GenObj_t11_arg2_183d94.f_5");
_Static_assert(offsetof(GenObj_t11_arg2_183d94, f_8) == 0x8, "GenObj_t11_arg2_183d94.f_8");
_Static_assert(offsetof(GenObj_t11_arg2_183d94, f_9) == 0x9, "GenObj_t11_arg2_183d94.f_9");
_Static_assert(offsetof(GenObj_t11_arg2_183d94, f_a) == 0xa, "GenObj_t11_arg2_183d94.f_a");
_Static_assert(offsetof(GenObj_t11_arg2_183d94, f_c) == 0xc, "GenObj_t11_arg2_183d94.f_c");
_Static_assert(offsetof(GenObj_t11_arg2_183d94, f_d) == 0xd, "GenObj_t11_arg2_183d94.f_d");
_Static_assert(offsetof(GenObj_t11_arg2_183d94, f_e) == 0xe, "GenObj_t11_arg2_183d94.f_e");
struct GenObj_t11_000ad6e0_tmp2 {
    u8 pad_0[9];
    u8 f_9;
    u8 f_a;
    u8 f_b;
    u8 f_c;
    u8 f_d;
    u8 pad_e[5];
    u8 f_13;
    u8 f_14;
    u8 f_15;
    u8 f_16;
    u8 f_17;
    union __attribute__((packed)) {
        s8 f_18;
        u8 f_18_u8;
    };
};
_Static_assert(offsetof(GenObj_t11_000ad6e0_tmp2, f_9) == 0x9, "GenObj_t11_000ad6e0_tmp2.f_9");
_Static_assert(offsetof(GenObj_t11_000ad6e0_tmp2, f_a) == 0xa, "GenObj_t11_000ad6e0_tmp2.f_a");
_Static_assert(offsetof(GenObj_t11_000ad6e0_tmp2, f_b) == 0xb, "GenObj_t11_000ad6e0_tmp2.f_b");
_Static_assert(offsetof(GenObj_t11_000ad6e0_tmp2, f_c) == 0xc, "GenObj_t11_000ad6e0_tmp2.f_c");
_Static_assert(offsetof(GenObj_t11_000ad6e0_tmp2, f_d) == 0xd, "GenObj_t11_000ad6e0_tmp2.f_d");
_Static_assert(offsetof(GenObj_t11_000ad6e0_tmp2, f_13) == 0x13, "GenObj_t11_000ad6e0_tmp2.f_13");
_Static_assert(offsetof(GenObj_t11_000ad6e0_tmp2, f_14) == 0x14, "GenObj_t11_000ad6e0_tmp2.f_14");
_Static_assert(offsetof(GenObj_t11_000ad6e0_tmp2, f_15) == 0x15, "GenObj_t11_000ad6e0_tmp2.f_15");
_Static_assert(offsetof(GenObj_t11_000ad6e0_tmp2, f_16) == 0x16, "GenObj_t11_000ad6e0_tmp2.f_16");
_Static_assert(offsetof(GenObj_t11_000ad6e0_tmp2, f_17) == 0x17, "GenObj_t11_000ad6e0_tmp2.f_17");
_Static_assert(offsetof(GenObj_t11_000ad6e0_tmp2, f_18) == 0x18, "GenObj_t11_000ad6e0_tmp2.f_18");
struct GenObj_t11_arg0_41c460 {
    u8 pad_0[716];
    u32 f_2cc;
};
_Static_assert(offsetof(GenObj_t11_arg0_41c460, f_2cc) == 0x2cc, "GenObj_t11_arg0_41c460.f_2cc");
struct GenObj_t11_arg1_fb118b {
    u8 pad_0[8];
    union __attribute__((packed)) {
        s32 f_8;
        GT_PTR32(void) f_8_ptr;
    };
    u8 pad_c[4];
    u8 f_10[0x2bc];
    s32 f_2cc[23];
    s8 f_328;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t11_arg1_fb118b, f_8) == 0x8, "GenObj_t11_arg1_fb118b.f_8");
_Static_assert(offsetof(GenObj_t11_arg1_fb118b, f_10) == 0x10, "GenObj_t11_arg1_fb118b.f_10");
_Static_assert(offsetof(GenObj_t11_arg1_fb118b, f_2cc) == 0x2cc, "GenObj_t11_arg1_fb118b.f_2cc");
_Static_assert(offsetof(GenObj_t11_arg1_fb118b, f_328) == 0x328, "GenObj_t11_arg1_fb118b.f_328");
#endif
struct GenObj_t11_arg0_cbe165 {
    u8 pad_0[12];
    u32 f_c;
    u32 f_10;
    u8 pad_14[16];
    union __attribute__((packed)) {
        u32 f_24;
        GT_PTR32(void) f_24_ptr;
    };
    u8 pad_28[4];
    u32 f_2c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t11_arg0_cbe165, f_c) == 0xc, "GenObj_t11_arg0_cbe165.f_c");
_Static_assert(offsetof(GenObj_t11_arg0_cbe165, f_10) == 0x10, "GenObj_t11_arg0_cbe165.f_10");
_Static_assert(offsetof(GenObj_t11_arg0_cbe165, f_24) == 0x24, "GenObj_t11_arg0_cbe165.f_24");
_Static_assert(offsetof(GenObj_t11_arg0_cbe165, f_2c) == 0x2c, "GenObj_t11_arg0_cbe165.f_2c");
#endif
struct GenObj_t11_arg1_1f5de6 {
    u8 pad_0[12];
    u32 f_c;
    u32 f_10;
    u8 pad_14[24];
    u32 f_2c;
};
_Static_assert(offsetof(GenObj_t11_arg1_1f5de6, f_c) == 0xc, "GenObj_t11_arg1_1f5de6.f_c");
_Static_assert(offsetof(GenObj_t11_arg1_1f5de6, f_10) == 0x10, "GenObj_t11_arg1_1f5de6.f_10");
_Static_assert(offsetof(GenObj_t11_arg1_1f5de6, f_2c) == 0x2c, "GenObj_t11_arg1_1f5de6.f_2c");
struct GenObj_t11_000c0754_tmp {
    u8 pad_0[156];
    float f_9c;
    u8 pad_a0[1];
    s8 f_a1;
};
_Static_assert(offsetof(GenObj_t11_000c0754_tmp, f_9c) == 0x9c, "GenObj_t11_000c0754_tmp.f_9c");
_Static_assert(offsetof(GenObj_t11_000c0754_tmp, f_a1) == 0xa1, "GenObj_t11_000c0754_tmp.f_a1");
struct GenObj_t11_000c1324_tmp {
    u8 pad_0[2];
    s8 f_2;
};
_Static_assert(offsetof(GenObj_t11_000c1324_tmp, f_2) == 0x2, "GenObj_t11_000c1324_tmp.f_2");
struct GenObj_t11_arg0_100bfc {
    u8 pad_0[192];
    GT_PTR32(GenObj_t11_000d3d04_tmp) f_c0;
    u8 pad_c4[1404];
    s32 f_640;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t11_arg0_100bfc, f_c0) == 0xc0, "GenObj_t11_arg0_100bfc.f_c0");
_Static_assert(offsetof(GenObj_t11_arg0_100bfc, f_640) == 0x640, "GenObj_t11_arg0_100bfc.f_640");
#endif
struct GenObj_t11_000d3d04_tmp {
    u8 pad_0[28];
    s32 f_1c;
    u8 pad_20[476];
    union { GT_PTR32(GenObj_t11_000d3d04_tmp) f_1fc; s32 f_1fc_s32; };
    u8 pad_200[180];
    s8 f_2b4;
    u8 pad_2b5[19];
    s32 f_2c8;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t11_000d3d04_tmp, f_1c) == 0x1c, "GenObj_t11_000d3d04_tmp.f_1c");
_Static_assert(offsetof(GenObj_t11_000d3d04_tmp, f_1fc) == 0x1fc, "GenObj_t11_000d3d04_tmp.f_1fc");
_Static_assert(offsetof(GenObj_t11_000d3d04_tmp, f_2b4) == 0x2b4, "GenObj_t11_000d3d04_tmp.f_2b4");
_Static_assert(offsetof(GenObj_t11_000d3d04_tmp, f_2c8) == 0x2c8, "GenObj_t11_000d3d04_tmp.f_2c8");
#endif
struct GenObj_t11_000ddadc_tmp2 {
    u8 pad_0[4];
    s32 f_4;
    u8 pad_8[4];
    s32 f_c;
    s8 f_10;
    u8 pad_11[491];
    s32 f_1fc;
};
_Static_assert(offsetof(GenObj_t11_000ddadc_tmp2, f_4) == 0x4, "GenObj_t11_000ddadc_tmp2.f_4");
_Static_assert(offsetof(GenObj_t11_000ddadc_tmp2, f_c) == 0xc, "GenObj_t11_000ddadc_tmp2.f_c");
_Static_assert(offsetof(GenObj_t11_000ddadc_tmp2, f_10) == 0x10, "GenObj_t11_000ddadc_tmp2.f_10");
_Static_assert(offsetof(GenObj_t11_000ddadc_tmp2, f_1fc) == 0x1fc, "GenObj_t11_000ddadc_tmp2.f_1fc");
extern float r2_fn_000b9a50(float fvalue, void *object2, void *object3, void *object4, void *object5);
extern float r2_fn_000bf808(void *object, void *object2);
extern s32 r2_fn_000d61c8(u32 value, u32 value2);
extern s32 r2_fn_b_000d22fc(void *object, u32 value2);
extern s32 r2_fn_000d6788(void *object, s32 value2);
extern s8 r2_fn_a_000e45e8(void *object);
extern u32 r2_fn_000da8d4(void *object, s32 value2);
extern u32 r2_fn_003ad63c(u32 value, u32 value2);
extern u32 r2_fn_p_003ad63c(u32 value, void *buf);
extern u32 r2_fn_a_000da8d4(void *object, s32 value2);
extern u32 r2_fn_003ad610(void *object, u32 value2);
extern u32 r2_fn_p_003ad610(void *object, void *buf);
extern u32 r2_fn_000da24c(void *object, u32 value2_word, s32 value3);
extern u32 r2_fn_003ad5e4(void *object, void *object2);
extern u64 r2_fn_000d5c24(void *object, u32, u32, u32);
extern u32 r2_fn_000ad6a4(s32 value);
extern u8 r2_fn_000b7b98(void *object);
extern void * r2_fn_c_000c10c4(void *object, void *object2);
extern void * r2_fn_00304a58(void *object);
extern void * r2_fn_a_000d61c8(u32 value, u32 value2);
extern void * r2_fn_000ddadc(void *object, s32 value2);
extern void * r2_fn_a_000b7b98(void *object);
extern void * r2_fn_a_000fa518(void *object);
extern void r2_fn_0032a2b8(u32 value);
extern void r2_fn_000c01ac(u32 value, u32 value2, u32 value3, void *object4, u32 value5);
extern void r2_fn_000cc924(s32 value, u32 value2);
extern void r2_fn_000b744c(void *object, u32 value2, u32 *object3, void *object4, u32 value5);
extern void r2_fn_000bf8ac(u32 value, u32 value2, u32 value3);
extern void r2_fn_000e5520(void *object, u32 value2);
extern void r2_fn_000bf858(void *object, void *object2);
extern void r2_fn_000cdfbc(u32 value, u32 value2, u32 value3_word);
extern void r2_fn_a_000d5bbc(void *object, u32 value2_word, u32 value3_word);
extern void r2_fn_000b6424(s32 *object, u32 *object2, u32 value3);
extern void r2_fn_000bfd5c(u32 value, u32 value2, u32 value3, void *object4, u32 value5);

typedef struct GenObj_t10_arg0_396fdd GenObj_t10_arg0_396fdd;
typedef struct GenObj_t10_000e1148_ptr GenObj_t10_000e1148_ptr;
typedef struct GenObj_t10_GenObjNest_000e1148_1 GenObj_t10_GenObjNest_000e1148_1;
typedef struct GenObj_t10_arg0_78b684 GenObj_t10_arg0_78b684;
typedef struct GenObj_t10_000abb3c_tmp GenObj_t10_000abb3c_tmp;
typedef struct GenObj_t10_GenObjNest_000abb3c_1 GenObj_t10_GenObjNest_000abb3c_1;
typedef struct GenObj_t10_arg0_b66264 GenObj_t10_arg0_b66264;
typedef struct GenObj_t10_arg1_0db3f7 GenObj_t10_arg1_0db3f7;
typedef struct GenObj_t10_arg1_ce2c0b GenObj_t10_arg1_ce2c0b;
typedef struct GenObj_t10_000bf088_tmp GenObj_t10_000bf088_tmp;
typedef struct GenObj_t10_GenObjNest_000bf088_1 GenObj_t10_GenObjNest_000bf088_1;
typedef struct GenObj_t10_arg2_5a3ef1 GenObj_t10_arg2_5a3ef1;
typedef struct GenObj_t10_arg0_7af76a GenObj_t10_arg0_7af76a;
typedef struct GenObj_t10_000d2a50_ptr GenObj_t10_000d2a50_ptr;
typedef struct GenObj_t10_arg0_8d20d6 GenObj_t10_arg0_8d20d6;
typedef struct GenObj_t10_arg0_602a0e GenObj_t10_arg0_602a0e;
typedef struct GenObj_t10_000d9870_tmp2 GenObj_t10_000d9870_tmp2;
typedef struct GenObj_t10_arg0_c90172 GenObj_t10_arg0_c90172;
typedef struct GenObj_t10_arg0_0fbeed GenObj_t10_arg0_0fbeed;
typedef struct GenObj_t10_arg1_8e0cdf GenObj_t10_arg1_8e0cdf;
typedef struct GenObj_t10_arg0_83562d GenObj_t10_arg0_83562d;
typedef struct GenObj_t10_000d73cc_tmp4 GenObj_t10_000d73cc_tmp4;
typedef struct GenObj_t10_arg0_8c90bb GenObj_t10_arg0_8c90bb;
typedef struct GenObj_t10_arg0_9a837b GenObj_t10_arg0_9a837b;
typedef struct GenObj_t10_000b7c70_tmp2 GenObj_t10_000b7c70_tmp2;
typedef struct GenObj_t10_000cde80_tmp3 GenObj_t10_000cde80_tmp3;
typedef struct GenObj_t10_arg0_a0a847 GenObj_t10_arg0_a0a847;
typedef struct GenObj_t10_arg0_60886f GenObj_t10_arg0_60886f;
typedef struct GenObj_t10_arg1_b8157c GenObj_t10_arg1_b8157c;
typedef struct GenObj_t10_arg0_b8157c GenObj_t10_arg0_b8157c;
typedef struct GenObj_t10_000d2114_tmp7 GenObj_t10_000d2114_tmp7;
typedef struct GenObj_t10_arg0_d211be GenObj_t10_arg0_d211be;
typedef struct GenObj_t10_arg0_46a8cf GenObj_t10_arg0_46a8cf;
typedef struct GenObj_t10_000ce6b4_tmp2 GenObj_t10_000ce6b4_tmp2;
typedef struct GenFrame_000b7c70 GenFrame_000b7c70;
struct GenFrame_000b7c70 {
    u32 f_20[4];
} __attribute__((aligned(16)));
_Static_assert(offsetof(GenFrame_000b7c70, f_20) == 0x0, "GenFrame_000b7c70.f_20");
struct GenObj_t10_arg0_396fdd {
    GT_PTR32(GenObj_t10_000e1148_ptr) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t10_arg0_396fdd, f_0) == 0x0, "GenObj_t10_arg0_396fdd.f_0");
#endif
struct GenObj_t10_000e1148_ptr {
    u16 f_0;
    u16 f_2;
    u16 f_4;
    u16 f_6;
    u8 pad_8[280];
    union __attribute__((packed)) {
        GT_PTR32(GenObj_t10_000e1148_ptr) f_120;
        GT_PTR32(void) f_120_ptr1;
    };
    u32 f_124;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t10_000e1148_ptr, f_0) == 0x0, "GenObj_t10_000e1148_ptr.f_0");
_Static_assert(offsetof(GenObj_t10_000e1148_ptr, f_2) == 0x2, "GenObj_t10_000e1148_ptr.f_2");
_Static_assert(offsetof(GenObj_t10_000e1148_ptr, f_4) == 0x4, "GenObj_t10_000e1148_ptr.f_4");
_Static_assert(offsetof(GenObj_t10_000e1148_ptr, f_6) == 0x6, "GenObj_t10_000e1148_ptr.f_6");
_Static_assert(offsetof(GenObj_t10_000e1148_ptr, f_120) == 0x120, "GenObj_t10_000e1148_ptr.f_120");
_Static_assert(offsetof(GenObj_t10_000e1148_ptr, f_124) == 0x124, "GenObj_t10_000e1148_ptr.f_124");
#endif
struct GenObj_t10_GenObjNest_000e1148_1 {
    u8 pad_0[288];
    GT_PTR32(void) f_120;
    u32 f_124;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t10_GenObjNest_000e1148_1, f_120) == 0x120, "GenObj_t10_GenObjNest_000e1148_1.f_120");
_Static_assert(offsetof(GenObj_t10_GenObjNest_000e1148_1, f_124) == 0x124, "GenObj_t10_GenObjNest_000e1148_1.f_124");
#endif
struct GenObj_t10_arg0_78b684 {
    u8 pad_0[20];
    union __attribute__((packed)) {
        u32 f_14;
        GT_PTR32(void) f_14_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t10_arg0_78b684, f_14) == 0x14, "GenObj_t10_arg0_78b684.f_14");
#endif
struct GenObj_t10_000abb3c_tmp {
    u8 pad_0[24];
    GT_PTR32(GenObj_t10_GenObjNest_000abb3c_1) f_18;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t10_000abb3c_tmp, f_18) == 0x18, "GenObj_t10_000abb3c_tmp.f_18");
#endif
struct GenObj_t10_GenObjNest_000abb3c_1 {
    u8 pad_0[4];
    s32 f_4;
};
_Static_assert(offsetof(GenObj_t10_GenObjNest_000abb3c_1, f_4) == 0x4, "GenObj_t10_GenObjNest_000abb3c_1.f_4");
struct GenObj_t10_arg0_b66264 {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t10_arg0_b66264, f_0) == 0x0, "GenObj_t10_arg0_b66264.f_0");
_Static_assert(offsetof(GenObj_t10_arg0_b66264, f_8) == 0x8, "GenObj_t10_arg0_b66264.f_8");
#endif
struct GenObj_t10_arg1_0db3f7 {
    u8 f_0;
};
_Static_assert(offsetof(GenObj_t10_arg1_0db3f7, f_0) == 0x0, "GenObj_t10_arg1_0db3f7.f_0");
struct GenObj_t10_arg1_ce2c0b {
    u8 pad_0[8];
    GT_PTR32(GenObj_t10_GenObjNest_000bf088_1) f_8;
    u8 pad_c[24];
    union __attribute__((packed)) {
        u32 f_24;
        GT_PTR32(void) f_24_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t10_arg1_ce2c0b, f_8) == 0x8, "GenObj_t10_arg1_ce2c0b.f_8");
_Static_assert(offsetof(GenObj_t10_arg1_ce2c0b, f_24) == 0x24, "GenObj_t10_arg1_ce2c0b.f_24");
#endif
struct GenObj_t10_000bf088_tmp {
    u8 pad_0[8];
    s32 f_8;
    u8 pad_c[136];
    s8 f_94;
};
_Static_assert(offsetof(GenObj_t10_000bf088_tmp, f_8) == 0x8, "GenObj_t10_000bf088_tmp.f_8");
_Static_assert(offsetof(GenObj_t10_000bf088_tmp, f_94) == 0x94, "GenObj_t10_000bf088_tmp.f_94");
struct GenObj_t10_GenObjNest_000bf088_1 {
    u8 pad_0[3];
    s8 f_3;
};
_Static_assert(offsetof(GenObj_t10_GenObjNest_000bf088_1, f_3) == 0x3, "GenObj_t10_GenObjNest_000bf088_1.f_3");
struct GenObj_t10_arg2_5a3ef1 {
    u16 f_0;
    u16 f_2;
    u16 f_4;
    u16 f_6;
};
_Static_assert(offsetof(GenObj_t10_arg2_5a3ef1, f_0) == 0x0, "GenObj_t10_arg2_5a3ef1.f_0");
_Static_assert(offsetof(GenObj_t10_arg2_5a3ef1, f_2) == 0x2, "GenObj_t10_arg2_5a3ef1.f_2");
_Static_assert(offsetof(GenObj_t10_arg2_5a3ef1, f_4) == 0x4, "GenObj_t10_arg2_5a3ef1.f_4");
_Static_assert(offsetof(GenObj_t10_arg2_5a3ef1, f_6) == 0x6, "GenObj_t10_arg2_5a3ef1.f_6");
struct GenObj_t10_arg0_7af76a {
    u8 pad_0[1432];
    union __attribute__((packed)) {
        u32 f_598;
        GT_PTR32(void) f_598_ptr;
    };
    u8 pad_59c[164];
    union __attribute__((packed)) {
        s32 f_640;
        u32 f_640_u32;
        GT_PTR32(void) f_640_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t10_arg0_7af76a, f_598) == 0x598, "GenObj_t10_arg0_7af76a.f_598");
_Static_assert(offsetof(GenObj_t10_arg0_7af76a, f_640) == 0x640, "GenObj_t10_arg0_7af76a.f_640");
#endif
struct GenObj_t10_000d2a50_ptr {
    union __attribute__((packed)) {
        u16 f_0;
        u8 f_0_u8;
    };
    u16 f_2;
    u16 f_4;
    u16 f_6;
};
_Static_assert(offsetof(GenObj_t10_000d2a50_ptr, f_0) == 0x0, "GenObj_t10_000d2a50_ptr.f_0");
_Static_assert(offsetof(GenObj_t10_000d2a50_ptr, f_2) == 0x2, "GenObj_t10_000d2a50_ptr.f_2");
_Static_assert(offsetof(GenObj_t10_000d2a50_ptr, f_4) == 0x4, "GenObj_t10_000d2a50_ptr.f_4");
_Static_assert(offsetof(GenObj_t10_000d2a50_ptr, f_6) == 0x6, "GenObj_t10_000d2a50_ptr.f_6");
struct GenObj_t10_arg0_8d20d6 {
    u8 pad_0[192];
    union __attribute__((packed)) {
        s32 f_c0;
        u32 f_c0_u32;
    };
};
_Static_assert(offsetof(GenObj_t10_arg0_8d20d6, f_c0) == 0xc0, "GenObj_t10_arg0_8d20d6.f_c0");
struct GenObj_t10_arg0_602a0e {
    u8 pad_0[192];
    union __attribute__((packed)) {
        u32 f_c0;
        GT_PTR32(void) f_c0_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t10_arg0_602a0e, f_c0) == 0xc0, "GenObj_t10_arg0_602a0e.f_c0");
#endif
struct GenObj_t10_000d9870_tmp2 {
    u8 pad_0[4];
    s32 f_4;
    u8 pad_8[500];
    s32 f_1fc;
};
_Static_assert(offsetof(GenObj_t10_000d9870_tmp2, f_4) == 0x4, "GenObj_t10_000d9870_tmp2.f_4");
_Static_assert(offsetof(GenObj_t10_000d9870_tmp2, f_1fc) == 0x1fc, "GenObj_t10_000d9870_tmp2.f_1fc");
struct GenObj_t10_arg0_c90172 {
    u8 pad_0[122];
    s8 f_7a;
};
_Static_assert(offsetof(GenObj_t10_arg0_c90172, f_7a) == 0x7a, "GenObj_t10_arg0_c90172.f_7a");
struct GenObj_t10_arg0_0fbeed {
    u8 pad_0[732];
    union __attribute__((packed)) {
        s32 f_2dc;
        u32 f_2dc_u32;
    };
    union __attribute__((packed)) {
        s32 f_2e0;
        u32 f_2e0_u32;
    };
    u8 pad_2e4[12];
    union __attribute__((packed)) {
        u32 f_2f0;
        GT_PTR32(void) f_2f0_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t10_arg0_0fbeed, f_2dc) == 0x2dc, "GenObj_t10_arg0_0fbeed.f_2dc");
_Static_assert(offsetof(GenObj_t10_arg0_0fbeed, f_2e0) == 0x2e0, "GenObj_t10_arg0_0fbeed.f_2e0");
_Static_assert(offsetof(GenObj_t10_arg0_0fbeed, f_2f0) == 0x2f0, "GenObj_t10_arg0_0fbeed.f_2f0");
#endif
struct GenObj_t10_arg1_8e0cdf {
    float f_0;
    float f_4;
    u8 pad_8[8];
    s32 f_10;
    s32 f_14;
    s32 f_18;
    s32 f_1c;
};
_Static_assert(offsetof(GenObj_t10_arg1_8e0cdf, f_0) == 0x0, "GenObj_t10_arg1_8e0cdf.f_0");
_Static_assert(offsetof(GenObj_t10_arg1_8e0cdf, f_4) == 0x4, "GenObj_t10_arg1_8e0cdf.f_4");
_Static_assert(offsetof(GenObj_t10_arg1_8e0cdf, f_10) == 0x10, "GenObj_t10_arg1_8e0cdf.f_10");
_Static_assert(offsetof(GenObj_t10_arg1_8e0cdf, f_14) == 0x14, "GenObj_t10_arg1_8e0cdf.f_14");
_Static_assert(offsetof(GenObj_t10_arg1_8e0cdf, f_18) == 0x18, "GenObj_t10_arg1_8e0cdf.f_18");
_Static_assert(offsetof(GenObj_t10_arg1_8e0cdf, f_1c) == 0x1c, "GenObj_t10_arg1_8e0cdf.f_1c");
struct GenObj_t10_arg0_83562d {
    u8 pad_0[88];
    u32 f_58;
    u32 f_5c;
    u8 pad_60[96];
    union __attribute__((packed)) {
        s32 f_c0;
        u32 f_c0_u32;
    };
    u8 pad_c4[108];
    union __attribute__((packed)) {
        u32 f_130;
        GT_PTR32(void) f_130_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t10_arg0_83562d, f_58) == 0x58, "GenObj_t10_arg0_83562d.f_58");
_Static_assert(offsetof(GenObj_t10_arg0_83562d, f_5c) == 0x5c, "GenObj_t10_arg0_83562d.f_5c");
_Static_assert(offsetof(GenObj_t10_arg0_83562d, f_c0) == 0xc0, "GenObj_t10_arg0_83562d.f_c0");
_Static_assert(offsetof(GenObj_t10_arg0_83562d, f_130) == 0x130, "GenObj_t10_arg0_83562d.f_130");
#endif
struct GenObj_t10_000d73cc_tmp4 {
    u8 pad_0[88];
    u32 f_58;
    u32 f_5c;
};
_Static_assert(offsetof(GenObj_t10_000d73cc_tmp4, f_58) == 0x58, "GenObj_t10_000d73cc_tmp4.f_58");
_Static_assert(offsetof(GenObj_t10_000d73cc_tmp4, f_5c) == 0x5c, "GenObj_t10_000d73cc_tmp4.f_5c");
struct GenObj_t10_arg0_8c90bb {
    u8 pad_0[392];
    u32 f_188;
};
_Static_assert(offsetof(GenObj_t10_arg0_8c90bb, f_188) == 0x188, "GenObj_t10_arg0_8c90bb.f_188");
struct GenObj_t10_arg0_9a837b {
    u8 pad_0[28];
    u32 f_1c;
    u8 pad_20[4];
    union __attribute__((packed)) {
        u32 f_24;
        GT_PTR32(void) f_24_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t10_arg0_9a837b, f_1c) == 0x1c, "GenObj_t10_arg0_9a837b.f_1c");
_Static_assert(offsetof(GenObj_t10_arg0_9a837b, f_24) == 0x24, "GenObj_t10_arg0_9a837b.f_24");
#endif
struct GenObj_t10_000b7c70_tmp2 {
    u8 pad_0[16];
    u8 f_10;
    u8 f_11;
};
_Static_assert(offsetof(GenObj_t10_000b7c70_tmp2, f_10) == 0x10, "GenObj_t10_000b7c70_tmp2.f_10");
_Static_assert(offsetof(GenObj_t10_000b7c70_tmp2, f_11) == 0x11, "GenObj_t10_000b7c70_tmp2.f_11");
struct GenObj_t10_000cde80_tmp3 {
    u8 pad_0[204];
    u32 f_cc;
};
_Static_assert(offsetof(GenObj_t10_000cde80_tmp3, f_cc) == 0xcc, "GenObj_t10_000cde80_tmp3.f_cc");
struct GenObj_t10_arg0_a0a847 {
    u8 pad_0[204];
    u32 f_cc;
    u8 pad_d0[328];
    u32 f_218;
};
_Static_assert(offsetof(GenObj_t10_arg0_a0a847, f_cc) == 0xcc, "GenObj_t10_arg0_a0a847.f_cc");
_Static_assert(offsetof(GenObj_t10_arg0_a0a847, f_218) == 0x218, "GenObj_t10_arg0_a0a847.f_218");
struct GenObj_t10_arg0_60886f {
    u8 pad_0[536];
    union __attribute__((packed)) {
        s32 f_218;
        u32 f_218_u32;
    };
    union __attribute__((packed)) {
        s32 f_21c;
        u32 f_21c_u32;
    };
};
_Static_assert(offsetof(GenObj_t10_arg0_60886f, f_218) == 0x218, "GenObj_t10_arg0_60886f.f_218");
_Static_assert(offsetof(GenObj_t10_arg0_60886f, f_21c) == 0x21c, "GenObj_t10_arg0_60886f.f_21c");
struct GenObj_t10_arg1_b8157c {
    GT_PTR32(GenObj_t10_000d2114_tmp7) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t10_arg1_b8157c, f_0) == 0x0, "GenObj_t10_arg1_b8157c.f_0");
#endif
struct GenObj_t10_arg0_b8157c {
    GT_PTR32(GenObj_t10_000d2114_tmp7) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t10_arg0_b8157c, f_0) == 0x0, "GenObj_t10_arg0_b8157c.f_0");
#endif
struct GenObj_t10_000d2114_tmp7 {
    u8 pad_0[40];
    u32 f_28;
    u32 f_2c;
    u8 pad_30[28];
    s8 f_4c;
};
_Static_assert(offsetof(GenObj_t10_000d2114_tmp7, f_28) == 0x28, "GenObj_t10_000d2114_tmp7.f_28");
_Static_assert(offsetof(GenObj_t10_000d2114_tmp7, f_2c) == 0x2c, "GenObj_t10_000d2114_tmp7.f_2c");
_Static_assert(offsetof(GenObj_t10_000d2114_tmp7, f_4c) == 0x4c, "GenObj_t10_000d2114_tmp7.f_4c");
struct GenObj_t10_arg0_d211be {
    u8 pad_0[44];
    union __attribute__((packed)) {
        s32 f_2c;
        u32 f_2c_u32;
    };
    u8 pad_30[1452];
    u32 f_5dc;
    u8 pad_5e0[48];
    float f_610;
    float f_614;
    u8 pad_618[29];
    u8 f_635;
    u8 pad_636[1306];
    u32 f_b50;
    float f_b54;
    float f_b58;
};
_Static_assert(offsetof(GenObj_t10_arg0_d211be, f_2c) == 0x2c, "GenObj_t10_arg0_d211be.f_2c");
_Static_assert(offsetof(GenObj_t10_arg0_d211be, f_5dc) == 0x5dc, "GenObj_t10_arg0_d211be.f_5dc");
_Static_assert(offsetof(GenObj_t10_arg0_d211be, f_610) == 0x610, "GenObj_t10_arg0_d211be.f_610");
_Static_assert(offsetof(GenObj_t10_arg0_d211be, f_614) == 0x614, "GenObj_t10_arg0_d211be.f_614");
_Static_assert(offsetof(GenObj_t10_arg0_d211be, f_635) == 0x635, "GenObj_t10_arg0_d211be.f_635");
_Static_assert(offsetof(GenObj_t10_arg0_d211be, f_b50) == 0xb50, "GenObj_t10_arg0_d211be.f_b50");
_Static_assert(offsetof(GenObj_t10_arg0_d211be, f_b54) == 0xb54, "GenObj_t10_arg0_d211be.f_b54");
_Static_assert(offsetof(GenObj_t10_arg0_d211be, f_b58) == 0xb58, "GenObj_t10_arg0_d211be.f_b58");
struct GenObj_t10_arg0_46a8cf {
    u8 pad_0[168];
    u32 f_a8;
    u32 f_ac;
    u32 f_b0;
    u32 f_b4;
    u32 f_b8;
    u32 f_bc;
    u32 f_c0;
    u32 f_c4;
    u8 pad_c8[4];
    u32 f_cc;
    u32 f_d0;
    u32 f_d4;
    u8 pad_d8[4];
    u32 f_dc;
    u32 f_e0;
    u32 f_e4;
    u8 pad_e8[4];
    u32 f_ec;
    u32 f_f0;
};
_Static_assert(offsetof(GenObj_t10_arg0_46a8cf, f_a8) == 0xa8, "GenObj_t10_arg0_46a8cf.f_a8");
_Static_assert(offsetof(GenObj_t10_arg0_46a8cf, f_ac) == 0xac, "GenObj_t10_arg0_46a8cf.f_ac");
_Static_assert(offsetof(GenObj_t10_arg0_46a8cf, f_b0) == 0xb0, "GenObj_t10_arg0_46a8cf.f_b0");
_Static_assert(offsetof(GenObj_t10_arg0_46a8cf, f_b4) == 0xb4, "GenObj_t10_arg0_46a8cf.f_b4");
_Static_assert(offsetof(GenObj_t10_arg0_46a8cf, f_b8) == 0xb8, "GenObj_t10_arg0_46a8cf.f_b8");
_Static_assert(offsetof(GenObj_t10_arg0_46a8cf, f_bc) == 0xbc, "GenObj_t10_arg0_46a8cf.f_bc");
_Static_assert(offsetof(GenObj_t10_arg0_46a8cf, f_c0) == 0xc0, "GenObj_t10_arg0_46a8cf.f_c0");
_Static_assert(offsetof(GenObj_t10_arg0_46a8cf, f_c4) == 0xc4, "GenObj_t10_arg0_46a8cf.f_c4");
_Static_assert(offsetof(GenObj_t10_arg0_46a8cf, f_cc) == 0xcc, "GenObj_t10_arg0_46a8cf.f_cc");
_Static_assert(offsetof(GenObj_t10_arg0_46a8cf, f_d0) == 0xd0, "GenObj_t10_arg0_46a8cf.f_d0");
_Static_assert(offsetof(GenObj_t10_arg0_46a8cf, f_d4) == 0xd4, "GenObj_t10_arg0_46a8cf.f_d4");
_Static_assert(offsetof(GenObj_t10_arg0_46a8cf, f_dc) == 0xdc, "GenObj_t10_arg0_46a8cf.f_dc");
_Static_assert(offsetof(GenObj_t10_arg0_46a8cf, f_e0) == 0xe0, "GenObj_t10_arg0_46a8cf.f_e0");
_Static_assert(offsetof(GenObj_t10_arg0_46a8cf, f_e4) == 0xe4, "GenObj_t10_arg0_46a8cf.f_e4");
_Static_assert(offsetof(GenObj_t10_arg0_46a8cf, f_ec) == 0xec, "GenObj_t10_arg0_46a8cf.f_ec");
_Static_assert(offsetof(GenObj_t10_arg0_46a8cf, f_f0) == 0xf0, "GenObj_t10_arg0_46a8cf.f_f0");
struct GenObj_t10_000ce6b4_tmp2 {
    u8 pad_0[204];
    union __attribute__((packed)) {
        s32 f_cc;
        u32 f_cc_u32;
    };
    u8 pad_d0[60];
    union __attribute__((packed)) {
        s32 f_10c;
        u32 f_10c_u32;
    };
};
_Static_assert(offsetof(GenObj_t10_000ce6b4_tmp2, f_cc) == 0xcc, "GenObj_t10_000ce6b4_tmp2.f_cc");
_Static_assert(offsetof(GenObj_t10_000ce6b4_tmp2, f_10c) == 0x10c, "GenObj_t10_000ce6b4_tmp2.f_10c");
extern float r2_fn_000f7028(s32 *object);
extern void * r2_fn_c_000c10c4(void *object, void *object2);
extern s32 r2_fn_000d236c(void *object, s32 value2);
extern s8 r2_fn_000e45e8(void * value);
extern u32 r2_fn_00305658(void *object);
extern u32 r2_fn_000b0f3c(s32 value, s32 value2);
extern u32 r2_fn_a_000ce6a0(void *object, void *);
extern u32 r2_fn_000ce6a0(u32 value);
extern u32 r2_fn_00305530(void *object);
extern void * r2_fn_a_000c1324(void *object, s32 value2);
extern s32 r2_fn_s_000c1324(void *object, s32 value2);
extern void * r2_fn_0035b100(void *object);
extern void * r2_fn_000d0d88(u32 value);
extern void r2_fn_a_000cddac(u32 value, u32 *object2);
extern void r2_fn_000e0b6c(u32 value, u32 value2, void *object3);
extern void r2_fn_a_000e0b6c(void *, u32, void *);
extern void r2_fn_a_00375a88(u32 *object, u32 *object2, u32 value3);
extern void r2_fn_b_000cdd90(void *object);
extern void r2_fn_000c10b8(void *object, u32 value2, u32 value3);
extern void r2_fn_000be2c8(void *object);
extern void r2_fn_000d9144(void *object, s32 value2, u32 value3, u32 value4, u32 value5);
extern void r2_fn_000c95dc(void *object);
extern void r2_fn_b_000cddac(void *object, u32 *object2);
extern void r2_fn_000cdd90(u32 *object);
extern void r2_fn_000e3ebc(s32 value, u32 value2);
extern void r2_fn_000bee20(void *object);
extern void r2_fn_000e56f4(void *object);
extern void r2_fn_000bc66c(void *object);
extern void r2_fn_000c79b0(void *object, s32 value2);
extern void r2_fn_000bee18(void *object);
extern void r2_fn_000b8a94(void *object);

typedef struct GenObj_t09_arg3_18e029 GenObj_t09_arg3_18e029;
typedef struct GenObj_t09_arg0_fc5cb8 GenObj_t09_arg0_fc5cb8;
typedef struct GenObj_t09_arg0_879a6f GenObj_t09_arg0_879a6f;
typedef struct GenObj_t09_arg0_c90172 GenObj_t09_arg0_c90172;
typedef struct GenObj_t09_arg0_ba98b7 GenObj_t09_arg0_ba98b7;
typedef struct GenObj_t09_000e1c1c_tmp2 GenObj_t09_000e1c1c_tmp2;
typedef struct GenObj_t09_arg0_2ac0bb GenObj_t09_arg0_2ac0bb;
typedef struct GenObj_t09_arg0_cea156 GenObj_t09_arg0_cea156;
typedef struct GenObj_t09_arg1_f8d21e GenObj_t09_arg1_f8d21e;
typedef struct GenObj_t09_arg1_810c9b GenObj_t09_arg1_810c9b;
typedef struct GenObj_t09_arg0_b1eaa2 GenObj_t09_arg0_b1eaa2;
typedef struct GenObj_t09_arg0_c77ae2 GenObj_t09_arg0_c77ae2;
typedef struct GenObj_t09_arg2_c76783 GenObj_t09_arg2_c76783;
typedef struct GenObj_t09_000c0ffc_ptr GenObj_t09_000c0ffc_ptr;
typedef struct GenObj_t09_arg0_b39dec GenObj_t09_arg0_b39dec;
typedef struct GenObj_t09_000ea154_tmp2 GenObj_t09_000ea154_tmp2;
typedef struct GenObj_t09_arg1_1cc627 GenObj_t09_arg1_1cc627;
typedef struct GenObj_t09_000c12a0_tmp GenObj_t09_000c12a0_tmp;
typedef struct GenObj_t09_arg0_d4b104 GenObj_t09_arg0_d4b104;
typedef struct GenObj_t09_arg0_6d4f96 GenObj_t09_arg0_6d4f96;
typedef struct GenObj_t09_arg0_a8e7d4 GenObj_t09_arg0_a8e7d4;
typedef struct GenObj_t09_000d3ff8_tmp GenObj_t09_000d3ff8_tmp;
typedef struct GenObj_t09_arg0_602a0e GenObj_t09_arg0_602a0e;
typedef struct GenObj_t09_000d8180_tmp GenObj_t09_000d8180_tmp;
typedef struct GenObj_t09_arg0_c5dca6 GenObj_t09_arg0_c5dca6;
typedef struct GenFrame_000ebc74 GenFrame_000ebc74;
struct GenFrame_000ebc74 {
    s32 f_20[4];
} __attribute__((aligned(16)));
_Static_assert(offsetof(GenFrame_000ebc74, f_20) == 0x0, "GenFrame_000ebc74.f_20");
struct GenObj_t09_arg3_18e029 {
    u8 pad_0[1448];
    u32 f_5a8;
};
_Static_assert(offsetof(GenObj_t09_arg3_18e029, f_5a8) == 0x5a8, "GenObj_t09_arg3_18e029.f_5a8");
struct GenObj_t09_arg0_fc5cb8 {
    u8 pad_0[4];
    union __attribute__((packed)) {
        u32 f_4;
        GT_PTR32(void) f_4_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t09_arg0_fc5cb8, f_4) == 0x4, "GenObj_t09_arg0_fc5cb8.f_4");
#endif
struct GenObj_t09_arg0_879a6f {
    u8 pad_0[212];
    union __attribute__((packed)) {
        u32 f_d4;
        GT_PTR32(void) f_d4_ptr;
    };
    u8 pad_d8[4];
    union __attribute__((packed)) {
        u32 f_dc;
        GT_PTR32(void) f_dc_ptr;
    };
    union __attribute__((packed)) {
        s32 f_e0;
        u32 f_e0_u32;
    };
    union __attribute__((packed)) {
        GT_PTR32(u16) f_e4;
        u32 f_e4_u32;
        GT_PTR32(void) f_e4_ptr2;
        GT_PTR32(void) f_e4_ptr3;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t09_arg0_879a6f, f_d4) == 0xd4, "GenObj_t09_arg0_879a6f.f_d4");
_Static_assert(offsetof(GenObj_t09_arg0_879a6f, f_dc) == 0xdc, "GenObj_t09_arg0_879a6f.f_dc");
_Static_assert(offsetof(GenObj_t09_arg0_879a6f, f_e0) == 0xe0, "GenObj_t09_arg0_879a6f.f_e0");
_Static_assert(offsetof(GenObj_t09_arg0_879a6f, f_e4) == 0xe4, "GenObj_t09_arg0_879a6f.f_e4");
#endif
struct GenObj_t09_arg0_c90172 {
    u8 pad_0[122];
    u8 f_7a;
};
_Static_assert(offsetof(GenObj_t09_arg0_c90172, f_7a) == 0x7a, "GenObj_t09_arg0_c90172.f_7a");
struct GenObj_t09_arg0_ba98b7 {
    GT_PTR32(GenObj_t09_000e1c1c_tmp2) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t09_arg0_ba98b7, f_0) == 0x0, "GenObj_t09_arg0_ba98b7.f_0");
#endif
struct GenObj_t09_000e1c1c_tmp2 {
    u8 pad_0[1228];
    union __attribute__((packed)) {
        s32 f_4cc;
        u32 f_4cc_u32;
    };
    union __attribute__((packed)) {
        s32 f_4d0;
        u32 f_4d0_u32;
    };
};
_Static_assert(offsetof(GenObj_t09_000e1c1c_tmp2, f_4cc) == 0x4cc, "GenObj_t09_000e1c1c_tmp2.f_4cc");
_Static_assert(offsetof(GenObj_t09_000e1c1c_tmp2, f_4d0) == 0x4d0, "GenObj_t09_000e1c1c_tmp2.f_4d0");
struct GenObj_t09_arg0_2ac0bb {
    u8 pad_0[676];
    u32 f_2a4;
    u32 f_2a8;
};
_Static_assert(offsetof(GenObj_t09_arg0_2ac0bb, f_2a4) == 0x2a4, "GenObj_t09_arg0_2ac0bb.f_2a4");
_Static_assert(offsetof(GenObj_t09_arg0_2ac0bb, f_2a8) == 0x2a8, "GenObj_t09_arg0_2ac0bb.f_2a8");
struct GenObj_t09_arg0_cea156 {
    u8 pad_0[212];
    union __attribute__((packed)) {
        u32 f_d4;
        GT_PTR32(void) f_d4_ptr;
    };
    u8 pad_d8[16];
    union __attribute__((packed)) {
        u32 f_e8;
        GT_PTR32(void) f_e8_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t09_arg0_cea156, f_d4) == 0xd4, "GenObj_t09_arg0_cea156.f_d4");
_Static_assert(offsetof(GenObj_t09_arg0_cea156, f_e8) == 0xe8, "GenObj_t09_arg0_cea156.f_e8");
#endif
struct GenObj_t09_arg1_f8d21e {
    s8 f_0;
};
_Static_assert(offsetof(GenObj_t09_arg1_f8d21e, f_0) == 0x0, "GenObj_t09_arg1_f8d21e.f_0");
struct GenObj_t09_arg1_810c9b {
    u8 pad_0[4];
    float f_4;
    u8 pad_8[8];
    float f_10;
    float f_14;
    float f_18;
    u8 pad_1c[24];
    float f_34;
    float f_38;
};
_Static_assert(offsetof(GenObj_t09_arg1_810c9b, f_4) == 0x4, "GenObj_t09_arg1_810c9b.f_4");
_Static_assert(offsetof(GenObj_t09_arg1_810c9b, f_10) == 0x10, "GenObj_t09_arg1_810c9b.f_10");
_Static_assert(offsetof(GenObj_t09_arg1_810c9b, f_14) == 0x14, "GenObj_t09_arg1_810c9b.f_14");
_Static_assert(offsetof(GenObj_t09_arg1_810c9b, f_18) == 0x18, "GenObj_t09_arg1_810c9b.f_18");
_Static_assert(offsetof(GenObj_t09_arg1_810c9b, f_34) == 0x34, "GenObj_t09_arg1_810c9b.f_34");
_Static_assert(offsetof(GenObj_t09_arg1_810c9b, f_38) == 0x38, "GenObj_t09_arg1_810c9b.f_38");
struct GenObj_t09_arg0_b1eaa2 {
    u8 pad_0[392];
    union __attribute__((packed)) {
        s32 f_188;
        u32 f_188_u32;
    };
};
_Static_assert(offsetof(GenObj_t09_arg0_b1eaa2, f_188) == 0x188, "GenObj_t09_arg0_b1eaa2.f_188");
struct GenObj_t09_arg0_c77ae2 {
    u8 pad_0[16];
    union __attribute__((packed)) {
        u32 f_10;
        GT_PTR32(void) f_10_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t09_arg0_c77ae2, f_10) == 0x10, "GenObj_t09_arg0_c77ae2.f_10");
#endif
struct GenObj_t09_arg2_c76783 {
    float f_0;
    float f_4;
    float f_8;
};
_Static_assert(offsetof(GenObj_t09_arg2_c76783, f_0) == 0x0, "GenObj_t09_arg2_c76783.f_0");
_Static_assert(offsetof(GenObj_t09_arg2_c76783, f_4) == 0x4, "GenObj_t09_arg2_c76783.f_4");
_Static_assert(offsetof(GenObj_t09_arg2_c76783, f_8) == 0x8, "GenObj_t09_arg2_c76783.f_8");
struct GenObj_t09_000c0ffc_ptr {
    u32 f_0;
    u32 f_4;
    u32 f_8;
};
_Static_assert(offsetof(GenObj_t09_000c0ffc_ptr, f_0) == 0x0, "GenObj_t09_000c0ffc_ptr.f_0");
_Static_assert(offsetof(GenObj_t09_000c0ffc_ptr, f_4) == 0x4, "GenObj_t09_000c0ffc_ptr.f_4");
_Static_assert(offsetof(GenObj_t09_000c0ffc_ptr, f_8) == 0x8, "GenObj_t09_000c0ffc_ptr.f_8");
struct GenObj_t09_arg0_b39dec {
    u8 pad_0[284];
    union __attribute__((packed)) {
        s32 f_11c;
        u32 f_11c_u32;
        GT_PTR32(void) f_11c_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t09_arg0_b39dec, f_11c) == 0x11c, "GenObj_t09_arg0_b39dec.f_11c");
#endif
struct GenObj_t09_000ea154_tmp2 {
    u8 pad_0[24];
    u8 f_18;
    union __attribute__((packed)) {
        s8 f_19;
        u8 f_19_u8;
    };
    s8 f_1a;
};
_Static_assert(offsetof(GenObj_t09_000ea154_tmp2, f_18) == 0x18, "GenObj_t09_000ea154_tmp2.f_18");
_Static_assert(offsetof(GenObj_t09_000ea154_tmp2, f_19) == 0x19, "GenObj_t09_000ea154_tmp2.f_19");
_Static_assert(offsetof(GenObj_t09_000ea154_tmp2, f_1a) == 0x1a, "GenObj_t09_000ea154_tmp2.f_1a");
struct GenObj_t09_arg1_1cc627 {
    u8 f_0;
    u8 f_1;
};
_Static_assert(offsetof(GenObj_t09_arg1_1cc627, f_0) == 0x0, "GenObj_t09_arg1_1cc627.f_0");
_Static_assert(offsetof(GenObj_t09_arg1_1cc627, f_1) == 0x1, "GenObj_t09_arg1_1cc627.f_1");
struct GenObj_t09_000c12a0_tmp {
    u8 pad_0[2];
    s8 f_2;
};
_Static_assert(offsetof(GenObj_t09_000c12a0_tmp, f_2) == 0x2, "GenObj_t09_000c12a0_tmp.f_2");
struct GenObj_t09_arg0_d4b104 {
    u8 pad_0[16];
    union __attribute__((packed)) {
        u32 f_10;
        GT_PTR32(void) f_10_ptr;
    };
    u8 pad_14[20];
    union __attribute__((packed)) {
        s32 f_28;
        u32 f_28_u32;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t09_arg0_d4b104, f_10) == 0x10, "GenObj_t09_arg0_d4b104.f_10");
_Static_assert(offsetof(GenObj_t09_arg0_d4b104, f_28) == 0x28, "GenObj_t09_arg0_d4b104.f_28");
#endif
struct GenObj_t09_arg0_6d4f96 {
    u8 pad_0[8];
    u8 f_8;
    u8 pad_9[3];
    union __attribute__((packed)) {
        s32 f_c;
        u32 f_c_u32;
    };
    union __attribute__((packed)) {
        s32 f_10;
        u32 f_10_u32;
    };
    union __attribute__((packed)) {
        s32 f_14;
        u32 f_14_u32;
    };
    u8 pad_18[16];
    u32 f_28;
};
_Static_assert(offsetof(GenObj_t09_arg0_6d4f96, f_8) == 0x8, "GenObj_t09_arg0_6d4f96.f_8");
_Static_assert(offsetof(GenObj_t09_arg0_6d4f96, f_c) == 0xc, "GenObj_t09_arg0_6d4f96.f_c");
_Static_assert(offsetof(GenObj_t09_arg0_6d4f96, f_10) == 0x10, "GenObj_t09_arg0_6d4f96.f_10");
_Static_assert(offsetof(GenObj_t09_arg0_6d4f96, f_14) == 0x14, "GenObj_t09_arg0_6d4f96.f_14");
_Static_assert(offsetof(GenObj_t09_arg0_6d4f96, f_28) == 0x28, "GenObj_t09_arg0_6d4f96.f_28");
struct GenObj_t09_arg0_a8e7d4 {
    u8 pad_0[28];
    u8 f_1c;
    u8 f_1d;
    u8 pad_1e[8];
    u8 f_26;
    u8 pad_27[5];
    u32 f_2c;
    u8 pad_30[1552];
    union __attribute__((packed)) {
        s32 f_640;
        u32 f_640_u32;
    };
};
_Static_assert(offsetof(GenObj_t09_arg0_a8e7d4, f_1c) == 0x1c, "GenObj_t09_arg0_a8e7d4.f_1c");
_Static_assert(offsetof(GenObj_t09_arg0_a8e7d4, f_1d) == 0x1d, "GenObj_t09_arg0_a8e7d4.f_1d");
_Static_assert(offsetof(GenObj_t09_arg0_a8e7d4, f_26) == 0x26, "GenObj_t09_arg0_a8e7d4.f_26");
_Static_assert(offsetof(GenObj_t09_arg0_a8e7d4, f_2c) == 0x2c, "GenObj_t09_arg0_a8e7d4.f_2c");
_Static_assert(offsetof(GenObj_t09_arg0_a8e7d4, f_640) == 0x640, "GenObj_t09_arg0_a8e7d4.f_640");
struct GenObj_t09_000d3ff8_tmp {
    u8 pad_0[12];
    s32 f_c;
    s8 f_10;
};
_Static_assert(offsetof(GenObj_t09_000d3ff8_tmp, f_c) == 0xc, "GenObj_t09_000d3ff8_tmp.f_c");
_Static_assert(offsetof(GenObj_t09_000d3ff8_tmp, f_10) == 0x10, "GenObj_t09_000d3ff8_tmp.f_10");
struct GenObj_t09_arg0_602a0e {
    u8 pad_0[192];
    union __attribute__((packed)) {
        u32 f_c0;
        GT_PTR32(void) f_c0_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t09_arg0_602a0e, f_c0) == 0xc0, "GenObj_t09_arg0_602a0e.f_c0");
#endif
struct GenObj_t09_000d8180_tmp {
    u8 pad_0[84];
    s8 f_54;
    u8 pad_55[3];
    s8 f_58;
};
_Static_assert(offsetof(GenObj_t09_000d8180_tmp, f_54) == 0x54, "GenObj_t09_000d8180_tmp.f_54");
_Static_assert(offsetof(GenObj_t09_000d8180_tmp, f_58) == 0x58, "GenObj_t09_000d8180_tmp.f_58");
struct GenObj_t09_arg0_c5dca6 {
    u8 pad_0[84];
    union __attribute__((packed)) {
        s8 f_54;
        u8 f_54_u8;
    };
    u8 pad_55[3];
    u8 f_58;
};
_Static_assert(offsetof(GenObj_t09_arg0_c5dca6, f_54) == 0x54, "GenObj_t09_arg0_c5dca6.f_54");
_Static_assert(offsetof(GenObj_t09_arg0_c5dca6, f_58) == 0x58, "GenObj_t09_arg0_c5dca6.f_58");
extern float r2_fn_a_000f9c78(u32 *object, s32 value2);
extern float r2_fn_a_000f9b9c(void *object, s32 value2);
extern s32 r2_fn_003275e0(u32 value);
extern void * r2_fn_b_000c10c4(void *object, s32 value2);
extern u32 r2_fn_000b2a3c(float *object, float *object2);
extern u32 r2_fn_000b27dc(float *object, float *object2, float *object3);
extern u32 r2_fn_000f6ed4(void *object);
extern u32 r2_fn_000f9a60(u32 value);
extern u8 r2_fn_000d6adc(void *object);
extern void * r2_fn_000f6f3c(void *object, s32 value2);
extern void * r2_fn_d_000d5f80(void *object);
extern void * r2_fn_003b4a64(u32 value, void *object2, s32 *object3);
extern void r2_fn_00305298(u32 *object, void *object2);
extern void r2_fn_000ebc00(void *object, u32 value2);
extern void r2_fn_000c6c4c(float fvalue, void *object2, s32 value3, s32 value4);
extern void r2_fn_00378830(s8 *object, u32 value2, u32 value3);
extern void r2_fn_000c6b30(void *object);
extern void r2_fn_000c71cc(void *object);
extern void r2_fn_000eadd8(u32 *object);
extern void r2_fn_000ead18(s32 *object);
extern void r2_fn_a_00346560(float fvalue, void *object2);

typedef struct GenObj_t08_arg0_e3d84b GenObj_t08_arg0_e3d84b;
typedef struct GenObj_t08_arg0_32845c GenObj_t08_arg0_32845c;
typedef struct GenObj_t08_GenObjNest_000d81b8_1 GenObj_t08_GenObjNest_000d81b8_1;
typedef struct GenObj_t08_arg0_2ea288 GenObj_t08_arg0_2ea288;
typedef struct GenObj_t08_arg0_9862ea GenObj_t08_arg0_9862ea;
typedef struct GenObj_t08_arg0_77f738 GenObj_t08_arg0_77f738;
typedef struct GenObj_t08_GenObjNest_000b06a8_1 GenObj_t08_GenObjNest_000b06a8_1;
typedef struct GenObj_t08_arg1_c436b5 GenObj_t08_arg1_c436b5;
typedef struct GenObj_t08_arg0_dc4913 GenObj_t08_arg0_dc4913;
typedef struct GenObj_t08_000b73f8_tmp GenObj_t08_000b73f8_tmp;
typedef struct GenObj_t08_arg0_d48ab3 GenObj_t08_arg0_d48ab3;
typedef struct GenObj_t08_arg0_f459df GenObj_t08_arg0_f459df;
typedef struct GenObj_t08_000cbc48_fval GenObj_t08_000cbc48_fval;
typedef struct GenObj_t08_arg0_d48ccb GenObj_t08_arg0_d48ccb;
typedef struct GenObj_t08_000cc934_tmp2 GenObj_t08_000cc934_tmp2;
typedef struct GenObj_t08_arg0_5fd436 GenObj_t08_arg0_5fd436;
typedef struct GenObj_t08_000db180_tmp2 GenObj_t08_000db180_tmp2;
typedef struct GenObj_t08_000ed310_ptr GenObj_t08_000ed310_ptr;
typedef struct GenObj_t08_arg0_acbcb5 GenObj_t08_arg0_acbcb5;
typedef struct GenObj_t08_arg0_58d6e1 GenObj_t08_arg0_58d6e1;
typedef struct GenObj_t08_arg1_babb7a GenObj_t08_arg1_babb7a;
typedef struct GenObj_t08_arg0_0e669a GenObj_t08_arg0_0e669a;
typedef struct GenObj_t08_000cc514_ptr GenObj_t08_000cc514_ptr;
typedef struct GenObj_t08_arg0_9c5504 GenObj_t08_arg0_9c5504;
typedef struct GenObj_t08_arg0_e332a6 GenObj_t08_arg0_e332a6;
typedef struct GenFrame_000ec9c0 GenFrame_000ec9c0;
typedef struct GenFrame_000a866c GenFrame_000a866c;
typedef struct GenFrame_000adc04 GenFrame_000adc04;
struct GenFrame_000ec9c0 {
    s32 f_20[4];
} __attribute__((aligned(16)));
_Static_assert(offsetof(GenFrame_000ec9c0, f_20) == 0x0, "GenFrame_000ec9c0.f_20");
struct GenFrame_000a866c {
    u32 f_20;
    u32 f_1c;
};
_Static_assert(offsetof(GenFrame_000a866c, f_20) == 0x0, "GenFrame_000a866c.f_20");
_Static_assert(offsetof(GenFrame_000a866c, f_1c) == 0x4, "GenFrame_000a866c.f_1c");
struct GenFrame_000adc04 {
    GT_PTR32(void) f_20[2];
    u32 f_18;
    u32 f_14;
    u8 tail[8]; /* written or read by a callee */
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenFrame_000adc04, f_20) == 0x0, "GenFrame_000adc04.f_20");
_Static_assert(offsetof(GenFrame_000adc04, f_18) == 0x8, "GenFrame_000adc04.f_18");
_Static_assert(offsetof(GenFrame_000adc04, f_14) == 0xc, "GenFrame_000adc04.f_14");
#endif
struct GenObj_t08_arg0_e3d84b {
    u8 pad_0[1460];
    u8 f_5b4;
    u8 pad_5b5[139];
    union __attribute__((packed)) {
        s32 f_640;
        u32 f_640_u32;
    };
};
_Static_assert(offsetof(GenObj_t08_arg0_e3d84b, f_5b4) == 0x5b4, "GenObj_t08_arg0_e3d84b.f_5b4");
_Static_assert(offsetof(GenObj_t08_arg0_e3d84b, f_640) == 0x640, "GenObj_t08_arg0_e3d84b.f_640");
struct GenObj_t08_arg0_32845c {
    u8 pad_0[48];
    u32 f_30;
    u8 pad_34[0xfc];
    GT_PTR32(GenObj_t08_GenObjNest_000d81b8_1) f_130;
    u8 pad_134[1292];
    union __attribute__((packed)) {
        s32 f_640;
        u32 f_640_u32;
        GT_PTR32(void) f_640_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t08_arg0_32845c, f_30) == 0x30, "GenObj_t08_arg0_32845c.f_30");
_Static_assert(offsetof(GenObj_t08_arg0_32845c, f_130) == 0x130, "GenObj_t08_arg0_32845c.f_130");
_Static_assert(offsetof(GenObj_t08_arg0_32845c, f_640) == 0x640, "GenObj_t08_arg0_32845c.f_640");
#endif
struct GenObj_t08_GenObjNest_000d81b8_1 {
    u8 pad_0[1];
    s8 f_1;
};
_Static_assert(offsetof(GenObj_t08_GenObjNest_000d81b8_1, f_1) == 0x1, "GenObj_t08_GenObjNest_000d81b8_1.f_1");
struct GenObj_t08_arg0_2ea288 {
    u8 pad_0[32];
    u8 f_20;
    u8 f_21;
};
_Static_assert(offsetof(GenObj_t08_arg0_2ea288, f_20) == 0x20, "GenObj_t08_arg0_2ea288.f_20");
_Static_assert(offsetof(GenObj_t08_arg0_2ea288, f_21) == 0x21, "GenObj_t08_arg0_2ea288.f_21");
struct GenObj_t08_arg0_9862ea {
    u8 pad_0[220];
    union __attribute__((packed)) {
        u32 f_dc;
        GT_PTR32(void) f_dc_ptr;
    };
    union __attribute__((packed)) {
        s32 f_e0;
        u32 f_e0_u32;
    };
    union __attribute__((packed)) {
        u32 f_e4;
        GT_PTR32(void) f_e4_ptr1;
        GT_PTR32(void) f_e4_ptr2;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t08_arg0_9862ea, f_dc) == 0xdc, "GenObj_t08_arg0_9862ea.f_dc");
_Static_assert(offsetof(GenObj_t08_arg0_9862ea, f_e0) == 0xe0, "GenObj_t08_arg0_9862ea.f_e0");
_Static_assert(offsetof(GenObj_t08_arg0_9862ea, f_e4) == 0xe4, "GenObj_t08_arg0_9862ea.f_e4");
#endif
struct GenObj_t08_arg0_77f738 {
    u8 pad_0[12];
    GT_PTR32(GenObj_t08_GenObjNest_000b06a8_1) f_c;
    u32 f_10;
    u32 f_14;
    u8 pad_18[8];
    union __attribute__((packed)) {
        u32 f_20;
        GT_PTR32(void) f_20_ptr;
    };
    u8 pad_24[8];
    u32 f_2c;
    union __attribute__((packed)) {
        u32 f_30;
        GT_PTR32(void) f_30_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t08_arg0_77f738, f_c) == 0xc, "GenObj_t08_arg0_77f738.f_c");
_Static_assert(offsetof(GenObj_t08_arg0_77f738, f_10) == 0x10, "GenObj_t08_arg0_77f738.f_10");
_Static_assert(offsetof(GenObj_t08_arg0_77f738, f_14) == 0x14, "GenObj_t08_arg0_77f738.f_14");
_Static_assert(offsetof(GenObj_t08_arg0_77f738, f_20) == 0x20, "GenObj_t08_arg0_77f738.f_20");
_Static_assert(offsetof(GenObj_t08_arg0_77f738, f_2c) == 0x2c, "GenObj_t08_arg0_77f738.f_2c");
_Static_assert(offsetof(GenObj_t08_arg0_77f738, f_30) == 0x30, "GenObj_t08_arg0_77f738.f_30");
#endif
struct GenObj_t08_GenObjNest_000b06a8_1 {
    union __attribute__((packed)) {
        float f_0;
        struct { u8 pad_alias_3_f_3[3]; s8 f_3; } __attribute__((packed));
    };
};
_Static_assert(offsetof(GenObj_t08_GenObjNest_000b06a8_1, f_0) == 0x0, "GenObj_t08_GenObjNest_000b06a8_1.f_0");
_Static_assert(offsetof(GenObj_t08_GenObjNest_000b06a8_1, f_3) == 0x3, "GenObj_t08_GenObjNest_000b06a8_1.f_3");
struct GenObj_t08_arg1_c436b5 {
    GT_PTR32(GenObj_t08_000b73f8_tmp) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t08_arg1_c436b5, f_0) == 0x0, "GenObj_t08_arg1_c436b5.f_0");
#endif
struct GenObj_t08_arg0_dc4913 {
    u8 pad_0[68];
    float f_44;
    float f_48;
};
_Static_assert(offsetof(GenObj_t08_arg0_dc4913, f_44) == 0x44, "GenObj_t08_arg0_dc4913.f_44");
_Static_assert(offsetof(GenObj_t08_arg0_dc4913, f_48) == 0x48, "GenObj_t08_arg0_dc4913.f_48");
struct GenObj_t08_000b73f8_tmp {
    u8 pad_0[0x13cc];
    float f_13cc;
    u8 pad_13d0[0x34];
    float f_1404;
    float f_1408;
    u8 pad_140c[3];
    s8 f_140f;
    u8 pad_1410[12];
    float f_141c;
};
_Static_assert(offsetof(GenObj_t08_000b73f8_tmp, f_1404) == 0x1404, "GenObj_t08_000b73f8_tmp.f_1404");
_Static_assert(offsetof(GenObj_t08_000b73f8_tmp, f_1408) == 0x1408, "GenObj_t08_000b73f8_tmp.f_1408");
_Static_assert(offsetof(GenObj_t08_000b73f8_tmp, f_140f) == 0x140f, "GenObj_t08_000b73f8_tmp.f_140f");
_Static_assert(offsetof(GenObj_t08_000b73f8_tmp, f_141c) == 0x141c, "GenObj_t08_000b73f8_tmp.f_141c");
struct GenObj_t08_arg0_d48ab3 {
    u8 pad_0[16];
    u32 f_10;
    u32 f_14;
};
_Static_assert(offsetof(GenObj_t08_arg0_d48ab3, f_10) == 0x10, "GenObj_t08_arg0_d48ab3.f_10");
_Static_assert(offsetof(GenObj_t08_arg0_d48ab3, f_14) == 0x14, "GenObj_t08_arg0_d48ab3.f_14");
struct GenObj_t08_arg0_f459df {
    u32 f_0;
    u8 pad_4[8];
    GT_PTR32(s32) f_c;
    u32 f_10;
    u8 pad_14[292];
    GT_PTR32(void) f_138;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t08_arg0_f459df, f_0) == 0x0, "GenObj_t08_arg0_f459df.f_0");
_Static_assert(offsetof(GenObj_t08_arg0_f459df, f_c) == 0xc, "GenObj_t08_arg0_f459df.f_c");
_Static_assert(offsetof(GenObj_t08_arg0_f459df, f_10) == 0x10, "GenObj_t08_arg0_f459df.f_10");
_Static_assert(offsetof(GenObj_t08_arg0_f459df, f_138) == 0x138, "GenObj_t08_arg0_f459df.f_138");
#endif
struct GenObj_t08_000cbc48_fval {
    float f_0;
    float f_4;
    u8 pad_8[4];
    float f_c;
    u8 pad_10[4];
    float f_14;
    float f_18;
};
_Static_assert(offsetof(GenObj_t08_000cbc48_fval, f_0) == 0x0, "GenObj_t08_000cbc48_fval.f_0");
_Static_assert(offsetof(GenObj_t08_000cbc48_fval, f_4) == 0x4, "GenObj_t08_000cbc48_fval.f_4");
_Static_assert(offsetof(GenObj_t08_000cbc48_fval, f_c) == 0xc, "GenObj_t08_000cbc48_fval.f_c");
_Static_assert(offsetof(GenObj_t08_000cbc48_fval, f_14) == 0x14, "GenObj_t08_000cbc48_fval.f_14");
_Static_assert(offsetof(GenObj_t08_000cbc48_fval, f_18) == 0x18, "GenObj_t08_000cbc48_fval.f_18");
struct GenObj_t08_arg0_d48ccb {
    u8 pad_0[112];
    union __attribute__((packed)) {
        s32 f_70;
        u32 f_70_u32;
    };
    u8 pad_74[72];
    u32 f_bc;
    u32 f_c0;
    u8 pad_c4[60];
    u32 f_100;
    u8 pad_104[64];
    u32 f_144;
};
_Static_assert(offsetof(GenObj_t08_arg0_d48ccb, f_70) == 0x70, "GenObj_t08_arg0_d48ccb.f_70");
_Static_assert(offsetof(GenObj_t08_arg0_d48ccb, f_bc) == 0xbc, "GenObj_t08_arg0_d48ccb.f_bc");
_Static_assert(offsetof(GenObj_t08_arg0_d48ccb, f_c0) == 0xc0, "GenObj_t08_arg0_d48ccb.f_c0");
_Static_assert(offsetof(GenObj_t08_arg0_d48ccb, f_100) == 0x100, "GenObj_t08_arg0_d48ccb.f_100");
_Static_assert(offsetof(GenObj_t08_arg0_d48ccb, f_144) == 0x144, "GenObj_t08_arg0_d48ccb.f_144");
struct GenObj_t08_000cc934_tmp2 {
    u8 pad_0[188];
    s32 f_bc;
    u32 f_c0;
    u8 pad_c4[60];
    s32 f_100;
    u8 pad_104[64];
    u32 f_144;
};
_Static_assert(offsetof(GenObj_t08_000cc934_tmp2, f_bc) == 0xbc, "GenObj_t08_000cc934_tmp2.f_bc");
_Static_assert(offsetof(GenObj_t08_000cc934_tmp2, f_c0) == 0xc0, "GenObj_t08_000cc934_tmp2.f_c0");
_Static_assert(offsetof(GenObj_t08_000cc934_tmp2, f_100) == 0x100, "GenObj_t08_000cc934_tmp2.f_100");
_Static_assert(offsetof(GenObj_t08_000cc934_tmp2, f_144) == 0x144, "GenObj_t08_000cc934_tmp2.f_144");
struct GenObj_t08_arg0_5fd436 {
    u8 pad_0[304];
    union __attribute__((packed)) {
        u32 f_130;
        GT_PTR32(void) f_130_ptr;
    };
    u8 pad_134[1292];
    union __attribute__((packed)) {
        s32 f_640;
        u32 f_640_u32;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t08_arg0_5fd436, f_130) == 0x130, "GenObj_t08_arg0_5fd436.f_130");
_Static_assert(offsetof(GenObj_t08_arg0_5fd436, f_640) == 0x640, "GenObj_t08_arg0_5fd436.f_640");
#endif
struct GenObj_t08_000db180_tmp2 {
    u8 pad_0[124];
    u32 f_7c;
};
_Static_assert(offsetof(GenObj_t08_000db180_tmp2, f_7c) == 0x7c, "GenObj_t08_000db180_tmp2.f_7c");
struct GenObj_t08_000ed310_ptr {
    u32 f_0;
    u32 f_4;
};
_Static_assert(offsetof(GenObj_t08_000ed310_ptr, f_0) == 0x0, "GenObj_t08_000ed310_ptr.f_0");
_Static_assert(offsetof(GenObj_t08_000ed310_ptr, f_4) == 0x4, "GenObj_t08_000ed310_ptr.f_4");
struct GenObj_t08_arg0_acbcb5 {
    u8 pad_0[4];
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
};
_Static_assert(offsetof(GenObj_t08_arg0_acbcb5, f_4) == 0x4, "GenObj_t08_arg0_acbcb5.f_4");
_Static_assert(offsetof(GenObj_t08_arg0_acbcb5, f_8) == 0x8, "GenObj_t08_arg0_acbcb5.f_8");
_Static_assert(offsetof(GenObj_t08_arg0_acbcb5, f_c) == 0xc, "GenObj_t08_arg0_acbcb5.f_c");
_Static_assert(offsetof(GenObj_t08_arg0_acbcb5, f_10) == 0x10, "GenObj_t08_arg0_acbcb5.f_10");
struct GenObj_t08_arg0_58d6e1 {
    u8 pad_0[736];
    u32 f_2e0;
    u8 pad_2e4[36];
    u32 f_308;
    u32 f_30c;
};
_Static_assert(offsetof(GenObj_t08_arg0_58d6e1, f_2e0) == 0x2e0, "GenObj_t08_arg0_58d6e1.f_2e0");
_Static_assert(offsetof(GenObj_t08_arg0_58d6e1, f_308) == 0x308, "GenObj_t08_arg0_58d6e1.f_308");
_Static_assert(offsetof(GenObj_t08_arg0_58d6e1, f_30c) == 0x30c, "GenObj_t08_arg0_58d6e1.f_30c");
struct GenObj_t08_arg1_babb7a {
    float f_0;
    u8 pad_4[4];
    float f_8;
    u8 pad_c[4];
    float f_10;
    u8 pad_14[4];
    float f_18;
    u8 pad_1c[4];
    float f_20;
    u8 pad_24[4];
    float f_28;
    u8 pad_2c[4];
    float f_30;
    u8 pad_34[4];
    float f_38;
    u8 pad_3c[340];
    float f_190;
    float f_194;
};
_Static_assert(offsetof(GenObj_t08_arg1_babb7a, f_0) == 0x0, "GenObj_t08_arg1_babb7a.f_0");
_Static_assert(offsetof(GenObj_t08_arg1_babb7a, f_8) == 0x8, "GenObj_t08_arg1_babb7a.f_8");
_Static_assert(offsetof(GenObj_t08_arg1_babb7a, f_10) == 0x10, "GenObj_t08_arg1_babb7a.f_10");
_Static_assert(offsetof(GenObj_t08_arg1_babb7a, f_18) == 0x18, "GenObj_t08_arg1_babb7a.f_18");
_Static_assert(offsetof(GenObj_t08_arg1_babb7a, f_20) == 0x20, "GenObj_t08_arg1_babb7a.f_20");
_Static_assert(offsetof(GenObj_t08_arg1_babb7a, f_28) == 0x28, "GenObj_t08_arg1_babb7a.f_28");
_Static_assert(offsetof(GenObj_t08_arg1_babb7a, f_30) == 0x30, "GenObj_t08_arg1_babb7a.f_30");
_Static_assert(offsetof(GenObj_t08_arg1_babb7a, f_38) == 0x38, "GenObj_t08_arg1_babb7a.f_38");
_Static_assert(offsetof(GenObj_t08_arg1_babb7a, f_190) == 0x190, "GenObj_t08_arg1_babb7a.f_190");
_Static_assert(offsetof(GenObj_t08_arg1_babb7a, f_194) == 0x194, "GenObj_t08_arg1_babb7a.f_194");
struct GenObj_t08_arg0_0e669a {
    float f_0;
    float f_4;
};
_Static_assert(offsetof(GenObj_t08_arg0_0e669a, f_0) == 0x0, "GenObj_t08_arg0_0e669a.f_0");
_Static_assert(offsetof(GenObj_t08_arg0_0e669a, f_4) == 0x4, "GenObj_t08_arg0_0e669a.f_4");
struct GenObj_t08_000cc514_ptr {
    u32 f_0;
    u8 pad_4[60];
    u32 f_40;
};
_Static_assert(offsetof(GenObj_t08_000cc514_ptr, f_0) == 0x0, "GenObj_t08_000cc514_ptr.f_0");
_Static_assert(offsetof(GenObj_t08_000cc514_ptr, f_40) == 0x40, "GenObj_t08_000cc514_ptr.f_40");
struct GenObj_t08_arg0_9c5504 {
    u8 pad_0[120];
    union __attribute__((packed)) {
        s8 f_78;
        u8 f_78_u8;
    };
    s8 f_79;
};
_Static_assert(offsetof(GenObj_t08_arg0_9c5504, f_78) == 0x78, "GenObj_t08_arg0_9c5504.f_78");
_Static_assert(offsetof(GenObj_t08_arg0_9c5504, f_79) == 0x79, "GenObj_t08_arg0_9c5504.f_79");
struct GenObj_t08_arg0_e332a6 {
    u8 pad_0[136];
    union __attribute__((packed)) {
        s32 f_88;
        u32 f_88_u32;
    };
    union __attribute__((packed)) {
        s32 f_8c;
        u32 f_8c_u32;
    };
};
_Static_assert(offsetof(GenObj_t08_arg0_e332a6, f_88) == 0x88, "GenObj_t08_arg0_e332a6.f_88");
_Static_assert(offsetof(GenObj_t08_arg0_e332a6, f_8c) == 0x8c, "GenObj_t08_arg0_e332a6.f_8c");
extern void r2_fn_000b1534(u32 value, void *object2);
extern void * r2_fn_b_000db13c(s32 value, void *object2);
extern s32 r2_fn_000fa518(s32 *object);
extern s32 r2_fn_000d1028(u32 *object, u32 *object2);
extern s32 r2_fn_000ad888(u32 value);
extern s32 r2_fn_000d0cdc(s32 *object);
extern u32 r2_fn_000d72c8(u32 value, u32 value2);
extern u32 r2_fn_003ace4c(void *object, void *object2);
extern u32 r2_fn_003ace20(void *object, void *object2);
extern u32 r2_fn_b_000f7144(float object, float fvalue2, float fvalue3, u32 value4);
extern u64 r2_fn_000e1218(u32 value);
extern u32 r2_fn_a_000d72c8(u32 value, void *object2);
extern u32 r2_fn_000d5f80(s32 value);
extern s32 r2_fn_p_000d6a64(void *p, s32 b);
extern s32 r2_fn_p_000d890c(void *p, s32 b);
extern u32 r2_fn_003ace78(void *object, void *object2);
extern u64 r2_fn_000d5c70(void *object);
extern u8 r2_fn_a_000d6a84(void *object);
extern u8 r2_fn_000c7430(void *object, s32 value2);
extern void * r2_fn_003b490c(void *object, void *object2, s32 *object3);
extern void r2_fn_000e249c(void *object, u32 value2);
extern void r2_fn_000da740(void *object);
extern void r2_fn_000cc4f0(u32 *object);
extern void r2_fn_b_00346c0c(u32 value, u32 value2, void *object3);
extern void r2_fn_000afd38(void *object, void *object2);
extern void r2_fn_000c8114(void *object, u32 value2, u32 value3, u32 value4);
extern void r2_fn_000d848c(void *object);
extern void r2_fn_000d8974(void *object, s32 value2);
extern void r2_fn_000d0988(s32 *object, s32 *object2);
extern void r2_fn_000e0160(void);
extern void r2_fn_000b1d94(u32 value);
extern void r2_fn_000ed308(void *object);
extern void r2_fn_a_00305298(void *object, void *);
extern void r2_fn_c_00346c0c(void *object, void *object2, void *object3);
extern void r2_fn_000ecfbc(void *object);
extern void r2_fn_000bf7c0(void *object);
extern void r2_fn_000b1670(float fvalue, u32 *object2, void *object3);
extern void r2_fn_000013c8(void);

typedef struct GenObj_t07_arg0_2c6ec7 GenObj_t07_arg0_2c6ec7;
typedef struct GenObj_t07_arg0_ff3799 GenObj_t07_arg0_ff3799;
typedef struct GenObj_t07_arg0_9161ff GenObj_t07_arg0_9161ff;
typedef struct GenObj_t07_GenObjNest_000d1fdc_1 GenObj_t07_GenObjNest_000d1fdc_1;
typedef struct GenObj_t07_arg0_0bffd3 GenObj_t07_arg0_0bffd3;
typedef struct GenObj_t07_arg0_8d20d6 GenObj_t07_arg0_8d20d6;
typedef struct GenObj_t07_arg0_36d0f9 GenObj_t07_arg0_36d0f9;
typedef struct GenObj_t07_arg0_79ffa1 GenObj_t07_arg0_79ffa1;
typedef struct GenObj_t07_arg0_df79d0 GenObj_t07_arg0_df79d0;
typedef struct GenObj_t07_arg0_1db263 GenObj_t07_arg0_1db263;
typedef struct GenObj_t07_arg0_6eb0f9 GenObj_t07_arg0_6eb0f9;
typedef struct GenObj_t07_arg0_e3034c GenObj_t07_arg0_e3034c;
typedef struct GenObj_t07_arg0_3d2198 GenObj_t07_arg0_3d2198;
typedef struct GenObj_t07_000db324_tmp GenObj_t07_000db324_tmp;
typedef struct GenObj_t07_GenObjNest_000db324_1 GenObj_t07_GenObjNest_000db324_1;
typedef struct GenObj_t07_arg0_b4f26e GenObj_t07_arg0_b4f26e;
typedef struct GenObj_t07_arg1_b4f26e GenObj_t07_arg1_b4f26e;
typedef struct GenObj_t07_GenObjNest_000b076c_1 GenObj_t07_GenObjNest_000b076c_1;
typedef struct GenObj_t07_000b7cf8_tmp GenObj_t07_000b7cf8_tmp;
typedef struct GenObj_t07_arg1_855b81 GenObj_t07_arg1_855b81;
typedef struct GenObj_t07_GenObjNest_000b7cf8_1 GenObj_t07_GenObjNest_000b7cf8_1;
typedef struct GenObj_t07_000b7d58_tmp GenObj_t07_000b7d58_tmp;
typedef struct GenObj_t07_arg1_35d3f7 GenObj_t07_arg1_35d3f7;
typedef struct GenObj_t07_GenObjNest_000b7d58_1 GenObj_t07_GenObjNest_000b7d58_1;
typedef struct GenObj_t07_arg0_3cfadc GenObj_t07_arg0_3cfadc;
typedef struct GenObj_t07_arg1_12d848 GenObj_t07_arg1_12d848;
typedef struct GenObj_t07_000d35e0_tmp GenObj_t07_000d35e0_tmp;
typedef struct GenObj_t07_arg0_4a082b GenObj_t07_arg0_4a082b;
typedef struct GenFrame_000ada24 GenFrame_000ada24;
struct GenFrame_000ada24 {
    u32 f_20[2];
    u32 f_18;
    u32 f_14;
    u8 tail[8]; /* written or read by a callee */
};
_Static_assert(offsetof(GenFrame_000ada24, f_20) == 0x0, "GenFrame_000ada24.f_20");
_Static_assert(offsetof(GenFrame_000ada24, f_18) == 0x8, "GenFrame_000ada24.f_18");
_Static_assert(offsetof(GenFrame_000ada24, f_14) == 0xc, "GenFrame_000ada24.f_14");
struct GenObj_t07_arg0_2c6ec7 {
    u8 pad_0[12];
    float f_c;
    u8 pad_10[28];
    union __attribute__((packed)) {
        s32 f_2c;
        u32 f_2c_u32;
    };
    union __attribute__((packed)) {
        s32 f_30;
        u32 f_30_u32;
    };
    u8 f_34;
};
_Static_assert(offsetof(GenObj_t07_arg0_2c6ec7, f_c) == 0xc, "GenObj_t07_arg0_2c6ec7.f_c");
_Static_assert(offsetof(GenObj_t07_arg0_2c6ec7, f_2c) == 0x2c, "GenObj_t07_arg0_2c6ec7.f_2c");
_Static_assert(offsetof(GenObj_t07_arg0_2c6ec7, f_30) == 0x30, "GenObj_t07_arg0_2c6ec7.f_30");
_Static_assert(offsetof(GenObj_t07_arg0_2c6ec7, f_34) == 0x34, "GenObj_t07_arg0_2c6ec7.f_34");
struct GenObj_t07_arg0_ff3799 {
    float f_0;
    float f_4;
    u8 pad_8[36];
    u32 f_2c;
    u8 pad_30[4];
    u8 f_34;
    u8 pad_35[267];
    float f_140;
};
_Static_assert(offsetof(GenObj_t07_arg0_ff3799, f_0) == 0x0, "GenObj_t07_arg0_ff3799.f_0");
_Static_assert(offsetof(GenObj_t07_arg0_ff3799, f_4) == 0x4, "GenObj_t07_arg0_ff3799.f_4");
_Static_assert(offsetof(GenObj_t07_arg0_ff3799, f_2c) == 0x2c, "GenObj_t07_arg0_ff3799.f_2c");
_Static_assert(offsetof(GenObj_t07_arg0_ff3799, f_34) == 0x34, "GenObj_t07_arg0_ff3799.f_34");
_Static_assert(offsetof(GenObj_t07_arg0_ff3799, f_140) == 0x140, "GenObj_t07_arg0_ff3799.f_140");
struct GenObj_t07_arg0_9161ff {
    GT_PTR32(GenObj_t07_GenObjNest_000d1fdc_1) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t07_arg0_9161ff, f_0) == 0x0, "GenObj_t07_arg0_9161ff.f_0");
#endif
struct GenObj_t07_GenObjNest_000d1fdc_1 {
    u8 pad_0[40];
    u32 f_28;
    u32 f_2c;
};
_Static_assert(offsetof(GenObj_t07_GenObjNest_000d1fdc_1, f_28) == 0x28, "GenObj_t07_GenObjNest_000d1fdc_1.f_28");
_Static_assert(offsetof(GenObj_t07_GenObjNest_000d1fdc_1, f_2c) == 0x2c, "GenObj_t07_GenObjNest_000d1fdc_1.f_2c");
struct GenObj_t07_arg0_0bffd3 {
    u8 pad_0[20];
    u32 f_14;
    u8 pad_18[1704];
    u32 f_6c0;
    u32 f_6c4;
};
_Static_assert(offsetof(GenObj_t07_arg0_0bffd3, f_14) == 0x14, "GenObj_t07_arg0_0bffd3.f_14");
_Static_assert(offsetof(GenObj_t07_arg0_0bffd3, f_6c0) == 0x6c0, "GenObj_t07_arg0_0bffd3.f_6c0");
_Static_assert(offsetof(GenObj_t07_arg0_0bffd3, f_6c4) == 0x6c4, "GenObj_t07_arg0_0bffd3.f_6c4");
struct GenObj_t07_arg0_8d20d6 {
    u8 pad_0[192];
    union __attribute__((packed)) {
        s32 f_c0;
        u32 f_c0_u32;
    };
};
_Static_assert(offsetof(GenObj_t07_arg0_8d20d6, f_c0) == 0xc0, "GenObj_t07_arg0_8d20d6.f_c0");
struct GenObj_t07_arg0_36d0f9 {
    u8 pad_0[192];
    union __attribute__((packed)) {
        s32 f_c0;
        u32 f_c0_u32;
        GT_PTR32(u8) f_c0_ptr;
    };
    u8 pad_c4[1288];
    u32 f_5cc;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t07_arg0_36d0f9, f_c0) == 0xc0, "GenObj_t07_arg0_36d0f9.f_c0");
_Static_assert(offsetof(GenObj_t07_arg0_36d0f9, f_5cc) == 0x5cc, "GenObj_t07_arg0_36d0f9.f_5cc");
#endif
struct GenObj_t07_arg0_79ffa1 {
    u8 pad_0[8];
    union __attribute__((packed)) {
        s32 f_8;
        u32 f_8_u32;
    };
    union __attribute__((packed)) {
        s32 f_c;
        u32 f_c_u32;
    };
    u8 pad_10[4];
    union __attribute__((packed)) {
        s32 f_14;
        u32 f_14_u32;
    };
};
_Static_assert(offsetof(GenObj_t07_arg0_79ffa1, f_8) == 0x8, "GenObj_t07_arg0_79ffa1.f_8");
_Static_assert(offsetof(GenObj_t07_arg0_79ffa1, f_c) == 0xc, "GenObj_t07_arg0_79ffa1.f_c");
_Static_assert(offsetof(GenObj_t07_arg0_79ffa1, f_14) == 0x14, "GenObj_t07_arg0_79ffa1.f_14");
struct GenObj_t07_arg0_df79d0 {
    u8 pad_0[776];
    u32 f_308;
    u32 f_30c;
};
_Static_assert(offsetof(GenObj_t07_arg0_df79d0, f_308) == 0x308, "GenObj_t07_arg0_df79d0.f_308");
_Static_assert(offsetof(GenObj_t07_arg0_df79d0, f_30c) == 0x30c, "GenObj_t07_arg0_df79d0.f_30c");
struct GenObj_t07_arg0_1db263 {
    u8 pad_0[8];
    u32 f_8;
};
_Static_assert(offsetof(GenObj_t07_arg0_1db263, f_8) == 0x8, "GenObj_t07_arg0_1db263.f_8");
struct GenObj_t07_arg0_6eb0f9 {
    u8 pad_0[88];
    union __attribute__((packed)) {
        s32 f_58;
        u32 f_58_u32;
    };
    union __attribute__((packed)) {
        s32 f_5c;
        u32 f_5c_u32;
    };
};
_Static_assert(offsetof(GenObj_t07_arg0_6eb0f9, f_58) == 0x58, "GenObj_t07_arg0_6eb0f9.f_58");
_Static_assert(offsetof(GenObj_t07_arg0_6eb0f9, f_5c) == 0x5c, "GenObj_t07_arg0_6eb0f9.f_5c");
struct GenObj_t07_arg0_e3034c {
    u8 pad_0[192];
    union __attribute__((packed)) {
        s32 f_c0;
        u32 f_c0_u32;
    };
    u8 pad_c4[136];
    u32 f_14c;
};
_Static_assert(offsetof(GenObj_t07_arg0_e3034c, f_c0) == 0xc0, "GenObj_t07_arg0_e3034c.f_c0");
_Static_assert(offsetof(GenObj_t07_arg0_e3034c, f_14c) == 0x14c, "GenObj_t07_arg0_e3034c.f_14c");
struct GenObj_t07_arg0_3d2198 {
    u8 pad_0[1560];
    GT_PTR32(GenObj_t07_GenObjNest_000db324_1) f_618;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t07_arg0_3d2198, f_618) == 0x618, "GenObj_t07_arg0_3d2198.f_618");
#endif
struct GenObj_t07_000db324_tmp {
    u8 pad_0[124];
    u32 f_7c;
};
_Static_assert(offsetof(GenObj_t07_000db324_tmp, f_7c) == 0x7c, "GenObj_t07_000db324_tmp.f_7c");
struct GenObj_t07_GenObjNest_000db324_1 {
    u8 pad_0[560];
    u32 f_230;
};
_Static_assert(offsetof(GenObj_t07_GenObjNest_000db324_1, f_230) == 0x230, "GenObj_t07_GenObjNest_000db324_1.f_230");
struct GenObj_t07_arg0_b4f26e {
    u8 pad_0[12];
    GT_PTR32(GenObj_t07_GenObjNest_000b076c_1) f_c;
    u8 pad_10[28];
    union __attribute__((packed)) {
        u32 f_2c;
        GT_PTR32(void) f_2c_ptr;
    };
    u32 f_30;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t07_arg0_b4f26e, f_c) == 0xc, "GenObj_t07_arg0_b4f26e.f_c");
_Static_assert(offsetof(GenObj_t07_arg0_b4f26e, f_2c) == 0x2c, "GenObj_t07_arg0_b4f26e.f_2c");
_Static_assert(offsetof(GenObj_t07_arg0_b4f26e, f_30) == 0x30, "GenObj_t07_arg0_b4f26e.f_30");
#endif
struct GenObj_t07_arg1_b4f26e {
    u8 pad_0[12];
    GT_PTR32(GenObj_t07_GenObjNest_000b076c_1) f_c;
    u8 pad_10[28];
    union __attribute__((packed)) {
        u32 f_2c;
        GT_PTR32(void) f_2c_ptr;
    };
    u32 f_30;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t07_arg1_b4f26e, f_c) == 0xc, "GenObj_t07_arg1_b4f26e.f_c");
_Static_assert(offsetof(GenObj_t07_arg1_b4f26e, f_2c) == 0x2c, "GenObj_t07_arg1_b4f26e.f_2c");
_Static_assert(offsetof(GenObj_t07_arg1_b4f26e, f_30) == 0x30, "GenObj_t07_arg1_b4f26e.f_30");
#endif
struct GenObj_t07_GenObjNest_000b076c_1 {
    u8 pad_0[3];
    s8 f_3;
};
_Static_assert(offsetof(GenObj_t07_GenObjNest_000b076c_1, f_3) == 0x3, "GenObj_t07_GenObjNest_000b076c_1.f_3");
struct GenObj_t07_000b7cf8_tmp {
    u8 pad_0[20];
    u32 f_14;
};
_Static_assert(offsetof(GenObj_t07_000b7cf8_tmp, f_14) == 0x14, "GenObj_t07_000b7cf8_tmp.f_14");
struct GenObj_t07_arg1_855b81 {
    u8 pad_0[36];
    GT_PTR32(GenObj_t07_GenObjNest_000b7cf8_1) f_24;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t07_arg1_855b81, f_24) == 0x24, "GenObj_t07_arg1_855b81.f_24");
#endif
struct GenObj_t07_GenObjNest_000b7cf8_1 {
    u8 pad_0[28];
    union __attribute__((packed)) {
        float f_1c;
        u32 f_1c_u32;
    };
};
_Static_assert(offsetof(GenObj_t07_GenObjNest_000b7cf8_1, f_1c) == 0x1c, "GenObj_t07_GenObjNest_000b7cf8_1.f_1c");
struct GenObj_t07_000b7d58_tmp {
    u8 pad_0[20];
    u32 f_14;
};
_Static_assert(offsetof(GenObj_t07_000b7d58_tmp, f_14) == 0x14, "GenObj_t07_000b7d58_tmp.f_14");
struct GenObj_t07_arg1_35d3f7 {
    u8 pad_0[36];
    GT_PTR32(GenObj_t07_GenObjNest_000b7d58_1) f_24;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t07_arg1_35d3f7, f_24) == 0x24, "GenObj_t07_arg1_35d3f7.f_24");
#endif
struct GenObj_t07_GenObjNest_000b7d58_1 {
    u8 pad_0[24];
    union __attribute__((packed)) {
        float f_18;
        u32 f_18_u32;
    };
};
_Static_assert(offsetof(GenObj_t07_GenObjNest_000b7d58_1, f_18) == 0x18, "GenObj_t07_GenObjNest_000b7d58_1.f_18");
struct GenObj_t07_arg0_3cfadc {
    u8 pad_0[16];
    union __attribute__((packed)) {
        s32 f_10;
        GT_PTR32(void) f_10_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t07_arg0_3cfadc, f_10) == 0x10, "GenObj_t07_arg0_3cfadc.f_10");
#endif
struct GenObj_t07_arg1_12d848 {
    float f_0;
    u8 pad_4[4];
    union __attribute__((packed)) {
        GT_PTR32(GenObj_t07_arg0_3cfadc) f_8;
        GT_PTR32(GenObj_t07_arg0_3cfadc) f_8_ptr1;
    };
    union __attribute__((packed)) {
        GT_PTR32(u8) f_c;
        GT_PTR32(void) f_c_ptr1;
        GT_PTR32(void) f_c_ptr2;
    };
    union __attribute__((packed)) {
        GT_PTR32(u8) f_10;
        GT_PTR32(void) f_10_ptr1;
        GT_PTR32(void) f_10_ptr2;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t07_arg1_12d848, f_0) == 0x0, "GenObj_t07_arg1_12d848.f_0");
_Static_assert(offsetof(GenObj_t07_arg1_12d848, f_8) == 0x8, "GenObj_t07_arg1_12d848.f_8");
_Static_assert(offsetof(GenObj_t07_arg1_12d848, f_c) == 0xc, "GenObj_t07_arg1_12d848.f_c");
_Static_assert(offsetof(GenObj_t07_arg1_12d848, f_10) == 0x10, "GenObj_t07_arg1_12d848.f_10");
#endif
struct GenObj_t07_000d35e0_tmp {
    u8 pad_0[28];
    s32 f_1c;
};
_Static_assert(offsetof(GenObj_t07_000d35e0_tmp, f_1c) == 0x1c, "GenObj_t07_000d35e0_tmp.f_1c");
struct GenObj_t07_arg0_4a082b {
    u8 pad_0[20];
    u32 f_14;
};
_Static_assert(offsetof(GenObj_t07_arg0_4a082b, f_14) == 0x14, "GenObj_t07_arg0_4a082b.f_14");
extern s32 r2_fn_000ccc80(float fvalue, void *object2, void *object3);
extern float r2_fn_000f717c(float fvalue, float fvalue2, float fvalue3, u32 value4);
extern float r2_fn_a_000f7028(void *object);
extern float r2_fn_000f6e64(u32 value, u32 value2, u32 value3);
extern s32 r2_fn_a_000d22fc(void *object);
extern void * r2_fn_d_000db13c(void *object, s32 value2);
extern u32 r2_fn_000e3f14(s32 value);
extern u32 r2_fn_000b7c40(void *object);
extern u32 r2_fn_000d6a8c(void *object);
extern u32 r2_fn_0015e4fc(void *object);
extern GenObj_tailfin_000b7cf8_tmp * r2_fn_000b7c70(void *object, s32 value2);
extern u32 r2_fn_000e4474(s32 value);
extern u32 r2_fn_000e45c4(void *object);
extern u32 r2_fn_003aced0(void *object, void *object2);
extern u32 r2_fn_0012d2dc(u32 value, u32 value2);
extern u32 r2_fn_003acea4(void *object, void *object2);
extern u32 r2_fn_003acefc(void *object, void *object2);
extern u32 r2_fn_000f71b4(float fvalue, u32 value2);
extern u8 r2_fn_000ab3c8(void *object, s32 value2);
extern u8 r2_fn_000d5fac(void *object);
extern u8 r2_str_0049caac[];
extern void r2_fn_00324c74(void *object);
extern void r2_fn_000e30b0(void *value, u32 value2, void *object3, u32 value4);
extern void r2_fn_000f4924(s32 value);
extern void r2_fn_000b0178(void *object, void *object2);
extern void r2_fn_000c0754(void *object, void *object2);
extern void r2_fn_000cc934(void *object, s32 value2, s32 value3);
extern void r2_fn_000e4a44(void *object, s32 value2);
extern void r2_fn_0033367c(void * value, u32 value2, void *object3, ...);
extern void r2_fn_000e49e4(s32 value);
extern void r2_fn_000b422c(void *object, u32 value2, u32 value3);
extern void r2_fn_000fa2b4(u32 value);
extern void r2_fn_a_000d1ed0(void *object, u32 value2, u32 value3, u32 value4, u32 value5_word);

typedef struct GenObj_t06_arg0_35b172 GenObj_t06_arg0_35b172;
typedef struct GenObj_t06_GenObjNest_000ca914_1 GenObj_t06_GenObjNest_000ca914_1;
typedef struct GenObj_t06_arg0_c247c9 GenObj_t06_arg0_c247c9;
typedef struct GenObj_t06_arg0_f1f5fd GenObj_t06_arg0_f1f5fd;
typedef struct GenObj_t06_arg0_a23bfa GenObj_t06_arg0_a23bfa;
typedef struct GenObj_t06_arg0_42fc8d GenObj_t06_arg0_42fc8d;
typedef struct GenObj_t06_arg0_b76cda GenObj_t06_arg0_b76cda;
typedef struct GenObj_t06_arg0_c0045c GenObj_t06_arg0_c0045c;
typedef struct GenObj_t06_000e3178_tmp GenObj_t06_000e3178_tmp;
typedef struct GenObj_t06_arg0_eb3e27 GenObj_t06_arg0_eb3e27;
typedef struct GenObj_t06_arg0_c0d21f GenObj_t06_arg0_c0d21f;
typedef struct GenObj_t06_arg0_f8a9bb GenObj_t06_arg0_f8a9bb;
typedef struct GenObj_t06_arg0_c0a2be GenObj_t06_arg0_c0a2be;
typedef struct GenObj_t06_000e4348_tmp GenObj_t06_000e4348_tmp;
typedef struct GenObj_t06_000e83c4_tmp2 GenObj_t06_000e83c4_tmp2;
typedef struct GenObj_t06_GenObjNest_000e83c4_1 GenObj_t06_GenObjNest_000e83c4_1;
typedef struct GenObj_t06_arg0_1db263 GenObj_t06_arg0_1db263;
typedef struct GenObj_t06_arg0_8f9d23 GenObj_t06_arg0_8f9d23;
typedef struct GenObj_t06_000cc590_ptr GenObj_t06_000cc590_ptr;
typedef struct GenObj_t06_arg0_447a39 GenObj_t06_arg0_447a39;
struct GenObj_t06_arg0_35b172 {
    u8 pad_0[4];
    GT_PTR32(GenObj_t06_GenObjNest_000ca914_1) f_4;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t06_arg0_35b172, f_4) == 0x4, "GenObj_t06_arg0_35b172.f_4");
#endif
struct GenObj_t06_GenObjNest_000ca914_1 {
    u8 pad_0[1464];
    union __attribute__((packed)) {
        s8 f_5b8;
        u8 f_5b8_u8;
    };
};
_Static_assert(offsetof(GenObj_t06_GenObjNest_000ca914_1, f_5b8) == 0x5b8, "GenObj_t06_GenObjNest_000ca914_1.f_5b8");
struct GenObj_t06_arg0_c247c9 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u8 pad_10[144];
    u32 f_a0;
    u8 f_a4;
    u8 f_a5;
    u8 pad_a6[126];
    u32 f_124;
};
_Static_assert(offsetof(GenObj_t06_arg0_c247c9, f_0) == 0x0, "GenObj_t06_arg0_c247c9.f_0");
_Static_assert(offsetof(GenObj_t06_arg0_c247c9, f_4) == 0x4, "GenObj_t06_arg0_c247c9.f_4");
_Static_assert(offsetof(GenObj_t06_arg0_c247c9, f_8) == 0x8, "GenObj_t06_arg0_c247c9.f_8");
_Static_assert(offsetof(GenObj_t06_arg0_c247c9, f_c) == 0xc, "GenObj_t06_arg0_c247c9.f_c");
_Static_assert(offsetof(GenObj_t06_arg0_c247c9, f_a0) == 0xa0, "GenObj_t06_arg0_c247c9.f_a0");
_Static_assert(offsetof(GenObj_t06_arg0_c247c9, f_a4) == 0xa4, "GenObj_t06_arg0_c247c9.f_a4");
_Static_assert(offsetof(GenObj_t06_arg0_c247c9, f_a5) == 0xa5, "GenObj_t06_arg0_c247c9.f_a5");
_Static_assert(offsetof(GenObj_t06_arg0_c247c9, f_124) == 0x124, "GenObj_t06_arg0_c247c9.f_124");
struct GenObj_t06_arg0_f1f5fd {
    GT_PTR32(void) f_0;
    float f_4;
    u8 pad_8[52];
    u8 f_3c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t06_arg0_f1f5fd, f_0) == 0x0, "GenObj_t06_arg0_f1f5fd.f_0");
_Static_assert(offsetof(GenObj_t06_arg0_f1f5fd, f_4) == 0x4, "GenObj_t06_arg0_f1f5fd.f_4");
_Static_assert(offsetof(GenObj_t06_arg0_f1f5fd, f_3c) == 0x3c, "GenObj_t06_arg0_f1f5fd.f_3c");
#endif
struct GenObj_t06_arg0_a23bfa {
    u8 pad_0[332];
    union __attribute__((packed)) {
        s32 f_14c;
        u32 f_14c_u32;
    };
};
_Static_assert(offsetof(GenObj_t06_arg0_a23bfa, f_14c) == 0x14c, "GenObj_t06_arg0_a23bfa.f_14c");
struct GenObj_t06_arg0_42fc8d {
    u8 pad_0[1468];
    u8 f_5bc;
    u8 pad_5bd[131];
    union __attribute__((packed)) {
        s32 f_640;
        u32 f_640_u32;
    };
};
_Static_assert(offsetof(GenObj_t06_arg0_42fc8d, f_5bc) == 0x5bc, "GenObj_t06_arg0_42fc8d.f_5bc");
_Static_assert(offsetof(GenObj_t06_arg0_42fc8d, f_640) == 0x640, "GenObj_t06_arg0_42fc8d.f_640");
struct GenObj_t06_arg0_b76cda {
    u8 pad_0[1488];
    union __attribute__((packed)) {
        s32 f_5d0;
        u32 f_5d0_u32;
    };
    union __attribute__((packed)) {
        u32 f_5d4;
        GT_PTR32(void) f_5d4_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t06_arg0_b76cda, f_5d0) == 0x5d0, "GenObj_t06_arg0_b76cda.f_5d0");
_Static_assert(offsetof(GenObj_t06_arg0_b76cda, f_5d4) == 0x5d4, "GenObj_t06_arg0_b76cda.f_5d4");
#endif
struct GenObj_t06_arg0_c0045c {
    u8 pad_0[4];
    u32 f_4;
    union __attribute__((packed)) {
        s32 f_8;
        u32 f_8_u32;
    };
};
_Static_assert(offsetof(GenObj_t06_arg0_c0045c, f_4) == 0x4, "GenObj_t06_arg0_c0045c.f_4");
_Static_assert(offsetof(GenObj_t06_arg0_c0045c, f_8) == 0x8, "GenObj_t06_arg0_c0045c.f_8");
struct GenObj_t06_000e3178_tmp {
    u8 pad_0[20];
    u32 f_14;
};
_Static_assert(offsetof(GenObj_t06_000e3178_tmp, f_14) == 0x14, "GenObj_t06_000e3178_tmp.f_14");
struct GenObj_t06_arg0_eb3e27 {
    u8 pad_0[19];
    u8 f_13;
    u8 f_14;
    u8 f_15;
    u8 f_16;
    u8 f_17;
};
_Static_assert(offsetof(GenObj_t06_arg0_eb3e27, f_13) == 0x13, "GenObj_t06_arg0_eb3e27.f_13");
_Static_assert(offsetof(GenObj_t06_arg0_eb3e27, f_14) == 0x14, "GenObj_t06_arg0_eb3e27.f_14");
_Static_assert(offsetof(GenObj_t06_arg0_eb3e27, f_15) == 0x15, "GenObj_t06_arg0_eb3e27.f_15");
_Static_assert(offsetof(GenObj_t06_arg0_eb3e27, f_16) == 0x16, "GenObj_t06_arg0_eb3e27.f_16");
_Static_assert(offsetof(GenObj_t06_arg0_eb3e27, f_17) == 0x17, "GenObj_t06_arg0_eb3e27.f_17");
struct GenObj_t06_arg0_c0d21f {
    u8 pad_0[100];
    union __attribute__((packed)) {
        s32 f_64;
        u32 f_64_u32;
    };
    u8 pad_68[80];
    float f_b8;
    u8 pad_bc[4];
    union __attribute__((packed)) {
        s32 f_c0;
        u32 f_c0_u32;
    };
};
_Static_assert(offsetof(GenObj_t06_arg0_c0d21f, f_64) == 0x64, "GenObj_t06_arg0_c0d21f.f_64");
_Static_assert(offsetof(GenObj_t06_arg0_c0d21f, f_b8) == 0xb8, "GenObj_t06_arg0_c0d21f.f_b8");
_Static_assert(offsetof(GenObj_t06_arg0_c0d21f, f_c0) == 0xc0, "GenObj_t06_arg0_c0d21f.f_c0");
struct GenObj_t06_arg0_f8a9bb {
    u8 pad_0[37];
    u8 f_25;
    u8 pad_26[1426];
    u8 f_5b8;
};
_Static_assert(offsetof(GenObj_t06_arg0_f8a9bb, f_25) == 0x25, "GenObj_t06_arg0_f8a9bb.f_25");
_Static_assert(offsetof(GenObj_t06_arg0_f8a9bb, f_5b8) == 0x5b8, "GenObj_t06_arg0_f8a9bb.f_5b8");
struct GenObj_t06_arg0_c0a2be {
    u8 pad_0[28];
    union __attribute__((packed)) {
        s32 f_1c;
        u32 f_1c_u32;
    };
    u8 pad_20[4];
    union __attribute__((packed)) {
        s32 f_24;
        u32 f_24_u32;
    };
    u8 pad_28[700];
    union __attribute__((packed)) {
        s32 f_2e4;
        u32 f_2e4_u32;
    };
};
_Static_assert(offsetof(GenObj_t06_arg0_c0a2be, f_1c) == 0x1c, "GenObj_t06_arg0_c0a2be.f_1c");
_Static_assert(offsetof(GenObj_t06_arg0_c0a2be, f_24) == 0x24, "GenObj_t06_arg0_c0a2be.f_24");
_Static_assert(offsetof(GenObj_t06_arg0_c0a2be, f_2e4) == 0x2e4, "GenObj_t06_arg0_c0a2be.f_2e4");
struct GenObj_t06_000e4348_tmp {
    u8 pad_0[5];
    s8 f_5;
};
_Static_assert(offsetof(GenObj_t06_000e4348_tmp, f_5) == 0x5, "GenObj_t06_000e4348_tmp.f_5");
struct GenObj_t06_000e83c4_tmp2 {
    u8 pad_0[1432];
    u32 f_598;
    u8 pad_59c[12];
    GT_PTR32(GenObj_t06_GenObjNest_000e83c4_1) f_5a8;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t06_000e83c4_tmp2, f_598) == 0x598, "GenObj_t06_000e83c4_tmp2.f_598");
_Static_assert(offsetof(GenObj_t06_000e83c4_tmp2, f_5a8) == 0x5a8, "GenObj_t06_000e83c4_tmp2.f_5a8");
#endif
struct GenObj_t06_GenObjNest_000e83c4_1 {
    u8 pad_0[56];
    u32 f_38;
};
_Static_assert(offsetof(GenObj_t06_GenObjNest_000e83c4_1, f_38) == 0x38, "GenObj_t06_GenObjNest_000e83c4_1.f_38");
struct GenObj_t06_arg0_1db263 {
    u8 pad_0[8];
    u32 f_8;
};
_Static_assert(offsetof(GenObj_t06_arg0_1db263, f_8) == 0x8, "GenObj_t06_arg0_1db263.f_8");
struct GenObj_t06_arg0_8f9d23 {
    u8 pad_0[100];
    union __attribute__((packed)) {
        s32 f_64;
        u32 f_64_u32;
    };
    u8 pad_68[76];
    u32 f_b4;
    u32 f_b8;
    u8 pad_bc[4];
    union __attribute__((packed)) {
        s32 f_c0;
        u32 f_c0_u32;
    };
    u8 pad_c4[12];
    float f_d0;
    float f_d4;
};
_Static_assert(offsetof(GenObj_t06_arg0_8f9d23, f_64) == 0x64, "GenObj_t06_arg0_8f9d23.f_64");
_Static_assert(offsetof(GenObj_t06_arg0_8f9d23, f_b4) == 0xb4, "GenObj_t06_arg0_8f9d23.f_b4");
_Static_assert(offsetof(GenObj_t06_arg0_8f9d23, f_b8) == 0xb8, "GenObj_t06_arg0_8f9d23.f_b8");
_Static_assert(offsetof(GenObj_t06_arg0_8f9d23, f_c0) == 0xc0, "GenObj_t06_arg0_8f9d23.f_c0");
_Static_assert(offsetof(GenObj_t06_arg0_8f9d23, f_d0) == 0xd0, "GenObj_t06_arg0_8f9d23.f_d0");
_Static_assert(offsetof(GenObj_t06_arg0_8f9d23, f_d4) == 0xd4, "GenObj_t06_arg0_8f9d23.f_d4");
struct GenObj_t06_000cc590_ptr {
    u32 f_0;
    u8 pad_4[60];
    u32 f_40;
};
_Static_assert(offsetof(GenObj_t06_000cc590_ptr, f_0) == 0x0, "GenObj_t06_000cc590_ptr.f_0");
_Static_assert(offsetof(GenObj_t06_000cc590_ptr, f_40) == 0x40, "GenObj_t06_000cc590_ptr.f_40");
struct GenObj_t06_arg0_447a39 {
    u8 pad_0[124];
    u32 f_7c;
    u32 f_80;
    u32 f_84;
    u8 pad_88[188];
    u32 f_144;
    u32 f_148;
};
_Static_assert(offsetof(GenObj_t06_arg0_447a39, f_7c) == 0x7c, "GenObj_t06_arg0_447a39.f_7c");
_Static_assert(offsetof(GenObj_t06_arg0_447a39, f_80) == 0x80, "GenObj_t06_arg0_447a39.f_80");
_Static_assert(offsetof(GenObj_t06_arg0_447a39, f_84) == 0x84, "GenObj_t06_arg0_447a39.f_84");
_Static_assert(offsetof(GenObj_t06_arg0_447a39, f_144) == 0x144, "GenObj_t06_arg0_447a39.f_144");
_Static_assert(offsetof(GenObj_t06_arg0_447a39, f_148) == 0x148, "GenObj_t06_arg0_447a39.f_148");
extern float r2_fn_000cb8b0(void *object);
extern float r2_fn_a_000f7100(float object, float fvalue2, u32 value3, u32 value4);
extern void r2_fn_000cda90(void *object);
extern s32 r2_fn_000cb978(void *object);
extern s32 r2_fn_000cb2cc(void *object, u32 value2, s32 value3);
extern s32 r2_fn_000f5c80(s32 *object, s32 value2);
extern u32 r2_fn_b_000d5f80(void *object);
extern u32 r2_fn_000f4d58(u32 value, u32 value2);
extern u32 r2_fn_0030579c(void);
extern u8 r2_fn_a_000d0c9c(void *object);
extern void * r2_fn_c_000db13c(u32 value, u32 value2);
extern void r2_fn_000c734c(void *object, u32 value2);
extern void r2_fn_000cc514(void *object);
extern void r2_fn_b_003304e0(void *object, u32 value2);
extern void r2_fn_00306340(u32 value, void *object2, u32 value3);
extern void r2_fn_a_000caa34(void *);
extern void r2_fn_000f5e38(s32 *object, s32 value2);
extern void r2_fn_000cc4fc(u32 *object, u32 *object2);
extern void r2_fn_000cc7c0(void *object);

typedef struct GenObj_t05_arg0_eb65f3 GenObj_t05_arg0_eb65f3;
typedef struct GenObj_t05_GenObjNest_000e8a54_1 GenObj_t05_GenObjNest_000e8a54_1;
typedef struct GenObj_t05_arg0_aafaf3 GenObj_t05_arg0_aafaf3;
typedef struct GenObj_t05_arg0_03cc66 GenObj_t05_arg0_03cc66;
typedef struct GenObj_t05_GenObjNest_000edc40_1 GenObj_t05_GenObjNest_000edc40_1;
typedef struct GenObj_t05_arg0_63a82c GenObj_t05_arg0_63a82c;
typedef struct GenObj_t05_arg0_007bdd GenObj_t05_arg0_007bdd;
typedef struct GenObj_t05_arg0_8c7233 GenObj_t05_arg0_8c7233;
typedef struct GenObj_t05_arg1_ebf497 GenObj_t05_arg1_ebf497;
typedef struct GenObj_t05_GenObjNest_000b15ec_1 GenObj_t05_GenObjNest_000b15ec_1;
typedef struct GenObj_t05_arg0_26ab4f GenObj_t05_arg0_26ab4f;
typedef struct GenObj_t05_000cb108_fval GenObj_t05_000cb108_fval;
typedef struct GenObj_t05_arg0_f7a1b5 GenObj_t05_arg0_f7a1b5;
typedef struct GenObj_t05_000d34dc_tmp GenObj_t05_000d34dc_tmp;
typedef struct GenObj_t05_000d3658_tmp GenObj_t05_000d3658_tmp;
typedef struct GenObj_t05_arg0_c0045c GenObj_t05_arg0_c0045c;
typedef struct GenObj_t05_arg0_c0a2be GenObj_t05_arg0_c0a2be;
typedef struct GenObj_t05_000e4688_tmp GenObj_t05_000e4688_tmp;
typedef struct GenObj_t05_arg0_000904 GenObj_t05_arg0_000904;
typedef struct GenObj_t05_GenObjNest_000ec534_1 GenObj_t05_GenObjNest_000ec534_1;
typedef struct GenObj_t05_arg0_e0aa2e GenObj_t05_arg0_e0aa2e;
typedef struct GenObj_t05_arg0_9d3597 GenObj_t05_arg0_9d3597;
typedef struct GenObj_t05_arg0_c437f4 GenObj_t05_arg0_c437f4;
typedef struct GenObj_t05_000c73a4_tmp GenObj_t05_000c73a4_tmp;
typedef struct GenObj_t05_000c7474_tmp GenObj_t05_000c7474_tmp;
typedef struct GenFrame_000c0f3c GenFrame_000c0f3c;
struct GenFrame_000c0f3c {
    u8 f_20[4];
    u32 f_1c;
    u8 pad_end[8];
};
_Static_assert(offsetof(GenFrame_000c0f3c, f_20) == 0x0, "GenFrame_000c0f3c.f_20");
_Static_assert(offsetof(GenFrame_000c0f3c, f_1c) == 0x4, "GenFrame_000c0f3c.f_1c");
struct GenObj_t05_arg0_eb65f3 {
    u8 pad_0[284];
    GT_PTR32(GenObj_t05_GenObjNest_000e8a54_1) f_11c;
    u8 pad_120[920];
    u8 f_4b8;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t05_arg0_eb65f3, f_11c) == 0x11c, "GenObj_t05_arg0_eb65f3.f_11c");
_Static_assert(offsetof(GenObj_t05_arg0_eb65f3, f_4b8) == 0x4b8, "GenObj_t05_arg0_eb65f3.f_4b8");
#endif
struct GenObj_t05_GenObjNest_000e8a54_1 {
    u8 pad_0[26];
    u8 f_1a;
};
_Static_assert(offsetof(GenObj_t05_GenObjNest_000e8a54_1, f_1a) == 0x1a, "GenObj_t05_GenObjNest_000e8a54_1.f_1a");
struct GenObj_t05_arg0_aafaf3 {
    u8 pad_0[146];
    u8 f_92;
};
_Static_assert(offsetof(GenObj_t05_arg0_aafaf3, f_92) == 0x92, "GenObj_t05_arg0_aafaf3.f_92");
struct GenObj_t05_arg0_03cc66 {
    u8 pad_0[8];
    GT_PTR32(GenObj_t05_GenObjNest_000edc40_1) f_8;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t05_arg0_03cc66, f_8) == 0x8, "GenObj_t05_arg0_03cc66.f_8");
#endif
struct GenObj_t05_GenObjNest_000edc40_1 {
    u8 pad_0[2500];
    s8 f_9c4;
};
_Static_assert(offsetof(GenObj_t05_GenObjNest_000edc40_1, f_9c4) == 0x9c4, "GenObj_t05_GenObjNest_000edc40_1.f_9c4");
struct GenObj_t05_arg0_63a82c {
    u8 pad_0[16];
    u32 f_10;
    union __attribute__((packed)) {
        GT_PTR32(u8) f_14;
        GT_PTR32(void) f_14_ptr1;
        GT_PTR32(void) f_14_ptr2;
    };
    union __attribute__((packed)) {
        GT_PTR32(u8) f_18;
        GT_PTR32(void) f_18_ptr1;
        GT_PTR32(void) f_18_ptr2;
    };
    u32 f_1c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t05_arg0_63a82c, f_10) == 0x10, "GenObj_t05_arg0_63a82c.f_10");
_Static_assert(offsetof(GenObj_t05_arg0_63a82c, f_14) == 0x14, "GenObj_t05_arg0_63a82c.f_14");
_Static_assert(offsetof(GenObj_t05_arg0_63a82c, f_18) == 0x18, "GenObj_t05_arg0_63a82c.f_18");
_Static_assert(offsetof(GenObj_t05_arg0_63a82c, f_1c) == 0x1c, "GenObj_t05_arg0_63a82c.f_1c");
#endif
struct GenObj_t05_arg0_007bdd {
    u32 f_0;
    u32 f_4;
    u8 pad_8[4];
    u32 f_c;
    u32 f_10;
    union __attribute__((packed)) {
        GT_PTR32(u32) f_14;
        GT_PTR32(void) f_14_ptr1;
    };
    union __attribute__((packed)) {
        GT_PTR32(u32) f_18;
        GT_PTR32(void) f_18_ptr1;
    };
    u32 f_1c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t05_arg0_007bdd, f_0) == 0x0, "GenObj_t05_arg0_007bdd.f_0");
_Static_assert(offsetof(GenObj_t05_arg0_007bdd, f_4) == 0x4, "GenObj_t05_arg0_007bdd.f_4");
_Static_assert(offsetof(GenObj_t05_arg0_007bdd, f_c) == 0xc, "GenObj_t05_arg0_007bdd.f_c");
_Static_assert(offsetof(GenObj_t05_arg0_007bdd, f_10) == 0x10, "GenObj_t05_arg0_007bdd.f_10");
_Static_assert(offsetof(GenObj_t05_arg0_007bdd, f_14) == 0x14, "GenObj_t05_arg0_007bdd.f_14");
_Static_assert(offsetof(GenObj_t05_arg0_007bdd, f_18) == 0x18, "GenObj_t05_arg0_007bdd.f_18");
_Static_assert(offsetof(GenObj_t05_arg0_007bdd, f_1c) == 0x1c, "GenObj_t05_arg0_007bdd.f_1c");
#endif
struct GenObj_t05_arg0_8c7233 {
    u8 pad_0[76];
    float f_4c;
    float f_50;
    float f_54;
    float f_58;
    float f_5c;
    float f_60;
};
_Static_assert(offsetof(GenObj_t05_arg0_8c7233, f_4c) == 0x4c, "GenObj_t05_arg0_8c7233.f_4c");
_Static_assert(offsetof(GenObj_t05_arg0_8c7233, f_50) == 0x50, "GenObj_t05_arg0_8c7233.f_50");
_Static_assert(offsetof(GenObj_t05_arg0_8c7233, f_54) == 0x54, "GenObj_t05_arg0_8c7233.f_54");
_Static_assert(offsetof(GenObj_t05_arg0_8c7233, f_58) == 0x58, "GenObj_t05_arg0_8c7233.f_58");
_Static_assert(offsetof(GenObj_t05_arg0_8c7233, f_5c) == 0x5c, "GenObj_t05_arg0_8c7233.f_5c");
_Static_assert(offsetof(GenObj_t05_arg0_8c7233, f_60) == 0x60, "GenObj_t05_arg0_8c7233.f_60");
struct GenObj_t05_arg1_ebf497 {
    GT_PTR32(GenObj_t05_GenObjNest_000b15ec_1) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t05_arg1_ebf497, f_0) == 0x0, "GenObj_t05_arg1_ebf497.f_0");
#endif
struct GenObj_t05_GenObjNest_000b15ec_1 {
    union __attribute__((packed)) {
        float f_0;
        u32 f_0_u32;
    };
    union __attribute__((packed)) {
        float f_4;
        u32 f_4_u32;
    };
    float f_8;
    float f_c;
};
_Static_assert(offsetof(GenObj_t05_GenObjNest_000b15ec_1, f_0) == 0x0, "GenObj_t05_GenObjNest_000b15ec_1.f_0");
_Static_assert(offsetof(GenObj_t05_GenObjNest_000b15ec_1, f_4) == 0x4, "GenObj_t05_GenObjNest_000b15ec_1.f_4");
_Static_assert(offsetof(GenObj_t05_GenObjNest_000b15ec_1, f_8) == 0x8, "GenObj_t05_GenObjNest_000b15ec_1.f_8");
_Static_assert(offsetof(GenObj_t05_GenObjNest_000b15ec_1, f_c) == 0xc, "GenObj_t05_GenObjNest_000b15ec_1.f_c");
struct GenObj_t05_arg0_26ab4f {
    u32 f_0;
    u8 pad_4[12];
    u32 f_10;
};
_Static_assert(offsetof(GenObj_t05_arg0_26ab4f, f_0) == 0x0, "GenObj_t05_arg0_26ab4f.f_0");
_Static_assert(offsetof(GenObj_t05_arg0_26ab4f, f_10) == 0x10, "GenObj_t05_arg0_26ab4f.f_10");
struct GenObj_t05_000cb108_fval {
    float f_0;
    u8 pad_4[8];
    float f_c;
    u8 pad_10[4];
    float f_14;
    float f_18;
};
_Static_assert(offsetof(GenObj_t05_000cb108_fval, f_0) == 0x0, "GenObj_t05_000cb108_fval.f_0");
_Static_assert(offsetof(GenObj_t05_000cb108_fval, f_c) == 0xc, "GenObj_t05_000cb108_fval.f_c");
_Static_assert(offsetof(GenObj_t05_000cb108_fval, f_14) == 0x14, "GenObj_t05_000cb108_fval.f_14");
_Static_assert(offsetof(GenObj_t05_000cb108_fval, f_18) == 0x18, "GenObj_t05_000cb108_fval.f_18");
struct GenObj_t05_arg0_f7a1b5 {
    u8 pad_0[1600];
    union __attribute__((packed)) {
        s32 f_640;
        u32 f_640_u32;
        GT_PTR32(void) f_640_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t05_arg0_f7a1b5, f_640) == 0x640, "GenObj_t05_arg0_f7a1b5.f_640");
#endif
struct GenObj_t05_000d34dc_tmp {
    u8 pad_0[28];
    s32 f_1c;
    u8 pad_20[708];
    u32 f_2e4;
};
_Static_assert(offsetof(GenObj_t05_000d34dc_tmp, f_1c) == 0x1c, "GenObj_t05_000d34dc_tmp.f_1c");
_Static_assert(offsetof(GenObj_t05_000d34dc_tmp, f_2e4) == 0x2e4, "GenObj_t05_000d34dc_tmp.f_2e4");
struct GenObj_t05_000d3658_tmp {
    u8 pad_0[28];
    s32 f_1c;
    u8 pad_20[708];
    u32 f_2e4;
};
_Static_assert(offsetof(GenObj_t05_000d3658_tmp, f_1c) == 0x1c, "GenObj_t05_000d3658_tmp.f_1c");
_Static_assert(offsetof(GenObj_t05_000d3658_tmp, f_2e4) == 0x2e4, "GenObj_t05_000d3658_tmp.f_2e4");
struct GenObj_t05_arg0_c0045c {
    u8 pad_0[4];
    u32 f_4;
    union __attribute__((packed)) {
        s32 f_8;
        u32 f_8_u32;
    };
};
_Static_assert(offsetof(GenObj_t05_arg0_c0045c, f_4) == 0x4, "GenObj_t05_arg0_c0045c.f_4");
_Static_assert(offsetof(GenObj_t05_arg0_c0045c, f_8) == 0x8, "GenObj_t05_arg0_c0045c.f_8");
struct GenObj_t05_arg0_c0a2be {
    u8 pad_0[28];
    union __attribute__((packed)) {
        s32 f_1c;
        u32 f_1c_u32;
    };
    u8 pad_20[4];
    union __attribute__((packed)) {
        s32 f_24;
        u32 f_24_u32;
    };
    u8 pad_28[700];
    union __attribute__((packed)) {
        s32 f_2e4;
        u32 f_2e4_u32;
    };
};
_Static_assert(offsetof(GenObj_t05_arg0_c0a2be, f_1c) == 0x1c, "GenObj_t05_arg0_c0a2be.f_1c");
_Static_assert(offsetof(GenObj_t05_arg0_c0a2be, f_24) == 0x24, "GenObj_t05_arg0_c0a2be.f_24");
_Static_assert(offsetof(GenObj_t05_arg0_c0a2be, f_2e4) == 0x2e4, "GenObj_t05_arg0_c0a2be.f_2e4");
struct GenObj_t05_000e4688_tmp {
    u8 pad_0[5];
    u8 f_5;
};
_Static_assert(offsetof(GenObj_t05_000e4688_tmp, f_5) == 0x5, "GenObj_t05_000e4688_tmp.f_5");
struct GenObj_t05_arg0_000904 {
    u8 pad_0[204];
    GT_PTR32(GenObj_t05_GenObjNest_000ec534_1) f_cc;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t05_arg0_000904, f_cc) == 0xcc, "GenObj_t05_arg0_000904.f_cc");
#endif
struct GenObj_t05_GenObjNest_000ec534_1 {
    u32 f_0;
    u8 pad_4[4];
    s32 f_8;
};
_Static_assert(offsetof(GenObj_t05_GenObjNest_000ec534_1, f_0) == 0x0, "GenObj_t05_GenObjNest_000ec534_1.f_0");
_Static_assert(offsetof(GenObj_t05_GenObjNest_000ec534_1, f_8) == 0x8, "GenObj_t05_GenObjNest_000ec534_1.f_8");
struct GenObj_t05_arg0_e0aa2e {
    u8 pad_0[8];
    float f_8;
};
_Static_assert(offsetof(GenObj_t05_arg0_e0aa2e, f_8) == 0x8, "GenObj_t05_arg0_e0aa2e.f_8");
struct GenObj_t05_arg0_9d3597 {
    u8 pad_0[16];
    u32 f_10;
};
_Static_assert(offsetof(GenObj_t05_arg0_9d3597, f_10) == 0x10, "GenObj_t05_arg0_9d3597.f_10");
struct GenObj_t05_arg0_c437f4 {
    u8 pad_0[4];
    u32 f_4;
    u8 f_8;
};
_Static_assert(offsetof(GenObj_t05_arg0_c437f4, f_4) == 0x4, "GenObj_t05_arg0_c437f4.f_4");
_Static_assert(offsetof(GenObj_t05_arg0_c437f4, f_8) == 0x8, "GenObj_t05_arg0_c437f4.f_8");
struct GenObj_t05_000c73a4_tmp {
    u8 pad_0[1588];
    u8 f_634;
};
_Static_assert(offsetof(GenObj_t05_000c73a4_tmp, f_634) == 0x634, "GenObj_t05_000c73a4_tmp.f_634");
struct GenObj_t05_000c7474_tmp {
    u8 pad_0[1536];
    u32 f_600;
};
_Static_assert(offsetof(GenObj_t05_000c7474_tmp, f_600) == 0x600, "GenObj_t05_000c7474_tmp.f_600");
extern void r2_fn_a_000b1534(void *, void *);
extern void r2_fn_000ed2e0(s32 value);
extern s32 r2_fn_a_000db13c(u32 value, u32 value2);
extern s32 r2_fn_000cc9a8(s32 value, s32 value2);
extern s32 r2_fn_000aafd4(void *object, u32 *object2);
extern u32 r2_fn_000cc9cc(s32 value);
extern u32 r2_fn_00330b24(void *object);
extern u8 r2_fn_00145a08(void * value);
extern u8 r2_fn_000f21c0(void *object, s32 value2);
extern void * r2_fn_a_000d6788(u32 value, u32 value2);
extern void * r2_fn_a_000d5b9c(void *object, s32 value2);
extern void * r2_fn_a_000c141c(s32 value, s32 value2);
extern void * r2_fn_000e3ea0(void *object);
extern void r2_fn_000e06dc(u32 value, u32 value2, u32 value3, u32 value4, u32 value5);
extern void r2_fn_a_000e06dc(void *, u32, u32, u32, u32);
extern void r2_fn_00330888(void *object);
extern void r2_fn_000ecf08(u32 value);
extern void r2_fn_0038f55c(void *object, u32 value2);
extern void r2_fn_000b6e08(void *object, u8 *object2, s32 value3, s32 value4);
extern void r2_fn_000b73f8(void *object, void *object2);
extern void r2_fn_000c53c4(void *object, u32 value2);
extern void r2_fn_000e09e4(void *object, void *object2);
extern void r2_fn_00324d34(void *object);
extern void r2_fn_000abaf0(void *object);
extern void r2_fn_000e06f0(u32 value, u32 value2, u32 value3, u32 value4);
extern void r2_fn_a_000e06f0(void *, u32, u32, u32);
extern void r2_fn_000abb14(void *object);

typedef struct GenObj_t04_arg0_be5bdb GenObj_t04_arg0_be5bdb;
typedef struct GenObj_t04_GenObjNest_000c0ae0_1 GenObj_t04_GenObjNest_000c0ae0_1;
typedef struct GenObj_t04_arg0_5f5451 GenObj_t04_arg0_5f5451;
typedef struct GenObj_t04_arg0_3b6d12 GenObj_t04_arg0_3b6d12;
typedef struct GenObj_t04_GenObjNest_000b05bc_1 GenObj_t04_GenObjNest_000b05bc_1;
typedef struct GenObj_t04_arg0_893965 GenObj_t04_arg0_893965;
typedef struct GenObj_t04_arg2_cd63f9 GenObj_t04_arg2_cd63f9;
typedef struct GenObj_t04_arg0_682b06 GenObj_t04_arg0_682b06;
typedef struct GenObj_t04_arg0_ad1b1c GenObj_t04_arg0_ad1b1c;
typedef struct GenObj_t04_GenObjNest_000e0b80_1 GenObj_t04_GenObjNest_000e0b80_1;
typedef struct GenObj_t04_arg0_53e4f1 GenObj_t04_arg0_53e4f1;
typedef struct GenObj_t04_GenObjNest_000edc98_1 GenObj_t04_GenObjNest_000edc98_1;
typedef struct GenObj_t04_arg0_1f206f GenObj_t04_arg0_1f206f;
typedef struct GenObj_t04_arg1_a2d9df GenObj_t04_arg1_a2d9df;
typedef struct GenObj_t04_arg0_eec452 GenObj_t04_arg0_eec452;
typedef struct GenObj_t04_000cc9a8_tmp GenObj_t04_000cc9a8_tmp;
typedef struct GenObj_t04_arg0_f0bb92 GenObj_t04_arg0_f0bb92;
typedef struct GenObj_t04_000d3560_tmp GenObj_t04_000d3560_tmp;
typedef struct GenObj_t04_arg0_f7a1b5 GenObj_t04_arg0_f7a1b5;
typedef struct GenObj_t04_000d36ec_tmp GenObj_t04_000d36ec_tmp;
typedef struct GenObj_t04_arg0_f8a9bb GenObj_t04_arg0_f8a9bb;
typedef struct GenObj_t04_arg0_994efd GenObj_t04_arg0_994efd;
typedef struct GenObj_t04_000e0804_tmp GenObj_t04_000e0804_tmp;
typedef struct GenObj_t04_arg0_063e5b GenObj_t04_arg0_063e5b;
typedef struct GenObj_t04_GenObjNest_000e11d0_1 GenObj_t04_GenObjNest_000e11d0_1;
typedef struct GenTailObj_000ae9fc GenTailObj_000ae9fc;
struct GenTailObj_000ae9fc {
    u8 pad_0[4];
    u32 f_4;
};
struct GenObj_t04_arg0_be5bdb {
    u8 pad_0[24];
    GT_PTR32(GenObj_t04_GenObjNest_000c0ae0_1) f_18;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t04_arg0_be5bdb, f_18) == 0x18, "GenObj_t04_arg0_be5bdb.f_18");
#endif
struct GenObj_t04_GenObjNest_000c0ae0_1 {
    u8 pad_0[150];
    u8 f_96;
};
_Static_assert(offsetof(GenObj_t04_GenObjNest_000c0ae0_1, f_96) == 0x96, "GenObj_t04_GenObjNest_000c0ae0_1.f_96");
struct GenObj_t04_arg0_5f5451 {
    u8 pad_0[4];
    u32 f_4;
};
_Static_assert(offsetof(GenObj_t04_arg0_5f5451, f_4) == 0x4, "GenObj_t04_arg0_5f5451.f_4");
struct GenObj_t04_arg0_3b6d12 {
    u8 pad_0[12];
    GT_PTR32(GenObj_t04_GenObjNest_000b05bc_1) f_c;
    u8 pad_10[28];
    u32 f_2c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t04_arg0_3b6d12, f_c) == 0xc, "GenObj_t04_arg0_3b6d12.f_c");
_Static_assert(offsetof(GenObj_t04_arg0_3b6d12, f_2c) == 0x2c, "GenObj_t04_arg0_3b6d12.f_2c");
#endif
struct GenObj_t04_GenObjNest_000b05bc_1 {
    u8 pad_0[3];
    s8 f_3;
};
_Static_assert(offsetof(GenObj_t04_GenObjNest_000b05bc_1, f_3) == 0x3, "GenObj_t04_GenObjNest_000b05bc_1.f_3");
struct GenObj_t04_arg0_893965 {
    u8 pad_0[112];
    u32 f_70;
    u8 pad_74[4];
    u32 f_78;
};
_Static_assert(offsetof(GenObj_t04_arg0_893965, f_70) == 0x70, "GenObj_t04_arg0_893965.f_70");
_Static_assert(offsetof(GenObj_t04_arg0_893965, f_78) == 0x78, "GenObj_t04_arg0_893965.f_78");
struct GenObj_t04_arg2_cd63f9 {
    u32 f_0;
    u32 f_4;
};
_Static_assert(offsetof(GenObj_t04_arg2_cd63f9, f_0) == 0x0, "GenObj_t04_arg2_cd63f9.f_0");
_Static_assert(offsetof(GenObj_t04_arg2_cd63f9, f_4) == 0x4, "GenObj_t04_arg2_cd63f9.f_4");
struct GenObj_t04_arg0_682b06 {
    union __attribute__((packed)) {
        s32 f_0;
        GT_PTR32(void) f_0_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t04_arg0_682b06, f_0) == 0x0, "GenObj_t04_arg0_682b06.f_0");
#endif
struct GenObj_t04_arg0_ad1b1c {
    GT_PTR32(GenObj_t04_GenObjNest_000e0b80_1) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t04_arg0_ad1b1c, f_0) == 0x0, "GenObj_t04_arg0_ad1b1c.f_0");
#endif
struct GenObj_t04_GenObjNest_000e0b80_1 {
    u8 pad_0[288];
    u32 f_120;
    s32 f_124;
};
_Static_assert(offsetof(GenObj_t04_GenObjNest_000e0b80_1, f_120) == 0x120, "GenObj_t04_GenObjNest_000e0b80_1.f_120");
_Static_assert(offsetof(GenObj_t04_GenObjNest_000e0b80_1, f_124) == 0x124, "GenObj_t04_GenObjNest_000e0b80_1.f_124");
struct GenObj_t04_arg0_53e4f1 {
    u8 pad_0[8];
    GT_PTR32(GenObj_t04_GenObjNest_000edc98_1) f_8;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t04_arg0_53e4f1, f_8) == 0x8, "GenObj_t04_arg0_53e4f1.f_8");
#endif
struct GenObj_t04_GenObjNest_000edc98_1 {
    u8 pad_0[2500];
    union __attribute__((packed)) {
        s8 f_9c4;
        u8 f_9c4_u8;
    };
};
_Static_assert(offsetof(GenObj_t04_GenObjNest_000edc98_1, f_9c4) == 0x9c4, "GenObj_t04_GenObjNest_000edc98_1.f_9c4");
struct GenObj_t04_arg0_1f206f {
    u8 pad_0[4];
    u32 f_4;
    float f_8;
    u8 pad_c[8];
    u8 f_14;
};
_Static_assert(offsetof(GenObj_t04_arg0_1f206f, f_4) == 0x4, "GenObj_t04_arg0_1f206f.f_4");
_Static_assert(offsetof(GenObj_t04_arg0_1f206f, f_8) == 0x8, "GenObj_t04_arg0_1f206f.f_8");
_Static_assert(offsetof(GenObj_t04_arg0_1f206f, f_14) == 0x14, "GenObj_t04_arg0_1f206f.f_14");
struct GenObj_t04_arg1_a2d9df {
    float f_0;
    GT_PTR32(s32) f_4;
    u32 f_8;
    u32 f_c;
    GT_PTR32(s32) f_10;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t04_arg1_a2d9df, f_0) == 0x0, "GenObj_t04_arg1_a2d9df.f_0");
_Static_assert(offsetof(GenObj_t04_arg1_a2d9df, f_4) == 0x4, "GenObj_t04_arg1_a2d9df.f_4");
_Static_assert(offsetof(GenObj_t04_arg1_a2d9df, f_8) == 0x8, "GenObj_t04_arg1_a2d9df.f_8");
_Static_assert(offsetof(GenObj_t04_arg1_a2d9df, f_c) == 0xc, "GenObj_t04_arg1_a2d9df.f_c");
_Static_assert(offsetof(GenObj_t04_arg1_a2d9df, f_10) == 0x10, "GenObj_t04_arg1_a2d9df.f_10");
#endif
struct GenObj_t04_arg0_eec452 {
    u8 pad_0[188];
    u32 f_bc;
    union __attribute__((packed)) {
        s32 f_c0;
        u32 f_c0_u32;
    };
};
_Static_assert(offsetof(GenObj_t04_arg0_eec452, f_bc) == 0xbc, "GenObj_t04_arg0_eec452.f_bc");
_Static_assert(offsetof(GenObj_t04_arg0_eec452, f_c0) == 0xc0, "GenObj_t04_arg0_eec452.f_c0");
struct GenObj_t04_000cc9a8_tmp {
    u8 pad_0[188];
    s32 f_bc;
    s32 f_c0;
};
_Static_assert(offsetof(GenObj_t04_000cc9a8_tmp, f_bc) == 0xbc, "GenObj_t04_000cc9a8_tmp.f_bc");
_Static_assert(offsetof(GenObj_t04_000cc9a8_tmp, f_c0) == 0xc0, "GenObj_t04_000cc9a8_tmp.f_c0");
struct GenObj_t04_arg0_f0bb92 {
    u8 pad_0[20];
    u32 f_14;
    u8 pad_18[8];
    u8 f_20;
};
_Static_assert(offsetof(GenObj_t04_arg0_f0bb92, f_14) == 0x14, "GenObj_t04_arg0_f0bb92.f_14");
_Static_assert(offsetof(GenObj_t04_arg0_f0bb92, f_20) == 0x20, "GenObj_t04_arg0_f0bb92.f_20");
struct GenObj_t04_000d3560_tmp {
    u8 pad_0[28];
    s32 f_1c;
};
_Static_assert(offsetof(GenObj_t04_000d3560_tmp, f_1c) == 0x1c, "GenObj_t04_000d3560_tmp.f_1c");
struct GenObj_t04_arg0_f7a1b5 {
    u8 pad_0[1600];
    union __attribute__((packed)) {
        s32 f_640;
        u32 f_640_u32;
        GT_PTR32(void) f_640_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t04_arg0_f7a1b5, f_640) == 0x640, "GenObj_t04_arg0_f7a1b5.f_640");
#endif
struct GenObj_t04_000d36ec_tmp {
    u8 pad_0[28];
    s32 f_1c;
    u8 pad_20[708];
    u32 f_2e4;
};
_Static_assert(offsetof(GenObj_t04_000d36ec_tmp, f_1c) == 0x1c, "GenObj_t04_000d36ec_tmp.f_1c");
_Static_assert(offsetof(GenObj_t04_000d36ec_tmp, f_2e4) == 0x2e4, "GenObj_t04_000d36ec_tmp.f_2e4");
struct GenObj_t04_arg0_f8a9bb {
    u8 pad_0[37];
    u8 f_25;
    u8 pad_26[1426];
    u8 f_5b8;
};
_Static_assert(offsetof(GenObj_t04_arg0_f8a9bb, f_25) == 0x25, "GenObj_t04_arg0_f8a9bb.f_25");
_Static_assert(offsetof(GenObj_t04_arg0_f8a9bb, f_5b8) == 0x5b8, "GenObj_t04_arg0_f8a9bb.f_5b8");
struct GenObj_t04_arg0_994efd {
    u8 pad_0[1488];
    union __attribute__((packed)) {
        s32 f_5d0;
        u32 f_5d0_u32;
    };
    union __attribute__((packed)) {
        s32 f_5d4;
        u32 f_5d4_u32;
        GT_PTR32(void) f_5d4_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t04_arg0_994efd, f_5d0) == 0x5d0, "GenObj_t04_arg0_994efd.f_5d0");
_Static_assert(offsetof(GenObj_t04_arg0_994efd, f_5d4) == 0x5d4, "GenObj_t04_arg0_994efd.f_5d4");
#endif
struct GenObj_t04_000e0804_tmp {
    u8 pad_0[1160];
    u32 f_488;
    u32 f_48c;
};
_Static_assert(offsetof(GenObj_t04_000e0804_tmp, f_488) == 0x488, "GenObj_t04_000e0804_tmp.f_488");
_Static_assert(offsetof(GenObj_t04_000e0804_tmp, f_48c) == 0x48c, "GenObj_t04_000e0804_tmp.f_48c");
struct GenObj_t04_arg0_063e5b {
    GT_PTR32(GenObj_t04_GenObjNest_000e11d0_1) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t04_arg0_063e5b, f_0) == 0x0, "GenObj_t04_arg0_063e5b.f_0");
#endif
struct GenObj_t04_GenObjNest_000e11d0_1 {
    u8 pad_0[1300];
    u8 f_514;
};
_Static_assert(offsetof(GenObj_t04_GenObjNest_000e11d0_1, f_514) == 0x514, "GenObj_t04_GenObjNest_000e11d0_1.f_514");
extern s32 r2_fn_a_000cc974(void *object, s32 value2, u32 value3);
extern s32 r2_fn_000c1494(s32 value, s32 value2);
extern u32 r2_fn_a_000d5f80(u32 value);
extern u32 r2_fn_000c141c(u32 value, s32);
extern u32 r2_fn_000c1bf0(void *object, s32 *object2, u32 value3, s32 *object4);
extern u32 r2_fn_000e111c(void *object);
extern u32 r2_fn_000c147c(s32 value, s32 value2);
extern u32 r2_tailcallee_000ae9fc_000ae994(u32 value1, u32);
extern u8 r2_fn_000fa2a4(void * value);
extern u8 r2_fn_a_000d5e58(void *object);
extern void * r2_fn_000d5b9c(s32 value, s32 value2);
extern void * r2_fn_a_000e45c4(void *object);
extern void * r2_fn_b_000d5b9c(void *, s32);
extern void r2_fn_000f20dc(void *object);
extern void r2_fn_003304e0(u32 value);
extern void r2_fn_a_0033057c(u32 value);
extern void r2_fn_000bf6e4(void *object);
extern void r2_fn_a_003304e0(void *object);
extern void r2_fn_000e0704(u32 value, u32 value2);
extern void r2_fn_a_000e0704(void *, u32);
extern void r2_fn_000e8b44(void *object, u32 value2_word);
extern void r2_fn_000d2a50(s32 value, s32 value2, u16 *object3);
extern u32 r2_fn_b_0033057c(void *object);
extern void r2_fn_000f5f00(void *object);
extern void r2_fn_b_00375a88(u32 *object, void *object2, u32 value3);
extern void r2_fn_00375a88(u32 *, u32, u32);

typedef struct GenObj_t03_arg1_5f8e73 GenObj_t03_arg1_5f8e73;
typedef struct GenObj_t03_arg0_fcaa2d GenObj_t03_arg0_fcaa2d;
typedef struct GenObj_t03_GenObjNest_000e0360_1 GenObj_t03_GenObjNest_000e0360_1;
typedef struct GenObj_t03_arg0_491200 GenObj_t03_arg0_491200;
typedef struct GenObj_t03_GenObjNest_000e036c_1 GenObj_t03_GenObjNest_000e036c_1;
typedef struct GenObj_t03_arg0_a65bf8 GenObj_t03_arg0_a65bf8;
typedef struct GenObj_t03_arg0_5f5451 GenObj_t03_arg0_5f5451;
typedef struct GenObj_t03_arg0_fc5cb8 GenObj_t03_arg0_fc5cb8;
typedef struct GenObj_t03_arg0_cd63f9 GenObj_t03_arg0_cd63f9;
typedef struct GenObj_t03_000c74fc_tmp GenObj_t03_000c74fc_tmp;
typedef struct GenObj_t03_arg0_91f231 GenObj_t03_arg0_91f231;
typedef struct GenObj_t03_arg0_89142d GenObj_t03_arg0_89142d;
typedef struct GenObj_t03_GenObjNest_000c0a40_1 GenObj_t03_GenObjNest_000c0a40_1;
typedef struct GenObj_t03_arg0_53afb1 GenObj_t03_arg0_53afb1;
typedef struct GenObj_t03_GenObjNest_000c0a90_1 GenObj_t03_GenObjNest_000c0a90_1;
struct GenObj_t03_arg1_5f8e73 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
};
_Static_assert(offsetof(GenObj_t03_arg1_5f8e73, f_0) == 0x0, "GenObj_t03_arg1_5f8e73.f_0");
_Static_assert(offsetof(GenObj_t03_arg1_5f8e73, f_4) == 0x4, "GenObj_t03_arg1_5f8e73.f_4");
_Static_assert(offsetof(GenObj_t03_arg1_5f8e73, f_8) == 0x8, "GenObj_t03_arg1_5f8e73.f_8");
struct GenObj_t03_arg0_fcaa2d {
    GT_PTR32(GenObj_t03_GenObjNest_000e0360_1) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t03_arg0_fcaa2d, f_0) == 0x0, "GenObj_t03_arg0_fcaa2d.f_0");
#endif
struct GenObj_t03_GenObjNest_000e0360_1 {
    u8 pad_0[172];
    u32 f_ac;
};
_Static_assert(offsetof(GenObj_t03_GenObjNest_000e0360_1, f_ac) == 0xac, "GenObj_t03_GenObjNest_000e0360_1.f_ac");
struct GenObj_t03_arg0_491200 {
    GT_PTR32(GenObj_t03_GenObjNest_000e036c_1) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t03_arg0_491200, f_0) == 0x0, "GenObj_t03_arg0_491200.f_0");
#endif
struct GenObj_t03_GenObjNest_000e036c_1 {
    u8 pad_0[172];
    u32 f_ac;
};
_Static_assert(offsetof(GenObj_t03_GenObjNest_000e036c_1, f_ac) == 0xac, "GenObj_t03_GenObjNest_000e036c_1.f_ac");
struct GenObj_t03_arg0_a65bf8 {
    u8 pad_0[16];
    union __attribute__((packed)) {
        s32 f_10;
        u32 f_10_u32;
    };
};
_Static_assert(offsetof(GenObj_t03_arg0_a65bf8, f_10) == 0x10, "GenObj_t03_arg0_a65bf8.f_10");
struct GenObj_t03_arg0_5f5451 {
    u8 pad_0[4];
    u32 f_4;
};
_Static_assert(offsetof(GenObj_t03_arg0_5f5451, f_4) == 0x4, "GenObj_t03_arg0_5f5451.f_4");
struct GenObj_t03_arg0_fc5cb8 {
    u8 pad_0[4];
    union __attribute__((packed)) {
        u32 f_4;
        GT_PTR32(void) f_4_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t03_arg0_fc5cb8, f_4) == 0x4, "GenObj_t03_arg0_fc5cb8.f_4");
#endif
struct GenObj_t03_arg0_cd63f9 {
    u32 f_0;
    u32 f_4;
};
_Static_assert(offsetof(GenObj_t03_arg0_cd63f9, f_0) == 0x0, "GenObj_t03_arg0_cd63f9.f_0");
_Static_assert(offsetof(GenObj_t03_arg0_cd63f9, f_4) == 0x4, "GenObj_t03_arg0_cd63f9.f_4");
struct GenObj_t03_000c74fc_tmp {
    u8 pad_0[1548];
    float f_60c;
};
_Static_assert(offsetof(GenObj_t03_000c74fc_tmp, f_60c) == 0x60c, "GenObj_t03_000c74fc_tmp.f_60c");
struct GenObj_t03_arg0_91f231 {
    u8 pad_0[2508];
    u8 f_9cc;
};
_Static_assert(offsetof(GenObj_t03_arg0_91f231, f_9cc) == 0x9cc, "GenObj_t03_arg0_91f231.f_9cc");
struct GenObj_t03_arg0_89142d {
    u8 pad_0[24];
    GT_PTR32(GenObj_t03_GenObjNest_000c0a40_1) f_18;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t03_arg0_89142d, f_18) == 0x18, "GenObj_t03_arg0_89142d.f_18");
#endif
struct GenObj_t03_GenObjNest_000c0a40_1 {
    u8 pad_0[150];
    u8 f_96;
};
_Static_assert(offsetof(GenObj_t03_GenObjNest_000c0a40_1, f_96) == 0x96, "GenObj_t03_GenObjNest_000c0a40_1.f_96");
struct GenObj_t03_arg0_53afb1 {
    u8 pad_0[24];
    GT_PTR32(GenObj_t03_GenObjNest_000c0a90_1) f_18;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t03_arg0_53afb1, f_18) == 0x18, "GenObj_t03_arg0_53afb1.f_18");
#endif
struct GenObj_t03_GenObjNest_000c0a90_1 {
    u8 pad_0[150];
    u8 f_96;
};
_Static_assert(offsetof(GenObj_t03_GenObjNest_000c0a90_1, f_96) == 0x96, "GenObj_t03_GenObjNest_000c0a90_1.f_96");
extern u32 r2_fn_000cddcc(u32 *object, u32 value2, u32 value3, u32 value4);
extern u32 r2_fn_000d756c(u32 value, u32, u32);
extern u32 r2_fn_000aedb0(u32 value, u32, u32);
extern u8 r2_fn_000d60bc(void * value);
extern u8 r2_fn_000d0c9c(s32 *object);
extern u8 r2_fn_000d5e58(void * value);
extern void * r2_fn_000c7360(s32 value);
extern void * r2_fn_000c09f0(void);
extern void r2_fn_000c15a0(u32 value, u32 value2, s32 value3);
extern void r2_fn_000eb438(u32 value);
extern void r2_fn_000c1088(u32, void *, u32);
extern void r2_fn_000f1ea0(void *object, u32 value2, u32 value3);
extern void *r2_fn_000f1f08(void *object, u32 value2);
extern void r2_fn_000a99b8(u32 value, float, float, float, float, float, float);
extern void r2_fn_000c157c(u32 value, u32 value2, s32 value3);
extern void r2_fn_000a745c(s32 value);
extern void r2_fn_000eb430(u32 value);

#include "../include/gt_fpu.h"
#define GenSqrtF gt_fpu_sqrt
#define GenAbsF gt_fpu_abs
#define GenNegF gt_fpu_neg
#define GenAddF gt_fpu_add
#define GenSubF gt_fpu_sub
#define GenMulF gt_fpu_mul
#define GenDivF gt_fpu_div
#define GenBitsF32 gt_fpu_from_bits
typedef struct GenObj_t02_arg0_5e69f4 GenObj_t02_arg0_5e69f4;
typedef struct GenObj_t02_arg0_1743a1 GenObj_t02_arg0_1743a1;
typedef struct GenObj_t02_arg1_dcc0bc GenObj_t02_arg1_dcc0bc;
typedef struct GenObj_t02_arg0_d76d96 GenObj_t02_arg0_d76d96;
typedef struct GenObj_t02_000a4710_tmp GenObj_t02_000a4710_tmp;
typedef struct GenObj_t02_GenObjNest_000a4710_1 GenObj_t02_GenObjNest_000a4710_1;
typedef struct GenObj_t02_000a4854_tmp GenObj_t02_000a4854_tmp;
typedef struct GenObj_t02_000a4924_tmp GenObj_t02_000a4924_tmp;
typedef struct GenObj_t02_000a49f4_tmp GenObj_t02_000a49f4_tmp;
typedef struct GenObj_t02_arg0_008b19 GenObj_t02_arg0_008b19;
typedef struct GenObj_t02_000a5104_tmp GenObj_t02_000a5104_tmp;
typedef struct GenObj_t02_arg1_d0ad12 GenObj_t02_arg1_d0ad12;
typedef struct GenObj_t02_000a5104_ptr GenObj_t02_000a5104_ptr;
typedef struct GenObj_t02_arg0_75694b GenObj_t02_arg0_75694b;
typedef struct GenObj_t02_arg0_7c3ca7 GenObj_t02_arg0_7c3ca7;
typedef struct GenObj_t02_000a5730_tmp GenObj_t02_000a5730_tmp;
typedef struct GenObj_t02_GenObjNest_000a5730_1 GenObj_t02_GenObjNest_000a5730_1;
typedef struct GenObj_t02_arg0_67a1c3 GenObj_t02_arg0_67a1c3;
typedef struct GenObj_t02_000a5d3c_tmp GenObj_t02_000a5d3c_tmp;
typedef struct GenObj_t02_arg1_c76783 GenObj_t02_arg1_c76783;
typedef struct GenObj_t02_GenObjNest_000a5d3c_1 GenObj_t02_GenObjNest_000a5d3c_1;
typedef struct GenObj_t02_arg0_c3c950 GenObj_t02_arg0_c3c950;
typedef struct GenObj_t02_000a5df8_tmp GenObj_t02_000a5df8_tmp;
typedef struct GenObj_t02_GenObjNest_000a5df8_1 GenObj_t02_GenObjNest_000a5df8_1;
typedef struct GenObj_t02_arg0_05a661 GenObj_t02_arg0_05a661;
typedef struct GenObj_t02_arg0_5ac96b GenObj_t02_arg0_5ac96b;
typedef struct GenObj_t02_000a6504_tmp2 GenObj_t02_000a6504_tmp2;
typedef struct GenObj_t02_000a6504_tmp3 GenObj_t02_000a6504_tmp3;
typedef struct GenObj_t02_000a6504_tmp GenObj_t02_000a6504_tmp;
typedef struct GenObj_t02_000a66f4_ptr GenObj_t02_000a66f4_ptr;
typedef struct GenObj_t02_000a66f4_tmp2 GenObj_t02_000a66f4_tmp2;
typedef struct GenObj_t02_arg0_3e00e3 GenObj_t02_arg0_3e00e3;
typedef struct GenObj_t02_arg0_bd7905 GenObj_t02_arg0_bd7905;
typedef struct GenObj_t02_000a76c4_tmp GenObj_t02_000a76c4_tmp;
typedef struct GenObj_t02_arg1_f3dcf6 GenObj_t02_arg1_f3dcf6;
typedef struct GenObj_t02_arg0_a3bb72 GenObj_t02_arg0_a3bb72;
typedef struct GenObj_t02_arg2_0e669a GenObj_t02_arg2_0e669a;
typedef struct GenObj_t02_arg0_555f78 GenObj_t02_arg0_555f78;
typedef struct GenObj_t02_arg1_c24176 GenObj_t02_arg1_c24176;
typedef struct GenObj_t02_000a7ca8_tmp GenObj_t02_000a7ca8_tmp;
typedef struct GenFrame_000a4420 GenFrame_000a4420;
typedef struct GenFrame_000a46bc GenFrame_000a46bc;
typedef struct GenFrame_000a4710 GenFrame_000a4710;
typedef struct GenFrame_000a4854 GenFrame_000a4854;
typedef struct GenFrame_000a4924 GenFrame_000a4924;
typedef struct GenFrame_000a49f4 GenFrame_000a49f4;
typedef struct GenFrame_000a5d3c GenFrame_000a5d3c;
typedef struct GenFrame_000a5df8 GenFrame_000a5df8;
typedef struct GenFrame_000a5f10 GenFrame_000a5f10;
typedef struct GenFrame_000a76c4 GenFrame_000a76c4;
typedef struct GenFrame_000a7798 GenFrame_000a7798;
struct GenFrame_000a4420 {
    u8 f_20[4];
    s32 f_1c;
    u32 f_18;
    u32 f_14;
};
_Static_assert(offsetof(GenFrame_000a4420, f_20) == 0x0, "GenFrame_000a4420.f_20");
_Static_assert(offsetof(GenFrame_000a4420, f_1c) == 0x4, "GenFrame_000a4420.f_1c");
_Static_assert(offsetof(GenFrame_000a4420, f_18) == 0x8, "GenFrame_000a4420.f_18");
_Static_assert(offsetof(GenFrame_000a4420, f_14) == 0xc, "GenFrame_000a4420.f_14");
struct GenFrame_000a46bc {
    u32 f_20;
    u32 f_1c;
    u32 f_18;
    u32 f_14;
};
_Static_assert(offsetof(GenFrame_000a46bc, f_20) == 0x0, "GenFrame_000a46bc.f_20");
_Static_assert(offsetof(GenFrame_000a46bc, f_1c) == 0x4, "GenFrame_000a46bc.f_1c");
_Static_assert(offsetof(GenFrame_000a46bc, f_18) == 0x8, "GenFrame_000a46bc.f_18");
_Static_assert(offsetof(GenFrame_000a46bc, f_14) == 0xc, "GenFrame_000a46bc.f_14");
struct GenFrame_000a4710 {
    u32 f_60;
    u32 f_5c;
    u32 f_58;
    u32 f_54;
    u32 f_50;
    u32 f_4c;
    u32 f_48;
    u32 f_44;
    u32 f_40;
    u32 f_3c;
    u32 f_38;
    u32 f_34;
    GT_PTR32(float) f_30[4];
} __attribute__((aligned(16)));
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenFrame_000a4710, f_60) == 0x0, "GenFrame_000a4710.f_60");
_Static_assert(offsetof(GenFrame_000a4710, f_5c) == 0x4, "GenFrame_000a4710.f_5c");
_Static_assert(offsetof(GenFrame_000a4710, f_58) == 0x8, "GenFrame_000a4710.f_58");
_Static_assert(offsetof(GenFrame_000a4710, f_54) == 0xc, "GenFrame_000a4710.f_54");
_Static_assert(offsetof(GenFrame_000a4710, f_50) == 0x10, "GenFrame_000a4710.f_50");
_Static_assert(offsetof(GenFrame_000a4710, f_4c) == 0x14, "GenFrame_000a4710.f_4c");
_Static_assert(offsetof(GenFrame_000a4710, f_48) == 0x18, "GenFrame_000a4710.f_48");
_Static_assert(offsetof(GenFrame_000a4710, f_44) == 0x1c, "GenFrame_000a4710.f_44");
_Static_assert(offsetof(GenFrame_000a4710, f_40) == 0x20, "GenFrame_000a4710.f_40");
_Static_assert(offsetof(GenFrame_000a4710, f_3c) == 0x24, "GenFrame_000a4710.f_3c");
_Static_assert(offsetof(GenFrame_000a4710, f_38) == 0x28, "GenFrame_000a4710.f_38");
_Static_assert(offsetof(GenFrame_000a4710, f_34) == 0x2c, "GenFrame_000a4710.f_34");
_Static_assert(offsetof(GenFrame_000a4710, f_30) == 0x30, "GenFrame_000a4710.f_30");
#endif
struct GenFrame_000a4854 {
    u32 f_60;
    u32 f_5c;
    u32 f_58;
    u32 f_54;
    u32 f_50;
    u32 f_4c;
    u32 f_48;
    u32 f_44;
    u32 f_40;
    u8 pad_24[12];
    u32 f_30[4];
} __attribute__((aligned(16)));
_Static_assert(offsetof(GenFrame_000a4854, f_60) == 0x0, "GenFrame_000a4854.f_60");
_Static_assert(offsetof(GenFrame_000a4854, f_5c) == 0x4, "GenFrame_000a4854.f_5c");
_Static_assert(offsetof(GenFrame_000a4854, f_58) == 0x8, "GenFrame_000a4854.f_58");
_Static_assert(offsetof(GenFrame_000a4854, f_54) == 0xc, "GenFrame_000a4854.f_54");
_Static_assert(offsetof(GenFrame_000a4854, f_50) == 0x10, "GenFrame_000a4854.f_50");
_Static_assert(offsetof(GenFrame_000a4854, f_4c) == 0x14, "GenFrame_000a4854.f_4c");
_Static_assert(offsetof(GenFrame_000a4854, f_48) == 0x18, "GenFrame_000a4854.f_48");
_Static_assert(offsetof(GenFrame_000a4854, f_44) == 0x1c, "GenFrame_000a4854.f_44");
_Static_assert(offsetof(GenFrame_000a4854, f_40) == 0x20, "GenFrame_000a4854.f_40");
_Static_assert(offsetof(GenFrame_000a4854, f_30) == 0x30, "GenFrame_000a4854.f_30");
struct GenFrame_000a4924 {
    u32 f_60;
    u32 f_5c;
    u32 f_58;
    u32 f_54;
    u32 f_50;
    u32 f_4c;
    u32 f_48;
    u32 f_44;
    u32 f_40;
    u8 pad_24[12];
    u32 f_30[4];
} __attribute__((aligned(16)));
_Static_assert(offsetof(GenFrame_000a4924, f_60) == 0x0, "GenFrame_000a4924.f_60");
_Static_assert(offsetof(GenFrame_000a4924, f_5c) == 0x4, "GenFrame_000a4924.f_5c");
_Static_assert(offsetof(GenFrame_000a4924, f_58) == 0x8, "GenFrame_000a4924.f_58");
_Static_assert(offsetof(GenFrame_000a4924, f_54) == 0xc, "GenFrame_000a4924.f_54");
_Static_assert(offsetof(GenFrame_000a4924, f_50) == 0x10, "GenFrame_000a4924.f_50");
_Static_assert(offsetof(GenFrame_000a4924, f_4c) == 0x14, "GenFrame_000a4924.f_4c");
_Static_assert(offsetof(GenFrame_000a4924, f_48) == 0x18, "GenFrame_000a4924.f_48");
_Static_assert(offsetof(GenFrame_000a4924, f_44) == 0x1c, "GenFrame_000a4924.f_44");
_Static_assert(offsetof(GenFrame_000a4924, f_40) == 0x20, "GenFrame_000a4924.f_40");
_Static_assert(offsetof(GenFrame_000a4924, f_30) == 0x30, "GenFrame_000a4924.f_30");
struct GenFrame_000a49f4 {
    u32 f_60;
    u32 f_5c;
    u32 f_58;
    u32 f_54;
    u32 f_50;
    u32 f_4c;
    u32 f_48;
    u32 f_44;
    u32 f_40;
    u8 pad_24[12];
    u32 f_30[4];
} __attribute__((aligned(16)));
_Static_assert(offsetof(GenFrame_000a49f4, f_60) == 0x0, "GenFrame_000a49f4.f_60");
_Static_assert(offsetof(GenFrame_000a49f4, f_5c) == 0x4, "GenFrame_000a49f4.f_5c");
_Static_assert(offsetof(GenFrame_000a49f4, f_58) == 0x8, "GenFrame_000a49f4.f_58");
_Static_assert(offsetof(GenFrame_000a49f4, f_54) == 0xc, "GenFrame_000a49f4.f_54");
_Static_assert(offsetof(GenFrame_000a49f4, f_50) == 0x10, "GenFrame_000a49f4.f_50");
_Static_assert(offsetof(GenFrame_000a49f4, f_4c) == 0x14, "GenFrame_000a49f4.f_4c");
_Static_assert(offsetof(GenFrame_000a49f4, f_48) == 0x18, "GenFrame_000a49f4.f_48");
_Static_assert(offsetof(GenFrame_000a49f4, f_44) == 0x1c, "GenFrame_000a49f4.f_44");
_Static_assert(offsetof(GenFrame_000a49f4, f_40) == 0x20, "GenFrame_000a49f4.f_40");
_Static_assert(offsetof(GenFrame_000a49f4, f_30) == 0x30, "GenFrame_000a49f4.f_30");
struct GenFrame_000a5d3c {
    float f_30;
    u32 f_2c;
    u32 f_28;
    u8 pad_end[4];
};
_Static_assert(offsetof(GenFrame_000a5d3c, f_30) == 0x0, "GenFrame_000a5d3c.f_30");
_Static_assert(offsetof(GenFrame_000a5d3c, f_2c) == 0x4, "GenFrame_000a5d3c.f_2c");
_Static_assert(offsetof(GenFrame_000a5d3c, f_28) == 0x8, "GenFrame_000a5d3c.f_28");
struct GenFrame_000a5df8 {
    u32 f_20;
    u32 f_1c[3];
};
_Static_assert(offsetof(GenFrame_000a5df8, f_20) == 0x0, "GenFrame_000a5df8.f_20");
_Static_assert(offsetof(GenFrame_000a5df8, f_1c) == 0x4, "GenFrame_000a5df8.f_1c");
struct GenFrame_000a5f10 {
    float f_20;
    float f_1c;
    float f_18;
    float f_14;
};
_Static_assert(offsetof(GenFrame_000a5f10, f_20) == 0x0, "GenFrame_000a5f10.f_20");
_Static_assert(offsetof(GenFrame_000a5f10, f_1c) == 0x4, "GenFrame_000a5f10.f_1c");
_Static_assert(offsetof(GenFrame_000a5f10, f_18) == 0x8, "GenFrame_000a5f10.f_18");
_Static_assert(offsetof(GenFrame_000a5f10, f_14) == 0xc, "GenFrame_000a5f10.f_14");
struct GenFrame_000a76c4 {
    float f_30;
    float f_2c;
    float f_28;
    float f_24;
    u32 f_20;
    u32 f_1c;
    float f_18;
    u32 f_14;
};
_Static_assert(offsetof(GenFrame_000a76c4, f_30) == 0x0, "GenFrame_000a76c4.f_30");
_Static_assert(offsetof(GenFrame_000a76c4, f_2c) == 0x4, "GenFrame_000a76c4.f_2c");
_Static_assert(offsetof(GenFrame_000a76c4, f_28) == 0x8, "GenFrame_000a76c4.f_28");
_Static_assert(offsetof(GenFrame_000a76c4, f_24) == 0xc, "GenFrame_000a76c4.f_24");
_Static_assert(offsetof(GenFrame_000a76c4, f_20) == 0x10, "GenFrame_000a76c4.f_20");
_Static_assert(offsetof(GenFrame_000a76c4, f_1c) == 0x14, "GenFrame_000a76c4.f_1c");
_Static_assert(offsetof(GenFrame_000a76c4, f_18) == 0x18, "GenFrame_000a76c4.f_18");
_Static_assert(offsetof(GenFrame_000a76c4, f_14) == 0x1c, "GenFrame_000a76c4.f_14");
struct GenFrame_000a7798 {
    float f_20;
    float f_1c[3];
};
_Static_assert(offsetof(GenFrame_000a7798, f_20) == 0x0, "GenFrame_000a7798.f_20");
_Static_assert(offsetof(GenFrame_000a7798, f_1c) == 0x4, "GenFrame_000a7798.f_1c");
struct GenObj_t02_arg0_5e69f4 {
    u8 pad_0[8];
    union __attribute__((packed)) {
        s32 f_8;
        u32 f_8_u32;
        GT_PTR32(void) f_8_ptr;
    };
    union __attribute__((packed)) {
        s16 f_c;
        u16 f_c_u16;
    };
    u8 pad_e[6];
    union __attribute__((packed)) {
        s32 f_14;
        u32 f_14_u32;
    };
    u32 f_18;
    u32 f_1c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t02_arg0_5e69f4, f_8) == 0x8, "GenObj_t02_arg0_5e69f4.f_8");
_Static_assert(offsetof(GenObj_t02_arg0_5e69f4, f_c) == 0xc, "GenObj_t02_arg0_5e69f4.f_c");
_Static_assert(offsetof(GenObj_t02_arg0_5e69f4, f_14) == 0x14, "GenObj_t02_arg0_5e69f4.f_14");
_Static_assert(offsetof(GenObj_t02_arg0_5e69f4, f_18) == 0x18, "GenObj_t02_arg0_5e69f4.f_18");
_Static_assert(offsetof(GenObj_t02_arg0_5e69f4, f_1c) == 0x1c, "GenObj_t02_arg0_5e69f4.f_1c");
#endif
struct GenObj_t02_arg0_1743a1 {
    u8 pad_0[4];
    union __attribute__((packed)) {
        u32 f_4;
        GT_PTR32(void) f_4_ptr;
    };
    union __attribute__((packed)) {
        u32 f_8;
        GT_PTR32(void) f_8_ptr;
    };
    u8 pad_c[4];
    float f_10;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t02_arg0_1743a1, f_4) == 0x4, "GenObj_t02_arg0_1743a1.f_4");
_Static_assert(offsetof(GenObj_t02_arg0_1743a1, f_8) == 0x8, "GenObj_t02_arg0_1743a1.f_8");
_Static_assert(offsetof(GenObj_t02_arg0_1743a1, f_10) == 0x10, "GenObj_t02_arg0_1743a1.f_10");
#endif
struct GenObj_t02_arg1_dcc0bc {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
_Static_assert(offsetof(GenObj_t02_arg1_dcc0bc, f_0) == 0x0, "GenObj_t02_arg1_dcc0bc.f_0");
_Static_assert(offsetof(GenObj_t02_arg1_dcc0bc, f_4) == 0x4, "GenObj_t02_arg1_dcc0bc.f_4");
_Static_assert(offsetof(GenObj_t02_arg1_dcc0bc, f_8) == 0x8, "GenObj_t02_arg1_dcc0bc.f_8");
_Static_assert(offsetof(GenObj_t02_arg1_dcc0bc, f_c) == 0xc, "GenObj_t02_arg1_dcc0bc.f_c");
struct GenObj_t02_arg0_d76d96 {
    u8 pad_0[4];
    union __attribute__((packed)) {
        u32 f_4;
        GT_PTR32(void) f_4_ptr;
    };
    union __attribute__((packed)) {
        u32 f_8;
        GT_PTR32(void) f_8_ptr;
    };
    float f_c;
    float f_10;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t02_arg0_d76d96, f_4) == 0x4, "GenObj_t02_arg0_d76d96.f_4");
_Static_assert(offsetof(GenObj_t02_arg0_d76d96, f_8) == 0x8, "GenObj_t02_arg0_d76d96.f_8");
_Static_assert(offsetof(GenObj_t02_arg0_d76d96, f_c) == 0xc, "GenObj_t02_arg0_d76d96.f_c");
_Static_assert(offsetof(GenObj_t02_arg0_d76d96, f_10) == 0x10, "GenObj_t02_arg0_d76d96.f_10");
#endif
struct GenObj_t02_000a4710_tmp {
    u8 pad_0[52];
    u32 f_34;
    u32 f_38;
    u32 f_3c;
    u32 f_40;
};
_Static_assert(offsetof(GenObj_t02_000a4710_tmp, f_34) == 0x34, "GenObj_t02_000a4710_tmp.f_34");
_Static_assert(offsetof(GenObj_t02_000a4710_tmp, f_38) == 0x38, "GenObj_t02_000a4710_tmp.f_38");
_Static_assert(offsetof(GenObj_t02_000a4710_tmp, f_3c) == 0x3c, "GenObj_t02_000a4710_tmp.f_3c");
_Static_assert(offsetof(GenObj_t02_000a4710_tmp, f_40) == 0x40, "GenObj_t02_000a4710_tmp.f_40");
struct GenObj_t02_GenObjNest_000a4710_1 {
    u32 f_0;
};
_Static_assert(offsetof(GenObj_t02_GenObjNest_000a4710_1, f_0) == 0x0, "GenObj_t02_GenObjNest_000a4710_1.f_0");
struct GenObj_t02_000a4854_tmp {
    u8 pad_0[16];
    u32 f_10;
    u32 f_14;
    u32 f_18;
};
_Static_assert(offsetof(GenObj_t02_000a4854_tmp, f_10) == 0x10, "GenObj_t02_000a4854_tmp.f_10");
_Static_assert(offsetof(GenObj_t02_000a4854_tmp, f_14) == 0x14, "GenObj_t02_000a4854_tmp.f_14");
_Static_assert(offsetof(GenObj_t02_000a4854_tmp, f_18) == 0x18, "GenObj_t02_000a4854_tmp.f_18");
struct GenObj_t02_000a4924_tmp {
    u8 pad_0[28];
    u32 f_1c;
    u32 f_20;
    u32 f_24;
};
_Static_assert(offsetof(GenObj_t02_000a4924_tmp, f_1c) == 0x1c, "GenObj_t02_000a4924_tmp.f_1c");
_Static_assert(offsetof(GenObj_t02_000a4924_tmp, f_20) == 0x20, "GenObj_t02_000a4924_tmp.f_20");
_Static_assert(offsetof(GenObj_t02_000a4924_tmp, f_24) == 0x24, "GenObj_t02_000a4924_tmp.f_24");
struct GenObj_t02_000a49f4_tmp {
    u8 pad_0[40];
    u32 f_28;
    u32 f_2c;
    u32 f_30;
};
_Static_assert(offsetof(GenObj_t02_000a49f4_tmp, f_28) == 0x28, "GenObj_t02_000a49f4_tmp.f_28");
_Static_assert(offsetof(GenObj_t02_000a49f4_tmp, f_2c) == 0x2c, "GenObj_t02_000a49f4_tmp.f_2c");
_Static_assert(offsetof(GenObj_t02_000a49f4_tmp, f_30) == 0x30, "GenObj_t02_000a49f4_tmp.f_30");
struct GenObj_t02_arg0_008b19 {
    u8 pad_0[8];
    union __attribute__((packed)) {
        u32 f_8;
        GT_PTR32(void) f_8_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t02_arg0_008b19, f_8) == 0x8, "GenObj_t02_arg0_008b19.f_8");
#endif
struct GenObj_t02_000a5104_tmp {
    u8 pad_0[60];
    GT_PTR32(GenObj_t02_000a5104_ptr) f_3c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t02_000a5104_tmp, f_3c) == 0x3c, "GenObj_t02_000a5104_tmp.f_3c");
#endif
struct GenObj_t02_arg1_d0ad12 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
    float f_10;
    float f_14;
};
_Static_assert(offsetof(GenObj_t02_arg1_d0ad12, f_0) == 0x0, "GenObj_t02_arg1_d0ad12.f_0");
_Static_assert(offsetof(GenObj_t02_arg1_d0ad12, f_4) == 0x4, "GenObj_t02_arg1_d0ad12.f_4");
_Static_assert(offsetof(GenObj_t02_arg1_d0ad12, f_8) == 0x8, "GenObj_t02_arg1_d0ad12.f_8");
_Static_assert(offsetof(GenObj_t02_arg1_d0ad12, f_c) == 0xc, "GenObj_t02_arg1_d0ad12.f_c");
_Static_assert(offsetof(GenObj_t02_arg1_d0ad12, f_10) == 0x10, "GenObj_t02_arg1_d0ad12.f_10");
_Static_assert(offsetof(GenObj_t02_arg1_d0ad12, f_14) == 0x14, "GenObj_t02_arg1_d0ad12.f_14");
struct GenObj_t02_000a5104_ptr {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
};
_Static_assert(offsetof(GenObj_t02_000a5104_ptr, f_0) == 0x0, "GenObj_t02_000a5104_ptr.f_0");
_Static_assert(offsetof(GenObj_t02_000a5104_ptr, f_4) == 0x4, "GenObj_t02_000a5104_ptr.f_4");
_Static_assert(offsetof(GenObj_t02_000a5104_ptr, f_8) == 0x8, "GenObj_t02_000a5104_ptr.f_8");
_Static_assert(offsetof(GenObj_t02_000a5104_ptr, f_c) == 0xc, "GenObj_t02_000a5104_ptr.f_c");
_Static_assert(offsetof(GenObj_t02_000a5104_ptr, f_10) == 0x10, "GenObj_t02_000a5104_ptr.f_10");
_Static_assert(offsetof(GenObj_t02_000a5104_ptr, f_14) == 0x14, "GenObj_t02_000a5104_ptr.f_14");
struct GenObj_t02_arg0_75694b {
    u8 pad_0[12];
    union __attribute__((packed)) {
        s32 f_c;
        u32 f_c_u32;
    };
};
_Static_assert(offsetof(GenObj_t02_arg0_75694b, f_c) == 0xc, "GenObj_t02_arg0_75694b.f_c");
struct GenObj_t02_arg0_7c3ca7 {
    u8 pad_0[4];
    u32 f_4;
    GT_PTR32(GenObj_t02_GenObjNest_000a5730_1) f_8;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t02_arg0_7c3ca7, f_4) == 0x4, "GenObj_t02_arg0_7c3ca7.f_4");
_Static_assert(offsetof(GenObj_t02_arg0_7c3ca7, f_8) == 0x8, "GenObj_t02_arg0_7c3ca7.f_8");
#endif
struct GenObj_t02_000a5730_tmp {
    u8 pad_0[12];
    u32 f_c;
    u8 pad_10[68];
    u32 f_54;
};
_Static_assert(offsetof(GenObj_t02_000a5730_tmp, f_c) == 0xc, "GenObj_t02_000a5730_tmp.f_c");
_Static_assert(offsetof(GenObj_t02_000a5730_tmp, f_54) == 0x54, "GenObj_t02_000a5730_tmp.f_54");
struct GenObj_t02_GenObjNest_000a5730_1 {
    u8 pad_0[12];
    s32 f_c;
};
_Static_assert(offsetof(GenObj_t02_GenObjNest_000a5730_1, f_c) == 0xc, "GenObj_t02_GenObjNest_000a5730_1.f_c");
struct GenObj_t02_arg0_67a1c3 {
    u8 pad_0[4];
    u32 f_4;
    GT_PTR32(GenObj_t02_000a5d3c_tmp) f_8;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t02_arg0_67a1c3, f_4) == 0x4, "GenObj_t02_arg0_67a1c3.f_4");
_Static_assert(offsetof(GenObj_t02_arg0_67a1c3, f_8) == 0x8, "GenObj_t02_arg0_67a1c3.f_8");
#endif
struct GenObj_t02_000a5d3c_tmp {
    u8 pad_0[12];
    u32 f_c;
    u8 pad_10[36];
    u32 f_34;
};
_Static_assert(offsetof(GenObj_t02_000a5d3c_tmp, f_c) == 0xc, "GenObj_t02_000a5d3c_tmp.f_c");
_Static_assert(offsetof(GenObj_t02_000a5d3c_tmp, f_34) == 0x34, "GenObj_t02_000a5d3c_tmp.f_34");
struct GenObj_t02_arg1_c76783 {
    float f_0;
    float f_4;
    float f_8;
};
_Static_assert(offsetof(GenObj_t02_arg1_c76783, f_0) == 0x0, "GenObj_t02_arg1_c76783.f_0");
_Static_assert(offsetof(GenObj_t02_arg1_c76783, f_4) == 0x4, "GenObj_t02_arg1_c76783.f_4");
_Static_assert(offsetof(GenObj_t02_arg1_c76783, f_8) == 0x8, "GenObj_t02_arg1_c76783.f_8");
struct GenObj_t02_GenObjNest_000a5d3c_1 {
    u8 pad_0[12];
    u32 f_c;
    u8 pad_10[36];
    float f_34;
};
_Static_assert(offsetof(GenObj_t02_GenObjNest_000a5d3c_1, f_c) == 0xc, "GenObj_t02_GenObjNest_000a5d3c_1.f_c");
_Static_assert(offsetof(GenObj_t02_GenObjNest_000a5d3c_1, f_34) == 0x34, "GenObj_t02_GenObjNest_000a5d3c_1.f_34");
struct GenObj_t02_arg0_c3c950 {
    u8 pad_0[8];
    GT_PTR32(GenObj_t02_000a5df8_tmp) f_8;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t02_arg0_c3c950, f_8) == 0x8, "GenObj_t02_arg0_c3c950.f_8");
#endif
struct GenObj_t02_000a5df8_tmp {
    u8 pad_0[28];
    u8 f_1c;
    u8 pad_1d[783];
    union __attribute__((packed)) {
        GT_PTR32(u8) f_32c;
        GT_PTR32(void) f_32c_ptr1;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t02_000a5df8_tmp, f_1c) == 0x1c, "GenObj_t02_000a5df8_tmp.f_1c");
_Static_assert(offsetof(GenObj_t02_000a5df8_tmp, f_32c) == 0x32c, "GenObj_t02_000a5df8_tmp.f_32c");
#endif
struct GenObj_t02_GenObjNest_000a5df8_1 {
    u8 pad_0[812];
    s32 f_32c;
};
_Static_assert(offsetof(GenObj_t02_GenObjNest_000a5df8_1, f_32c) == 0x32c, "GenObj_t02_GenObjNest_000a5df8_1.f_32c");
struct GenObj_t02_arg0_05a661 {
    u8 pad_0[12];
    union __attribute__((packed)) {
        s32 f_c;
        u32 f_c_u32;
    };
    u8 pad_10[8];
    u8 f_18;
};
_Static_assert(offsetof(GenObj_t02_arg0_05a661, f_c) == 0xc, "GenObj_t02_arg0_05a661.f_c");
_Static_assert(offsetof(GenObj_t02_arg0_05a661, f_18) == 0x18, "GenObj_t02_arg0_05a661.f_18");
struct GenObj_t02_arg0_5ac96b {
    u8 pad_0[4];
    u32 f_4;
    u32 f_8;
    union __attribute__((packed)) {
        s32 f_c;
        u32 f_c_u32;
    };
    u8 pad_10[4];
    union __attribute__((packed)) {
        s8 f_14;
        u8 f_14_u8;
    };
    union __attribute__((packed)) {
        s8 f_15;
        u8 f_15_u8;
    };
    u8 f_16;
    u8 f_17;
    u8 pad_18[36];
    u32 f_3c;
    u32 f_40;
    u32 f_44;
    u8 f_48;
    u8 pad_49[3];
    u32 f_4c;
    u8 f_50;
    u8 pad_51[3];
    u32 f_54;
    u32 f_58;
    u32 f_5c;
    u8 f_60;
    u8 pad_61[3];
    u32 f_64;
    u8 f_68;
    u8 pad_69[51];
    u8 f_9c;
    u8 pad_9d[3];
    u32 f_a0;
    u8 pad_a4[4];
    u32 f_a8;
    u32 f_ac;
    u8 pad_b0[4];
    u32 f_b4;
    u32 f_b8;
    u32 f_bc;
    u8 pad_c0[4];
    u32 f_c4;
    u32 f_c8;
    u8 pad_cc[4];
    u32 f_d0;
    u32 f_d4;
    u32 f_d8;
    u8 pad_dc[60];
    u32 f_118;
    u32 f_11c;
    u8 pad_120[4];
    u32 f_124;
    u32 f_128;
};
_Static_assert(offsetof(GenObj_t02_arg0_5ac96b, f_4) == 0x4, "GenObj_t02_arg0_5ac96b.f_4");
_Static_assert(offsetof(GenObj_t02_arg0_5ac96b, f_8) == 0x8, "GenObj_t02_arg0_5ac96b.f_8");
_Static_assert(offsetof(GenObj_t02_arg0_5ac96b, f_c) == 0xc, "GenObj_t02_arg0_5ac96b.f_c");
_Static_assert(offsetof(GenObj_t02_arg0_5ac96b, f_14) == 0x14, "GenObj_t02_arg0_5ac96b.f_14");
_Static_assert(offsetof(GenObj_t02_arg0_5ac96b, f_15) == 0x15, "GenObj_t02_arg0_5ac96b.f_15");
_Static_assert(offsetof(GenObj_t02_arg0_5ac96b, f_16) == 0x16, "GenObj_t02_arg0_5ac96b.f_16");
_Static_assert(offsetof(GenObj_t02_arg0_5ac96b, f_17) == 0x17, "GenObj_t02_arg0_5ac96b.f_17");
_Static_assert(offsetof(GenObj_t02_arg0_5ac96b, f_3c) == 0x3c, "GenObj_t02_arg0_5ac96b.f_3c");
_Static_assert(offsetof(GenObj_t02_arg0_5ac96b, f_40) == 0x40, "GenObj_t02_arg0_5ac96b.f_40");
_Static_assert(offsetof(GenObj_t02_arg0_5ac96b, f_44) == 0x44, "GenObj_t02_arg0_5ac96b.f_44");
_Static_assert(offsetof(GenObj_t02_arg0_5ac96b, f_48) == 0x48, "GenObj_t02_arg0_5ac96b.f_48");
_Static_assert(offsetof(GenObj_t02_arg0_5ac96b, f_4c) == 0x4c, "GenObj_t02_arg0_5ac96b.f_4c");
_Static_assert(offsetof(GenObj_t02_arg0_5ac96b, f_50) == 0x50, "GenObj_t02_arg0_5ac96b.f_50");
_Static_assert(offsetof(GenObj_t02_arg0_5ac96b, f_54) == 0x54, "GenObj_t02_arg0_5ac96b.f_54");
_Static_assert(offsetof(GenObj_t02_arg0_5ac96b, f_58) == 0x58, "GenObj_t02_arg0_5ac96b.f_58");
_Static_assert(offsetof(GenObj_t02_arg0_5ac96b, f_5c) == 0x5c, "GenObj_t02_arg0_5ac96b.f_5c");
_Static_assert(offsetof(GenObj_t02_arg0_5ac96b, f_60) == 0x60, "GenObj_t02_arg0_5ac96b.f_60");
_Static_assert(offsetof(GenObj_t02_arg0_5ac96b, f_64) == 0x64, "GenObj_t02_arg0_5ac96b.f_64");
_Static_assert(offsetof(GenObj_t02_arg0_5ac96b, f_68) == 0x68, "GenObj_t02_arg0_5ac96b.f_68");
_Static_assert(offsetof(GenObj_t02_arg0_5ac96b, f_9c) == 0x9c, "GenObj_t02_arg0_5ac96b.f_9c");
_Static_assert(offsetof(GenObj_t02_arg0_5ac96b, f_a0) == 0xa0, "GenObj_t02_arg0_5ac96b.f_a0");
_Static_assert(offsetof(GenObj_t02_arg0_5ac96b, f_a8) == 0xa8, "GenObj_t02_arg0_5ac96b.f_a8");
_Static_assert(offsetof(GenObj_t02_arg0_5ac96b, f_ac) == 0xac, "GenObj_t02_arg0_5ac96b.f_ac");
_Static_assert(offsetof(GenObj_t02_arg0_5ac96b, f_b4) == 0xb4, "GenObj_t02_arg0_5ac96b.f_b4");
_Static_assert(offsetof(GenObj_t02_arg0_5ac96b, f_b8) == 0xb8, "GenObj_t02_arg0_5ac96b.f_b8");
_Static_assert(offsetof(GenObj_t02_arg0_5ac96b, f_bc) == 0xbc, "GenObj_t02_arg0_5ac96b.f_bc");
_Static_assert(offsetof(GenObj_t02_arg0_5ac96b, f_c4) == 0xc4, "GenObj_t02_arg0_5ac96b.f_c4");
_Static_assert(offsetof(GenObj_t02_arg0_5ac96b, f_c8) == 0xc8, "GenObj_t02_arg0_5ac96b.f_c8");
_Static_assert(offsetof(GenObj_t02_arg0_5ac96b, f_d0) == 0xd0, "GenObj_t02_arg0_5ac96b.f_d0");
_Static_assert(offsetof(GenObj_t02_arg0_5ac96b, f_d4) == 0xd4, "GenObj_t02_arg0_5ac96b.f_d4");
_Static_assert(offsetof(GenObj_t02_arg0_5ac96b, f_d8) == 0xd8, "GenObj_t02_arg0_5ac96b.f_d8");
_Static_assert(offsetof(GenObj_t02_arg0_5ac96b, f_118) == 0x118, "GenObj_t02_arg0_5ac96b.f_118");
_Static_assert(offsetof(GenObj_t02_arg0_5ac96b, f_11c) == 0x11c, "GenObj_t02_arg0_5ac96b.f_11c");
_Static_assert(offsetof(GenObj_t02_arg0_5ac96b, f_124) == 0x124, "GenObj_t02_arg0_5ac96b.f_124");
_Static_assert(offsetof(GenObj_t02_arg0_5ac96b, f_128) == 0x128, "GenObj_t02_arg0_5ac96b.f_128");
struct GenObj_t02_000a6504_tmp2 {
    u8 pad_0[8];
    u32 f_8;
    u32 f_c;
    u32 f_10;
    union __attribute__((packed)) {
        s8 f_14;
        u32 f_14_u32;
    };
    union __attribute__((packed)) {
        u32 f_18;
        u8 f_18_u8;
    };
    u32 f_1c;
    u8 f_20;
};
_Static_assert(offsetof(GenObj_t02_000a6504_tmp2, f_8) == 0x8, "GenObj_t02_000a6504_tmp2.f_8");
_Static_assert(offsetof(GenObj_t02_000a6504_tmp2, f_c) == 0xc, "GenObj_t02_000a6504_tmp2.f_c");
_Static_assert(offsetof(GenObj_t02_000a6504_tmp2, f_10) == 0x10, "GenObj_t02_000a6504_tmp2.f_10");
_Static_assert(offsetof(GenObj_t02_000a6504_tmp2, f_14) == 0x14, "GenObj_t02_000a6504_tmp2.f_14");
_Static_assert(offsetof(GenObj_t02_000a6504_tmp2, f_18) == 0x18, "GenObj_t02_000a6504_tmp2.f_18");
_Static_assert(offsetof(GenObj_t02_000a6504_tmp2, f_1c) == 0x1c, "GenObj_t02_000a6504_tmp2.f_1c");
_Static_assert(offsetof(GenObj_t02_000a6504_tmp2, f_20) == 0x20, "GenObj_t02_000a6504_tmp2.f_20");
struct GenObj_t02_000a6504_tmp3 {
    u8 pad_0[8];
    s32 f_8;
    union __attribute__((packed)) {
        GT_PTR32(GenObj_t02_arg0_5ac96b) f_c;
        GT_PTR32(GenObj_t02_arg0_5ac96b) f_c_ptr1;
    };
    u8 pad_10[4];
    s32 f_14;
    union __attribute__((packed)) {
        GT_PTR32(GenObj_t02_arg0_5ac96b) f_18;
        GT_PTR32(GenObj_t02_arg0_5ac96b) f_18_ptr1;
    };
    u32 f_1c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t02_000a6504_tmp3, f_8) == 0x8, "GenObj_t02_000a6504_tmp3.f_8");
_Static_assert(offsetof(GenObj_t02_000a6504_tmp3, f_c) == 0xc, "GenObj_t02_000a6504_tmp3.f_c");
_Static_assert(offsetof(GenObj_t02_000a6504_tmp3, f_14) == 0x14, "GenObj_t02_000a6504_tmp3.f_14");
_Static_assert(offsetof(GenObj_t02_000a6504_tmp3, f_18) == 0x18, "GenObj_t02_000a6504_tmp3.f_18");
_Static_assert(offsetof(GenObj_t02_000a6504_tmp3, f_1c) == 0x1c, "GenObj_t02_000a6504_tmp3.f_1c");
#endif
struct GenObj_t02_000a6504_tmp {
    u8 pad_0[4];
    s32 f_4;
    union __attribute__((packed)) {
        GT_PTR32(GenObj_t02_arg0_5ac96b) f_8;
        GT_PTR32(GenObj_t02_arg0_5ac96b) f_8_ptr1;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t02_000a6504_tmp, f_4) == 0x4, "GenObj_t02_000a6504_tmp.f_4");
_Static_assert(offsetof(GenObj_t02_000a6504_tmp, f_8) == 0x8, "GenObj_t02_000a6504_tmp.f_8");
#endif
struct GenObj_t02_000a66f4_ptr {
    GT_PTR32(GenObj_t02_000a66f4_tmp2) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_t02_000a66f4_ptr, f_0) == 0x0, "GenObj_t02_000a66f4_ptr.f_0");
#endif
struct GenObj_t02_000a66f4_tmp2 {
    u8 pad_0[104];
    s32 f_68;
};
_Static_assert(offsetof(GenObj_t02_000a66f4_tmp2, f_68) == 0x68, "GenObj_t02_000a66f4_tmp2.f_68");
struct GenObj_t02_arg0_3e00e3 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
    u32 f_1c;
    u8 pad_20[40];
    u32 f_48;
    u32 f_4c;
    u32 f_50;
    u32 f_54;
    u32 f_58;
    u8 pad_5c[640];
    u8 f_2dc;
};
_Static_assert(offsetof(GenObj_t02_arg0_3e00e3, f_0) == 0x0, "GenObj_t02_arg0_3e00e3.f_0");
_Static_assert(offsetof(GenObj_t02_arg0_3e00e3, f_4) == 0x4, "GenObj_t02_arg0_3e00e3.f_4");
_Static_assert(offsetof(GenObj_t02_arg0_3e00e3, f_8) == 0x8, "GenObj_t02_arg0_3e00e3.f_8");
_Static_assert(offsetof(GenObj_t02_arg0_3e00e3, f_c) == 0xc, "GenObj_t02_arg0_3e00e3.f_c");
_Static_assert(offsetof(GenObj_t02_arg0_3e00e3, f_10) == 0x10, "GenObj_t02_arg0_3e00e3.f_10");
_Static_assert(offsetof(GenObj_t02_arg0_3e00e3, f_14) == 0x14, "GenObj_t02_arg0_3e00e3.f_14");
_Static_assert(offsetof(GenObj_t02_arg0_3e00e3, f_18) == 0x18, "GenObj_t02_arg0_3e00e3.f_18");
_Static_assert(offsetof(GenObj_t02_arg0_3e00e3, f_1c) == 0x1c, "GenObj_t02_arg0_3e00e3.f_1c");
_Static_assert(offsetof(GenObj_t02_arg0_3e00e3, f_48) == 0x48, "GenObj_t02_arg0_3e00e3.f_48");
_Static_assert(offsetof(GenObj_t02_arg0_3e00e3, f_4c) == 0x4c, "GenObj_t02_arg0_3e00e3.f_4c");
_Static_assert(offsetof(GenObj_t02_arg0_3e00e3, f_50) == 0x50, "GenObj_t02_arg0_3e00e3.f_50");
_Static_assert(offsetof(GenObj_t02_arg0_3e00e3, f_54) == 0x54, "GenObj_t02_arg0_3e00e3.f_54");
_Static_assert(offsetof(GenObj_t02_arg0_3e00e3, f_58) == 0x58, "GenObj_t02_arg0_3e00e3.f_58");
_Static_assert(offsetof(GenObj_t02_arg0_3e00e3, f_2dc) == 0x2dc, "GenObj_t02_arg0_3e00e3.f_2dc");
struct GenObj_t02_arg0_bd7905 {
    u8 pad_0[16];
    float f_10;
    u8 pad_14[104];
    float f_7c;
    float f_80;
    u8 pad_84[60];
    float f_c0;
};
_Static_assert(offsetof(GenObj_t02_arg0_bd7905, f_10) == 0x10, "GenObj_t02_arg0_bd7905.f_10");
_Static_assert(offsetof(GenObj_t02_arg0_bd7905, f_7c) == 0x7c, "GenObj_t02_arg0_bd7905.f_7c");
_Static_assert(offsetof(GenObj_t02_arg0_bd7905, f_80) == 0x80, "GenObj_t02_arg0_bd7905.f_80");
_Static_assert(offsetof(GenObj_t02_arg0_bd7905, f_c0) == 0xc0, "GenObj_t02_arg0_bd7905.f_c0");
struct GenObj_t02_000a76c4_tmp {
    u8 pad_0[28];
    float f_1c;
    u8 pad_20[60];
    float f_5c;
};
_Static_assert(offsetof(GenObj_t02_000a76c4_tmp, f_1c) == 0x1c, "GenObj_t02_000a76c4_tmp.f_1c");
_Static_assert(offsetof(GenObj_t02_000a76c4_tmp, f_5c) == 0x5c, "GenObj_t02_000a76c4_tmp.f_5c");
struct GenObj_t02_arg1_f3dcf6 {
    u8 pad_0[4];
    float f_4;
    float f_8;
    u8 pad_c[4];
    float f_10;
};
_Static_assert(offsetof(GenObj_t02_arg1_f3dcf6, f_4) == 0x4, "GenObj_t02_arg1_f3dcf6.f_4");
_Static_assert(offsetof(GenObj_t02_arg1_f3dcf6, f_8) == 0x8, "GenObj_t02_arg1_f3dcf6.f_8");
_Static_assert(offsetof(GenObj_t02_arg1_f3dcf6, f_10) == 0x10, "GenObj_t02_arg1_f3dcf6.f_10");
struct GenObj_t02_arg0_a3bb72 {
    u8 pad_0[4];
    float f_4;
    float f_8;
    u8 pad_c[8];
    float f_14;
    float f_18;
    float f_1c;
    float f_20;
    u8 pad_24[64];
    float f_64;
    float f_68;
    u8 pad_6c[8];
    float f_74;
    float f_78;
    float f_7c;
    float f_80;
    u8 pad_84[36];
    float f_a8;
    float f_ac;
};
_Static_assert(offsetof(GenObj_t02_arg0_a3bb72, f_4) == 0x4, "GenObj_t02_arg0_a3bb72.f_4");
_Static_assert(offsetof(GenObj_t02_arg0_a3bb72, f_8) == 0x8, "GenObj_t02_arg0_a3bb72.f_8");
_Static_assert(offsetof(GenObj_t02_arg0_a3bb72, f_14) == 0x14, "GenObj_t02_arg0_a3bb72.f_14");
_Static_assert(offsetof(GenObj_t02_arg0_a3bb72, f_18) == 0x18, "GenObj_t02_arg0_a3bb72.f_18");
_Static_assert(offsetof(GenObj_t02_arg0_a3bb72, f_1c) == 0x1c, "GenObj_t02_arg0_a3bb72.f_1c");
_Static_assert(offsetof(GenObj_t02_arg0_a3bb72, f_20) == 0x20, "GenObj_t02_arg0_a3bb72.f_20");
_Static_assert(offsetof(GenObj_t02_arg0_a3bb72, f_64) == 0x64, "GenObj_t02_arg0_a3bb72.f_64");
_Static_assert(offsetof(GenObj_t02_arg0_a3bb72, f_68) == 0x68, "GenObj_t02_arg0_a3bb72.f_68");
_Static_assert(offsetof(GenObj_t02_arg0_a3bb72, f_74) == 0x74, "GenObj_t02_arg0_a3bb72.f_74");
_Static_assert(offsetof(GenObj_t02_arg0_a3bb72, f_78) == 0x78, "GenObj_t02_arg0_a3bb72.f_78");
_Static_assert(offsetof(GenObj_t02_arg0_a3bb72, f_7c) == 0x7c, "GenObj_t02_arg0_a3bb72.f_7c");
_Static_assert(offsetof(GenObj_t02_arg0_a3bb72, f_80) == 0x80, "GenObj_t02_arg0_a3bb72.f_80");
_Static_assert(offsetof(GenObj_t02_arg0_a3bb72, f_a8) == 0xa8, "GenObj_t02_arg0_a3bb72.f_a8");
_Static_assert(offsetof(GenObj_t02_arg0_a3bb72, f_ac) == 0xac, "GenObj_t02_arg0_a3bb72.f_ac");
struct GenObj_t02_arg2_0e669a {
    float f_0;
    float f_4;
};
_Static_assert(offsetof(GenObj_t02_arg2_0e669a, f_0) == 0x0, "GenObj_t02_arg2_0e669a.f_0");
_Static_assert(offsetof(GenObj_t02_arg2_0e669a, f_4) == 0x4, "GenObj_t02_arg2_0e669a.f_4");
struct GenObj_t02_arg0_555f78 {
    u8 pad_0[4];
    u32 f_4;
    float f_8;
    float f_c;
    float f_10;
    float f_14;
    float f_18;
    u8 pad_1c[32];
    float f_3c;
    float f_40;
    float f_44;
    float f_48;
    u8 pad_4c[40];
    float f_74;
    float f_78;
    float f_7c;
    float f_80;
    u8 pad_84[52];
    float f_b8;
    float f_bc;
    float f_c0;
    float f_c4;
    u8 pad_c8[876];
    float f_434;
    u8 f_438;
    u8 f_439;
    u8 pad_43a[2];
    u8 f_43c;
    u8 f_43d;
    u8 pad_43e[1];
    u8 f_43f;
};
_Static_assert(offsetof(GenObj_t02_arg0_555f78, f_4) == 0x4, "GenObj_t02_arg0_555f78.f_4");
_Static_assert(offsetof(GenObj_t02_arg0_555f78, f_8) == 0x8, "GenObj_t02_arg0_555f78.f_8");
_Static_assert(offsetof(GenObj_t02_arg0_555f78, f_c) == 0xc, "GenObj_t02_arg0_555f78.f_c");
_Static_assert(offsetof(GenObj_t02_arg0_555f78, f_10) == 0x10, "GenObj_t02_arg0_555f78.f_10");
_Static_assert(offsetof(GenObj_t02_arg0_555f78, f_14) == 0x14, "GenObj_t02_arg0_555f78.f_14");
_Static_assert(offsetof(GenObj_t02_arg0_555f78, f_18) == 0x18, "GenObj_t02_arg0_555f78.f_18");
_Static_assert(offsetof(GenObj_t02_arg0_555f78, f_3c) == 0x3c, "GenObj_t02_arg0_555f78.f_3c");
_Static_assert(offsetof(GenObj_t02_arg0_555f78, f_40) == 0x40, "GenObj_t02_arg0_555f78.f_40");
_Static_assert(offsetof(GenObj_t02_arg0_555f78, f_44) == 0x44, "GenObj_t02_arg0_555f78.f_44");
_Static_assert(offsetof(GenObj_t02_arg0_555f78, f_48) == 0x48, "GenObj_t02_arg0_555f78.f_48");
_Static_assert(offsetof(GenObj_t02_arg0_555f78, f_74) == 0x74, "GenObj_t02_arg0_555f78.f_74");
_Static_assert(offsetof(GenObj_t02_arg0_555f78, f_78) == 0x78, "GenObj_t02_arg0_555f78.f_78");
_Static_assert(offsetof(GenObj_t02_arg0_555f78, f_7c) == 0x7c, "GenObj_t02_arg0_555f78.f_7c");
_Static_assert(offsetof(GenObj_t02_arg0_555f78, f_80) == 0x80, "GenObj_t02_arg0_555f78.f_80");
_Static_assert(offsetof(GenObj_t02_arg0_555f78, f_b8) == 0xb8, "GenObj_t02_arg0_555f78.f_b8");
_Static_assert(offsetof(GenObj_t02_arg0_555f78, f_bc) == 0xbc, "GenObj_t02_arg0_555f78.f_bc");
_Static_assert(offsetof(GenObj_t02_arg0_555f78, f_c0) == 0xc0, "GenObj_t02_arg0_555f78.f_c0");
_Static_assert(offsetof(GenObj_t02_arg0_555f78, f_c4) == 0xc4, "GenObj_t02_arg0_555f78.f_c4");
_Static_assert(offsetof(GenObj_t02_arg0_555f78, f_434) == 0x434, "GenObj_t02_arg0_555f78.f_434");
_Static_assert(offsetof(GenObj_t02_arg0_555f78, f_438) == 0x438, "GenObj_t02_arg0_555f78.f_438");
_Static_assert(offsetof(GenObj_t02_arg0_555f78, f_439) == 0x439, "GenObj_t02_arg0_555f78.f_439");
_Static_assert(offsetof(GenObj_t02_arg0_555f78, f_43c) == 0x43c, "GenObj_t02_arg0_555f78.f_43c");
_Static_assert(offsetof(GenObj_t02_arg0_555f78, f_43d) == 0x43d, "GenObj_t02_arg0_555f78.f_43d");
_Static_assert(offsetof(GenObj_t02_arg0_555f78, f_43f) == 0x43f, "GenObj_t02_arg0_555f78.f_43f");
struct GenObj_t02_arg1_c24176 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
    float f_10;
    float f_14;
    u8 pad_18[8];
    float f_20;
    u8 pad_24[8];
    float f_2c;
    u8 pad_30[8];
    float f_38;
};
_Static_assert(offsetof(GenObj_t02_arg1_c24176, f_0) == 0x0, "GenObj_t02_arg1_c24176.f_0");
_Static_assert(offsetof(GenObj_t02_arg1_c24176, f_4) == 0x4, "GenObj_t02_arg1_c24176.f_4");
_Static_assert(offsetof(GenObj_t02_arg1_c24176, f_8) == 0x8, "GenObj_t02_arg1_c24176.f_8");
_Static_assert(offsetof(GenObj_t02_arg1_c24176, f_c) == 0xc, "GenObj_t02_arg1_c24176.f_c");
_Static_assert(offsetof(GenObj_t02_arg1_c24176, f_10) == 0x10, "GenObj_t02_arg1_c24176.f_10");
_Static_assert(offsetof(GenObj_t02_arg1_c24176, f_14) == 0x14, "GenObj_t02_arg1_c24176.f_14");
_Static_assert(offsetof(GenObj_t02_arg1_c24176, f_20) == 0x20, "GenObj_t02_arg1_c24176.f_20");
_Static_assert(offsetof(GenObj_t02_arg1_c24176, f_2c) == 0x2c, "GenObj_t02_arg1_c24176.f_2c");
_Static_assert(offsetof(GenObj_t02_arg1_c24176, f_38) == 0x38, "GenObj_t02_arg1_c24176.f_38");
struct GenObj_t02_000a7ca8_tmp {
    u8 pad_0[4];
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
};
_Static_assert(offsetof(GenObj_t02_000a7ca8_tmp, f_4) == 0x4, "GenObj_t02_000a7ca8_tmp.f_4");
_Static_assert(offsetof(GenObj_t02_000a7ca8_tmp, f_8) == 0x8, "GenObj_t02_000a7ca8_tmp.f_8");
_Static_assert(offsetof(GenObj_t02_000a7ca8_tmp, f_c) == 0xc, "GenObj_t02_000a7ca8_tmp.f_c");
_Static_assert(offsetof(GenObj_t02_000a7ca8_tmp, f_10) == 0x10, "GenObj_t02_000a7ca8_tmp.f_10");
extern float r2_fn_00142c58(u32 value, s32 value2, s32 value3);
extern float r2_fn_00152104(float fvalue, u32 value);
extern float r2_fn_00151e54(float value, u32 value2, u32 value3);
extern float r2_fn_a_000a75d0(float *object, u32 value2, void *object3);
extern void r2_fn_000a75d0(float *, void *, void *);
extern float r2_fn_00136d80(u32 value, float *object2, u32 *object3, u32 *object4, float *object5, float *object6);
extern s32 r2_fn_003291a8(void *object);
extern GenObj_tailfin_000a5730_tmp * r2_fn_00151300(GenObj_tailfin_000a5730_tmp *value, u32 value2);
extern float r2_fn_001526f0(float value, u32 value2, u32 value3);
extern float r2_fn_00152650(float value, u32 value2, u32 value3);
extern void * r2_fn_000a66d8(s32 *object);
extern void * r2_fn_0015e4ec(u32 value);
extern void r2_fn_00363c24(float fvalue, void *object2, void *object3);
extern void r2_fn_003a9aa8(void *object, u32 *object2);
extern void r2_fn_a_00346890(void *object, void *object2, void *object3);
extern void r2_fn_002ffa04(void *object, s32 value2);
extern void r2_fn_a_003466a0(float fvalue, void *object2);
extern void r2_fn_00324dcc(void *object);
extern void r2_fn_003465e8(float fvalue, void *object2);
extern void r2_fn_00346d90(void *object, u32 value2, void *object3);
extern void r2_fn_003a9978(void *object, void *object2);
extern void r2_fn_00346ce0(u32 *object, GT_PTR32(u8) *object2, u32 *object3);
extern void r2_fn_a_00346ce0(void *, GT_PTR32(u8) *, void *);
extern void r2_fn_00331254(u32 value);
extern void r2_fn_003a9adc(void *object, u32 *object2);
extern void r2_fn_000a7798(void *object, void *object2, u32 value3_word);
extern void r2_fn_003a9950(void *object, void *object2);
extern void r2_fn_0034bc34(float fvalue, void *object2, void *object3, void *object4);
extern void r2_fn_00346a34(void *object, void *object2, void *object3);
extern void r2_fn_003a8238(u32 value, u32 value2, void *object3);
extern void r2_fn_000a81d4(void);
u32 r2_t02_000a4710(GenObj_t02_arg0_d76d96 *value, float *object2);
u32 r2_t02_000a5730(GenObj_t02_arg0_7c3ca7 *value);

typedef void (*GenCode)(void);
static __inline__ __attribute__((unused)) s32 GenSrem(s32 a, s32 b)
{
    if (b == 0) return a;
    if (b == -1) return 0;
    return a % b;
}
typedef struct GenObj_tail_arg0_d5b46f GenObj_tail_arg0_d5b46f;
typedef struct GenObj_tail_GenObjNest_000a1cc0_1 GenObj_tail_GenObjNest_000a1cc0_1;
typedef struct GenObj_tail_arg0_c89c16 GenObj_tail_arg0_c89c16;
typedef struct GenObj_tail_000a1db8_tmp2 GenObj_tail_000a1db8_tmp2;
typedef struct GenObj_tail_arg0_682b06 GenObj_tail_arg0_682b06;
typedef struct GenObj_tail_000a1e5c_tmp GenObj_tail_000a1e5c_tmp;
typedef struct GenObj_tail_arg1_28b7ff GenObj_tail_arg1_28b7ff;
typedef struct GenObj_tail_arg0_28b7ff GenObj_tail_arg0_28b7ff;
typedef struct GenObj_tail_000a1f60_tmp2 GenObj_tail_000a1f60_tmp2;
typedef struct GenObj_tail_GenObjNest_000a1f60_1 GenObj_tail_GenObjNest_000a1f60_1;
typedef struct GenObj_tail_000a21a4_tmp3 GenObj_tail_000a21a4_tmp3;
typedef struct GenObj_tail_000a21a4_tmp2 GenObj_tail_000a21a4_tmp2;
typedef struct GenObj_tail_arg0_dfce6a GenObj_tail_arg0_dfce6a;
typedef struct GenObj_tail_GenObjNest_000a227c_1 GenObj_tail_GenObjNest_000a227c_1;
typedef struct GenObj_tail_arg0_4e5683 GenObj_tail_arg0_4e5683;
typedef struct GenObj_tail_000a257c_tmp2 GenObj_tail_000a257c_tmp2;
typedef struct GenObj_tail_arg0_dfe249 GenObj_tail_arg0_dfe249;
typedef struct GenObj_tail_GenObjNest_000a26a4_1 GenObj_tail_GenObjNest_000a26a4_1;
typedef struct GenObj_tail_000a293c_ptr2 GenObj_tail_000a293c_ptr2;
typedef struct GenObj_tail_arg0_ae9c7a GenObj_tail_arg0_ae9c7a;
typedef struct GenObj_tail_000a2abc_ptr GenObj_tail_000a2abc_ptr;
typedef struct GenObj_tail_arg0_17c556 GenObj_tail_arg0_17c556;
typedef struct GenObj_tail_000a2abc_tmp GenObj_tail_000a2abc_tmp;
typedef struct GenObj_tail_GenObjNest_000a2abc_1 GenObj_tail_GenObjNest_000a2abc_1;
typedef struct GenObj_tail_arg0_0c3bd7 GenObj_tail_arg0_0c3bd7;
typedef struct GenObj_tail_GenObjNest_000a2fb4_1 GenObj_tail_GenObjNest_000a2fb4_1;
typedef struct GenObj_tail_arg0_2e0228 GenObj_tail_arg0_2e0228;
typedef struct GenObj_tail_000a30cc_tmp GenObj_tail_000a30cc_tmp;
typedef struct GenObj_tail_arg0_4b6f10 GenObj_tail_arg0_4b6f10;
typedef struct GenObj_tail_000a348c_tmp5 GenObj_tail_000a348c_tmp5;
typedef struct GenObj_tail_000a348c_ptr2 GenObj_tail_000a348c_ptr2;
typedef struct GenObj_tail_arg0_b48a97 GenObj_tail_arg0_b48a97;
typedef struct GenObj_tail_000a3628_tmp5 GenObj_tail_000a3628_tmp5;
typedef struct GenObj_tail_000a3628_ptr2 GenObj_tail_000a3628_ptr2;
typedef struct GenObj_tail_arg0_c1d1a8 GenObj_tail_arg0_c1d1a8;
typedef struct GenObj_tail_arg3_dd28f2 GenObj_tail_arg3_dd28f2;
typedef struct GenObj_tail_000a3ce8_ptr GenObj_tail_000a3ce8_ptr;
typedef struct GenObj_tail_000a3ce8_fval GenObj_tail_000a3ce8_fval;
typedef struct GenObj_tail_GenObjNest_000a3ce8_1 GenObj_tail_GenObjNest_000a3ce8_1;
typedef struct GenObj_tail_GenObjNest_000a3ce8_2 GenObj_tail_GenObjNest_000a3ce8_2;
typedef struct GenObj_tail_arg3_bbea72 GenObj_tail_arg3_bbea72;
typedef struct GenObj_tail_000a3f1c_ptr GenObj_tail_000a3f1c_ptr;
typedef struct GenObj_tail_000a3f1c_fval GenObj_tail_000a3f1c_fval;
typedef struct GenObj_tail_GenObjNest_000a3f1c_1 GenObj_tail_GenObjNest_000a3f1c_1;
typedef struct GenObj_tail_GenObjNest_000a3f1c_2 GenObj_tail_GenObjNest_000a3f1c_2;
typedef struct GenFrame_000a2abc GenFrame_000a2abc;
typedef struct GenTailObj_000a2de4 GenTailObj_000a2de4;
typedef struct GenTailObj_000a2f74 GenTailObj_000a2f74;
typedef struct GenFrame_000a2fb4 GenFrame_000a2fb4;
typedef struct GenTailObj_000a3308 GenTailObj_000a3308;
typedef struct GenFrame_000a3ce8 GenFrame_000a3ce8;
typedef struct GenFrame_000a3f1c GenFrame_000a3f1c;
struct GenFrame_000a2abc {
    s32 f_1a0[96];
} __attribute__((aligned(16)));
_Static_assert(offsetof(GenFrame_000a2abc, f_1a0) == 0x0, "GenFrame_000a2abc.f_1a0");
struct GenTailObj_000a2de4 {
    u32 f_0;
};
struct GenTailObj_000a2f74 {
    u32 f_0;
};
struct GenFrame_000a2fb4 {
    u8 f_30[4];
    float f_2c[3];
};
_Static_assert(offsetof(GenFrame_000a2fb4, f_30) == 0x0, "GenFrame_000a2fb4.f_30");
_Static_assert(offsetof(GenFrame_000a2fb4, f_2c) == 0x4, "GenFrame_000a2fb4.f_2c");
struct GenTailObj_000a3308 {
    u32 f_0;
};
struct GenFrame_000a3ce8 {
    u64 f_e8;
    u64 f_e0;
    u64 f_d8;
    u64 f_d0;
    u64 f_c8;
    u8 f_c0[12];
    u8 f_b4[12];
    u8 f_a8[12];
    u8 f_9c[12];
    float f_90;
    float f_8c;
    float f_88;
    float f_84;
    u8 f_80[12];
    float f_74;
    u8 f_70[12];
    u32 f_64;
    u8 f_60[12];
    u32 f_54;
    u64 f_50;
};
_Static_assert(offsetof(GenFrame_000a3ce8, f_e8) == 0x0, "GenFrame_000a3ce8.f_e8");
_Static_assert(offsetof(GenFrame_000a3ce8, f_e0) == 0x8, "GenFrame_000a3ce8.f_e0");
_Static_assert(offsetof(GenFrame_000a3ce8, f_d8) == 0x10, "GenFrame_000a3ce8.f_d8");
_Static_assert(offsetof(GenFrame_000a3ce8, f_d0) == 0x18, "GenFrame_000a3ce8.f_d0");
_Static_assert(offsetof(GenFrame_000a3ce8, f_c8) == 0x20, "GenFrame_000a3ce8.f_c8");
_Static_assert(offsetof(GenFrame_000a3ce8, f_c0) == 0x28, "GenFrame_000a3ce8.f_c0");
_Static_assert(offsetof(GenFrame_000a3ce8, f_b4) == 0x34, "GenFrame_000a3ce8.f_b4");
_Static_assert(offsetof(GenFrame_000a3ce8, f_a8) == 0x40, "GenFrame_000a3ce8.f_a8");
_Static_assert(offsetof(GenFrame_000a3ce8, f_9c) == 0x4c, "GenFrame_000a3ce8.f_9c");
_Static_assert(offsetof(GenFrame_000a3ce8, f_90) == 0x58, "GenFrame_000a3ce8.f_90");
_Static_assert(offsetof(GenFrame_000a3ce8, f_8c) == 0x5c, "GenFrame_000a3ce8.f_8c");
_Static_assert(offsetof(GenFrame_000a3ce8, f_88) == 0x60, "GenFrame_000a3ce8.f_88");
_Static_assert(offsetof(GenFrame_000a3ce8, f_84) == 0x64, "GenFrame_000a3ce8.f_84");
_Static_assert(offsetof(GenFrame_000a3ce8, f_80) == 0x68, "GenFrame_000a3ce8.f_80");
_Static_assert(offsetof(GenFrame_000a3ce8, f_74) == 0x74, "GenFrame_000a3ce8.f_74");
_Static_assert(offsetof(GenFrame_000a3ce8, f_70) == 0x78, "GenFrame_000a3ce8.f_70");
_Static_assert(offsetof(GenFrame_000a3ce8, f_64) == 0x84, "GenFrame_000a3ce8.f_64");
_Static_assert(offsetof(GenFrame_000a3ce8, f_60) == 0x88, "GenFrame_000a3ce8.f_60");
_Static_assert(offsetof(GenFrame_000a3ce8, f_54) == 0x94, "GenFrame_000a3ce8.f_54");
_Static_assert(offsetof(GenFrame_000a3ce8, f_50) == 0x98, "GenFrame_000a3ce8.f_50");
struct GenFrame_000a3f1c {
    u64 f_f4;
    u64 f_ec;
    u64 f_e4;
    u64 f_dc;
    u8 f_d4[12];
    u8 f_c8[12];
    u8 f_bc[12];
    u8 f_b0[12];
    u8 f_a4[12];
    float f_98;
    float f_94;
    float f_90;
    float f_8c;
    u8 f_88[12];
    float f_7c;
    u8 f_78[12];
    u32 f_6c;
    u8 f_68[12];
    u32 f_5c;
    u8 pad_9c[8];
    u64 f_50;
} __attribute__((packed));
_Static_assert(offsetof(GenFrame_000a3f1c, f_f4) == 0x0, "GenFrame_000a3f1c.f_f4");
_Static_assert(offsetof(GenFrame_000a3f1c, f_ec) == 0x8, "GenFrame_000a3f1c.f_ec");
_Static_assert(offsetof(GenFrame_000a3f1c, f_e4) == 0x10, "GenFrame_000a3f1c.f_e4");
_Static_assert(offsetof(GenFrame_000a3f1c, f_dc) == 0x18, "GenFrame_000a3f1c.f_dc");
_Static_assert(offsetof(GenFrame_000a3f1c, f_d4) == 0x20, "GenFrame_000a3f1c.f_d4");
_Static_assert(offsetof(GenFrame_000a3f1c, f_c8) == 0x2c, "GenFrame_000a3f1c.f_c8");
_Static_assert(offsetof(GenFrame_000a3f1c, f_bc) == 0x38, "GenFrame_000a3f1c.f_bc");
_Static_assert(offsetof(GenFrame_000a3f1c, f_b0) == 0x44, "GenFrame_000a3f1c.f_b0");
_Static_assert(offsetof(GenFrame_000a3f1c, f_a4) == 0x50, "GenFrame_000a3f1c.f_a4");
_Static_assert(offsetof(GenFrame_000a3f1c, f_98) == 0x5c, "GenFrame_000a3f1c.f_98");
_Static_assert(offsetof(GenFrame_000a3f1c, f_94) == 0x60, "GenFrame_000a3f1c.f_94");
_Static_assert(offsetof(GenFrame_000a3f1c, f_90) == 0x64, "GenFrame_000a3f1c.f_90");
_Static_assert(offsetof(GenFrame_000a3f1c, f_8c) == 0x68, "GenFrame_000a3f1c.f_8c");
_Static_assert(offsetof(GenFrame_000a3f1c, f_88) == 0x6c, "GenFrame_000a3f1c.f_88");
_Static_assert(offsetof(GenFrame_000a3f1c, f_7c) == 0x78, "GenFrame_000a3f1c.f_7c");
_Static_assert(offsetof(GenFrame_000a3f1c, f_78) == 0x7c, "GenFrame_000a3f1c.f_78");
_Static_assert(offsetof(GenFrame_000a3f1c, f_6c) == 0x88, "GenFrame_000a3f1c.f_6c");
_Static_assert(offsetof(GenFrame_000a3f1c, f_68) == 0x8c, "GenFrame_000a3f1c.f_68");
_Static_assert(offsetof(GenFrame_000a3f1c, f_5c) == 0x98, "GenFrame_000a3f1c.f_5c");
_Static_assert(offsetof(GenFrame_000a3f1c, f_50) == 0xa4, "GenFrame_000a3f1c.f_50");
struct GenObj_tail_arg0_d5b46f {
    GT_PTR32(GenObj_tail_GenObjNest_000a1cc0_1) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tail_arg0_d5b46f, f_0) == 0x0, "GenObj_tail_arg0_d5b46f.f_0");
#endif
struct GenObj_tail_GenObjNest_000a1cc0_1 {
    u8 pad_0[1224];
    s32 f_4c8;
};
_Static_assert(offsetof(GenObj_tail_GenObjNest_000a1cc0_1, f_4c8) == 0x4c8, "GenObj_tail_GenObjNest_000a1cc0_1.f_4c8");
struct GenObj_tail_arg0_c89c16 {
    union __attribute__((packed)) {
        s32 f_0;
        u32 f_0_u32;
        GT_PTR32(void) f_0_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tail_arg0_c89c16, f_0) == 0x0, "GenObj_tail_arg0_c89c16.f_0");
#endif
struct GenObj_tail_000a1db8_tmp2 {
    u8 pad_0[1216];
    u32 f_4c0;
};
_Static_assert(offsetof(GenObj_tail_000a1db8_tmp2, f_4c0) == 0x4c0, "GenObj_tail_000a1db8_tmp2.f_4c0");
struct GenObj_tail_arg0_682b06 {
    union __attribute__((packed)) {
        s32 f_0;
        GT_PTR32(void) f_0_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tail_arg0_682b06, f_0) == 0x0, "GenObj_tail_arg0_682b06.f_0");
#endif
struct GenObj_tail_000a1e5c_tmp {
    u8 pad_0[1216];
    u32 f_4c0;
};
_Static_assert(offsetof(GenObj_tail_000a1e5c_tmp, f_4c0) == 0x4c0, "GenObj_tail_000a1e5c_tmp.f_4c0");
struct GenObj_tail_arg1_28b7ff {
    GT_PTR32(GenObj_tail_000a1f60_tmp2) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tail_arg1_28b7ff, f_0) == 0x0, "GenObj_tail_arg1_28b7ff.f_0");
#endif
struct GenObj_tail_arg0_28b7ff {
    GT_PTR32(GenObj_tail_000a1f60_tmp2) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tail_arg0_28b7ff, f_0) == 0x0, "GenObj_tail_arg0_28b7ff.f_0");
#endif
struct __attribute__((packed)) GenObj_tail_000a1f60_tmp2 {
    u8 pad_0[12];
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
    u32 f_1c;
    u32 f_20;
    u32 f_24;
    u32 f_28;
    union __attribute__((packed)) {
        union {
            u32 f_2c;
            u8 f_2c_u8;
        };
        struct { u8 pad_alias_2d_f_2d[1]; union { u32 f_2d; u8 f_2d_u8; }; } __attribute__((packed));
        struct { u8 pad_alias_2e_f_2e[2]; union { u32 f_2e; u8 f_2e_u8; }; } __attribute__((packed));
        struct { u8 pad_alias_30_f_30[4]; u32 f_30; } __attribute__((packed));
    };
};
_Static_assert(offsetof(GenObj_tail_000a1f60_tmp2, f_c) == 0xc, "GenObj_tail_000a1f60_tmp2.f_c");
_Static_assert(offsetof(GenObj_tail_000a1f60_tmp2, f_10) == 0x10, "GenObj_tail_000a1f60_tmp2.f_10");
_Static_assert(offsetof(GenObj_tail_000a1f60_tmp2, f_14) == 0x14, "GenObj_tail_000a1f60_tmp2.f_14");
_Static_assert(offsetof(GenObj_tail_000a1f60_tmp2, f_18) == 0x18, "GenObj_tail_000a1f60_tmp2.f_18");
_Static_assert(offsetof(GenObj_tail_000a1f60_tmp2, f_1c) == 0x1c, "GenObj_tail_000a1f60_tmp2.f_1c");
_Static_assert(offsetof(GenObj_tail_000a1f60_tmp2, f_20) == 0x20, "GenObj_tail_000a1f60_tmp2.f_20");
_Static_assert(offsetof(GenObj_tail_000a1f60_tmp2, f_24) == 0x24, "GenObj_tail_000a1f60_tmp2.f_24");
_Static_assert(offsetof(GenObj_tail_000a1f60_tmp2, f_28) == 0x28, "GenObj_tail_000a1f60_tmp2.f_28");
_Static_assert(offsetof(GenObj_tail_000a1f60_tmp2, f_2c) == 0x2c, "GenObj_tail_000a1f60_tmp2.f_2c");
_Static_assert(offsetof(GenObj_tail_000a1f60_tmp2, f_2d) == 0x2d, "GenObj_tail_000a1f60_tmp2.f_2d");
_Static_assert(offsetof(GenObj_tail_000a1f60_tmp2, f_2e) == 0x2e, "GenObj_tail_000a1f60_tmp2.f_2e");
_Static_assert(offsetof(GenObj_tail_000a1f60_tmp2, f_30) == 0x30, "GenObj_tail_000a1f60_tmp2.f_30");
struct GenObj_tail_GenObjNest_000a1f60_1 {
    u8 pad_0[44];
    u8 f_2c;
    u8 f_2d;
    u8 f_2e;
    u8 pad_2f[1];
    u32 f_30;
};
_Static_assert(offsetof(GenObj_tail_GenObjNest_000a1f60_1, f_2c) == 0x2c, "GenObj_tail_GenObjNest_000a1f60_1.f_2c");
_Static_assert(offsetof(GenObj_tail_GenObjNest_000a1f60_1, f_2d) == 0x2d, "GenObj_tail_GenObjNest_000a1f60_1.f_2d");
_Static_assert(offsetof(GenObj_tail_GenObjNest_000a1f60_1, f_2e) == 0x2e, "GenObj_tail_GenObjNest_000a1f60_1.f_2e");
_Static_assert(offsetof(GenObj_tail_GenObjNest_000a1f60_1, f_30) == 0x30, "GenObj_tail_GenObjNest_000a1f60_1.f_30");
struct GenObj_tail_000a21a4_tmp3 {
    u8 pad_0[8];
    s8 f_8;
    u8 pad_9[1215];
    union __attribute__((packed)) {
        GT_PTR32(GenObj_tail_000a21a4_tmp2) f_4c8;
        GT_PTR32(void) f_4c8_ptr1;
    };
    s8 f_4cc;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tail_000a21a4_tmp3, f_8) == 0x8, "GenObj_tail_000a21a4_tmp3.f_8");
_Static_assert(offsetof(GenObj_tail_000a21a4_tmp3, f_4c8) == 0x4c8, "GenObj_tail_000a21a4_tmp3.f_4c8");
_Static_assert(offsetof(GenObj_tail_000a21a4_tmp3, f_4cc) == 0x4cc, "GenObj_tail_000a21a4_tmp3.f_4cc");
#endif
struct GenObj_tail_000a21a4_tmp2 {
    u8 pad_0[7340];
    union __attribute__((packed)) {
        GT_PTR32(void) f_1cac;
        GT_PTR32(void) f_1cac_ptr1;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tail_000a21a4_tmp2, f_1cac) == 0x1cac, "GenObj_tail_000a21a4_tmp2.f_1cac");
#endif
struct GenObj_tail_arg0_dfce6a {
    GT_PTR32(GenObj_tail_GenObjNest_000a227c_1) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tail_arg0_dfce6a, f_0) == 0x0, "GenObj_tail_arg0_dfce6a.f_0");
#endif
struct GenObj_tail_GenObjNest_000a227c_1 {
    u8 pad_0[1228];
    union __attribute__((packed)) {
        s8 f_4cc;
        u8 f_4cc_u8;
    };
};
_Static_assert(offsetof(GenObj_tail_GenObjNest_000a227c_1, f_4cc) == 0x4cc, "GenObj_tail_GenObjNest_000a227c_1.f_4cc");
struct GenObj_tail_arg0_4e5683 {
    GT_PTR32(GenObj_tail_000a257c_tmp2) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tail_arg0_4e5683, f_0) == 0x0, "GenObj_tail_arg0_4e5683.f_0");
#endif
struct GenObj_tail_000a257c_tmp2 {
    u8 pad_0[8];
    s8 f_8;
    u8 pad_9[1211];
    union __attribute__((packed)) {
        GT_PTR32(u32) f_4c4;
        GT_PTR32(void) f_4c4_ptr1;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tail_000a257c_tmp2, f_8) == 0x8, "GenObj_tail_000a257c_tmp2.f_8");
_Static_assert(offsetof(GenObj_tail_000a257c_tmp2, f_4c4) == 0x4c4, "GenObj_tail_000a257c_tmp2.f_4c4");
#endif
struct GenObj_tail_arg0_dfe249 {
    GT_PTR32(GenObj_tail_GenObjNest_000a26a4_1) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tail_arg0_dfe249, f_0) == 0x0, "GenObj_tail_arg0_dfe249.f_0");
#endif
struct GenObj_tail_GenObjNest_000a26a4_1 {
    u8 pad_0[1216];
    u32 f_4c0;
};
_Static_assert(offsetof(GenObj_tail_GenObjNest_000a26a4_1, f_4c0) == 0x4c0, "GenObj_tail_GenObjNest_000a26a4_1.f_4c0");
struct GenObj_tail_000a293c_ptr2 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
};
_Static_assert(offsetof(GenObj_tail_000a293c_ptr2, f_0) == 0x0, "GenObj_tail_000a293c_ptr2.f_0");
_Static_assert(offsetof(GenObj_tail_000a293c_ptr2, f_4) == 0x4, "GenObj_tail_000a293c_ptr2.f_4");
_Static_assert(offsetof(GenObj_tail_000a293c_ptr2, f_8) == 0x8, "GenObj_tail_000a293c_ptr2.f_8");
_Static_assert(offsetof(GenObj_tail_000a293c_ptr2, f_c) == 0xc, "GenObj_tail_000a293c_ptr2.f_c");
struct GenObj_tail_arg0_ae9c7a {
    u8 pad_0[4];
    u32 f_4;
    s8 f_8;
    u8 pad_9[3];
    u32 f_c;
    u32 f_10;
};
_Static_assert(offsetof(GenObj_tail_arg0_ae9c7a, f_4) == 0x4, "GenObj_tail_arg0_ae9c7a.f_4");
_Static_assert(offsetof(GenObj_tail_arg0_ae9c7a, f_8) == 0x8, "GenObj_tail_arg0_ae9c7a.f_8");
_Static_assert(offsetof(GenObj_tail_arg0_ae9c7a, f_c) == 0xc, "GenObj_tail_arg0_ae9c7a.f_c");
_Static_assert(offsetof(GenObj_tail_arg0_ae9c7a, f_10) == 0x10, "GenObj_tail_arg0_ae9c7a.f_10");
struct GenObj_tail_000a2abc_ptr {
    s32 f_0;
    union __attribute__((packed)) {
        GT_PTR32(GenObj_tail_000a2abc_tmp) f_4;
        GT_PTR32(GenObj_tail_000a2abc_tmp) f_4_ptr1;
    };
    s32 f_8;
    s32 f_c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tail_000a2abc_ptr, f_0) == 0x0, "GenObj_tail_000a2abc_ptr.f_0");
_Static_assert(offsetof(GenObj_tail_000a2abc_ptr, f_4) == 0x4, "GenObj_tail_000a2abc_ptr.f_4");
_Static_assert(offsetof(GenObj_tail_000a2abc_ptr, f_8) == 0x8, "GenObj_tail_000a2abc_ptr.f_8");
_Static_assert(offsetof(GenObj_tail_000a2abc_ptr, f_c) == 0xc, "GenObj_tail_000a2abc_ptr.f_c");
#endif
struct GenObj_tail_arg0_17c556 {
    GT_PTR32(GenObj_tail_000a2abc_tmp) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tail_arg0_17c556, f_0) == 0x0, "GenObj_tail_arg0_17c556.f_0");
#endif
struct GenObj_tail_000a2abc_tmp {
    u8 pad_0[4];
    u32 f_4;
    union __attribute__((packed)) {
        s8 f_8;
        u32 f_8_u32;
    };
};
_Static_assert(offsetof(GenObj_tail_000a2abc_tmp, f_4) == 0x4, "GenObj_tail_000a2abc_tmp.f_4");
_Static_assert(offsetof(GenObj_tail_000a2abc_tmp, f_8) == 0x8, "GenObj_tail_000a2abc_tmp.f_8");
struct GenObj_tail_GenObjNest_000a2abc_1 {
    u8 pad_0[8];
    s8 f_8;
};
_Static_assert(offsetof(GenObj_tail_GenObjNest_000a2abc_1, f_8) == 0x8, "GenObj_tail_GenObjNest_000a2abc_1.f_8");
struct GenObj_tail_arg0_0c3bd7 {
    GT_PTR32(GenObj_tail_GenObjNest_000a2fb4_1) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tail_arg0_0c3bd7, f_0) == 0x0, "GenObj_tail_arg0_0c3bd7.f_0");
#endif
struct GenObj_tail_GenObjNest_000a2fb4_1 {
    u8 pad_0[8];
    s8 f_8;
    u8 pad_9[1201];
    u16 f_4ba;
    u16 f_4bc;
    u16 f_4be;
};
_Static_assert(offsetof(GenObj_tail_GenObjNest_000a2fb4_1, f_8) == 0x8, "GenObj_tail_GenObjNest_000a2fb4_1.f_8");
_Static_assert(offsetof(GenObj_tail_GenObjNest_000a2fb4_1, f_4ba) == 0x4ba, "GenObj_tail_GenObjNest_000a2fb4_1.f_4ba");
_Static_assert(offsetof(GenObj_tail_GenObjNest_000a2fb4_1, f_4bc) == 0x4bc, "GenObj_tail_GenObjNest_000a2fb4_1.f_4bc");
_Static_assert(offsetof(GenObj_tail_GenObjNest_000a2fb4_1, f_4be) == 0x4be, "GenObj_tail_GenObjNest_000a2fb4_1.f_4be");
struct GenObj_tail_arg0_2e0228 {
    u8 pad_0[4];
    u32 f_4;
    u8 f_8;
    u8 f_9;
    u8 f_a;
    u8 f_b;
    u8 pad_c[32];
    u8 f_2c;
    u8 f_2d;
    u8 f_2e;
    u8 f_2f;
    u32 f_30;
    u8 pad_34[1156];
    u16 f_4b8;
    u16 f_4ba;
    u16 f_4bc;
    u16 f_4be;
};
_Static_assert(offsetof(GenObj_tail_arg0_2e0228, f_4) == 0x4, "GenObj_tail_arg0_2e0228.f_4");
_Static_assert(offsetof(GenObj_tail_arg0_2e0228, f_8) == 0x8, "GenObj_tail_arg0_2e0228.f_8");
_Static_assert(offsetof(GenObj_tail_arg0_2e0228, f_9) == 0x9, "GenObj_tail_arg0_2e0228.f_9");
_Static_assert(offsetof(GenObj_tail_arg0_2e0228, f_a) == 0xa, "GenObj_tail_arg0_2e0228.f_a");
_Static_assert(offsetof(GenObj_tail_arg0_2e0228, f_b) == 0xb, "GenObj_tail_arg0_2e0228.f_b");
_Static_assert(offsetof(GenObj_tail_arg0_2e0228, f_2c) == 0x2c, "GenObj_tail_arg0_2e0228.f_2c");
_Static_assert(offsetof(GenObj_tail_arg0_2e0228, f_2d) == 0x2d, "GenObj_tail_arg0_2e0228.f_2d");
_Static_assert(offsetof(GenObj_tail_arg0_2e0228, f_2e) == 0x2e, "GenObj_tail_arg0_2e0228.f_2e");
_Static_assert(offsetof(GenObj_tail_arg0_2e0228, f_2f) == 0x2f, "GenObj_tail_arg0_2e0228.f_2f");
_Static_assert(offsetof(GenObj_tail_arg0_2e0228, f_30) == 0x30, "GenObj_tail_arg0_2e0228.f_30");
_Static_assert(offsetof(GenObj_tail_arg0_2e0228, f_4b8) == 0x4b8, "GenObj_tail_arg0_2e0228.f_4b8");
_Static_assert(offsetof(GenObj_tail_arg0_2e0228, f_4ba) == 0x4ba, "GenObj_tail_arg0_2e0228.f_4ba");
_Static_assert(offsetof(GenObj_tail_arg0_2e0228, f_4bc) == 0x4bc, "GenObj_tail_arg0_2e0228.f_4bc");
_Static_assert(offsetof(GenObj_tail_arg0_2e0228, f_4be) == 0x4be, "GenObj_tail_arg0_2e0228.f_4be");
struct GenObj_tail_000a30cc_tmp {
    u8 pad_0[8];
    u32 f_8;
    u32 f_c;
};
_Static_assert(offsetof(GenObj_tail_000a30cc_tmp, f_8) == 0x8, "GenObj_tail_000a30cc_tmp.f_8");
_Static_assert(offsetof(GenObj_tail_000a30cc_tmp, f_c) == 0xc, "GenObj_tail_000a30cc_tmp.f_c");
struct GenObj_tail_arg0_4b6f10 {
    GT_PTR32(GenObj_tail_000a348c_tmp5) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tail_arg0_4b6f10, f_0) == 0x0, "GenObj_tail_arg0_4b6f10.f_0");
#endif
struct GenObj_tail_000a348c_tmp5 {
    u8 pad_0[4];
    u32 f_4;
    s8 f_8;
};
_Static_assert(offsetof(GenObj_tail_000a348c_tmp5, f_4) == 0x4, "GenObj_tail_000a348c_tmp5.f_4");
_Static_assert(offsetof(GenObj_tail_000a348c_tmp5, f_8) == 0x8, "GenObj_tail_000a348c_tmp5.f_8");
struct GenObj_tail_000a348c_ptr2 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
};
_Static_assert(offsetof(GenObj_tail_000a348c_ptr2, f_0) == 0x0, "GenObj_tail_000a348c_ptr2.f_0");
_Static_assert(offsetof(GenObj_tail_000a348c_ptr2, f_4) == 0x4, "GenObj_tail_000a348c_ptr2.f_4");
_Static_assert(offsetof(GenObj_tail_000a348c_ptr2, f_8) == 0x8, "GenObj_tail_000a348c_ptr2.f_8");
_Static_assert(offsetof(GenObj_tail_000a348c_ptr2, f_c) == 0xc, "GenObj_tail_000a348c_ptr2.f_c");
struct GenObj_tail_arg0_b48a97 {
    GT_PTR32(GenObj_tail_000a3628_tmp5) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tail_arg0_b48a97, f_0) == 0x0, "GenObj_tail_arg0_b48a97.f_0");
#endif
struct GenObj_tail_000a3628_tmp5 {
    u8 pad_0[4];
    u32 f_4;
    s8 f_8;
};
_Static_assert(offsetof(GenObj_tail_000a3628_tmp5, f_4) == 0x4, "GenObj_tail_000a3628_tmp5.f_4");
_Static_assert(offsetof(GenObj_tail_000a3628_tmp5, f_8) == 0x8, "GenObj_tail_000a3628_tmp5.f_8");
struct GenObj_tail_000a3628_ptr2 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
};
_Static_assert(offsetof(GenObj_tail_000a3628_ptr2, f_0) == 0x0, "GenObj_tail_000a3628_ptr2.f_0");
_Static_assert(offsetof(GenObj_tail_000a3628_ptr2, f_4) == 0x4, "GenObj_tail_000a3628_ptr2.f_4");
_Static_assert(offsetof(GenObj_tail_000a3628_ptr2, f_8) == 0x8, "GenObj_tail_000a3628_ptr2.f_8");
_Static_assert(offsetof(GenObj_tail_000a3628_ptr2, f_c) == 0xc, "GenObj_tail_000a3628_ptr2.f_c");
struct GenObj_tail_arg0_c1d1a8 {
    u8 pad_0[4];
    u32 f_4;
    s8 f_8;
    s8 f_9;
    s8 f_a;
    s8 f_b;
    u8 pad_c[32];
    s8 f_2c;
    s8 f_2d;
    s8 f_2e;
    s8 f_2f;
    u32 f_30;
    u8 pad_34[1156];
    u16 f_4b8;
    u16 f_4ba;
    u16 f_4bc;
    u16 f_4be;
    u8 pad_4c0[16];
    s32 f_4d0;
};
_Static_assert(offsetof(GenObj_tail_arg0_c1d1a8, f_4) == 0x4, "GenObj_tail_arg0_c1d1a8.f_4");
_Static_assert(offsetof(GenObj_tail_arg0_c1d1a8, f_8) == 0x8, "GenObj_tail_arg0_c1d1a8.f_8");
_Static_assert(offsetof(GenObj_tail_arg0_c1d1a8, f_9) == 0x9, "GenObj_tail_arg0_c1d1a8.f_9");
_Static_assert(offsetof(GenObj_tail_arg0_c1d1a8, f_a) == 0xa, "GenObj_tail_arg0_c1d1a8.f_a");
_Static_assert(offsetof(GenObj_tail_arg0_c1d1a8, f_b) == 0xb, "GenObj_tail_arg0_c1d1a8.f_b");
_Static_assert(offsetof(GenObj_tail_arg0_c1d1a8, f_2c) == 0x2c, "GenObj_tail_arg0_c1d1a8.f_2c");
_Static_assert(offsetof(GenObj_tail_arg0_c1d1a8, f_2d) == 0x2d, "GenObj_tail_arg0_c1d1a8.f_2d");
_Static_assert(offsetof(GenObj_tail_arg0_c1d1a8, f_2e) == 0x2e, "GenObj_tail_arg0_c1d1a8.f_2e");
_Static_assert(offsetof(GenObj_tail_arg0_c1d1a8, f_2f) == 0x2f, "GenObj_tail_arg0_c1d1a8.f_2f");
_Static_assert(offsetof(GenObj_tail_arg0_c1d1a8, f_30) == 0x30, "GenObj_tail_arg0_c1d1a8.f_30");
_Static_assert(offsetof(GenObj_tail_arg0_c1d1a8, f_4b8) == 0x4b8, "GenObj_tail_arg0_c1d1a8.f_4b8");
_Static_assert(offsetof(GenObj_tail_arg0_c1d1a8, f_4ba) == 0x4ba, "GenObj_tail_arg0_c1d1a8.f_4ba");
_Static_assert(offsetof(GenObj_tail_arg0_c1d1a8, f_4bc) == 0x4bc, "GenObj_tail_arg0_c1d1a8.f_4bc");
_Static_assert(offsetof(GenObj_tail_arg0_c1d1a8, f_4be) == 0x4be, "GenObj_tail_arg0_c1d1a8.f_4be");
_Static_assert(offsetof(GenObj_tail_arg0_c1d1a8, f_4d0) == 0x4d0, "GenObj_tail_arg0_c1d1a8.f_4d0");
struct GenObj_tail_arg3_dd28f2 {
    u8 pad_0[260];
    GT_PTR32(GenObj_tail_GenObjNest_000a3ce8_1) f_104;
    s32 f_108;
    s32 f_10c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tail_arg3_dd28f2, f_104) == 0x104, "GenObj_tail_arg3_dd28f2.f_104");
_Static_assert(offsetof(GenObj_tail_arg3_dd28f2, f_108) == 0x108, "GenObj_tail_arg3_dd28f2.f_108");
_Static_assert(offsetof(GenObj_tail_arg3_dd28f2, f_10c) == 0x10c, "GenObj_tail_arg3_dd28f2.f_10c");
#endif
struct GenObj_tail_000a3ce8_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tail_000a3ce8_ptr, f_0) == 0x0, "GenObj_tail_000a3ce8_ptr.f_0");
_Static_assert(offsetof(GenObj_tail_000a3ce8_ptr, f_4) == 0x4, "GenObj_tail_000a3ce8_ptr.f_4");
#endif
struct GenObj_tail_000a3ce8_fval {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
_Static_assert(offsetof(GenObj_tail_000a3ce8_fval, f_0) == 0x0, "GenObj_tail_000a3ce8_fval.f_0");
_Static_assert(offsetof(GenObj_tail_000a3ce8_fval, f_4) == 0x4, "GenObj_tail_000a3ce8_fval.f_4");
_Static_assert(offsetof(GenObj_tail_000a3ce8_fval, f_8) == 0x8, "GenObj_tail_000a3ce8_fval.f_8");
_Static_assert(offsetof(GenObj_tail_000a3ce8_fval, f_c) == 0xc, "GenObj_tail_000a3ce8_fval.f_c");
struct GenObj_tail_GenObjNest_000a3ce8_1 {
    GT_PTR32(GenObj_tail_GenObjNest_000a3ce8_2) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tail_GenObjNest_000a3ce8_1, f_0) == 0x0, "GenObj_tail_GenObjNest_000a3ce8_1.f_0");
#endif
struct GenObj_tail_GenObjNest_000a3ce8_2 {
    u8 pad_0[12];
    float f_c;
};
_Static_assert(offsetof(GenObj_tail_GenObjNest_000a3ce8_2, f_c) == 0xc, "GenObj_tail_GenObjNest_000a3ce8_2.f_c");
struct GenObj_tail_arg3_bbea72 {
    u8 pad_0[260];
    GT_PTR32(GenObj_tail_GenObjNest_000a3f1c_1) f_104;
    s32 f_108;
    s32 f_10c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tail_arg3_bbea72, f_104) == 0x104, "GenObj_tail_arg3_bbea72.f_104");
_Static_assert(offsetof(GenObj_tail_arg3_bbea72, f_108) == 0x108, "GenObj_tail_arg3_bbea72.f_108");
_Static_assert(offsetof(GenObj_tail_arg3_bbea72, f_10c) == 0x10c, "GenObj_tail_arg3_bbea72.f_10c");
#endif
struct GenObj_tail_000a3f1c_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tail_000a3f1c_ptr, f_0) == 0x0, "GenObj_tail_000a3f1c_ptr.f_0");
_Static_assert(offsetof(GenObj_tail_000a3f1c_ptr, f_4) == 0x4, "GenObj_tail_000a3f1c_ptr.f_4");
#endif
struct GenObj_tail_000a3f1c_fval {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
_Static_assert(offsetof(GenObj_tail_000a3f1c_fval, f_0) == 0x0, "GenObj_tail_000a3f1c_fval.f_0");
_Static_assert(offsetof(GenObj_tail_000a3f1c_fval, f_4) == 0x4, "GenObj_tail_000a3f1c_fval.f_4");
_Static_assert(offsetof(GenObj_tail_000a3f1c_fval, f_8) == 0x8, "GenObj_tail_000a3f1c_fval.f_8");
_Static_assert(offsetof(GenObj_tail_000a3f1c_fval, f_c) == 0xc, "GenObj_tail_000a3f1c_fval.f_c");
struct GenObj_tail_GenObjNest_000a3f1c_1 {
    GT_PTR32(GenObj_tail_GenObjNest_000a3f1c_2) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_tail_GenObjNest_000a3f1c_1, f_0) == 0x0, "GenObj_tail_GenObjNest_000a3f1c_1.f_0");
#endif
struct GenObj_tail_GenObjNest_000a3f1c_2 {
    u8 pad_0[12];
    float f_c;
};
_Static_assert(offsetof(GenObj_tail_GenObjNest_000a3f1c_2, f_c) == 0xc, "GenObj_tail_GenObjNest_000a3f1c_2.f_c");
extern void r2_fn_001542f8(void *object);
extern void r2_fn_0012e2cc(u32 *object);
extern float r2_fn_000a1ae4(void *object);
extern u32 r2_fn_00130f78(u64);
extern s32 r2_fn_0014d304(void *object, void *object2, void *object3, u8 *object4);
extern u32 r2_fn_0012eda0(void *object);
extern u32 r2_fn_000a179c(void *object, u32 value2);
extern u32 r2_fn_000a1740(void);
extern u32 r2_fn_0012ed40(void *object);
extern u32 r2_tailcallee_000a2de4_000a2c80(u32 value1, void *);
extern u32 r2_tailcallee_000a2f74_000a2dec(u32 value1, void *);
extern u32 r2_tailcallee_000a3308_000a31a4(u32 value1, void *);
extern u64 r2_fn_0012e558(u64 *object);
extern u64 r2_fn_0012f8b0(void);
extern u64 r2_fn_a_0012e558(void *object);
extern u64 r2_fn_003aa278(void *object, u32 value2);
extern u64 r2_fn_003aa264(u32 value, u32 value2);
extern u64 r2_fn_a_003aa278(void *object, void *object2);
extern u64 r2_fn_003aa250(u32 value, void *object2);
extern u64 r2_fn_0012b95c(u32 value, u32 value2, s32 value3);
extern u64 r2_fn_0012f89c(void);
extern u8 r2_fn_0012e494(void *object, void *object2);
extern u8 r2_fn_000a1f00(void *object, void *object2);
extern u8 r2_fn_0012c69c(u32 value, u32 value2);
extern u8 r2_fn_0012cebc(u32 value, u32 value2, void *object3, void *object4);
extern void * r2_fn_0035e344(s32 value);
extern void * r2_fn_003a8230(u32 value);
extern float r2_fn_00144d04(void *object, void *object2);
extern void * r2_fn_000a2608(void *object);
extern void * r2_fn_0015432c(void *object, void *object2);
extern void * r2_fn_003aa28c(void *object);
extern void r2_fn_00127f7c(s8 *object, u32 value2_word);
extern void r2_fn_a_003a8284(void *object, u32 value2, u32 value3);
extern void r2_fn_003aa330(void *object, void *object2);
extern void r2_fn_000a1a48(void *object, void *object2, void *object3);
extern void r2_fn_003aa2b0(void *object, float *object2, float *object3);
extern void r2_fn_001308d0(void *object, u32 value2, u32 value3, u32 value4);
extern void r2_fn_000a1d50(void *data);
extern void r2_fn_00140aac(u32 value, void *, void *, void *, void *, void *);
extern void r2_fn_0012b0a8(u32 *object, void *object2);
extern void r2_fn_0012e448(void *object);
extern void r2_fn_000a1cd0(void *object);
extern void r2_fn_0015d08c(void *object, void *object2);
extern void r2_fn_003aa2fc(void *object, u32 value2, void *object3);
extern void r2_fn_0012f88c(void);
extern void r2_fn_000a1e54(void *object);
extern void r2_fn_00140100(void *object, void *object2, u32 value3, s32 value4);
extern void r2_fn_000a21a4(void *object);
extern void r2_fn_0012a51c(void *object, void *object2);
extern void r2_fn_001284b8(void *object, u32 value2, u32 value3, u32 value4, u32 value5);
extern void r2_fn_000a1748(u32 value);
extern void r2_fn_003aa294(void *object, void *object2);
extern void r2_fn_003a8284(void *object, float *object2, float *object3);
extern void r2_fn_00332018(u32 *object, u32 value2, u32 value3);
extern void r2_fn_0012afb4(u32 *object);
extern void r2_fn_a_000a1d50(void *object, void *object2);
extern void r2_fn_000a1a0c(void *object);
extern void r2_fn_003aa364(void *object, void *object2);
extern void r2_fn_0013200c(void *object);

typedef struct R2TailObjA R2TailObjA;
typedef struct R2TailObjB R2TailObjB;
typedef struct R2TailObjC R2TailObjC;
typedef struct R2TailObjD R2TailObjD;
typedef struct R2TailObjE R2TailObjE;
typedef struct R2TailObjF R2TailObjF;
typedef struct R2TailObjG R2TailObjG;
typedef struct R2TailObjH R2TailObjH;
typedef struct R2TailObjI R2TailObjI;
typedef struct R2TailObjJ R2TailObjJ;
typedef struct R2TailObjK R2TailObjK;
typedef struct R2TailObjL R2TailObjL;
typedef struct R2TailObjM R2TailObjM;
typedef struct R2TailObjN R2TailObjN;
typedef struct R2TailObjO R2TailObjO;
typedef struct R2TailObjP R2TailObjP;

#define CONCAT44(hi, lo) (((u64)(hi) << 32) | (u32)(lo))
#define CONCAT11(hi, lo) ((u16)(((u16)(u8)(hi) << 8) | (u8)(lo)))
#define CONCAT12(hi, lo) ((u32)(((u32)(u8)(hi) << 16) | (u16)(lo)))
#define CONCAT13(hi, lo) ((u32)(((u32)(u8)(hi) << 24) | (u16)(lo)))
#define CONCAT21(a, b) ((u16)(((u16)(u8)((a)&0xff) << 8) | (u16)(u8)((b)&0xff)))
#define CONCAT22(a, b) ((u32)(((u32)(u16)(a) << 16) | (u16)(b)))
#define CONCAT31(a, b) ((u32)(((u32)(u8)((a)&0xff) << 24) | (u32)(b)))
static __inline__ __attribute__((unused)) u64 r2_concat44(u32 hi, u32 lo) { return ((u64)hi << 32) | lo; }
typedef struct R2LeafObj { u8 bytes[0x4000]; } R2LeafObj;
_Static_assert(sizeof(R2LeafObj) == 0x4000, "R2LeafObj size");
typedef struct R2B03ObjA R2B03ObjA;
typedef struct R2B03ObjB R2B03ObjB;
typedef struct R2B03ObjC R2B03ObjC;
typedef struct R2B03ObjD R2B03ObjD;
typedef struct R2B03ObjE R2B03ObjE;
typedef struct R2B03ObjF R2B03ObjF;
typedef struct R2B03ObjG R2B03ObjG;
typedef struct R2B03ObjH R2B03ObjH;
typedef struct R2B03ObjI R2B03ObjI;
/* R2B03ObjA: guest object layout at 0xa5524; 4 access sites */
typedef struct __attribute__((packed)) R2B03ObjA {
    u32 u32_0; /* +0x0 */
    u8 pad_4[0x4];
    s32 s32_8; /* +0x8 */
    s32 s32_c; /* +0xc */
    u8 pad_10[0x4];
    u32 u32_14; /* +0x14 */
    u8 pad_18[0x6a8];
    u32 u32_6c0; /* +0x6c0 */
    u32 u32_6c4; /* +0x6c4 */
} R2B03ObjA;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2B03ObjA, u32_0) == 0x0, "R2B03ObjA.u32_0 offset");
_Static_assert(offsetof(R2B03ObjA, s32_8) == 0x8, "R2B03ObjA.s32_8 offset");
_Static_assert(offsetof(R2B03ObjA, s32_c) == 0xc, "R2B03ObjA.s32_c offset");
_Static_assert(offsetof(R2B03ObjA, u32_14) == 0x14, "R2B03ObjA.u32_14 offset");
_Static_assert(offsetof(R2B03ObjA, u32_6c0) == 0x6c0, "R2B03ObjA.u32_6c0 offset");
_Static_assert(offsetof(R2B03ObjA, u32_6c4) == 0x6c4, "R2B03ObjA.u32_6c4 offset");
_Static_assert(sizeof(R2B03ObjA) == 0x6c8, "R2B03ObjA size");
#endif
/* R2B03ObjB: guest object layout at 0xab2e0; 3 access sites */
typedef struct __attribute__((packed)) R2B03ObjB {
    u32 u32_0; /* +0x0 */
    u8 pad_4[0x4];
    u32 u32_8; /* +0x8 */
    u32 u32_c; /* +0xc */
    u32 u32_10; /* +0x10 */
} R2B03ObjB;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2B03ObjB, u32_0) == 0x0, "R2B03ObjB.u32_0 offset");
_Static_assert(offsetof(R2B03ObjB, u32_8) == 0x8, "R2B03ObjB.u32_8 offset");
_Static_assert(offsetof(R2B03ObjB, u32_c) == 0xc, "R2B03ObjB.u32_c offset");
_Static_assert(offsetof(R2B03ObjB, u32_10) == 0x10, "R2B03ObjB.u32_10 offset");
_Static_assert(sizeof(R2B03ObjB) == 0x14, "R2B03ObjB size");
#endif
/* R2B03ObjC: guest object layout at 0xc74fc; 1 access sites */
typedef struct __attribute__((packed)) R2B03ObjC {
    u8 pad_0[0x60c];
    u32 u32_60c; /* +0x60c */
} R2B03ObjC;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2B03ObjC, u32_60c) == 0x60c, "R2B03ObjC.u32_60c offset");
_Static_assert(sizeof(R2B03ObjC) == 0x610, "R2B03ObjC size");
#endif
/* R2B03ObjD: guest object layout at 0xc962c; 1 access sites */
typedef struct __attribute__((packed)) R2B03ObjD {
    u8 pad_0[0x2c];
    s32 s32_2c; /* +0x2c */
    u8 pad_30[0x5ac];
    u32 u32_5dc; /* +0x5dc */
    u8 pad_5e0[0x30];
    u32 u32_610; /* +0x610 */
    u32 u32_614; /* +0x614 */
    u8 pad_618[0x1d];
    u8 u8_635; /* +0x635 */
    u8 pad_636[0x51a];
    u32 u32_b50; /* +0xb50 */
    u32 u32_b54; /* +0xb54 */
    u32 u32_b58; /* +0xb58 */
} R2B03ObjD;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2B03ObjD, s32_2c) == 0x2c, "R2B03ObjD.s32_2c offset");
_Static_assert(offsetof(R2B03ObjD, u32_5dc) == 0x5dc, "R2B03ObjD.u32_5dc offset");
_Static_assert(offsetof(R2B03ObjD, u32_610) == 0x610, "R2B03ObjD.u32_610 offset");
_Static_assert(offsetof(R2B03ObjD, u32_614) == 0x614, "R2B03ObjD.u32_614 offset");
_Static_assert(offsetof(R2B03ObjD, u8_635) == 0x635, "R2B03ObjD.u8_635 offset");
_Static_assert(offsetof(R2B03ObjD, u32_b50) == 0xb50, "R2B03ObjD.u32_b50 offset");
_Static_assert(offsetof(R2B03ObjD, u32_b54) == 0xb54, "R2B03ObjD.u32_b54 offset");
_Static_assert(offsetof(R2B03ObjD, u32_b58) == 0xb58, "R2B03ObjD.u32_b58 offset");
_Static_assert(sizeof(R2B03ObjD) == 0xb5c, "R2B03ObjD size");
#endif
/* R2B03ObjE: guest object layout at 0xcba54; 1 access sites */
typedef struct __attribute__((packed)) R2B03ObjE {
    u8 pad_0[0x9c];
    s32 s32_9c; /* +0x9c */
    u8 pad_a0[0x10];
    u32 u32_b0; /* +0xb0 */
    u8 pad_b4[0x78];
    s32 s32_12c; /* +0x12c */
} R2B03ObjE;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2B03ObjE, s32_9c) == 0x9c, "R2B03ObjE.s32_9c offset");
_Static_assert(offsetof(R2B03ObjE, u32_b0) == 0xb0, "R2B03ObjE.u32_b0 offset");
_Static_assert(offsetof(R2B03ObjE, s32_12c) == 0x12c, "R2B03ObjE.s32_12c offset");
_Static_assert(sizeof(R2B03ObjE) == 0x130, "R2B03ObjE size");
#endif
/* R2B03ObjF: guest object layout at 0xcc97c; 1 access sites */
typedef struct __attribute__((packed)) R2B03ObjF {
    u8 pad_0[0x70];
    u32 u32_70; /* +0x70 */
    u8 pad_74[0x4];
    u32 u32_78; /* +0x78 */
} R2B03ObjF;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2B03ObjF, u32_70) == 0x70, "R2B03ObjF.u32_70 offset");
_Static_assert(offsetof(R2B03ObjF, u32_78) == 0x78, "R2B03ObjF.u32_78 offset");
_Static_assert(sizeof(R2B03ObjF) == 0x7c, "R2B03ObjF size");
#endif
/* R2B03ObjG: guest object layout at 0xcdfbc; 2 access sites */
typedef struct __attribute__((packed)) R2B03ObjG {
    union {
    };
} R2B03ObjG;
#if __SIZEOF_POINTER__ == 4
#endif
/* R2B03ObjH: guest object layout at 0xd34dc; 9 access sites */
typedef struct __attribute__((packed)) R2B03ObjH {
    u8 pad_0[0x5];
    u8 u8_5; /* +0x5 */
    u8 pad_6[0x16];
    s32 s32_1c; /* +0x1c */
    u8 pad_20[0x4];
    s32 s32_24; /* +0x24 */
    u8 pad_28[0x2bc];
    u32 u32_2e4; /* +0x2e4 */
    u8 pad_2e8[0x358];
    u32 u32_640; /* +0x640 */
} R2B03ObjH;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2B03ObjH, u8_5) == 0x5, "R2B03ObjH.u8_5 offset");
_Static_assert(offsetof(R2B03ObjH, s32_1c) == 0x1c, "R2B03ObjH.s32_1c offset");
_Static_assert(offsetof(R2B03ObjH, s32_24) == 0x24, "R2B03ObjH.s32_24 offset");
_Static_assert(offsetof(R2B03ObjH, u32_2e4) == 0x2e4, "R2B03ObjH.u32_2e4 offset");
_Static_assert(offsetof(R2B03ObjH, u32_640) == 0x640, "R2B03ObjH.u32_640 offset");
_Static_assert(sizeof(R2B03ObjH) == 0x644, "R2B03ObjH size");
#endif
/* R2B03ObjI: guest object layout at 0xd64dc; 3 access sites */
typedef struct __attribute__((packed)) R2B03ObjI {
    u8 pad_0[0xc0];
    s32 s32_c0; /* +0xc0 */
    u8 pad_c4[0x508];
    u32 u32_5cc; /* +0x5cc */
} R2B03ObjI;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2B03ObjI, s32_c0) == 0xc0, "R2B03ObjI.s32_c0 offset");
_Static_assert(offsetof(R2B03ObjI, u32_5cc) == 0x5cc, "R2B03ObjI.u32_5cc offset");
_Static_assert(sizeof(R2B03ObjI) == 0x5d0, "R2B03ObjI size");
#endif


#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wstrict-prototypes"
extern u32 r2_ext_000013c8(void);
extern u32 r2_ext_00093014(void *p_0);
extern u32 r2_ext_000a1740(void);
extern u32 r2_ext_000a1748(void *p_0);
extern u32 r2_ext_000a179c(void *p_0);
extern u32 r2_ext_000a195c(void *p_0);
extern u32 r2_ext_000a1984(u32 v_0);
extern u32 r2_ext_000a1a0c(void);
extern u32 r2_ext_000a1a48(void *p_0, void *p_1, void *p_2);
extern u32 r2_ext_000a1ae4(void *p_0);
extern u32 r2_ext_000a1cd0(void *p_0);
extern u32 r2_ext_000a1d50(void *p_0);
extern u32 r2_ext_000a1e54(void *p_0);
extern u32 r2_ext_000a1f00(u32, u32);
extern u32 r2_ext_000a21a4(void *p_0);
extern R2TailObjA * r2_ext_000a2608(void *);
extern u32 r2_ext_000a2c54(u32 v_0);
extern u32 r2_ext_000a2c70(void);
extern u32 r2_ext_000a30cc(void *);
extern u32 r2_ext_000a36f8(u32 v_0, u32 v_1);
extern R2TailObjB * r2_ext_000a5a0c(void *);
extern R2TailObjA * r2_ext_000a66d8(u32 v_0);
extern u32 r2_ext_000a745c(u32 v_0);
extern u32 r2_ext_000a75d0(void *p_0, u32 v_1, u32 v_2);
extern u32 r2_ext_000a7798(u32 v_0, u32 v_1, u32 v_2);
extern u32 r2_ext_000a81d4(void *, void *);
extern void r2_ext_000a976c(u32 v_0);
extern u32 r2_ext_000a99b8(u32 v_0);
extern u32 r2_ext_000aafd4(void *p_0, void *p_1);
extern u32 r2_ext_000ab3c8(u32 v_0, u32 v_1);
extern u32 r2_ext_000abaf0(void *p_0);
extern u32 r2_ext_000abb14(void *p_0);
extern u32 r2_ext_000ad6a4(u32 v_0);
extern u32 r2_ext_000ad6d4(u32 v_0);
extern u32 r2_ext_000ad888(u32 v_0);
extern u32 r2_ext_000ada0c(void *p_0);
extern u32 r2_ext_000ae9fc(void *p_0, u32 v_1);
extern u32 r2_ext_000aedb0(u32 v_0);
extern u32 r2_ext_000afd38(void *p_0, void *p_1);
extern u32 r2_ext_000afde8(void *p_0, void *p_1);
extern u32 r2_ext_000b0178(void *p_0, void *p_1);
extern u32 r2_ext_000b05bc(u32 v_0);
extern u32 r2_ext_000b0740(u32 v_0);
extern u32 r2_ext_000b076c(u32 v_0, u32 v_1);
extern u32 r2_ext_000b0f3c(u32 v_0, u32 v_1);
extern u32 r2_ext_000b1534(void *, void *);
extern u32 r2_ext_000b1670(float, void *, void *);
extern u32 r2_ext_000b1d30(u32 v_0);
extern u32 r2_ext_000b1d38(void *p_0, u32 v_1);
extern u32 r2_ext_000b1e24(void *p_0);
extern void r2_ext_000b1ed4(float a, float b, void *param_3, void *param_4);
extern u32 r2_ext_000b2600(u32 v_0, void *p_1);
extern u32 r2_ext_000b2698(u32 v_0, void *p_1);
extern u32 r2_ext_000b26e8(u32 v_0, void *p_1);
extern void r2_ext_000b2758(float *matrix, float *v);
extern u32 r2_ext_000b27dc(void *p_0, void *p_1, void *p_2);
extern u32 r2_ext_000b2a3c(void *p_0, void *p_1);
extern u32 r2_ext_000b2f80(void *, s32, void *);
extern void r2_ext_000b35d0(u32 v_0, u32 v_1);
extern u32 r2_ext_000b3f74(void *p_0, u32 v_1, u32 v_2);
extern u32 r2_ext_000b6424(void *p_0, void *p_1, u32 v_2);
extern u32 r2_ext_000b6e08(void *p_0, void *p_1, u32 v_2, u32 v_3);
extern u32 r2_ext_000b73f8(u32 v_0, void *p_1);
extern u32 r2_ext_000b744c(void *p_0, u32 v_1, void *p_2, u32 v_3, u32 v_4);
extern float r2_ext_000b74b8(float value, s32 a, s32 b, s32 c);
extern void r2_ext_000b757c(void *object);
extern u32 r2_ext_000b75a0(u32 v_0);
extern u32 r2_ext_000b7a00(u32 v_0, void *p_1);
extern u32 r2_ext_000b7b98(u32 v_0);
extern u32 r2_ext_000b7c40(u32 v_0);
extern u32 r2_ext_000b7c70(u32 v_0, u32 v_1);
extern u32 r2_ext_000b7db8(void *p_0);
extern u32 r2_ext_000b8000(float, void *);
extern u32 r2_ext_000b89a8(u32 v_0);
extern u32 r2_ext_000b8a5c(void *);
extern u32 r2_ext_000b8a94(u32 v_0);
extern float r2_ext_000b8b80(float value, void *a, void *b);
extern u32 r2_ext_000b8c9c(u32 v_0);
extern u32 r2_ext_000b90c4(u32 v_0);
extern float r2_ext_000b923c(float, void *);
extern float r2_ext_000b9288(float a, float b, s32 c, void *d, s32 e, s32 f, u32 g);
extern float r2_ext_000b9a50(float, void *, u32, u32, void *);
extern float r2_ext_000b9ee0(void *p_0, u32 v_1);
extern u32 r2_ext_000ba160(u32 v_0);
extern float r2_ext_000bac3c(void *p_0, u32 v_1);
extern void r2_ext_000bb82c(void *p_0);
extern u32 r2_ext_000bb978(u32 v_0, u32 v_1, void *p_2);
extern u32 r2_ext_000bbe70(u32 v_0, void *p_1);
extern u32 r2_ext_000bc66c(u32 v_0);
extern u32 r2_ext_000be2c8(void *p_0);
extern u32 r2_ext_000bea9c(u32 v_0);
extern u32 r2_ext_000bee20(u32 v_0);
extern u32 r2_ext_000bf6e4(void *p_0);
extern u32 r2_ext_000bf7c0(u32 v_0);
extern float r2_ext_000bf808(void *, void *);
extern u32 r2_ext_000bf858(u32 v_0, u32 v_1);
extern u32 r2_ext_000bf8ac(u32 v_0, u32 v_1, u32 v_2);
extern u32 r2_ext_000bfd5c(u32 v_0, u32 v_1, u32 v_2, u32 v_3, u32 v_4);
extern u32 r2_ext_000c01ac(u32 v_0, u32 v_1, u32 v_2, u32 v_3, u32 v_4);
extern u32 r2_ext_000c0754(u32 v_0, u32 v_1);
extern u32 r2_ext_000c09f0(void);
extern u32 r2_ext_000c09fc(void *);
extern u32 r2_ext_000c0a08(void *p_0);
extern float r2_ext_000c0a40(u32 v_0);
extern float r2_ext_000c0a90(u32 v_0);
extern float r2_ext_000c0ae0(void *);
extern void r2_ext_000c0ba4(void *p_0, u32 v_1);
extern void r2_ext_000c0d28(void *p_0);
extern u32 r2_ext_000c1088(u32, void *, u32);
extern void r2_ext_000c10b8(void *p_0, u32 v_1, u32 v_2);
extern u32 r2_ext_000c10c4(void *, s32);
extern u32 r2_ext_000c12a0(void *p_0);
extern u32 r2_ext_000c1324(void *p_0, u32 v_1);
extern u32 r2_ext_000c141c(void *, s32);
extern u32 r2_ext_000c147c(void *, s32);
extern u32 r2_ext_000c1494(u32 v_0, u32 v_1);
extern u32 r2_ext_000c157c(u32 v_0, u32 v_1, u32 v_2);
extern u32 r2_ext_000c15a0(u32 v_0, u32 v_1, u32 v_2);
extern u32 r2_ext_000c1bf0(u32 v_0, void *p_1, void *p_2, void *p_3);
extern u32 r2_ext_000c3920(void *p_0, void *p_1);
extern u32 r2_ext_000c3948(void *p_0, void *p_1, u32 v_2);
extern u32 r2_ext_000c3d50(float, void *, u32);
extern u32 r2_ext_000c4070(void *p_0, void *p_1);
extern u32 r2_ext_000c4130(void *p_0, u32 v_1);
extern void r2_ext_000c45e4(float value, void *a, void *b, u32 c_word);
extern void r2_ext_000c4ae8(float a, float b, void *c);
extern void r2_ext_000c5088(float value, void *a);
extern u32 r2_ext_000c53c4(u32 v_0, u32 v_1);
extern u32 r2_ext_000c58f0(void *p_0, void *p_1);
extern u32 r2_ext_000c5918(u32 v_0, u32 v_1, u32 v_2, u32 v_3);
extern u32 r2_ext_000c5c08(u32 v_0, u32 v_1);
extern u32 r2_ext_000c6740(float, void *, void *, u32);
extern u32 r2_ext_000c6b30(u32 v_0);
extern u32 r2_ext_000c6c4c(float, void *, s32, s32);
extern u32 r2_ext_000c71cc(u32 v_0);
extern u32 r2_ext_000c734c(u32 v_0, u32 v_1);
extern u32 r2_ext_000c7360(u32 index);
extern u32 r2_ext_000c73a4(u32 v_0);
extern u32 r2_ext_000c7430(u32 v_0, u32 v_1);
extern u32 r2_ext_000c753c(void *p_0);
extern u32 r2_ext_000c7910(u32 v_0, void *p_1, void *p_2);
extern u32 r2_ext_000c79b0(u32 v_0, u32 v_1);
extern void r2_ext_000c7bc8(u32 v_0);
extern u32 r2_ext_000c7fd4(void);
extern u32 r2_ext_000c8058(u32 v_0, void *p_1, u32 v_2);
extern u32 r2_ext_000c8114(u32 v_0, u32 v_1, u32 v_2, u32 v_3);
extern void r2_ext_000c92fc(u32 v_0, u32 v_1);
extern u32 r2_ext_000c95dc(u32 v_0);
extern void r2_ext_000c962c(u32 object, u32 arg, float value);
extern u32 r2_ext_000caa34(void *);
extern u32 r2_ext_000caa60(void *p_0);
extern u32 r2_ext_000cad68(void *);
extern float r2_ext_000caf88(void *self);
extern float r2_ext_000caf98(void *self);
extern u32 r2_ext_000cb2cc(u32 v_0, u32 v_1, u32 v_2);
extern u32 r2_ext_000cb328(void *p_0);
extern s32 r2_ext_000cb6d0(void *self);
extern float r2_ext_000cb8b0(void *);
extern u32 r2_ext_000cb978(void *);
extern u32 r2_ext_000cba28(void *);
extern u32 r2_ext_000cc4f0(void *p_0);
extern u32 r2_ext_000cc4fc(void *p_0, void *p_1);
extern u32 r2_ext_000cc514(void *p_0);
extern u32 r2_ext_000cc6a4(void);
extern u32 r2_ext_000cc7c0(u32 v_0);
extern void r2_ext_000cc8b8(void *target, u32 mode);
extern u32 r2_ext_000cc924(u32 v_0, u32 v_1);
extern u32 r2_ext_000cc934(void *p_0, u32 v_1, u32 v_2);
extern u32 r2_ext_000cc974(u32 v_0, u32 v_1, u32 v_2);
extern u32 r2_ext_000cc9a8(u32 v_0, u32 v_1);
extern u32 r2_ext_000cc9cc(u32 v_0);
extern u32 r2_ext_000cca14(void *p_0, u32 v_1);
extern u32 r2_ext_000cca60(void *p_0, u32 v_1);
extern u32 r2_ext_000ccab4(void *p_0);
extern u32 r2_ext_000ccad8(void *p_0);
extern u32 r2_ext_000ccb0c(void *p_0, void *p_1, u32 v_2);
extern u32 r2_ext_000ccc80(float value, void *self, void *arg);
extern u32 r2_ext_000ccccc(void *p_0, u32 v_1, u32 v_2);
extern u32 r2_ext_000ccd78(void *p_0, u32 v_1, u32 v_2);
extern u32 r2_ext_000ccdc4(void *p_0, u32 v_1, u32 v_2, void *p_3, u32 v_4);
extern u32 r2_ext_000cd034(void *p_0, void *p_1, u32 v_2, u32 v_3);
extern u32 r2_ext_000cd0e4(void *p_0, void *p_1, u32 v_2, u32 v_3, u32 v_4);
extern u32 r2_ext_000cd2ac(void *p_0, u32 v_1, u32 v_2, u32 v_3);
extern u32 r2_ext_000cd3e0(void *p_0, u32 v_1, u32 v_2, u32 v_3);
extern u32 r2_ext_000cda90(void *p_0);
extern void r2_ext_000cdd90(u32 v_0);
extern u32 r2_ext_000cddac(void *p_0, void *p_1);
extern u32 r2_ext_000cddcc(void *p_0, void *p_1, void *p_2, void *p_3);
extern void r2_ext_000cde14(s32);
extern u32 r2_ext_000cde78(u32 v_0);
extern void r2_ext_000cdf14(void *p_0);
extern u32 r2_ext_000cdf30(u32 v_0);
extern u32 r2_ext_000cdf88(void *, u32);
extern u32 r2_ext_000cdfbc(u32 v_0, u32 v_1, u32 v_2);
extern u32 r2_ext_000ce01c(void *p_0);
extern u32 r2_ext_000ce098(u32 v_0, void *);
extern u32 r2_ext_000ce320(u32 v_0, void *);
extern void r2_ext_000ce594(u32 v_0, u32 v_1, void *p_2);
extern u32 r2_ext_000ce674(u32 v_0, void *p_1);
extern u32 r2_ext_000ce6a0(u32 v_0);
extern u32 r2_ext_000cea74(u32 v_0, u32 v_1);
extern u8 *r2_ext_000ceb34(void *object);
extern float r2_ext_000cebc8(float value, u32 context);
extern u32 r2_ext_000ced10(void *p_0, void *p_1, u32 v_2);
extern float r2_ext_000cede0(float value, u32 context);
extern void r2_ext_000cef9c(void *state);
extern u32 r2_ext_000cf0b0(void *context_holder);
extern void r2_ext_000cf90c(float x, float y, u32 context, void *out1, void *out2, s32 count);
extern void r2_ext_000d03e4(u32 v_0);
extern void r2_ext_000d04bc(u32 v_0, u32 v_1);
extern void r2_ext_000d05d8(u32 v_0, void *p_1);
extern u32 r2_ext_000d06b8(u32 v_0);
extern u32 r2_ext_000d0768(u32 v_0, void *p_1, u32 v_2);
extern u32 r2_ext_000d07ec(void);
extern u32 r2_ext_000d0800(void);
extern u32 r2_ext_000d0808(void);
extern u32 r2_ext_000d0988(void *p_0, void *p_1);
extern u32 r2_ext_000d0c9c(void *p_0);
extern u32 r2_ext_000d0cdc(void *p_0);
extern u32 r2_ext_000d0d14(void *p_0, u32 v_1);
extern u32 r2_ext_000d0d24(void *p_0);
extern u32 r2_ext_000d0d48(void *p_0, void *p_1);
extern u32 r2_ext_000d0d88(void *);
extern u32 r2_ext_000d0e08(void *p_0);
extern u32 r2_ext_000d0e24(const void *, u32);
extern u32 r2_ext_000d0e34(void *object, u32 arg);
extern u32 r2_ext_000d1028(void *p_0, void *p_1);
extern u32 r2_ext_000d1afc(void *p_0);
extern u32 r2_ext_000d1cf0(void *p_0);
extern u32 r2_ext_000d1d34(void *p_0);
extern u32 r2_ext_000d1d54(void *p_0, void *p_1, void *p_2, void *p_3);
extern u32 r2_ext_000d1e70(void *p_0);
extern u32 r2_ext_000d1e80(void *);
extern u32 r2_ext_000d1ed0(void *, u32, u32, u32, u32);
extern float r2_ext_000d21e0(void *object, u32 arg);
extern u32 r2_ext_000d2218(void *p_0, u32 v_1);
extern u32 r2_ext_000d22fc(const void *);
extern u32 r2_ext_000d2358(void *p_0);
extern u32 r2_ext_000d236c(u32 v_0, u32 v_1);
extern u32 r2_ext_000d271c(void *p_0, void *p_1);
extern u32 r2_ext_000d2a50(u32 v_0, u32 v_1, void *p_2);
extern u32 r2_ext_000d2e9c(u32 v_0);
extern u32 r2_ext_000d2ecc(u32 v_0, u32 v_1);
extern u32 r2_ext_000d2fd4(void *, u32, u32, u32);
extern u32 r2_ext_000d3158(u32 v_0, u32 v_1);
extern u32 r2_ext_000d376c(u32 v_0, u32 v_1);
extern u32 r2_ext_000d38ec(u32 v_0, u32 v_1, u32 v_2);
extern u32 r2_ext_000d5b9c(void *, s32);
extern u32 r2_ext_000d5bbc(u32 v_0, u32 v_1, u32 v_2);
extern u32 r2_ext_000d5c24(u32 v_0);
extern u64 r2_ext_000d5c70(void *);
extern u32 r2_ext_000d5cc4(void *p_0);
extern u32 r2_ext_000d5ccc(u32 v_0);
extern u32 r2_ext_000d5e58(void *);
extern u32 r2_ext_000d5f80(void *);
extern u32 r2_ext_000d5fac(void *);
extern u32 r2_ext_000d5fd8(void);
extern u32 r2_ext_000d60bc(u32 v_0);
extern u32 r2_ext_000d6160(void *p_0);
extern u32 r2_ext_000d6168(u32 v_0);
extern u32 r2_ext_000d6170(u32 v_0, u32 v_1);
extern u32 r2_ext_000d61c8(u32 v_0, u32 v_1);
extern u32 r2_ext_000d63ec(u32 v_0);
extern u32 r2_ext_000d6424(u32 v_0, u32 v_1);
extern u32 r2_ext_000d64b0(void *context);
extern u32 r2_ext_000d64c8(u32 v_0, u32 v_1);
extern u32 r2_ext_000d6588(u32 v_0, u32 v_1);
extern u32 r2_ext_000d6788(u32 object, u32 index);
extern u32 r2_ext_000d6880(u32 v_0);
extern u32 r2_ext_000d6a64(u32 v_0, u32 v_1);
extern u32 r2_ext_000d6a84(void *);
extern u32 r2_ext_000d6a8c(s32);
extern u32 r2_ext_000d6ac4(u32 v_0);
extern u32 r2_ext_000d6adc(u32 v_0);
extern u32 r2_ext_000d70ac(u32 v_0, u32 v_1);
extern u32 r2_ext_000d72c8(u32 v_0, u32 v_1);
extern u32 r2_ext_000d73cc(u32 v_0, u32 v_1);
extern u32 r2_ext_000d74a8(u32 v_0, u32 v_1);
extern u32 r2_ext_000d756c(void *p_0);
extern u32 r2_ext_000d75c4(void *v_0);
extern u32 r2_ext_000d75d4(u32 v_0, u32 v_1);
extern u32 r2_ext_000d767c(u32 v_0, u32 v_1);
extern u32 r2_ext_000d7c40(u32 v_0);
extern u32 r2_ext_000d7e80(u32 v_0);
extern u32 r2_ext_000d7f0c(void *);
extern u32 r2_ext_000d81b8(u32 v_0, u32 v_1);
extern u32 r2_ext_000d848c(u32 v_0);
extern u32 r2_ext_000d8784(u32 v_0, u32 v_1);
extern u32 r2_ext_000d87c0(u32 v_0, u32 v_1);
extern u32 r2_ext_000d8858(void *p_0, u32 v_1);
extern u32 r2_ext_000d890c(u32 v_0, u32 v_1);
extern u32 r2_ext_000d8974(u32 v_0, u32 v_1);
extern u32 r2_ext_000d90e4(u32 v_0, u32 v_1);
extern u32 r2_ext_000d9144(u32 v_0, u32 v_1, u32 v_2, u32 v_3, u32 v_4);
extern void r2_ext_000d9714(void *, s32, u32);
extern u32 r2_ext_000d97d8(u32 v_0);
extern u32 r2_ext_000d9984(u32 v_0, u32 v_1);
extern u32 r2_ext_000d9b6c(void *);
extern u32 r2_ext_000da24c(u32 v_0, u32 v_1, u32 v_2);
extern u32 r2_ext_000da740(u32 v_0);
extern u32 r2_ext_000da8d4(void *, s32);
extern R2TailObjD * r2_ext_000db13c(u32 v_0, u32 v_1);
extern u32 r2_ext_000db324(void *p_0, u32 v_1, u32 v_2);
extern u32 r2_ext_000db63c(u32 v_0);
extern u32 r2_ext_000dc6e8(u32 v_0);
extern u32 r2_ext_000dc984(u32 v_0, u32 v_1, u32 v_2, u32 v_3, u32 v_4, u32 v_5);
extern u32 r2_ext_000dcc50(u32 v_0);
extern u32 r2_ext_000dccb8(u32 v_0);
extern u32 r2_ext_000ddadc(void *, s32);
extern u32 r2_ext_000ddb90(u32 v_0, u32 v_1);
extern u32 r2_ext_000e0120(void *);
extern u32 r2_ext_000e012c(u32 v_0);
extern void r2_ext_000e0360(u32 v_0, u32 v_1, u32 v_2, u32 v_3);
extern void r2_ext_000e0380(u32 v_0);
extern u64 r2_ext_000e03a8(u32 v_0, u32 v_1, u32, u32);
extern u32 r2_ext_000e069c(void *p_0, u32 v_1);
extern u32 r2_ext_000e06bc(void *p_0, u32 v_1);
extern u32 r2_ext_000e06dc(void *p_0, u32 v_1, u32 v_2, u32 v_3, u32 v_4);
extern u32 r2_ext_000e06f0(void *p_0, u32 v_1, u32 v_2, u32 v_3);
extern u32 r2_ext_000e0704(void *p_0, u32 v_1);
extern u32 r2_ext_000e072c(void *p_0);
extern u32 r2_ext_000e0744(void *p_0, u32 v_1);
extern u32 r2_ext_000e0754(void *p_0, u32 v_1);
extern u32 r2_ext_000e07b4(void *p_0, u32 v_1);
extern u32 r2_ext_000e0804(void *p_0, u32 v_1);
extern u32 r2_ext_000e0860(void *p_0, u32 v_1);
extern void r2_ext_000e0878(u32 v_0, u32 v_1, u32 v_2, u32 v_3, u32 v_4);
extern u32 r2_ext_000e08a4(void *p_0);
extern u32 r2_ext_000e08e8(void *p_0);
extern u32 r2_ext_000e09d8(u32 v_0);
extern u32 r2_ext_000e09e4(void *p_0, u32 v_1);
extern u32 r2_ext_000e0a30(void *p_0);
extern u32 r2_ext_000e0a58(void *p_0);
extern u32 r2_ext_000e0a80(void *p_0);
extern u32 r2_ext_000e0aa8(void *);
extern u32 r2_ext_000e0b48(void *p_0, u32 v_1);
extern u32 r2_ext_000e0b6c(void *p_0, u32 v_1, u32 v_2);
extern u32 r2_ext_000e0b80(void *p_0, u32 v_1);
extern u32 r2_ext_000e0c28(void *p_0, u32 v_1, u32 v_2, u32 v_3, u32 v_4, void *p_5);
extern u32 r2_ext_000e0dfc(u32 v_0, void *p_1, void *p_2, void *p_3, void *p_4);
extern u32 r2_ext_000e0ec0(u32 v_0);
extern u32 r2_ext_000e10f4(u32 v_0);
extern u32 r2_ext_000e111c(void *);
extern u32 r2_ext_000e1148(void *p_0, u32 v_1, u32 v_2);
extern void r2_ext_000e11d0(u32 v_0, u32 v_1);
extern u64 r2_ext_000e1218(u32 v_0);
extern u32 r2_ext_000e1234(void *p_0, u32 v_1, u32 v_2, u32 v_3, u32 v_4, u32 v_5);
extern u32 r2_ext_000e12cc(u32 v_0, u32 v_1);
extern u32 r2_ext_000e1300(void *);
extern u32 r2_ext_000e1b9c(void *);
extern void r2_ext_000e1c1c(u32 v_0, u32, s32);
extern u32 r2_ext_000e1dc4(u32 v_0);
extern u32 r2_ext_000e249c(void *p_0, u32 v_1);
extern u32 r2_ext_000e25e0(void *p_0, u32 v_1, void *p_2);
extern void r2_ext_000e2648(u32 v_0, u32, u32, u32);
extern u32 r2_ext_000e272c(u32 v_0, u32 v_1);
extern u32 r2_ext_000e2864(void *p_0, u32 v_1);
extern u32 r2_ext_000e28f8(void *p_0, u32 v_1);
extern u32 r2_ext_000e298c(void *p_0, u32 v_1);
extern u32 r2_ext_000e2a14(void *p_0, u32 v_1);
extern u32 r2_ext_000e2b0c(void *p_0);
extern u32 r2_ext_000e2b84(void *p_0);
extern u32 r2_ext_000e2f94(void *p_0, u32 v_1);
extern u32 r2_ext_000e3004(u32 v_0, u32);
extern u32 r2_ext_000e30b0(u32 v_0, u32 v_1, u32 v_2, u32 v_3);
extern u32 r2_ext_000e37b4(u32 v_0);
extern void r2_ext_000e3894(float value, void *a, void *b, void *out1, void *out2);
extern R2TailObjN * r2_ext_000e3ea0(void *);
extern u32 r2_ext_000e3ebc(u32 v_0, u32 v_1);
extern void r2_ext_000e3edc(u32 v_0, u32 v_1, u32 v_2);
extern u32 r2_ext_000e3f14(u32 v_0);
extern void r2_ext_000e3f1c(void *);
extern void r2_ext_000e3f48(u32 v_0, u32 v_1);
extern u32 r2_ext_000e3f6c(u32 v_0);
extern void r2_ext_000e4078(u32 v_0, u32 v_1);
extern void r2_ext_000e40c0(u32 v_0, u32 v_1);
extern u32 r2_ext_000e4108(void *);
extern u32 r2_ext_000e4394(u32 v_0, void *p_1);
extern u32 r2_ext_000e445c(u32 v_0);
extern u32 r2_ext_000e4474(u32 v_0);
extern u32 r2_ext_000e44b0(u32 v_0, u32 v_1);
extern void r2_ext_000e44b8(void *self, u32 mode, s32 a2, s32 a3);
extern u32 r2_ext_000e455c(u32 v_0);
extern u32 r2_ext_000e45c4(void *);
extern u32 r2_ext_000e45e8(void *);
extern u32 r2_ext_000e484c(u32 v_0, u32 v_1, u32 v_2, u32 v_3);
extern u32 r2_ext_000e49a4(u32 v_0);
extern u32 r2_ext_000e49e4(u32 v_0);
extern void r2_ext_000e4a24(u32 v_0, u32 v_1);
extern u32 r2_ext_000e4a44(u32 v_0, u32 v_1);
extern u32 r2_ext_000e4a84(u32 v_0, u32 v_1);
extern void r2_ext_000e5054(float v_0, u32 v_1, u32 v_2, u32 v_3, u32 v_4);
extern u32 r2_ext_000e5258(u32 v_0, u32 v_1, u32 v_2);
extern u32 r2_ext_000e5520(u32 v_0, u32 v_1);
extern u32 r2_ext_000e5614(u32 v_0);
extern u32 r2_ext_000e56f4(u32 v_0);
extern u32 r2_ext_000e5838(u32 v_0, u32 v_1, u32 v_2);
extern u32 r2_ext_000e8b0c(void *p_0, u32 v_1);
extern u32 r2_ext_000e8b1c(u32 v_0, s32);
extern u32 r2_ext_000e8b44(void *p_0, u32 v_1);
extern u32 r2_ext_000e9494(void *p_0);
extern u32 r2_ext_000ead18(void *p_0);
extern u32 r2_ext_000eadd8(void *p_0);
extern u32 r2_ext_000eaeb0(void *p_0);
extern u32 r2_ext_000eb2c4(u32 v_0);
extern u32 r2_ext_000eb408(void *p_0);
extern u32 r2_ext_000eb430(u32 v_0);
extern u32 r2_ext_000eb438(u32 v_0);
extern void r2_ext_000eb448(void *);
extern void r2_ext_000eb470(u32 v_0, u32, s32);
extern u32 r2_ext_000eb50c(u32 v_0);
extern void r2_ext_000eb554(u32 v_0, u32, s32);
extern u32 r2_ext_000eb910(u32 v_0);
extern u32 r2_ext_000eb918(u32 v_0);
extern u32 r2_ext_000ebc00(u32 v_0, void *p_1);
extern u32 r2_ext_000ebd54(u32 v_0, u32 v_1, u32 v_2, u32 v_3);
extern u32 r2_ext_000ecef4(void *p_0, void *p_1);
extern u32 r2_ext_000ecf08(void *p_0);
extern u32 r2_ext_000ecf68(u32 v_0);
extern u32 r2_ext_000ecfac(u32, u32);
extern u32 r2_ext_000ecfbc(u32 v_0);
extern u32 r2_ext_000ed278(s32, u32);
extern u32 r2_ext_000ed2c0(u32 v_0, u32 v_1, u32 v_2, u32 v_3, void *p_4);
extern u32 r2_ext_000ed2e0(u32 v_0);
extern u32 r2_ext_000ed310(void *p_0, void *p_1);
extern u32 r2_ext_000ed3a4(void *p_0, void *p_1, u32 v_2, u32 v_3);
extern u32 r2_ext_000ed87c(u32 v_0, void *p_1);
extern void r2_ext_000eef90(u32 v_0, void *p_1, u32 v_2, u32 v_3, u32 v_4, u32 v_5);
extern u32 r2_ext_000ef084(void *, void *);
extern u32 r2_ext_000ef140(u32 v_0, void *p_1);
extern u32 r2_ext_000ef60c(void *, void *, s32, s32);
extern u32 r2_ext_000ef81c(u32 v_0, void *p_1);
extern void r2_ext_000f1df0(float value, void *object);
extern u32 r2_ext_000f1ea0(u32 v_0, u32 v_1, u32 v_2);
extern u32 r2_ext_000f1f08(u32 v_0, u32 v_1);
extern u32 r2_ext_000f20dc(u32 v_0);
extern u32 r2_ext_000f21c0(u32 v_0, u32 v_1);
extern u32 r2_ext_000f4924(u32 v_0);
extern u32 r2_ext_000f4a14(u32 v_0, u32);
extern u32 r2_ext_000f4a20(u32 v_0, u32 v_1);
extern u32 r2_ext_000f4a84(u32 v_0, u32 v_1, u32 v_2);
extern u32 r2_ext_000f4b18(u32 v_0);
extern u32 r2_ext_000f4cc0(u32 v_0, void *p_1, u32 v_2);
extern R2TailObjM * r2_ext_000f4d58(void *, u32);
extern u32 r2_ext_000f5c80(void *p_0, u32 v_1);
extern u32 r2_ext_000f5e38(void *p_0, u32 v_1);
extern u32 r2_ext_000f5f00(void *p_0);
extern u32 r2_ext_000f6b84(u32 v_0, u32 v_1, u32 v_2);
extern void *r2_ext_000f6c80(void *object, void *object2, void *object3, float fvalue4);
extern u32 r2_ext_000f6e2c(u32 v_0, u32 v_1);
extern float r2_ext_000f6e64(u32 context, s32 index, u32 arg);
extern u32 r2_ext_000f6ed4(void *p_0);
extern u32 r2_ext_000f6f3c(void *p_0, u32 v_1);
extern float r2_ext_000f7000(u32 context);
extern float r2_ext_000f7028(u32 context);
extern float r2_ext_000f70c8(float value, u32 context);
extern float r2_ext_000f7100(float a, float b, u32 context, u32 flag);
extern s32 r2_ext_000f7144(float a, float b, float c, u32 context);
extern float r2_ext_000f717c(float a, float b, float c, u32 context);
extern u32 r2_ext_000f71b4(void *p_0, u32 v_1);
extern float r2_ext_000f7a1c(void *p_0, void *p_1, void *p_2);
extern u32 r2_ext_000f99d0(u32 v_0);
extern u32 r2_ext_000f9a60(u32 v_0);
extern u32 r2_ext_000f9b9c(void *p_0, u32 v_1);
extern float r2_ext_000f9c18(u32 arg);
extern u32 r2_ext_000f9c78(void *p_0, u32 v_1);
extern float r2_ext_000f9cf4(u32 v_0, u32 v_1);
extern float r2_ext_000f9d68(u32 arg);
extern u32 r2_ext_000fa2a4(u32 v_0);
extern u32 r2_ext_000fa2b4(u32 v_0);
extern u32 r2_ext_000fa2fc(u32 object);
extern u32 r2_ext_000fa388(void *p_0);
extern u32 r2_ext_000fa398(void *p_0);
extern u32 r2_ext_000fa3c0(void *p_0, u32 v_1, void *p_2, void *p_3);
extern u32 r2_ext_000fa470(void *p_0, u32 v_1, void *p_2, void *p_3);
extern u32 r2_ext_000fa518(u32 object);
extern u32 r2_ext_000fa620(void *, u32);
extern u32 r2_ext_00113888(u32 v_0);
extern u32 r2_ext_00127f7c(void *p_0, u32 v_1);
extern u32 r2_ext_001284b8(u32 v_0, u32 v_1, u32 v_2, u32 v_3, u32 v_4);
extern u32 r2_ext_0012a51c(u32 v_0, u32 v_1);
extern u32 r2_ext_0012afb4(void *p_0);
extern u32 r2_ext_0012b0a8(void *p_0, u32 v_1);
extern u32 r2_ext_0012b95c(u32 v_0, u32 v_1, u32 v_2);
extern u32 r2_ext_0012c67c(u32 v_0, u32 v_1);
extern u32 r2_ext_0012c69c(u32 v_0, u32 v_1);
extern u32 r2_ext_0012cebc(u32 v_0, u32 v_1, void *p_2, void *p_3);
extern u32 r2_ext_0012d2dc(u32 v_0, u32 v_1);
extern u32 r2_ext_0012e2cc(void *p_0);
extern u32 r2_ext_0012e448(void *p_0);
extern u32 r2_ext_0012e494(u32 v_0, u32 v_1);
extern u32 r2_ext_0012e558(void *p_0);
extern u32 r2_ext_0012ed40(u32 v_0);
extern u32 r2_ext_0012eda0(u32 v_0);
extern u32 r2_ext_0012f88c(void);
extern u32 r2_ext_0012f89c(void);
extern u32 r2_ext_0012f8b0(void);
extern u32 r2_ext_001308d0(u32 v_0);
extern u32 r2_ext_00130f78(u32 v_0, u32 v_1);
extern float r2_ext_001366bc(u32 v_0, u32 v_1);
extern float r2_ext_00136764(u32 v_0, u32 v_1);
extern float r2_ext_00136d80(u32 v_0, void *p_1, void *p_2, void *p_3, void *p_4, void *p_5);
extern u32 r2_ext_00138780(u32 v_0, u32 v_1);
extern u32 r2_ext_0013e68c(void *p_0, u32 v_1, u32 v_2);
extern u32 r2_ext_00140aac(u32 v_0);
extern u32 r2_ext_00142734(void *p_0, u32 v_1, void *p_2, void *p_3, u32 v_4, u32 v_5);
extern float r2_ext_001428c0(float value, void *out);
extern float r2_ext_00142c58(float, void *, s32);
extern float r2_ext_00144d04(u32 v_0, void *p_1);
extern u32 r2_ext_00145a08(void *p_0);
extern u32 r2_ext_00145e8c(u32 v_0);
extern u32 r2_ext_0014d304(u32 v_0, u32 v_1, void *p_2, void *p_3);
extern u32 r2_ext_00151208(u32 v_0);
extern float r2_ext_001512b4(u32 v_0);
extern float r2_ext_001512c8(u32 v_0);
extern float r2_ext_001512dc(u32 v_0);
extern float r2_ext_001512e8(u32 v_0);
extern R2TailObjB * r2_ext_00151300(u32 v_0, u32 v_1);
extern u32 r2_ext_0015141c(u32 v_0);
extern u32 r2_ext_00151428(u32 v_0);
extern u32 r2_ext_001514c8(u32 v_0);
extern u32 r2_ext_00151760(u32 v_0);
extern u32 r2_ext_0015187c(u32 v_0);
extern u32 r2_ext_00151888(u32 v_0);
extern u32 r2_ext_00151894(u32 v_0);
extern u32 r2_ext_0015189c(u32 v_0);
extern u32 r2_ext_00151990(u32 v_0);
extern float r2_ext_00151bc0(float, const void *, u32);
extern float r2_ext_00151c44(float, const void *, u32);
extern float r2_ext_00151cc8(float, const void *, u32);
extern float r2_ext_00151e54(float, const void *, u32);
extern float r2_ext_00151ed8(float, const void *);
extern float r2_ext_00151f44(float, const void *);
extern float r2_ext_00151fb0(float, const void *);
extern float r2_ext_0015201c(float value, u32 value2);
extern float r2_ext_00152098(float value, u32 value2);
extern float r2_ext_00152104(float, const void *);
extern float r2_ext_00152184(float value, u32 value2);
extern float r2_ext_00152200(u32 object, float angle);
extern float r2_ext_00152268(u32 object, float angle);
extern float r2_ext_001522d0(u32 object, float angle);
extern float r2_ext_00152338(float, const void *);
extern float r2_ext_001523a0(float, const void *);
extern float r2_ext_00152408(float, const void *);
extern u32 r2_ext_00152530(u32 v_0);
extern float r2_ext_00152650(void *, u32, float);
extern float r2_ext_001526f0(u32 v_0, u32 v_1);
extern u32 r2_ext_001542f8(void *p_0);
extern u32 r2_ext_0015432c(u32 v_0, u32 v_1);
extern u32 r2_ext_0015d08c(void *p_0, void *p_1);
extern u32 r2_ext_0015e4ec(void *p_0);
extern u32 r2_ext_0015e4fc(void *p_0);
extern void r2_ext_0015e75c(u32 v_0);
extern void r2_ext_002edde0(u32 v_0, u32 v_1, u32 v_2);
extern u32 r2_ext_002ee6f0(u32 v_0);
extern u32 r2_ext_002f2d14(const void *);
extern u32 r2_ext_002f7ef4(u32, u32, u32, u32, u32, u32, u32, u32, float, float, float, float, float, float, float, float);
extern u32 r2_ext_002ffa04(void *p_0, u32 v_1);
extern u32 r2_ext_003003d8(void *p_0);
extern u32 r2_ext_00304a58(void *p_0);
extern void r2_ext_00305264(void *);
extern void r2_ext_00305290(void);
extern u32 r2_ext_00305298(void *, const void *);
extern u32 r2_ext_00305314(void);
extern u32 r2_ext_00305530(u32 v_0);
extern u32 r2_ext_00305658(u32 v_0);
extern void r2_ext_00305660(void *p_0, u32 v_1);
extern void r2_ext_003056a4(void *p_0, u32 v_1);
extern u32 r2_ext_00305790(void);
extern u32 r2_ext_00305c78(u32 v_0, void *p_1);
extern u32 r2_ext_00306340(u32 v_0, u32 v_1, u32 v_2);
extern u32 r2_ext_00316844(void);
extern u32 r2_ext_00324c74(u32 v_0);
extern u32 r2_ext_00324d34(void *p_0);
extern u32 r2_ext_003275e0(u32 v_0);
extern u32 r2_ext_003291a8(u32 v_0);
extern u32 r2_ext_003304b0(void *p_0);
extern u32 r2_ext_003304e0(u32);
extern u32 r2_ext_0033053c(u32 v_0);
extern u32 r2_ext_0033057c(void *p_0);
extern u32 r2_ext_00330888(u32 v_0);
extern u32 r2_ext_00330b24(void *p_0);
extern u32 r2_ext_00331254(u32 v_0);
extern u32 r2_ext_00332018(void *, u32, u32);
extern u32 r2_ext_0033367c(u32 v_0, u32 v_1, u32 v_2, u32 v_3);
extern void r2_ext_003458ac(float angle, float *out0, float *out1);
extern float r2_ext_003459b8(float value);
extern float r2_ext_00345cc8(float);
extern float r2_ext_00345d7c(float value);
extern float r2_ext_00346430(float value, float other);
extern void r2_ext_00346560(float value, void *out);
extern u32 r2_ext_003465e8(float, void *);
extern u32 r2_ext_003466a0(float, void *);
extern float r2_ext_00346708(void *p_0);
extern u32 r2_ext_00346890(void *p_0, void *p_1, void *p_2);
extern u32 r2_ext_003468d4(void *p_0, void *p_1, void *p_2);
extern u32 r2_ext_00346a34(void *p_0, void *p_1, void *p_2);
extern float r2_ext_00346bcc(void *p_0, void *p_1);
extern float r2_ext_00346bec(void *p_0, void *p_1);
extern u32 r2_ext_00346c0c(void *p_0, void *p_1, void *p_2);
extern u32 r2_ext_00346c30(void *p_0, void *p_1, void *p_2);
extern u32 r2_ext_00346ce0(void *p_0, u32 v_1, void *p_2);
extern u32 r2_ext_00346d90(void *p_0, u32 v_1, void *p_2);
extern void r2_ext_00348bdc(float x, float y, float z, float *out);
extern u32 r2_ext_0034bc34(float, void *, void *, void *);
extern u32 r2_ext_0034e578(void *p_0, u32 v_1);
extern u32 r2_ext_00350fb8(u32);
extern u32 r2_ext_003510e0(u32 v_0);
extern u32 r2_ext_00351588(u32 v_0, u32 v_1);
extern u32 r2_ext_003515f8(u32 v_0);
extern u32 r2_ext_003516a0(u32 v_0, u32 v_1, u32 v_2, u32 v_3, u32 v_4, u32 v_5);
extern u32 r2_ext_00351aac(u32 v_0, u32 v_1);
extern u32 r2_ext_00351b90(void);
extern u32 r2_ext_003523c0(void);
extern u32 r2_ext_00352434(void);
extern u32 r2_ext_00352510(void);
extern u32 r2_ext_003527f4(void *p_0);
extern u32 r2_ext_00352940(void);
extern u32 r2_ext_003529a0(void);
extern u32 r2_ext_00352a00(u32 v_0);
extern u32 r2_ext_003530fc(u32 v_0, u32 v_1, u32 v_2, u32 v_3);
extern u32 r2_ext_00353104(u32 v_0, u32 v_1, u32 v_2, u32 v_3);
extern u32 r2_ext_0035311c(u32 v_0);
extern u32 r2_ext_003540f0(u32 v_0, void *p_1, void *p_2);
extern u32 r2_ext_003544d0(u32 v_0, u32 v_1, u32 v_2);
extern u32 r2_ext_0035477c(float, u32);
extern u32 r2_ext_003547a8(u32 v_0);
extern u32 r2_ext_00354874(u32 v_0);
extern u32 r2_ext_00354a74(u32 v_0);
extern u32 r2_ext_00354ad0(u32 v_0, u32 v_1, u32 v_2, u32 v_3);
extern u32 r2_ext_0035675c(void *p_0, void *p_1);
extern u32 r2_ext_003567f0(void *p_0, void *p_1);
extern u32 r2_ext_0035b100(u32 v_0);
extern u32 r2_ext_0035e344(u32 v_0);
extern u32 r2_ext_0036061c(u32 v_0);
extern void r2_ext_00360654(u32 v_0);
extern void r2_ext_00363c24(float angle, float *out0, float *out1);
extern u64 r2_ext_0036c2b4(u32 v_0, u32 v_1, u32 v_2, u32 v_3);
extern u32 r2_ext_00375a88(void *p_0, void *p_1, u32 v_2);
extern u32 r2_ext_00378830(void *p_0, void *p_1, u32 v_2);
extern u32 r2_ext_0038f55c(u32 v_0, u32 v_1);
extern void r2_ext_0038fcd8(u32 v_0, u32 v_1, void *p_2);
extern u32 r2_ext_003a8230(u32 v_0);
extern u32 r2_ext_003a8238(u32 v_0, u32 v_1, void *p_2);
extern u32 r2_ext_003a8284(void *p_0, void *p_1, void *p_2);
extern u32 r2_ext_003a9950(void *p_0, void *p_1);
extern u32 r2_ext_003a9978(void *p_0, void *p_1);
extern u32 r2_ext_003a9aa8(void *p_0, void *p_1);
extern u32 r2_ext_003a9adc(void *p_0, void *p_1);
extern u32 r2_ext_003aa250(u32 v_0, void *p_1);
extern u32 r2_ext_003aa264(u32 v_0, u32 v_1);
extern u32 r2_ext_003aa278(void *p_0, void *p_1);
extern u32 r2_ext_003aa28c(void *p_0);
extern u32 r2_ext_003aa294(void *p_0, void *p_1);
extern u32 r2_ext_003aa2b0(void *p_0, void *p_1, void *p_2);
extern u32 r2_ext_003aa2fc(void *p_0, void *p_1, void *p_2);
extern u32 r2_ext_003aa330(void *p_0, void *p_1);
extern u32 r2_ext_003aa364(void *p_0, void *p_1);
extern u32 r2_ext_003ace20(void *p_0, u32 v_1);
extern u32 r2_ext_003ace4c(void *p_0, void *p_1);
extern u32 r2_ext_003ace78(void *p_0, u32 v_1);
extern u32 r2_ext_003acea4(u32 v_0, u32 v_1);
extern u32 r2_ext_003aced0(void *p_0, void *p_1);
extern u32 r2_ext_003acefc(void *p_0, u32 v_1);
extern u32 r2_ext_003ad5e4(u32 v_0, void *p_1);
extern u32 r2_ext_003ad610(u32 v_0, u32 v_1);
extern u32 r2_ext_003ad63c(u32 v_0, u32 v_1);
extern void r2_ext_003ad6ec(u32 v_0, u32 v_1, void *p_2);
extern u32 r2_ext_003ad898(void *p_0, u32 v_1);
extern u32 r2_ext_003ad8c4(u32 v_0, u32 v_1);
extern u32 r2_ext_003ad8f0(u32 v_0, u32 v_1);
extern u32 r2_ext_003ad91c(u32 v_0, u32 v_1, u32 v_2, u32 v_3, void *p_4);
extern u32 r2_ext_003ada00(u32 v_0, u32 v_1, u32 v_2, u32 v_3, void *p_4);
extern u32 r2_ext_003b490c(void *p_0, void *p_1, void *p_2);
extern u32 r2_ext_003b4a64(u32 v_0, void *p_1, void *p_2);
extern u32 r2_ext_003b4b40(void *p_0, u32 v_1);
extern u32 r2_ext_003b4b6c(void *p_0, void *p_1);
extern u32 r2_ext_003b4b98(void *p_0, void *p_1);
extern u32 CarSpec_setupForQuickTune(void);
extern float fn_str_hbinaryreader_003621e8(float value);
extern void fn_str_oldsmoke_000eecec(void *, s32);
extern u32 sceKernelDelayThread(u32);
extern u8 s__s_ad_0049caac[];
extern s32 r2_tail_000a2c80(s32 *, u32 *);
extern s32 r2_tail_000a2dec(s32 *, u32 *);
extern s32 r2_tail_000a31a4(s32 *, u32 *);
extern s32 r2_tail_000ae994(R2LeafObj *, R2LeafObj *);
#pragma GCC diagnostic pop

typedef struct R2TailInterpInput {
    u8 pad_0[0xc];
    u32 object_c;
    u8 pad_10[0x24];
    float angle_34;
} R2TailInterpInput;
_Static_assert(offsetof(R2TailInterpInput, object_c) == 0xc, "R2TailInterpInput.object_c");
_Static_assert(offsetof(R2TailInterpInput, angle_34) == 0x34, "R2TailInterpInput.angle_34");
_Static_assert(sizeof(R2TailInterpInput) == 0x38, "R2TailInterpInput size");
typedef struct R2TailHandle {
    u8 pad_0[0x10];
    u32 state_10;
} R2TailHandle;
_Static_assert(offsetof(R2TailHandle, state_10) == 0x10, "R2TailHandle.state_10");
typedef struct R2TailWheelInput {
    u8 pad_0[0x20];
    float angle_20;
} R2TailWheelInput;
_Static_assert(offsetof(R2TailWheelInput, angle_20) == 0x20, "R2TailWheelInput.angle_20");
typedef struct R2TailSpeedState {
    u8 pad_0[0xd0];
    float elapsed_d0;
    float pending_d4;
    u8 pad_d8[8];
    u32 bucket_e0;
    u8 pad_e4[4];
    float stored_e8;
    float samples_ec[14];
    s32 limit_124;
    s32 index_128;
    s32 state_12c;
    u8 pad_130[0xc];
    float ratio_13c;
} R2TailSpeedState;
_Static_assert(offsetof(R2TailSpeedState, elapsed_d0) == 0xd0, "R2TailSpeedState.elapsed_d0");
_Static_assert(offsetof(R2TailSpeedState, pending_d4) == 0xd4, "R2TailSpeedState.pending_d4");
_Static_assert(offsetof(R2TailSpeedState, bucket_e0) == 0xe0, "R2TailSpeedState.bucket_e0");
_Static_assert(offsetof(R2TailSpeedState, stored_e8) == 0xe8, "R2TailSpeedState.stored_e8");
_Static_assert(offsetof(R2TailSpeedState, samples_ec) == 0xec, "R2TailSpeedState.samples_ec");
_Static_assert(offsetof(R2TailSpeedState, limit_124) == 0x124, "R2TailSpeedState.limit_124");
_Static_assert(offsetof(R2TailSpeedState, index_128) == 0x128, "R2TailSpeedState.index_128");
_Static_assert(offsetof(R2TailSpeedState, state_12c) == 0x12c, "R2TailSpeedState.state_12c");
_Static_assert(offsetof(R2TailSpeedState, ratio_13c) == 0x13c, "R2TailSpeedState.ratio_13c");
_Static_assert(sizeof(R2TailSpeedState) == 0x140, "R2TailSpeedState size");
typedef struct R2TailCallContext {
    u32 field_0;
    u32 field_4;
    u8 pad_8[0x61c - 8];
    u32 state_61c;
} R2TailCallContext;
typedef struct R2TailContextHolder {
    GT_PTR32(R2TailCallContext) context;
} R2TailContextHolder;
#if __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(R2TailContextHolder) == 4, "R2TailContextHolder size");
#endif
_Static_assert(offsetof(R2TailCallContext, field_4) == 4, "R2TailCallContext.field_4");
_Static_assert(offsetof(R2TailCallContext, state_61c) == 0x61c, "R2TailCallContext.state_61c");
_Static_assert(sizeof(R2TailCallContext) == 0x620, "R2TailCallContext size");
typedef struct R2TailTireState {
    float value_0;
    float limit_4;
    u8 pad_8[4];
    float threshold_c;
    u8 pad_10[4];
    s32 count_14;
    s32 total_18;
    u8 pad_1c[8];
    u8 flag_24;
    u8 pad_25[2];
    u8 flag_27;
    float result_28;
} R2TailTireState;
_Static_assert(offsetof(R2TailTireState, value_0) == 0, "R2TailTireState.value_0");
_Static_assert(offsetof(R2TailTireState, limit_4) == 4, "R2TailTireState.limit_4");
_Static_assert(offsetof(R2TailTireState, threshold_c) == 0xc, "R2TailTireState.threshold_c");
_Static_assert(offsetof(R2TailTireState, count_14) == 0x14, "R2TailTireState.count_14");
_Static_assert(offsetof(R2TailTireState, total_18) == 0x18, "R2TailTireState.total_18");
_Static_assert(offsetof(R2TailTireState, flag_24) == 0x24, "R2TailTireState.flag_24");
_Static_assert(offsetof(R2TailTireState, flag_27) == 0x27, "R2TailTireState.flag_27");
_Static_assert(offsetof(R2TailTireState, result_28) == 0x28, "R2TailTireState.result_28");
_Static_assert(sizeof(R2TailTireState) == 0x2c, "R2TailTireState size");
typedef struct R2TailTireGrip {
    float base_0;
    float limit_4;
    u8 pad_8[0x10];
    s32 value_18;
    s32 target_1c;
    float offset_20;
    u8 pad_24[0x36];
    u8 flag_5a;
    u8 pad_5b[0x129];
    u32 stamp_184[4];
} R2TailTireGrip;
_Static_assert(offsetof(R2TailTireGrip, base_0) == 0, "R2TailTireGrip.base_0");
_Static_assert(offsetof(R2TailTireGrip, limit_4) == 4, "R2TailTireGrip.limit_4");
_Static_assert(offsetof(R2TailTireGrip, value_18) == 0x18, "R2TailTireGrip.value_18");
_Static_assert(offsetof(R2TailTireGrip, target_1c) == 0x1c, "R2TailTireGrip.target_1c");
_Static_assert(offsetof(R2TailTireGrip, offset_20) == 0x20, "R2TailTireGrip.offset_20");
_Static_assert(offsetof(R2TailTireGrip, flag_5a) == 0x5a, "R2TailTireGrip.flag_5a");
_Static_assert(offsetof(R2TailTireGrip, stamp_184) == 0x184, "R2TailTireGrip.stamp_184");
_Static_assert(sizeof(R2TailTireGrip) == 0x194, "R2TailTireGrip size");
typedef struct R2TailAngleResult {
    float out_a[3];
    u32 out_b[3];
    float angle_18;
    u32 value_1c;
    u8 flag_20;
} R2TailAngleResult;
_Static_assert(offsetof(R2TailAngleResult, angle_18) == 0x18, "R2TailAngleResult.angle_18");
_Static_assert(offsetof(R2TailAngleResult, value_1c) == 0x1c, "R2TailAngleResult.value_1c");
_Static_assert(offsetof(R2TailAngleResult, flag_20) == 0x20, "R2TailAngleResult.flag_20");
_Static_assert(sizeof(R2TailAngleResult) == 0x24, "R2TailAngleResult size");
typedef struct R2TailTrackObj {
    u8 pad_0[0x30];
    u8 part_30[0x26];
    u8 flag_56;
    u8 pad_57[0x291];
} R2TailTrackObj;
_Static_assert(offsetof(R2TailTrackObj, part_30) == 0x30, "R2TailTrackObj.part_30");
_Static_assert(offsetof(R2TailTrackObj, flag_56) == 0x56, "R2TailTrackObj.flag_56");
_Static_assert(sizeof(R2TailTrackObj) == 0x2e8, "R2TailTrackObj size");
typedef struct R2TailAccumObj {
    u8 pad_0[0x844];
    u8 part_844[0x174];
    float pending_9b8;
    float gain_9bc;
    float peak_9c0;
} R2TailAccumObj;
_Static_assert(offsetof(R2TailAccumObj, part_844) == 0x844, "R2TailAccumObj.part_844");
_Static_assert(offsetof(R2TailAccumObj, pending_9b8) == 0x9b8, "R2TailAccumObj.pending_9b8");
_Static_assert(offsetof(R2TailAccumObj, gain_9bc) == 0x9bc, "R2TailAccumObj.gain_9bc");
_Static_assert(offsetof(R2TailAccumObj, peak_9c0) == 0x9c0, "R2TailAccumObj.peak_9c0");
void r2_tail_000a1cc0_op(GenObj_tail_arg0_d5b46f *object, void *object2, void *object3, void *object4, void *object5, void *object6);
u32 r2_tail_000a1db8_op(GenObj_tail_arg0_c89c16 *object, u32 value2);
void r2_tail_000a1e5c_op(GenObj_tail_arg0_682b06 *object, void *value2);
u32 r2_tail_000a1f60_op(GenObj_tail_arg0_28b7ff *object, GenObj_tail_arg1_28b7ff *object2);
void r2_tail_000a21a4_op(GenObj_tail_arg0_c89c16 *object);
void r2_tail_000a227c_op(GenObj_tail_arg0_dfce6a *object);
void r2_tail_000a257c_op(GenObj_tail_arg0_4e5683 *object);
void r2_tail_000a26a4_op(GenObj_tail_arg0_dfe249 *object, u32 value2, u32 value3, u32 value4, s32 value5, s32 value6);
void *r2_tail_000a293c_op(GenObj_tail_arg0_ae9c7a *value, u32 *object2);
u32 r2_tail_000a2abc_op(GenObj_tail_arg0_17c556 *object, s32 *object2, s32 value3);
u32 r2_tail_000a2de4_op(GenTailObj_000a2de4 *value, u32 value2);
u32 r2_tail_000a2f74_op(GenTailObj_000a2f74 *value, u32 value2);
void r2_tail_000a2fb4_op(GenObj_tail_arg0_0c3bd7 *object);
void r2_tail_000a30cc_op(GenObj_tail_arg0_2e0228 *value);
u32 r2_tail_000a3308_op(GenTailObj_000a3308 *value, u32 value2);
void r2_tail_000a348c_op(GenObj_tail_arg0_4b6f10 *object, u32 *object2);
u32 r2_tail_000a3628_op(GenObj_tail_arg0_b48a97 *object, u32 *object2);
u32 r2_tail_000a36f8_op(GenObj_tail_arg0_c1d1a8 *value, GenObj_tail_arg0_c1d1a8 *value2);
void r2_tail_000a3ce8_op(float fvalue, u32 value2, u32 value3, GenObj_tail_arg3_dd28f2 *value4, s32 value5, u32 value6, u32 value7);
void r2_tail_000a3f1c_op(float fvalue, u32 value2, u32 value3, GenObj_tail_arg3_bbea72 *value4, s32 value5, s32 value6, u32 value7, u32 value8, u32 value9);
void r2_tail_000a4420_op(GenObj_t02_arg0_5e69f4 *value);
void r2_tail_000a46bc_op(GenObj_t02_arg0_1743a1 *value, GenObj_t02_arg1_dcc0bc *object2);
u32 r2_tail_000a4710_op(GenObj_tailfin_arg0_d76d96 *value, float *object2);
void r2_tail_000a4854_op(GenObj_t02_arg0_d76d96 *value, u32 value2);
void r2_tail_000a4924_op(GenObj_t02_arg0_d76d96 *value, u32 value2);
void r2_tail_000a49f4_op(GenObj_t02_arg0_d76d96 *value, u32 value2);
void r2_tail_000a5104_op(GenObj_t02_arg0_008b19 *value, GenObj_t02_arg1_d0ad12 *object2, s32 value3);
void r2_tail_000a5524_op(GenObj_t02_arg0_75694b *value, float *object2);
u32 r2_tail_000a5730_op(GenObj_tailfin_arg0_7c3ca7 *value);
void r2_tail_000a5d3c_op(GenObj_t02_arg0_67a1c3 *value, GenObj_t02_arg1_c76783 *object2);
u32 r2_tail_000a5df8_op(GenObj_t02_arg0_c3c950 *value, s32 value2, u32 value3, u32 value4);
float r2_tail_000a5f10_op(GenObj_t02_arg0_05a661 *value);
void r2_tail_000a618c_op(R2TailInterpInput *input, float *out);
void r2_tail_000a6504_op(GenObj_t02_arg0_5ac96b *value, s32 value2);
u32 r2_tail_000a66f4_op(s32 *object);
void r2_tail_000a718c_op(GenObj_t02_arg0_3e00e3 *object);
void r2_tail_000a71f0_op(GenObj_t02_arg0_3e00e3 *object);
void r2_tail_000a76c4_op(GenObj_t02_arg0_bd7905 *value, u32 value2, u32 value3, u32 value4);
void r2_tail_000a7798_op(GenObj_t02_arg0_a3bb72 *value, GenObj_t02_arg1_f3dcf6 *value2, u32 value3_word);
void r2_tail_000a7868_op(GenObj_t02_arg2_0e669a *object, u32 value2, GenObj_t02_arg2_0e669a *object3);
void r2_tail_000a7ca8_op(GenObj_t02_arg0_555f78 *value, GenObj_t02_arg1_c24176 *object2);
void r2_tail_000a85ac_op(float fvalue, GenObj_t09_arg1_810c9b *value2);
void r2_tail_000a866c_op(u32 value, u32 value2, s32 value3);
void r2_tail_000a88f0_op(GenObj_t14_arg0_c543c4 *value);
void r2_tail_000a8d24_op(GenObj_tailfin_arg0_d3ce56 *value);
void r2_tail_000a9340_op(GenObj_tailfin_arg0_18d811 *value);
s32 r2_tail_000aafd4_op(GenObj_t14_arg0_fc5cb8 *value, GenObj_t14_arg1_621fe1 *object2);
void r2_tail_000ab2c8_op(GenObj_t03_arg0_a65bf8 *value, s32 value2, float fvalue3, float fvalue4, float fvalue5, float fvalue6, float fvalue7, float fvalue8);
void r2_tail_000ab2e0_op(R2B03ObjB *self, s32 value);;
void r2_tail_000ab2f8_op(GenObj_t03_arg0_a65bf8 *value, s32 value2);
void r2_tail_000ab9f4_op(GenObj_t07_arg0_79ffa1 *value);
void *r2_tail_000abb3c_op(GenObj_t10_arg0_78b684 *value);
u32 r2_tail_000ac754_op(GenObj_t05_arg0_63a82c *value);
void r2_tail_000ac7b8_op(GenObj_t05_arg0_007bdd *object);
s32 r2_tail_000ad6e0_op(GenObj_t11_arg0_41c460 *value, u32 value2, GenObj_t11_arg2_183d94 *object3);
s32 r2_tail_000ad7a8_op(float value, GenObj_t11_arg1_fb118b *value2, u32 value3, u32 value4);
void *r2_tail_000ada24_op(GenObj_t07_arg0_df79d0 *value, u32 value2);
void *r2_tail_000adc04_op(GenObj_t08_arg0_58d6e1 *value, void *value2);
void r2_tail_000ae43c_op(GenObj_t16_arg0_7ac249 *value);
u32 r2_tail_000ae9fc_op(GenTailObj_000ae9fc *value, u32 value2);
u32 r2_tail_000aedb0_op(GenObj_t10_arg0_0fbeed *value, u32 value2, u32 value3);
u32 r2_tail_000aee4c_op(GenObj_t03_arg0_5f5451 *value, u32 value2, u32 value3);
void r2_tail_000afd38_op(GenObj_t11_arg0_59ef09 *object, void *value2);
void r2_tail_000b0108_op(GenObj_t10_arg0_b66264 *object, s32 value2, s32 value3);
void r2_tail_000b05bc_op(GenObj_t04_arg0_3b6d12 *value);
void r2_tail_000b06a8_op(GenObj_t08_arg0_77f738 *value);
void r2_tail_000b076c_op(GenObj_t07_arg0_b4f26e *value, GenObj_t07_arg1_b4f26e *value2);
u32 r2_tail_000b0f3c_op(GenObj_tailfin_arg0_5c6261 *value, GenObj_tailfin_arg1_ece6aa *value2);
void r2_tail_000b15ec_op(GenObj_t05_arg0_8c7233 *value, GenObj_t05_arg1_ebf497 *object2);
GenObj_t08_arg0_0e669a *r2_tail_000b1e68_op(GenObj_t08_arg0_0e669a *object, GenObj_t08_arg1_babb7a *object2);
void r2_tail_000b1ed4_op(float fvalue, float fvalue2, GenObj_t18_arg2_ef3e32 *object3, GenObj_t18_arg3_905fb6 *object4);
void *r2_tail_000b26e8_op(u8 *value, GenObj_t09_arg1_1cc627 *object2);
u32 r2_tail_000b27dc_op(float *seg_a, float *seg_b, R2TailPoly *poly);
u32 r2_tail_000b2908_op(GenObj_t10_arg0_8c90bb *value, void *value2, void *value3, u32 value4);
u32 r2_tail_000b29ac_op(GenObj_t09_arg0_b1eaa2 *value, void *value2, void *value3);
u32 r2_tail_000b2a3c_op(float *point, R2TailPoly *poly);
u32 r2_tail_000b2ac8_op(GenObj_t09_arg0_b1eaa2 *value, void *value2);
u32 r2_tail_000b2c1c_op(u32 value, GenObj_t16_arg2_99836e *object2, GenObj_t16_arg2_99836e *object3, GenObj_t16_arg3_0e669a *object4);
float r2_tail_000b2e08_op(GenObj_t14_arg0_99836e *object, GenObj_t14_arg1_99836e *object2, GenObj_t14_arg2_6be036 *value3);
void r2_tail_000b30dc_op(s32 value, s32 value2, s32 value3, GenObj_t16_arg3_0e669a *object4);
GenObj_tailfin_000b323c_tmp7 *r2_tail_000b323c_op(float value, GenObj_tailfin_arg1_122478 *value2);
void r2_tail_000b33d0_op(GenObj_t17_arg0_53e5b5 *object, GenObj_t17_arg1_e71ead *value2);
void r2_tail_000b35d8_op(GenObj_t18_arg0_2fd60b *object, GenObj_t18_arg2_d12e4a *object2, GenObj_t18_arg2_d12e4a *object3, GenObj_t18_arg3_9256ca *object4);
void r2_tail_000b6424_op(GenObj_t15_arg0_27f637 *object, GenObj_t15_arg1_a510b8 *object2, u32 value3);
void r2_tail_000b6534_op(GenObj_tailfin_arg0_86d5ca *object, GenObj_tailfin_arg1_41449e *object2, u32 value3);
void r2_tail_000b6628_op(GenObj_t18_arg0_2ca8db *object, GenObj_t18_arg1_38add4 *object2);
void r2_tail_000b7178_op(GenObj_tailfin_arg0_ffbdc4 *value, GenObj_tailfin_arg1_683bba *value2, GenObj_tailfin_arg2_c13b66 *value3, GenObj_tailfin_arg3_75694b *value4, GenObj_tailfin_arg4_0b142c *value5, s32 value6);
void r2_tail_000b73f8_op(GenObj_t08_arg0_dc4913 *value, GenObj_t08_arg1_c436b5 *object2);
void r2_tail_000b744c_op(GenObj_t05_arg0_e0aa2e *value, void *value2, u32 *object3, u32 value4, u32 value5);
s32 r2_tail_000b7c70_op(GenObj_t10_arg0_9a837b *value, s32 value2);
float r2_tail_000b7cf8_op(u32 value, GenObj_tailfin_arg1_855b81 *value2, u32 *object3);
float r2_tail_000b7d58_op(u32 value, GenObj_tailfin_arg1_35d3f7 *value2, u32 *object3);
void r2_tail_000b8000_op(float fvalue, GenObj_t14_arg1_bcf820 *value2);
void r2_tail_000b821c_op(GenObj_t15_arg0_4c95cb *value);
void r2_tail_000b8a94_op(GenObj_t15_arg0_ac5d8f *value);
float r2_tail_000b8b80_op(float fvalue, GenObj_t13_arg1_339b7f *object2, float *object3);
void r2_tail_000b8c9c_op(GenObj_tailfin_arg0_bd7058 *value);
void r2_tail_000b90c4_op(float value, GenObj_t15_arg1_613451 *value2);
float r2_tail_000b9288_op(float fvalue, float fvalue2, GenObj_tailfin_arg2_40ac7e *value3, GenObj_tailfin_arg3_fb038d *object4, GenObj_tailfin_arg4_dc4913 *value5, GenObj_tailfin_arg5_92cdaf *value6, u32 value7);
float r2_tail_000b9574_op(GenObj_t12_arg0_24376b *object);
float r2_tail_000b96bc_op(GenObj_t16_arg0_e39733 *value, GenObj_t16_arg1_537845 *value2, GenObj_t16_arg2_4ccce6 *object3, GenObj_t16_arg3_d3c893 *value4, u32 value5);
void r2_tail_000ba160_op(R2TailObj_000ba160 *self);
void r2_tail_000bb82c_op(GenObj_t14_arg0_005ba1 *value);
void r2_tail_000bba4c_op(GenObj_tailfin_arg0_b00ad3 *object, u32 value2_word);
void r2_tail_000bc66c_op(GenObj_t12_arg0_5deb4e *value);
void r2_tail_000bf088_op(u32 value, GenObj_t10_arg1_ce2c0b *value2);
void r2_tail_000bf6e4_op(GenObj_t13_arg0_ac44da *object);
void r2_tail_000bf8ac_op(const u8 *self, const u8 *other, u8 *out);
void r2_tail_000c0754_op(GenObj_t11_arg0_cbe165 *value, GenObj_t11_arg1_1f5de6 *value2);
float r2_tail_000c0a40_op(GenObj_t03_arg0_89142d *value);
float r2_tail_000c0a90_op(GenObj_t03_arg0_53afb1 *value);
float r2_tail_000c0ae0_op(GenObj_t04_arg0_be5bdb *value);
void r2_tail_000c0bb0_op(GenObj_t14_arg0_29cd3d *value);
void r2_tail_000c0d5c_op(GenObj_t07_arg0_3cfadc *value, GenObj_t07_arg1_12d848 *object2);
float r2_tail_000c0dbc_op(GenObj_t12_arg0_c77ae2 *value, GenObj_t12_arg1_db50ed *object2);
float r2_tail_000c0e68_op(float value, R2TailHandle *handle, u32 arg, float *out);
u32 r2_tail_000c0f3c_op(GenObj_t05_arg0_9d3597 *value, void *value2);
u32 r2_tail_000c0ffc_op(GenObj_t09_arg0_c77ae2 *value, s32 value2, GenObj_t09_arg2_c76783 *object3);
void r2_tail_000c10b8_op(GenObj_t03_arg0_cd63f9 *object, void *object2, u32 value3);
s32 r2_tail_000c10d4_op(float fvalue, float fvalue2, GenObj_t16_arg2_0fe2ac *object3, s32 value4);
s32 r2_tail_000c12a0_op(s32 *object, s32 value2);
s32 r2_tail_000c1324_op(GenObj_tailfin_arg0_682b06 *object, s32 value2);
u32 r2_tail_000c14ac_op(u32 value, u32 value2, s32 *object3);
s32 r2_tail_000c15c4_op(u32 value);
float r2_tail_000c15fc_op(u32 value, s32 value2);
s32 r2_tail_000c1658_op(u32 value, u32 value2, GenObj_t04_arg2_cd63f9 *object3);
u32 r2_tail_000c1718_op(GenObj_t04_arg0_5f5451 *value, u32 value2);
void r2_tail_000c177c_op(GenObj_t03_arg0_5f5451 *value, u32 value2);
void r2_tail_000c179c_op(GenObj_t03_arg0_5f5451 *value, u32 value2);
void r2_tail_000c17bc_op(GenObj_t03_arg0_5f5451 *value, u32 value2);
void r2_tail_000c17dc_op(GenObj_t03_arg0_5f5451 *value, u32 value2);
void r2_tail_000c17fc_op(GenObj_t03_arg0_5f5451 *value, u32 value2);
u32 r2_tail_000c2304_op(GenObj_t04_arg0_1f206f *value, GenObj_t04_arg1_a2d9df *object2);
void r2_tail_000c24ac_op(float fvalue, GenObj_t16_arg1_dcf78a *object2, GenObj_t16_arg2_dcc0bc *value3, GenObj_t16_arg3_c76783 *object4, float *object5);
u32 r2_tail_000c2b34_op(float fvalue, s32 *object2, s32 value3, GenObj_tailfin_arg3_ddcd27 *object4, s32 *object5);
void r2_tail_000c35c4_op(GenObj_t15_arg0_253d30 *value, GenObj_t15_arg1_7cdaae *value2);
void r2_tail_000c3d50_op(float fvalue, GenObj_t17_arg1_4af5a0 *value2, u32 value3);
void r2_tail_000c4130_op(s32 value, u32 value2);
void r2_tail_000c4330_op(GenObj_t16_arg0_07409f *object, u32 value2);
void r2_tail_000c53c4_op(GenObj_t12_arg0_56874f *value, void *value2);
void r2_tail_000c5544_op(GenObj_t05_arg0_c437f4 *value, u32 value2, u32 value3);
void r2_tail_000c5c08_op(GenObj_tailfin_arg0_8d8667 *value, u32 value2);
void r2_tail_000c5f48_op(GenObj_tailfin_arg0_feefd5 *value, u32 value2);
void r2_tail_000c6b30_op(GenObj_t13_arg0_18b17f *value);
void r2_tail_000c71cc_op(GenObj_t09_arg0_d4b104 *value);
void r2_tail_000c726c_op(GenObj_t09_arg0_6d4f96 *value);
void r2_tail_000c73a4_op(void);
void *r2_tail_000c7474_op(u32 value, u32 value2);
float r2_tail_000c74fc_op(void);
u32 r2_tail_000c753c_op(GenObj_t14_arg0_dcc0bc *object);
void r2_tail_000c7958_op(GenObj_t06_arg0_1db263 *value, u32 value2, u32 value3);
void r2_tail_000c79b0_op(GenObj_t17_arg0_7c904d *value, s32 value2);
void r2_tail_000c7bc8_op(R2TailObj_000c7bc8 *self);
void r2_tail_000c8114_op(GenObj_t18_arg0_a2890d *value, u32 value2);
void r2_tail_000c87b0_op(GenObj_t08_arg0_d48ab3 *value, u32 value2);
void r2_tail_000c962c_op(GenObj_t10_arg0_d211be *value);
void r2_tail_000c96d8_op(u32 unused, R2TailWheelInput *input, u32 mode);
void r2_tail_000ca644_op(GenObj_t12_arg0_d76d96 *value, u32 value2);
u32 r2_tail_000ca848_op(GenObj_t03_arg0_fc5cb8 *value);
u32 r2_tail_000ca8b4_op(GenObj_t04_arg0_5f5451 *value);
u32 r2_tail_000ca8d4_op(GenObj_t03_arg0_5f5451 *value);
s32 r2_tail_000ca8f0_op(GenObj_t03_arg0_5f5451 *value);
u32 r2_tail_000ca914_op(GenObj_t06_arg0_35b172 *value);
void r2_tail_000cad68_op(GenObj_t10_arg0_46a8cf *value);
void r2_tail_000caf14_op(GenObj_t06_arg0_c247c9 *object, u32 value2, u32 value3, u32 value4, u32 value5);
float r2_tail_000caf98_op(R2TailSpeedState *state);
u32 r2_tail_000cb00c_op(GenObj_t11_arg0_f8810e *value);
u32 r2_tail_000cb108_op(GenObj_t05_arg0_26ab4f *object);
void r2_tail_000cb328_op(GenObj_t14_arg0_c5bb50 *value);
void r2_tail_000cb6d8_op(R2TailSpeedState *state);
void r2_tail_000cb7dc_op(GenObj_t11_arg0_7351f7 *value);
s32 r2_tail_000cb978_op(GenObj_t06_arg0_c0d21f *value);
void r2_tail_000cb9c4_op(GenObj_t06_arg0_8f9d23 *value);
u32 r2_tail_000cba54_op(R2B03ObjE *self);;
float r2_tail_000cba9c_op(float angle, float reference, GT_PTR32(R2TailCallContext) *context);
u32 r2_tail_000cbc48_op(GenObj_t08_arg0_f459df *object);
u32 r2_tail_000cbcd4_op(GenObj_t12_arg0_b6ab65 *object);
void r2_tail_000cbdc8_op(GenObj_tailfin_arg0_b8b7c8 *object);
void r2_tail_000cc514_op(u32 *object);
void r2_tail_000cc590_op(u32 *object);
void *r2_tail_000cc6ac_op(GenObj_t16_arg0_f2c9c9 *object, u32 *object2, u32 value3_word);
void r2_tail_000cc7c0_op(GenObj_t06_arg0_447a39 *value);
void r2_tail_000cc7f0_op(float fvalue, GenObj_t10_arg1_8e0cdf *ctx_b, s32 value3, void *arg_d);
void r2_tail_000cc934_op(GenObj_t08_arg0_d48ccb *value, s32 value2, s32 value3);
void r2_tail_000cc97c_op(GenObj_t04_arg0_893965 *value, u32 value2);
s32 r2_tail_000cc9a8_op(GenObj_t04_arg0_eec452 *value, s32 value2);
void r2_tail_000cca14_op(GenObj_t07_arg0_2c6ec7 *value, u32 value2);
void r2_tail_000cca60_op(GenObj_t06_arg0_f1f5fd *object, u32 value2);
void r2_tail_000ccb0c_op(R2TailTireState *state, u32 arg, u32 context);
void r2_tail_000ccdc4_op(R2TailTireGrip *param_1, u32 param_2, u8 *param_3, s8 *param_4, u32 param_5);
void r2_tail_000cd034_op(GenObj_t07_arg0_ff3799 *object, u8 *object2, u32 value3, u32 value4);
void r2_tail_000cd0e4_op(GenObj_t16_arg0_c0fa4d *value, u8 *object2, s32 value3, u32 value4, s32 value5);
void r2_tail_000cd2ac_op(GenObj_tailfin_arg0_06692d *object, s32 value2, u32 value3, u32 value4);
void *r2_tail_000cd76c_op(u32 *object, u32 *object2);
void r2_tail_000cd858_op(GenObj_t16_arg0_2e2108 *object, GenObj_t16_arg1_dcc0bc *object2, void *value3, u32 value4, u32 value5, u32 value6);
void r2_tail_000cde80_op(GenObj_t10_arg0_a0a847 *value);
void r2_tail_000cdfbc_op(GenObj_t07_arg0_1db263 *value, u32 value2, u32 value3_word);
u8 *r2_tail_000ce098_op(GenObj_t17_arg0_429c0f *object, GenObj_t17_arg1_757d41 *object2);
u8 *r2_tail_000ce320_op(GenObj_t17_arg0_429c0f *object, GenObj_t17_arg1_757d41 *object2);
void r2_tail_000ce594_op(s32 value, u32 value2, u32 *object3);
u32 r2_tail_000ce6a0_op(void *value, GenObj_t03_arg1_5f8e73 *object2);
s32 r2_tail_000ce6b4_op(s32 value, void *value2, s32 value3);
s32 r2_tail_000ce774_op(GenObj_t10_arg0_60886f *value, void *value2);
u32 r2_tail_000ce808_op(GenObj_t12_arg0_4bcdf8 *value, u32 value2, GenObj_t12_arg2_f09718 *object3, u32 value4);
void r2_tail_000ce904_op(GenObj_t12_arg0_1db263 *value);
void r2_tail_000ce9b0_op(GenObj_t12_arg0_1db263 *value);
float r2_tail_000cebc8_op(float param_1, u32 *param_2);
float r2_tail_000cec8c_op(float value, u32 *holder, u32 mode);
u32 r2_tail_000ced10_op(u32 *object, u32 value2, u32 value3);
GenObj_t12_arg0_963ca6 *r2_tail_000cf424_op(GenObj_t12_arg0_963ca6 *value, GenObj_t12_arg1_83264c *object2, s32 value3, u32 value4);
R2TailAngleResult *r2_tail_000cfd10_op(R2TailAngleResult *out, R2TailContextHolder *holder);
R2TailAngleResult *r2_tail_000cfda0_op(R2TailAngleResult *out, R2TailContextHolder *holder, u32 index, s32 mode);
R2TailAngleResult *r2_tail_000cfe98_op(R2TailAngleResult *out, R2TailContextHolder *holder, s32 delta, s32 offset);
void r2_tail_000d04bc_op(u32 *object, u32 *object2);
void r2_tail_000d05d8_op(GenObj_t08_arg0_9c5504 *value, void *object2);
u32 r2_tail_000d06c0_op(GenObj_t10_arg0_c90172 *value, u32 *object2, u32 *object3, s32 value4);
u32 r2_tail_000d0768_op(GenObj_t09_arg0_c90172 *value, void *value2, s32 value3);
void r2_tail_000d0988_op(GenObj_t15_arg0_39920e *object, GenObj_t15_arg1_39920e *object2);
void *r2_tail_000d1028_op(GenObj_t14_arg0_2ec340 *object, u32 *object2);
void *r2_tail_000d1108_op(GenObj_t13_arg0_2ec340 *object, u32 *object2);
void *r2_tail_000d13fc_op(GenObj_t17_arg0_682b06 *object, u32 *object2);
u8 *r2_tail_000d1588_op(GenObj_tailfin_arg0_682b06 *object, u32 *object2);
u8 *r2_tail_000d17a0_op(GenObj_t17_arg0_682b06 *object, u32 *object2);
void r2_tail_000d1afc_op(GenObj_t17_arg0_9f7665 *object);
void r2_tail_000d1ed0_op(GenObj_t14_arg0_5c6b12 *object, u32 value2, u32 value3, u32 value4, u32 value5_word);
void r2_tail_000d1fdc_op(GenObj_t07_arg0_9161ff *object, u32 value2, u32 value3);
u32 r2_tail_000d2114_op(GenObj_t10_arg0_b8157c *object, GenObj_t10_arg1_b8157c *object2);
s32 r2_tail_000d2294_op(u32 value, s32 value2);
void r2_tail_000d2a50_op(GenObj_t10_arg0_7af76a *value, s32 value2, GenObj_t10_arg2_5a3ef1 *object3);
u64 r2_tail_000d2b6c_op(GenObj_t08_arg0_5fd436 *value, void *value2);
void r2_tail_000d2c00_op(GenObj_tailfin_arg0_c70704 *value, s32 value2);
u32 r2_tail_000d2d58_op(GenObj_t07_arg0_6eb0f9 *value, s32 value2);
u32 r2_tail_000d2dc0_op(GenObj_t09_arg0_a8e7d4 *value);
void r2_tail_000d2e58_op(GenObj_t04_arg0_f0bb92 *value);
s32 r2_tail_000d2ecc_op(GenObj_t11_arg0_0a8bc1 *value, s32 value2);
s32 r2_tail_000d2fd4_op(GenObj_t17_arg0_2c0ef4 *value, u32 value2, u32 value3_word, u32 value4);
u32 r2_tail_000d3158_op(GenObj_t13_arg0_8eb574 *value, u32 value2_word);
u32 r2_tail_000d3214_op(GenObj_t17_arg0_5994b1 *value, u32 value2_word);
void r2_tail_000d34dc_op(GenObj_t05_arg0_f7a1b5 *value, u32 value2, u32 value3, u32 value4_word);
void r2_tail_000d3560_op(u32 value, u32 value2, void *value3);
u32 r2_tail_000d35e0_op(s32 value, u32 value2);
void r2_tail_000d3658_op(GenObj_t05_arg0_f7a1b5 *value, u32 value2, u32 value3, u32 value4, u32 value5);
void r2_tail_000d36ec_op(GenObj_t04_arg0_f7a1b5 *value, u32 value2);
u32 r2_tail_000d3794_op(GenObj_t16_arg0_a20174 *value, s32 value2);
u32 r2_tail_000d3b04_op(GenObj_t17_arg0_4ef0cf *value, s32 value2, u32 value3, u32 value4_word);
u32 r2_tail_000d3d04_op(GenObj_t11_arg0_100bfc *value, s32 value2);
u32 r2_tail_000d3dfc_op(GenObj_t16_arg0_1332f9 *value, void *value2, u32 value3_word, s16 *object4);
u32 r2_tail_000d3fb4_op(GenObj_t07_arg0_4a082b *value);
u32 r2_tail_000d3ff8_op(GenObj_t09_arg0_602a0e *value);
u32 r2_tail_000d40d4_op(GenObj_t07_arg0_0bffd3 *value, u32 value2, u32 value3, u32 value4);
u32 r2_tail_000d4154_op(R2TailObj_000d4154 *self);
void r2_tail_000d5bbc_op(GenObj_t08_arg0_e3d84b *value, u32 value2_word, u32 value3_word);
void r2_tail_000d5fb4_op(GenObj_t05_arg0_f7a1b5 *value, void *value2);
s32 r2_tail_000d61c8_op(GenObj_t12_arg0_ea430b *value, u32 value2);
u32 r2_tail_000d64dc_op(R2B03ObjI *self, s32 value);;
u32 r2_tail_000d6588_op(GenObj_t06_arg0_a23bfa *value, s32 value2);
u32 r2_tail_000d65f4_op(GenObj_t06_arg0_a23bfa *value, s32 value2);
void r2_tail_000d6964_op(GenObj_t07_arg0_e3034c *value, s32 value2);
u64 r2_tail_000d6af4_op(GenObj_t08_arg0_e332a6 *value);
s64 r2_tail_000d6c34_op(GenObj_t11_arg0_373954 *value);
s32 r2_tail_000d7118_op(GenObj_t12_arg0_bc1886 *value, s32 value2);
s32 r2_tail_000d72e4_op(u32 value);
void r2_tail_000d7348_op(R2B03ObjI *self, s32 value, u32 value_b_word);;
void r2_tail_000d73cc_op(GenObj_t10_arg0_83562d *value, s32 value2);
u32 r2_tail_000d7524_op(GenObj_t06_arg0_f8a9bb *value);
u32 r2_tail_000d75d4_op(GenObj_t12_arg0_602a0e *value, s32 value2);
u32 r2_tail_000d767c_op(GenObj_t07_arg0_8d20d6 *value, s32 value2);
u32 r2_tail_000d76e4_op(GenObj_t07_arg0_8d20d6 *value, s32 value2);
u8 *r2_tail_000d7758_op(GenObj_t07_arg0_36d0f9 *value, s32 value2);
void r2_tail_000d7c40_op(GenObj_t17_arg0_ce1273 *value, u32 value2, u32 value3, u32 value4);
void r2_tail_000d7f0c_op(GenObj_t15_arg0_5ab7cb *value);
void r2_tail_000d8180_op(GenObj_t09_arg0_c5dca6 *value, s32 value2, s32 value3, s32 value4);
void r2_tail_000d81b8_op(GenObj_t08_arg0_32845c *value, s32 value2);
void r2_tail_000d8974_op(u8 *value, s32 value2);
void r2_tail_000d97d8_op(GenObj_t10_arg0_8d20d6 *value);
s32 r2_tail_000d9870_op(GenObj_t10_arg0_602a0e *value);
void r2_tail_000d98e0_op(GenObj_t13_arg0_56a47a *value);
s32 r2_tail_000d9984_op(GenObj_t13_arg0_f9c7b1 *value, s32 value2);
u32 r2_tail_000d9a18_op(GenObj_t15_arg0_a89b85 *value);
u32 r2_tail_000da24c_op(GenObj_t15_arg0_e3d84b *value, u32 value2_word, s32 value3);
s32 r2_tail_000da5f4_op(GenObj_t12_arg0_5d9c91 *value);
u32 r2_tail_000da874_op(GenObj_t08_arg0_2ea288 *value);
u32 r2_tail_000da8d4_op(GenObj_t13_arg0_1147d8 *value, s32 value2);
u32 r2_tail_000da9cc_op(GenObj_t06_arg0_42fc8d *value);
u32 r2_tail_000dac58_op(GenObj_t11_arg0_c70b4e *value, s32 value2);
u32 r2_tail_000db180_op(u32 value);
u32 r2_tail_000db220_op(GenObj_t13_arg0_8bb710 *value);
u32 r2_tail_000db324_op(GenObj_tailfin_arg0_3d2198 *value, u32 value2, u32 value3_word);
void r2_tail_000db394_op(GenObj_t04_arg0_f8a9bb *value);
u32 r2_tail_000db3cc_op(GenObj_t16_arg0_54b71e *value);
void r2_tail_000dbda0_op(GenObj_t15_arg0_390f3b *value, u32 value2_word);
void r2_tail_000dca58_op(GenObj_t14_arg0_3a417b *value);
void r2_tail_000dcb78_op(GenObj_t06_arg0_b76cda *value, u32 value2);
s32 r2_tail_000dcbe4_op(GenObj_t06_arg0_b76cda *value, u32 value2);
void r2_tail_000dcc50_op(GenObj_t04_arg0_994efd *value);
void r2_tail_000dd310_op(GenObj_t13_arg0_2a1956 *value);
u64 r2_tail_000dd6d4_op(GenObj_t13_arg0_0eeba2 *value, s32 value2);
void r2_tail_000dd808_op(GenObj_t17_arg0_a71a82 *value);
u32 r2_tail_000ddadc_op(GenObj_t11_arg0_602a0e *value, s32 value2);
u32 r2_tail_000ddb90_op(GenObj_t11_arg0_602a0e *value, s32 value2);
void r2_tail_000e0360_op(GenObj_t03_arg0_fcaa2d *object);
void r2_tail_000e036c_op(GenObj_t03_arg0_491200 *object);
s32 r2_tail_000e0754_op(GenObj_t04_arg0_682b06 *object, s32 value2);
s32 r2_tail_000e07b4_op(GenObj_t04_arg0_682b06 *object, s32 value2);
void r2_tail_000e0804_op(GenObj_t04_arg0_682b06 *object, s32 value2);
s32 r2_tail_000e0b80_op(GenObj_t04_arg0_ad1b1c *object, void *value2);
void r2_tail_000e0c28_op(GenObj_t17_arg0_09a557 *object, u32 value2_word, u32 value3, u32 value4, s32 value5, u32 *object6);
u32 r2_tail_000e0dfc_op(GenObj_t11_arg0_682b06 *object, s32 *object2, GenObj_t11_arg2_cd63f9 *object3, s32 *object4, u32 *object5);
void r2_tail_000e1148_op(GenObj_t10_arg0_396fdd *object, void *value2, s32 value3);
void r2_tail_000e11d0_op(GenObj_t04_arg0_063e5b *object, u32 value2);
void r2_tail_000e1454_op(GenObj_t18_arg0_624d60 *object, GenObj_t18_arg1_0b0324 *object2, u32 value3_word);
u32 r2_tail_000e1b9c_op(GenObj_t11_arg0_dfb6d6 *object);
void r2_tail_000e1c1c_op(GenObj_t09_arg0_ba98b7 *object, u32 value2, s32 value3);
u32 r2_tail_000e1dc4_op(GenObj_t12_arg0_956c27 *object);
u32 r2_tail_000e3178_op(GenObj_t06_arg0_c0045c *value);
u32 r2_tail_000e31e8_op(GenObj_t05_arg0_c0045c *value);
u32 r2_tail_000e32e0_op(GenObj_t06_arg0_c0045c *value, s32 value2);
u32 r2_tail_000e332c_op(GenObj_t05_arg0_c0045c *value, u32 value2);
float r2_tail_000e34d8_op(GenObj_t06_arg0_c0045c *value);
void r2_tail_000e398c_op(float value, float angle, R2TailContextHolder *holder, void *arg);
u32 r2_tail_000e3fec_op(GenObj_t13_arg0_e378e8 *value, u32 *object2, GenObj_t13_arg2_c70445 *object3);
s32 r2_tail_000e42e4_op(GenObj_t09_arg0_2ac0bb *value, s32 value2);
u32 r2_tail_000e4348_op(GenObj_t06_arg0_c0a2be *value);
u32 r2_tail_000e4394_op(GenObj_t14_arg0_bcaa53 *value, s32 *object2);
void r2_tail_000e4518_op(R2TailTrackObj *obj, u32 mode_word);
u64 r2_tail_000e455c_op(GenObj_t11_arg0_aa7ee0 *value, u32 value2, u32 value3, s32 value4);
void r2_tail_000e4688_op(GenObj_t05_arg0_c0a2be *value);
u32 r2_tail_000e4778_op(GenObj_t13_arg0_4c9ca2 *value, s32 value2, u32 value3);
u32 r2_tail_000e4920_op(GenObj_t11_arg0_0ea6e3 *value, u32 value2_word);
void r2_tail_000e4cc0_op(GenObj_t06_arg0_eb3e27 *value);
void r2_tail_000e4d1c_op(GenObj_t13_arg0_ce8734 *value);
u32 r2_tail_000e5258_op(GenObj_t16_arg0_04a80d *value, u32 value2, GenObj_t16_arg2_78d518 *value3);
void r2_tail_000e5520_op(GenObj_t13_arg0_38f144 *value, u32 value2);
void r2_tail_000e5614_op(GenObj_t11_arg0_d70e03 *value);
void r2_tail_000e56f4_op(GenObj_t12_arg0_874d8e *value);
void r2_tail_000e5a6c_op(GenObj_t15_arg0_9ae06e *value);
u32 r2_tail_000e828c_op(s32 value, void *value2, u32 value3, GenObj_t09_arg3_18e029 *value4);
void r2_tail_000e83c4_op(s32 value, u32 value2, s32 value3);
void r2_tail_000e8a54_op(GenObj_t05_arg0_eb65f3 *value, s32 value2);
void r2_tail_000e9560_op(GenObj_t17_arg0_c61867 *object);
void r2_tail_000e9d5c_op(GenObj_t15_arg0_1c974c *value, u32 value2, GenObj_t15_arg2_7ccd7f *object3);
void r2_tail_000ea154_op(GenObj_t09_arg0_b39dec *value, u32 value2_word);
u32 *r2_tail_000eac88_op(GenObj_t13_arg0_38acb9 *object, u32 *object2, u32 value3_word);
void r2_tail_000ead18_op(GenObj_t14_arg0_d57e98 *object);
void r2_tail_000eadd8_op(GenObj_t14_arg0_a6681d *object);
void r2_tail_000eaeb8_op(GenObj_t09_arg0_fc5cb8 *value);
u32 r2_tail_000eb0a8_op(GenObj_t09_arg0_fc5cb8 *value);
void r2_tail_000eb2c4_op(GenObj_t11_arg0_4518ee *value, GenObj_t11_arg1_b293d0 *object2);
void r2_tail_000eb344_op(GenObj_t14_arg0_d3fe8f *value);
void *r2_tail_000eb50c_op(GenObj_t05_arg0_aafaf3 *value);
void r2_tail_000ebc00_op(GenObj_t09_arg0_cea156 *value, s32 value2);
void r2_tail_000ebc74_op(GenObj_t09_arg0_879a6f *value, s32 value2);
void r2_tail_000ec064_op(GenObj_tailfin_arg0_e3618a *value, u32 value2);
void r2_tail_000ec24c_op(GenObj_tailfin_arg0_8ac362 *value, GenObj_tailfin_arg1_31e67e *object2);
void r2_tail_000ec534_op(GenObj_tailfin_arg0_000904 *value, s32 value2);
void r2_tail_000ec5bc_op(GenObj_t15_arg0_a2445f *value);
void r2_tail_000ec9c0_op(GenObj_t08_arg0_9862ea *value, s32 value2);
void r2_tail_000ed310_op(GenObj_t08_arg0_acbcb5 *value);
void r2_tail_000ed8cc_op(GenObj_t15_arg0_e53c01 *object, GenObj_t15_arg1_a510b8 *object2, u32 value3);
void r2_tail_000ed9dc_op(GenObj_tailfin_arg0_5c3159 *object, GenObj_tailfin_arg1_41449e *object2, u32 value3);
void r2_tail_000edae8_op(float value, R2TailAccumObj *obj);
void *r2_tail_000edb78_op(GenObj_t03_arg0_91f231 *value, u32 value2);
void r2_tail_000edc40_op(GenObj_t05_arg0_03cc66 *value);
void r2_tail_000edc98_op(GenObj_t04_arg0_53e4f1 *value);
void r2_tail_000eef90_op(u32 value, GenObj_t14_arg1_c76783 *object2, GenObj_t14_arg2_0e669a *object3, u32 value4, u32 value5, s32 value6);
void r2_tail_000ef140_op(GenObj_t14_arg0_fc5cb8 *value, GenObj_t14_arg1_dcc0bc *object2);
float r2_tail_000ef304_op(GenObj_t13_arg0_86e5b0 *value, GenObj_t13_arg1_7e298e *object2, s32 value3);
void r2_tail_000ef564_op(u32 value, s32 value2, GenObj_t15_arg2_6910d8 *value3, GenObj_t15_arg3_9135bc *value4);
void r2_tail_000ef60c_op(void *context, R2TailSortRec_000ef60c *records, s32 low, s32 high);
void r2_tail_000efbc4_op(GenObj_t18_arg0_0ccf56 *value, s32 value2, u32 value3);

static __inline__ __attribute__((unused)) s32 r2_allegrex_srem(s32 a, s32 b)
{
    if (b == 0) return a;
    if (b == -1) return 0;
    return a % b;
}
static __inline__ __attribute__((unused)) u32 r2_f32_bits(float f) { u32 v; __builtin_memcpy(&v, &f, 4); return v; }
static __inline__ __attribute__((unused)) float r2_bits_f32(u32 v) { float f; __builtin_memcpy(&f, &v, 4); return f; }
typedef struct R2TailObjA R2TailObjA;
typedef struct R2TailObjB R2TailObjB;
typedef struct R2TailObjC R2TailObjC;
typedef struct R2TailObjD R2TailObjD;
typedef struct R2TailObjE R2TailObjE;
typedef struct R2TailObjF R2TailObjF;
typedef struct R2TailObjG R2TailObjG;
typedef struct R2TailObjH R2TailObjH;
typedef struct R2TailObjI R2TailObjI;
typedef struct R2TailObjJ R2TailObjJ;
typedef struct R2TailObjK R2TailObjK;
typedef struct R2TailObjL R2TailObjL;
typedef struct R2TailObjM R2TailObjM;
typedef struct R2TailObjN R2TailObjN;
typedef struct R2TailObjO R2TailObjO;
typedef struct R2TailObjP R2TailObjP;
/* R2TailObjA: guest object layout at 0xa2628; 32 access sites */
typedef struct __attribute__((packed)) R2TailObjA {
    u32 u32_0; /* +0x0 */
    u32 u32_4; /* +0x4 */
    u32 u32_8; /* +0x8 */
    u32 u32_c; /* +0xc */
    s32 s32_10; /* +0x10 */
    u8 pad_14[0x4];
    s8 s8_18; /* +0x18 */
    u8 pad_19[0x17];
    float float_30; /* +0x30 */
    u32 u32_34; /* +0x34 */
    u32 u32_38; /* +0x38 */
    u8 pad_3c[0xea];
    s8 s8_126; /* +0x126 */
    u8 pad_127[0x27];
    s8 s8_14e; /* +0x14e */
    u8 pad_14f[0x12];
    s8 s8_161; /* +0x161 */
    s8 s8_162; /* +0x162 */
    s8 s8_163; /* +0x163 */
} R2TailObjA;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2TailObjA, u32_0) == 0x0, "R2TailObjA.u32_0 offset");
_Static_assert(offsetof(R2TailObjA, u32_4) == 0x4, "R2TailObjA.u32_4 offset");
_Static_assert(offsetof(R2TailObjA, u32_8) == 0x8, "R2TailObjA.u32_8 offset");
_Static_assert(offsetof(R2TailObjA, u32_c) == 0xc, "R2TailObjA.u32_c offset");
_Static_assert(offsetof(R2TailObjA, s32_10) == 0x10, "R2TailObjA.s32_10 offset");
_Static_assert(offsetof(R2TailObjA, s8_18) == 0x18, "R2TailObjA.s8_18 offset");
_Static_assert(offsetof(R2TailObjA, float_30) == 0x30, "R2TailObjA.float_30 offset");
_Static_assert(offsetof(R2TailObjA, u32_34) == 0x34, "R2TailObjA.u32_34 offset");
_Static_assert(offsetof(R2TailObjA, u32_38) == 0x38, "R2TailObjA.u32_38 offset");
_Static_assert(offsetof(R2TailObjA, s8_126) == 0x126, "R2TailObjA.s8_126 offset");
_Static_assert(offsetof(R2TailObjA, s8_14e) == 0x14e, "R2TailObjA.s8_14e offset");
_Static_assert(offsetof(R2TailObjA, s8_161) == 0x161, "R2TailObjA.s8_161 offset");
_Static_assert(offsetof(R2TailObjA, s8_162) == 0x162, "R2TailObjA.s8_162 offset");
_Static_assert(offsetof(R2TailObjA, s8_163) == 0x163, "R2TailObjA.s8_163 offset");
_Static_assert(sizeof(R2TailObjA) == 0x164, "R2TailObjA size");
#endif
/* R2TailObjB: guest object layout at 0xa55c8; 25 access sites */
typedef struct __attribute__((packed)) R2TailObjB {
    u32 u32_0; /* +0x0 */
    u32 u32_4; /* +0x4 */
    GT_PTR32(R2TailObjB) ptr_8; /* +0x8 */
    u32 u32_c; /* +0xc */
    u8 pad_10[0x1c];
    s8 s8_2c; /* +0x2c */
    u8 pad_2d[0x2];
    u8 u8_2f; /* +0x2f */
    u32 u32_30; /* +0x30 */
    u32 u32_34; /* +0x34 */
    u8 pad_38[0x1c];
    u32 u32_54; /* +0x54 */
    u8 pad_58[0xa8];
    u32 u32_100; /* +0x100 */
    u32 u32_104; /* +0x104 */
    u32 u32_108; /* +0x108 */
} R2TailObjB;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2TailObjB, u32_0) == 0x0, "R2TailObjB.u32_0 offset");
_Static_assert(offsetof(R2TailObjB, u32_4) == 0x4, "R2TailObjB.u32_4 offset");
_Static_assert(offsetof(R2TailObjB, ptr_8) == 0x8, "R2TailObjB.ptr_8 offset");
_Static_assert(offsetof(R2TailObjB, u32_c) == 0xc, "R2TailObjB.u32_c offset");
_Static_assert(offsetof(R2TailObjB, s8_2c) == 0x2c, "R2TailObjB.s8_2c offset");
_Static_assert(offsetof(R2TailObjB, u8_2f) == 0x2f, "R2TailObjB.u8_2f offset");
_Static_assert(offsetof(R2TailObjB, u32_30) == 0x30, "R2TailObjB.u32_30 offset");
_Static_assert(offsetof(R2TailObjB, u32_34) == 0x34, "R2TailObjB.u32_34 offset");
_Static_assert(offsetof(R2TailObjB, u32_54) == 0x54, "R2TailObjB.u32_54 offset");
_Static_assert(offsetof(R2TailObjB, u32_100) == 0x100, "R2TailObjB.u32_100 offset");
_Static_assert(offsetof(R2TailObjB, u32_104) == 0x104, "R2TailObjB.u32_104 offset");
_Static_assert(offsetof(R2TailObjB, u32_108) == 0x108, "R2TailObjB.u32_108 offset");
_Static_assert(sizeof(R2TailObjB) == 0x10c, "R2TailObjB size");
#endif
/* R2TailObjC: guest object layout at 0xa5f98; 10 access sites */
typedef struct __attribute__((packed)) R2TailObjC {
    u8 pad_0[0x3];
    s8 s8_3; /* +0x3 */
    u8 pad_4[0x4];
    GT_PTR32(R2TailObjC) ptr_8; /* +0x8 */
    GT_PTR32(R2TailObjC) ptr_c; /* +0xc */
    u32 u32_10; /* +0x10 */
    u32 u32_14; /* +0x14 */
    u8 pad_18[0x10];
    float float_28; /* +0x28 */
    u32 u32_2c; /* +0x2c */
    u32 u32_30; /* +0x30 */
    float float_34; /* +0x34 */
    float float_38; /* +0x38 */
    float float_3c; /* +0x3c */
    float float_40; /* +0x40 */
    float float_44; /* +0x44 */
    float float_48; /* +0x48 */
    float float_4c; /* +0x4c */
    u8 pad_50[0x4];
    float float_54; /* +0x54 */
    float float_58; /* +0x58 */
    u8 pad_5c[0x4];
    float float_60; /* +0x60 */
    float float_64; /* +0x64 */
    float float_68; /* +0x68 */
    float float_6c; /* +0x6c */
    u8 pad_70[0x62e];
    s8 s8_69e; /* +0x69e */
    u8 pad_69f[0x51];
    float float_6f0; /* +0x6f0 */
    float float_6f4; /* +0x6f4 */
    float float_6f8; /* +0x6f8 */
    u32 u32_6fc; /* +0x6fc */
    u32 u32_700; /* +0x700 */
} R2TailObjC;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2TailObjC, s8_3) == 0x3, "R2TailObjC.s8_3 offset");
_Static_assert(offsetof(R2TailObjC, ptr_8) == 0x8, "R2TailObjC.ptr_8 offset");
_Static_assert(offsetof(R2TailObjC, ptr_c) == 0xc, "R2TailObjC.ptr_c offset");
_Static_assert(offsetof(R2TailObjC, u32_10) == 0x10, "R2TailObjC.u32_10 offset");
_Static_assert(offsetof(R2TailObjC, u32_14) == 0x14, "R2TailObjC.u32_14 offset");
_Static_assert(offsetof(R2TailObjC, float_28) == 0x28, "R2TailObjC.float_28 offset");
_Static_assert(offsetof(R2TailObjC, u32_2c) == 0x2c, "R2TailObjC.u32_2c offset");
_Static_assert(offsetof(R2TailObjC, u32_30) == 0x30, "R2TailObjC.u32_30 offset");
_Static_assert(offsetof(R2TailObjC, float_34) == 0x34, "R2TailObjC.float_34 offset");
_Static_assert(offsetof(R2TailObjC, float_38) == 0x38, "R2TailObjC.float_38 offset");
_Static_assert(offsetof(R2TailObjC, float_3c) == 0x3c, "R2TailObjC.float_3c offset");
_Static_assert(offsetof(R2TailObjC, float_40) == 0x40, "R2TailObjC.float_40 offset");
_Static_assert(offsetof(R2TailObjC, float_44) == 0x44, "R2TailObjC.float_44 offset");
_Static_assert(offsetof(R2TailObjC, float_48) == 0x48, "R2TailObjC.float_48 offset");
_Static_assert(offsetof(R2TailObjC, float_4c) == 0x4c, "R2TailObjC.float_4c offset");
_Static_assert(offsetof(R2TailObjC, float_54) == 0x54, "R2TailObjC.float_54 offset");
_Static_assert(offsetof(R2TailObjC, float_58) == 0x58, "R2TailObjC.float_58 offset");
_Static_assert(offsetof(R2TailObjC, float_60) == 0x60, "R2TailObjC.float_60 offset");
_Static_assert(offsetof(R2TailObjC, float_64) == 0x64, "R2TailObjC.float_64 offset");
_Static_assert(offsetof(R2TailObjC, float_68) == 0x68, "R2TailObjC.float_68 offset");
_Static_assert(offsetof(R2TailObjC, float_6c) == 0x6c, "R2TailObjC.float_6c offset");
_Static_assert(offsetof(R2TailObjC, s8_69e) == 0x69e, "R2TailObjC.s8_69e offset");
_Static_assert(offsetof(R2TailObjC, float_6f0) == 0x6f0, "R2TailObjC.float_6f0 offset");
_Static_assert(offsetof(R2TailObjC, float_6f4) == 0x6f4, "R2TailObjC.float_6f4 offset");
_Static_assert(offsetof(R2TailObjC, float_6f8) == 0x6f8, "R2TailObjC.float_6f8 offset");
_Static_assert(offsetof(R2TailObjC, u32_6fc) == 0x6fc, "R2TailObjC.u32_6fc offset");
_Static_assert(offsetof(R2TailObjC, u32_700) == 0x700, "R2TailObjC.u32_700 offset");
_Static_assert(sizeof(R2TailObjC) == 0x704, "R2TailObjC size");
#endif
/* R2TailObjD: guest object layout at 0xaffc4; 28 access sites */
typedef struct __attribute__((packed)) R2TailObjD {
    u32 u32_0; /* +0x0 */
    u32 u32_4; /* +0x4 */
    u32 u32_8; /* +0x8 */
    s32 s32_c; /* +0xc */
    u16 u16_10; /* +0x10 */
    u8 u8_12; /* +0x12 */
    u8 u8_13; /* +0x13 */
    u8 pad_14[0x12];
    u8 u8_26; /* +0x26 */
    u8 pad_27[0x15];
    u8 u8_3c; /* +0x3c */
    u8 pad_3d[0x37];
    u32 u32_74; /* +0x74 */
    u8 pad_78[0x4];
    u32 u32_7c; /* +0x7c */
    u8 pad_80[0x118];
    s8 s8_198; /* +0x198 */
    s8 s8_199; /* +0x199 */
} R2TailObjD;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2TailObjD, u32_0) == 0x0, "R2TailObjD.u32_0 offset");
_Static_assert(offsetof(R2TailObjD, u32_4) == 0x4, "R2TailObjD.u32_4 offset");
_Static_assert(offsetof(R2TailObjD, u32_8) == 0x8, "R2TailObjD.u32_8 offset");
_Static_assert(offsetof(R2TailObjD, s32_c) == 0xc, "R2TailObjD.s32_c offset");
_Static_assert(offsetof(R2TailObjD, u16_10) == 0x10, "R2TailObjD.u16_10 offset");
_Static_assert(offsetof(R2TailObjD, u8_12) == 0x12, "R2TailObjD.u8_12 offset");
_Static_assert(offsetof(R2TailObjD, u8_13) == 0x13, "R2TailObjD.u8_13 offset");
_Static_assert(offsetof(R2TailObjD, u8_26) == 0x26, "R2TailObjD.u8_26 offset");
_Static_assert(offsetof(R2TailObjD, u8_3c) == 0x3c, "R2TailObjD.u8_3c offset");
_Static_assert(offsetof(R2TailObjD, u32_74) == 0x74, "R2TailObjD.u32_74 offset");
_Static_assert(offsetof(R2TailObjD, u32_7c) == 0x7c, "R2TailObjD.u32_7c offset");
_Static_assert(offsetof(R2TailObjD, s8_198) == 0x198, "R2TailObjD.s8_198 offset");
_Static_assert(offsetof(R2TailObjD, s8_199) == 0x199, "R2TailObjD.s8_199 offset");
_Static_assert(sizeof(R2TailObjD) == 0x19a, "R2TailObjD size");
#endif
/* R2TailObjE: guest object layout at 0xb7664; 2 access sites */
typedef struct __attribute__((packed)) R2TailObjE {
    u8 pad_0[0x28];
    s8 s8_28; /* +0x28 */
    u8 pad_29[0x1b];
    float float_44; /* +0x44 */
    float float_48; /* +0x48 */
} R2TailObjE;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2TailObjE, s8_28) == 0x28, "R2TailObjE.s8_28 offset");
_Static_assert(offsetof(R2TailObjE, float_44) == 0x44, "R2TailObjE.float_44 offset");
_Static_assert(offsetof(R2TailObjE, float_48) == 0x48, "R2TailObjE.float_48 offset");
_Static_assert(sizeof(R2TailObjE) == 0x4c, "R2TailObjE size");
#endif
/* R2TailObjF: guest object layout at 0xb7db8; 21 access sites */
typedef struct __attribute__((packed)) R2TailObjF {
    u8 pad_0[0x3];
    u8 u8_3; /* +0x3 */
    u32 u32_4; /* +0x4 */
    GT_PTR32(R2TailObjF) ptr_8; /* +0x8 */
    s32 s32_c; /* +0xc */
    u8 u8_10; /* +0x10 */
    u8 u8_11; /* +0x11 */
    u8 u8_12; /* +0x12 */
    u8 pad_13[0x2];
    u8 u8_15; /* +0x15 */
    u8 pad_16[0x2];
    GT_PTR32(R2TailObjF) ptr_18; /* +0x18 */
    u32 u32_1c; /* +0x1c */
    u32 u32_20; /* +0x20 */
    GT_PTR32(R2TailObjF) ptr_24; /* +0x24 */
    u8 pad_28[0x4];
    s32 s32_2c; /* +0x2c */
    u8 pad_30[0x24];
    u32 u32_54; /* +0x54 */
    u8 pad_58[0x10];
    u16 u16_68; /* +0x68 */
    u8 pad_6a[0x12];
    u32 u32_7c; /* +0x7c */
    u32 u32_80; /* +0x80 */
    u32 u32_84; /* +0x84 */
    u8 pad_88[0xe];
    s8 s8_96; /* +0x96 */
    s8 s8_97; /* +0x97 */
    s8 s8_98; /* +0x98 */
    s8 s8_99; /* +0x99 */
    u8 pad_9a[0x6];
    s8 s8_a0; /* +0xa0 */
    u8 pad_a1[0x3];
    u8 u8_a4; /* +0xa4 */
    u8 pad_a5[0x20b];
    GT_PTR32(R2TailObjF) ptr_2b0; /* +0x2b0 */
    u8 pad_2b4[0x3];
    u8 u8_2b7; /* +0x2b7 */
    u8 pad_2b8[0x2c];
    GT_PTR32(R2TailObjF) ptr_2e4; /* +0x2e4 */
    u8 pad_2e8[0x2e0];
    u32 u32_5c8; /* +0x5c8 */
} R2TailObjF;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2TailObjF, u8_3) == 0x3, "R2TailObjF.u8_3 offset");
_Static_assert(offsetof(R2TailObjF, u32_4) == 0x4, "R2TailObjF.u32_4 offset");
_Static_assert(offsetof(R2TailObjF, ptr_8) == 0x8, "R2TailObjF.ptr_8 offset");
_Static_assert(offsetof(R2TailObjF, s32_c) == 0xc, "R2TailObjF.s32_c offset");
_Static_assert(offsetof(R2TailObjF, u8_10) == 0x10, "R2TailObjF.u8_10 offset");
_Static_assert(offsetof(R2TailObjF, u8_11) == 0x11, "R2TailObjF.u8_11 offset");
_Static_assert(offsetof(R2TailObjF, u8_12) == 0x12, "R2TailObjF.u8_12 offset");
_Static_assert(offsetof(R2TailObjF, u8_15) == 0x15, "R2TailObjF.u8_15 offset");
_Static_assert(offsetof(R2TailObjF, ptr_18) == 0x18, "R2TailObjF.ptr_18 offset");
_Static_assert(offsetof(R2TailObjF, u32_1c) == 0x1c, "R2TailObjF.u32_1c offset");
_Static_assert(offsetof(R2TailObjF, u32_20) == 0x20, "R2TailObjF.u32_20 offset");
_Static_assert(offsetof(R2TailObjF, ptr_24) == 0x24, "R2TailObjF.ptr_24 offset");
_Static_assert(offsetof(R2TailObjF, s32_2c) == 0x2c, "R2TailObjF.s32_2c offset");
_Static_assert(offsetof(R2TailObjF, u32_54) == 0x54, "R2TailObjF.u32_54 offset");
_Static_assert(offsetof(R2TailObjF, u16_68) == 0x68, "R2TailObjF.u16_68 offset");
_Static_assert(offsetof(R2TailObjF, u32_7c) == 0x7c, "R2TailObjF.u32_7c offset");
_Static_assert(offsetof(R2TailObjF, u32_80) == 0x80, "R2TailObjF.u32_80 offset");
_Static_assert(offsetof(R2TailObjF, u32_84) == 0x84, "R2TailObjF.u32_84 offset");
_Static_assert(offsetof(R2TailObjF, s8_96) == 0x96, "R2TailObjF.s8_96 offset");
_Static_assert(offsetof(R2TailObjF, s8_97) == 0x97, "R2TailObjF.s8_97 offset");
_Static_assert(offsetof(R2TailObjF, s8_98) == 0x98, "R2TailObjF.s8_98 offset");
_Static_assert(offsetof(R2TailObjF, s8_99) == 0x99, "R2TailObjF.s8_99 offset");
_Static_assert(offsetof(R2TailObjF, s8_a0) == 0xa0, "R2TailObjF.s8_a0 offset");
_Static_assert(offsetof(R2TailObjF, u8_a4) == 0xa4, "R2TailObjF.u8_a4 offset");
_Static_assert(offsetof(R2TailObjF, ptr_2b0) == 0x2b0, "R2TailObjF.ptr_2b0 offset");
_Static_assert(offsetof(R2TailObjF, u8_2b7) == 0x2b7, "R2TailObjF.u8_2b7 offset");
_Static_assert(offsetof(R2TailObjF, ptr_2e4) == 0x2e4, "R2TailObjF.ptr_2e4 offset");
_Static_assert(offsetof(R2TailObjF, u32_5c8) == 0x5c8, "R2TailObjF.u32_5c8 offset");
_Static_assert(sizeof(R2TailObjF) == 0x5cc, "R2TailObjF size");
#endif
/* R2TailObjG: guest object layout at 0xb89a8; 2 access sites */
typedef struct __attribute__((packed)) R2TailObjG {
    u8 pad_0[0x4];
    GT_PTR32(R2TailObjG) ptr_4; /* +0x4 */
    u8 pad_8[0x6c4];
    float float_6cc; /* +0x6cc */
    float float_6d0; /* +0x6d0 */
    float float_6d4; /* +0x6d4 */
    u8 pad_6d8[0x18];
    float float_6f0; /* +0x6f0 */
    float float_6f4; /* +0x6f4 */
    float float_6f8; /* +0x6f8 */
} R2TailObjG;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2TailObjG, ptr_4) == 0x4, "R2TailObjG.ptr_4 offset");
_Static_assert(offsetof(R2TailObjG, float_6cc) == 0x6cc, "R2TailObjG.float_6cc offset");
_Static_assert(offsetof(R2TailObjG, float_6d0) == 0x6d0, "R2TailObjG.float_6d0 offset");
_Static_assert(offsetof(R2TailObjG, float_6d4) == 0x6d4, "R2TailObjG.float_6d4 offset");
_Static_assert(offsetof(R2TailObjG, float_6f0) == 0x6f0, "R2TailObjG.float_6f0 offset");
_Static_assert(offsetof(R2TailObjG, float_6f4) == 0x6f4, "R2TailObjG.float_6f4 offset");
_Static_assert(offsetof(R2TailObjG, float_6f8) == 0x6f8, "R2TailObjG.float_6f8 offset");
_Static_assert(sizeof(R2TailObjG) == 0x6fc, "R2TailObjG size");
#endif
/* R2TailObjH: guest object layout at 0xbfd5c; 1 access sites */
typedef struct __attribute__((packed)) R2TailObjH {
    u8 pad_0[0x44];
    float float_44; /* +0x44 */
    u8 pad_48[0x2];
    u8 u8_4a; /* +0x4a */
    u8 u8_4b; /* +0x4b */
    u8 pad_4c[0x5];
    s8 s8_51; /* +0x51 */
    u8 pad_52[0x6];
    float float_58; /* +0x58 */
    float float_5c; /* +0x5c */
    float float_60; /* +0x60 */
} R2TailObjH;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2TailObjH, float_44) == 0x44, "R2TailObjH.float_44 offset");
_Static_assert(offsetof(R2TailObjH, u8_4a) == 0x4a, "R2TailObjH.u8_4a offset");
_Static_assert(offsetof(R2TailObjH, u8_4b) == 0x4b, "R2TailObjH.u8_4b offset");
_Static_assert(offsetof(R2TailObjH, s8_51) == 0x51, "R2TailObjH.s8_51 offset");
_Static_assert(offsetof(R2TailObjH, float_58) == 0x58, "R2TailObjH.float_58 offset");
_Static_assert(offsetof(R2TailObjH, float_5c) == 0x5c, "R2TailObjH.float_5c offset");
_Static_assert(offsetof(R2TailObjH, float_60) == 0x60, "R2TailObjH.float_60 offset");
_Static_assert(sizeof(R2TailObjH) == 0x64, "R2TailObjH size");
#endif
/* R2TailObjI: guest object layout at 0xcaa7c; 3 access sites */
typedef struct __attribute__((packed)) R2TailObjI {
    u8 pad_0[0x14];
    float float_14; /* +0x14 */
    u32 u32_18; /* +0x18 */
    float float_1c; /* +0x1c */
    float float_20; /* +0x20 */
    float float_24; /* +0x24 */
    float float_28; /* +0x28 */
    float float_2c; /* +0x2c */
    float float_30; /* +0x30 */
    union __attribute__((packed)) {
        u32 u32_34; /* +0x34 */
        float float_34; /* +0x34 */
        u8 u8_34; /* +0x34 */
    };
    float float_38; /* +0x38 */
    float float_3c; /* +0x3c */
    float float_40; /* +0x40 */
    u8 u8_44; /* +0x44 */
    u8 u8_45; /* +0x45 */
    u8 u8_46; /* +0x46 */
    u8 u8_47; /* +0x47 */
    u8 u8_48; /* +0x48 */
    u8 u8_49; /* +0x49 */
    u16 u16_4a; /* +0x4a */
    u16 u16_4c; /* +0x4c */
    u16 u16_4e; /* +0x4e */
    float float_50; /* +0x50 */
    float float_54; /* +0x54 */
    float float_58; /* +0x58 */
    u32 u32_5c; /* +0x5c */
    u32 u32_60; /* +0x60 */
    u32 u32_64; /* +0x64 */
    u32 u32_68; /* +0x68 */
    u32 u32_6c; /* +0x6c */
    u32 u32_70; /* +0x70 */
    u32 u32_74; /* +0x74 */
    u32 u32_78; /* +0x78 */
    float float_7c; /* +0x7c */
    float float_80; /* +0x80 */
    float float_84; /* +0x84 */
    float float_88; /* +0x88 */
    float float_8c; /* +0x8c */
    float float_90; /* +0x90 */
} R2TailObjI;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2TailObjI, float_14) == 0x14, "R2TailObjI.float_14 offset");
_Static_assert(offsetof(R2TailObjI, u32_18) == 0x18, "R2TailObjI.u32_18 offset");
_Static_assert(offsetof(R2TailObjI, float_1c) == 0x1c, "R2TailObjI.float_1c offset");
_Static_assert(offsetof(R2TailObjI, float_20) == 0x20, "R2TailObjI.float_20 offset");
_Static_assert(offsetof(R2TailObjI, float_24) == 0x24, "R2TailObjI.float_24 offset");
_Static_assert(offsetof(R2TailObjI, float_28) == 0x28, "R2TailObjI.float_28 offset");
_Static_assert(offsetof(R2TailObjI, float_2c) == 0x2c, "R2TailObjI.float_2c offset");
_Static_assert(offsetof(R2TailObjI, float_30) == 0x30, "R2TailObjI.float_30 offset");
_Static_assert(offsetof(R2TailObjI, u32_34) == 0x34, "R2TailObjI.u32_34 offset");
_Static_assert(offsetof(R2TailObjI, float_34) == 0x34, "R2TailObjI.float_34 offset");
_Static_assert(offsetof(R2TailObjI, u8_34) == 0x34, "R2TailObjI.u8_34 offset");
_Static_assert(offsetof(R2TailObjI, float_38) == 0x38, "R2TailObjI.float_38 offset");
_Static_assert(offsetof(R2TailObjI, float_3c) == 0x3c, "R2TailObjI.float_3c offset");
_Static_assert(offsetof(R2TailObjI, float_40) == 0x40, "R2TailObjI.float_40 offset");
_Static_assert(offsetof(R2TailObjI, u8_44) == 0x44, "R2TailObjI.u8_44 offset");
_Static_assert(offsetof(R2TailObjI, u8_45) == 0x45, "R2TailObjI.u8_45 offset");
_Static_assert(offsetof(R2TailObjI, u8_46) == 0x46, "R2TailObjI.u8_46 offset");
_Static_assert(offsetof(R2TailObjI, u8_47) == 0x47, "R2TailObjI.u8_47 offset");
_Static_assert(offsetof(R2TailObjI, u8_48) == 0x48, "R2TailObjI.u8_48 offset");
_Static_assert(offsetof(R2TailObjI, u8_49) == 0x49, "R2TailObjI.u8_49 offset");
_Static_assert(offsetof(R2TailObjI, u16_4a) == 0x4a, "R2TailObjI.u16_4a offset");
_Static_assert(offsetof(R2TailObjI, u16_4c) == 0x4c, "R2TailObjI.u16_4c offset");
_Static_assert(offsetof(R2TailObjI, u16_4e) == 0x4e, "R2TailObjI.u16_4e offset");
_Static_assert(offsetof(R2TailObjI, float_50) == 0x50, "R2TailObjI.float_50 offset");
_Static_assert(offsetof(R2TailObjI, float_54) == 0x54, "R2TailObjI.float_54 offset");
_Static_assert(offsetof(R2TailObjI, float_58) == 0x58, "R2TailObjI.float_58 offset");
_Static_assert(offsetof(R2TailObjI, u32_5c) == 0x5c, "R2TailObjI.u32_5c offset");
_Static_assert(offsetof(R2TailObjI, u32_60) == 0x60, "R2TailObjI.u32_60 offset");
_Static_assert(offsetof(R2TailObjI, u32_64) == 0x64, "R2TailObjI.u32_64 offset");
_Static_assert(offsetof(R2TailObjI, u32_68) == 0x68, "R2TailObjI.u32_68 offset");
_Static_assert(offsetof(R2TailObjI, u32_6c) == 0x6c, "R2TailObjI.u32_6c offset");
_Static_assert(offsetof(R2TailObjI, u32_70) == 0x70, "R2TailObjI.u32_70 offset");
_Static_assert(offsetof(R2TailObjI, u32_74) == 0x74, "R2TailObjI.u32_74 offset");
_Static_assert(offsetof(R2TailObjI, u32_78) == 0x78, "R2TailObjI.u32_78 offset");
_Static_assert(offsetof(R2TailObjI, float_7c) == 0x7c, "R2TailObjI.float_7c offset");
_Static_assert(offsetof(R2TailObjI, float_80) == 0x80, "R2TailObjI.float_80 offset");
_Static_assert(offsetof(R2TailObjI, float_84) == 0x84, "R2TailObjI.float_84 offset");
_Static_assert(offsetof(R2TailObjI, float_88) == 0x88, "R2TailObjI.float_88 offset");
_Static_assert(offsetof(R2TailObjI, float_8c) == 0x8c, "R2TailObjI.float_8c offset");
_Static_assert(offsetof(R2TailObjI, float_90) == 0x90, "R2TailObjI.float_90 offset");
_Static_assert(sizeof(R2TailObjI) == 0x94, "R2TailObjI size");
#endif
/* R2TailObjJ: guest object layout at 0xcaa7c; 1 access sites */
typedef struct __attribute__((packed)) R2TailObjJ {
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
} R2TailObjJ;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2TailObjJ, u8_0) == 0x0, "R2TailObjJ.u8_0 offset");
_Static_assert(offsetof(R2TailObjJ, u8_1) == 0x1, "R2TailObjJ.u8_1 offset");
_Static_assert(offsetof(R2TailObjJ, u8_2) == 0x2, "R2TailObjJ.u8_2 offset");
_Static_assert(offsetof(R2TailObjJ, u8_3) == 0x3, "R2TailObjJ.u8_3 offset");
_Static_assert(offsetof(R2TailObjJ, u8_4) == 0x4, "R2TailObjJ.u8_4 offset");
_Static_assert(offsetof(R2TailObjJ, u8_5) == 0x5, "R2TailObjJ.u8_5 offset");
_Static_assert(offsetof(R2TailObjJ, u8_6) == 0x6, "R2TailObjJ.u8_6 offset");
_Static_assert(offsetof(R2TailObjJ, u8_7) == 0x7, "R2TailObjJ.u8_7 offset");
_Static_assert(offsetof(R2TailObjJ, u8_8) == 0x8, "R2TailObjJ.u8_8 offset");
_Static_assert(offsetof(R2TailObjJ, u8_9) == 0x9, "R2TailObjJ.u8_9 offset");
_Static_assert(offsetof(R2TailObjJ, u8_a) == 0xa, "R2TailObjJ.u8_a offset");
_Static_assert(offsetof(R2TailObjJ, u8_b) == 0xb, "R2TailObjJ.u8_b offset");
_Static_assert(offsetof(R2TailObjJ, u8_c) == 0xc, "R2TailObjJ.u8_c offset");
_Static_assert(offsetof(R2TailObjJ, u8_d) == 0xd, "R2TailObjJ.u8_d offset");
_Static_assert(offsetof(R2TailObjJ, u8_e) == 0xe, "R2TailObjJ.u8_e offset");
_Static_assert(offsetof(R2TailObjJ, u8_f) == 0xf, "R2TailObjJ.u8_f offset");
_Static_assert(offsetof(R2TailObjJ, u8_10) == 0x10, "R2TailObjJ.u8_10 offset");
_Static_assert(offsetof(R2TailObjJ, u8_11) == 0x11, "R2TailObjJ.u8_11 offset");
_Static_assert(offsetof(R2TailObjJ, u8_12) == 0x12, "R2TailObjJ.u8_12 offset");
_Static_assert(offsetof(R2TailObjJ, u8_13) == 0x13, "R2TailObjJ.u8_13 offset");
_Static_assert(offsetof(R2TailObjJ, u8_14) == 0x14, "R2TailObjJ.u8_14 offset");
_Static_assert(offsetof(R2TailObjJ, u8_15) == 0x15, "R2TailObjJ.u8_15 offset");
_Static_assert(offsetof(R2TailObjJ, u8_16) == 0x16, "R2TailObjJ.u8_16 offset");
_Static_assert(offsetof(R2TailObjJ, u8_17) == 0x17, "R2TailObjJ.u8_17 offset");
_Static_assert(offsetof(R2TailObjJ, u8_18) == 0x18, "R2TailObjJ.u8_18 offset");
_Static_assert(offsetof(R2TailObjJ, u8_19) == 0x19, "R2TailObjJ.u8_19 offset");
_Static_assert(offsetof(R2TailObjJ, u8_1a) == 0x1a, "R2TailObjJ.u8_1a offset");
_Static_assert(offsetof(R2TailObjJ, u8_1b) == 0x1b, "R2TailObjJ.u8_1b offset");
_Static_assert(offsetof(R2TailObjJ, u8_1c) == 0x1c, "R2TailObjJ.u8_1c offset");
_Static_assert(offsetof(R2TailObjJ, u8_1d) == 0x1d, "R2TailObjJ.u8_1d offset");
_Static_assert(offsetof(R2TailObjJ, u8_1e) == 0x1e, "R2TailObjJ.u8_1e offset");
_Static_assert(offsetof(R2TailObjJ, u8_1f) == 0x1f, "R2TailObjJ.u8_1f offset");
_Static_assert(offsetof(R2TailObjJ, u8_20) == 0x20, "R2TailObjJ.u8_20 offset");
_Static_assert(offsetof(R2TailObjJ, u8_21) == 0x21, "R2TailObjJ.u8_21 offset");
_Static_assert(offsetof(R2TailObjJ, u8_22) == 0x22, "R2TailObjJ.u8_22 offset");
_Static_assert(offsetof(R2TailObjJ, u8_23) == 0x23, "R2TailObjJ.u8_23 offset");
_Static_assert(offsetof(R2TailObjJ, u8_24) == 0x24, "R2TailObjJ.u8_24 offset");
_Static_assert(offsetof(R2TailObjJ, u8_25) == 0x25, "R2TailObjJ.u8_25 offset");
_Static_assert(sizeof(R2TailObjJ) == 0x26, "R2TailObjJ size");
#endif
/* R2TailObjK: guest object layout at 0xcdf88; 2 access sites */
typedef struct __attribute__((packed)) R2TailObjK {
    u8 pad_0[0x8];
    s32 arr_s32_8[1]; /* +0x8 */
} R2TailObjK;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2TailObjK, arr_s32_8) == 0x8, "R2TailObjK.arr_s32_8 offset");
_Static_assert(sizeof(R2TailObjK) == 0xc, "R2TailObjK size");
#endif
/* R2TailObjL: guest object layout at 0xd03a8; 1 access sites */
typedef struct __attribute__((packed)) R2TailObjL {
    u8 pad_0[0x78];
    u8 u8_78; /* +0x78 */
    u8 u8_79; /* +0x79 */
    u8 u8_7a; /* +0x7a */
} R2TailObjL;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2TailObjL, u8_78) == 0x78, "R2TailObjL.u8_78 offset");
_Static_assert(offsetof(R2TailObjL, u8_79) == 0x79, "R2TailObjL.u8_79 offset");
_Static_assert(offsetof(R2TailObjL, u8_7a) == 0x7a, "R2TailObjL.u8_7a offset");
_Static_assert(sizeof(R2TailObjL) == 0x7b, "R2TailObjL size");
#endif
/* R2TailObjM: guest object layout at 0xd2928; 49 access sites */
typedef struct __attribute__((packed)) R2TailObjM {
    union {
        struct __attribute__((packed)) {
        u8 l0_pad_0[0x2];
        u16 u16_2; /* +0x2 */
        u8 l0_pad_4[0x6];
        u16 u16_a; /* +0xa */
        u8 u8_c; /* +0xc */
        u8 l0_pad_d[0x3];
        u16 u16_10; /* +0x10 */
        u8 l0_pad_12[0x2];
        u32 u32_14; /* +0x14 */
        u8 l0_pad_18[0x2];
        u8 u8_1a; /* +0x1a */
        u8 u8_1b; /* +0x1b */
        u8 l0_pad_1c[0x2];
        s8 s8_1e; /* +0x1e */
        u8 l0_pad_1f[0x9];
        u8 u8_28; /* +0x28 */
        u8 l0_pad_29[0x7];
        s64 s64_30; /* +0x30 */
        u32 u32_38; /* +0x38 */
        s32 s32_3c; /* +0x3c */
        u32 u32_40; /* +0x40 */
        s32 s32_44; /* +0x44 */
        u8 l0_pad_48[0x30];
        s8 arr_s8_78[1]; /* +0x78 */
        u8 l0_pad_79[0x1f];
        u32 u32_98; /* +0x98 */
        u8 l0_pad_9c[0x4];
        u32 u32_a0; /* +0xa0 */
        s32 s32_a4; /* +0xa4 */
        u8 l0_pad_a8[0x18];
        s32 s32_c0; /* +0xc0 */
        u8 l0_pad_c4[0x6c];
        GT_PTR32(R2TailObjM) ptr_130; /* +0x130 */
        u8 l0_pad_134[0x18];
        u32 u32_14c; /* +0x14c */
        u8 l0_pad_150[0x465];
        u8 u8_5b5; /* +0x5b5 */
        s8 s8_5b6; /* +0x5b6 */
        s8 s8_5b7; /* +0x5b7 */
        u8 l0_pad_5b8[0x60];
        u32 u32_618; /* +0x618 */
        u8 l0_pad_61c[0x14];
        s32 s32_630; /* +0x630 */
        u8 l0_pad_634[0xc];
        u32 u32_640; /* +0x640 */
        };
        struct __attribute__((packed)) {
        u8 l1_pad_0[0x34];
        s32 s32_34; /* +0x34 */
        };
    };
} R2TailObjM;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2TailObjM, u16_2) == 0x2, "R2TailObjM.u16_2 offset");
_Static_assert(offsetof(R2TailObjM, u16_a) == 0xa, "R2TailObjM.u16_a offset");
_Static_assert(offsetof(R2TailObjM, u8_c) == 0xc, "R2TailObjM.u8_c offset");
_Static_assert(offsetof(R2TailObjM, u16_10) == 0x10, "R2TailObjM.u16_10 offset");
_Static_assert(offsetof(R2TailObjM, u32_14) == 0x14, "R2TailObjM.u32_14 offset");
_Static_assert(offsetof(R2TailObjM, u8_1a) == 0x1a, "R2TailObjM.u8_1a offset");
_Static_assert(offsetof(R2TailObjM, u8_1b) == 0x1b, "R2TailObjM.u8_1b offset");
_Static_assert(offsetof(R2TailObjM, s8_1e) == 0x1e, "R2TailObjM.s8_1e offset");
_Static_assert(offsetof(R2TailObjM, u8_28) == 0x28, "R2TailObjM.u8_28 offset");
_Static_assert(offsetof(R2TailObjM, s64_30) == 0x30, "R2TailObjM.s64_30 offset");
_Static_assert(offsetof(R2TailObjM, s32_34) == 0x34, "R2TailObjM.s32_34 offset");
_Static_assert(offsetof(R2TailObjM, u32_38) == 0x38, "R2TailObjM.u32_38 offset");
_Static_assert(offsetof(R2TailObjM, s32_3c) == 0x3c, "R2TailObjM.s32_3c offset");
_Static_assert(offsetof(R2TailObjM, u32_40) == 0x40, "R2TailObjM.u32_40 offset");
_Static_assert(offsetof(R2TailObjM, s32_44) == 0x44, "R2TailObjM.s32_44 offset");
_Static_assert(offsetof(R2TailObjM, arr_s8_78) == 0x78, "R2TailObjM.arr_s8_78 offset");
_Static_assert(offsetof(R2TailObjM, u32_98) == 0x98, "R2TailObjM.u32_98 offset");
_Static_assert(offsetof(R2TailObjM, u32_a0) == 0xa0, "R2TailObjM.u32_a0 offset");
_Static_assert(offsetof(R2TailObjM, s32_a4) == 0xa4, "R2TailObjM.s32_a4 offset");
_Static_assert(offsetof(R2TailObjM, s32_c0) == 0xc0, "R2TailObjM.s32_c0 offset");
_Static_assert(offsetof(R2TailObjM, ptr_130) == 0x130, "R2TailObjM.ptr_130 offset");
_Static_assert(offsetof(R2TailObjM, u32_14c) == 0x14c, "R2TailObjM.u32_14c offset");
_Static_assert(offsetof(R2TailObjM, u8_5b5) == 0x5b5, "R2TailObjM.u8_5b5 offset");
_Static_assert(offsetof(R2TailObjM, s8_5b6) == 0x5b6, "R2TailObjM.s8_5b6 offset");
_Static_assert(offsetof(R2TailObjM, s8_5b7) == 0x5b7, "R2TailObjM.s8_5b7 offset");
_Static_assert(offsetof(R2TailObjM, u32_618) == 0x618, "R2TailObjM.u32_618 offset");
_Static_assert(offsetof(R2TailObjM, s32_630) == 0x630, "R2TailObjM.s32_630 offset");
_Static_assert(offsetof(R2TailObjM, u32_640) == 0x640, "R2TailObjM.u32_640 offset");
_Static_assert(sizeof(R2TailObjM) == 0x644, "R2TailObjM size");
#endif
/* R2TailObjN: guest object layout at 0xe46d0; 7 access sites */
typedef struct __attribute__((packed)) R2TailObjN {
    s32 s32_0; /* +0x0 */
    u8 pad_4[0x1];
    s8 s8_5; /* +0x5 */
    u8 pad_6[0xd];
    u8 u8_13; /* +0x13 */
    u8 u8_14; /* +0x14 */
    u8 pad_15[0x28];
    s8 s8_3d; /* +0x3d */
    s8 s8_3e; /* +0x3e */
    u8 pad_3f[0x15];
    u8 u8_54; /* +0x54 */
    u8 pad_55[0x24b];
    s8 s8_2a0; /* +0x2a0 */
    s8 s8_2a1; /* +0x2a1 */
    u8 pad_2a2[0x2];
    s32 s32_2a4; /* +0x2a4 */
    u8 pad_2a8[0xc];
    s8 s8_2b4; /* +0x2b4 */
    u8 pad_2b5[0x2f];
    GT_PTR32(R2TailObjN) ptr_2e4; /* +0x2e4 */
} R2TailObjN;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2TailObjN, s32_0) == 0x0, "R2TailObjN.s32_0 offset");
_Static_assert(offsetof(R2TailObjN, s8_5) == 0x5, "R2TailObjN.s8_5 offset");
_Static_assert(offsetof(R2TailObjN, u8_13) == 0x13, "R2TailObjN.u8_13 offset");
_Static_assert(offsetof(R2TailObjN, u8_14) == 0x14, "R2TailObjN.u8_14 offset");
_Static_assert(offsetof(R2TailObjN, s8_3d) == 0x3d, "R2TailObjN.s8_3d offset");
_Static_assert(offsetof(R2TailObjN, s8_3e) == 0x3e, "R2TailObjN.s8_3e offset");
_Static_assert(offsetof(R2TailObjN, u8_54) == 0x54, "R2TailObjN.u8_54 offset");
_Static_assert(offsetof(R2TailObjN, s8_2a0) == 0x2a0, "R2TailObjN.s8_2a0 offset");
_Static_assert(offsetof(R2TailObjN, s8_2a1) == 0x2a1, "R2TailObjN.s8_2a1 offset");
_Static_assert(offsetof(R2TailObjN, s32_2a4) == 0x2a4, "R2TailObjN.s32_2a4 offset");
_Static_assert(offsetof(R2TailObjN, s8_2b4) == 0x2b4, "R2TailObjN.s8_2b4 offset");
_Static_assert(offsetof(R2TailObjN, ptr_2e4) == 0x2e4, "R2TailObjN.ptr_2e4 offset");
_Static_assert(sizeof(R2TailObjN) == 0x2e8, "R2TailObjN size");
#endif
/* R2TailObjO: guest object layout at 0xebd04; 5 access sites */
typedef struct __attribute__((packed)) R2TailObjO {
    u8 pad_0[0x4];
    u32 u32_4; /* +0x4 */
    u32 u32_8; /* +0x8 */
    s32 s32_c; /* +0xc */
    u8 pad_10[0x8];
    u32 u32_18; /* +0x18 */
    u32 u32_1c; /* +0x1c */
    u32 u32_20; /* +0x20 */
    u32 u32_24; /* +0x24 */
    u32 u32_28; /* +0x28 */
    u32 u32_2c; /* +0x2c */
    u8 pad_30[0x9c];
    GT_PTR32(R2TailObjO) ptr_cc; /* +0xcc */
} R2TailObjO;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2TailObjO, u32_4) == 0x4, "R2TailObjO.u32_4 offset");
_Static_assert(offsetof(R2TailObjO, u32_8) == 0x8, "R2TailObjO.u32_8 offset");
_Static_assert(offsetof(R2TailObjO, s32_c) == 0xc, "R2TailObjO.s32_c offset");
_Static_assert(offsetof(R2TailObjO, u32_18) == 0x18, "R2TailObjO.u32_18 offset");
_Static_assert(offsetof(R2TailObjO, u32_1c) == 0x1c, "R2TailObjO.u32_1c offset");
_Static_assert(offsetof(R2TailObjO, u32_20) == 0x20, "R2TailObjO.u32_20 offset");
_Static_assert(offsetof(R2TailObjO, u32_24) == 0x24, "R2TailObjO.u32_24 offset");
_Static_assert(offsetof(R2TailObjO, u32_28) == 0x28, "R2TailObjO.u32_28 offset");
_Static_assert(offsetof(R2TailObjO, u32_2c) == 0x2c, "R2TailObjO.u32_2c offset");
_Static_assert(offsetof(R2TailObjO, ptr_cc) == 0xcc, "R2TailObjO.ptr_cc offset");
_Static_assert(sizeof(R2TailObjO) == 0xd0, "R2TailObjO size");
#endif
/* R2TailObjP: guest object layout at 0xecfbc; 1 access sites */
typedef struct __attribute__((packed)) R2TailObjP {
    u8 pad_0[0x1c];
    u16 u16_1c; /* +0x1c */
    u16 u16_1e; /* +0x1e */
    u8 pad_20[0x14];
    u16 u16_34; /* +0x34 */
} R2TailObjP;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2TailObjP, u16_1c) == 0x1c, "R2TailObjP.u16_1c offset");
_Static_assert(offsetof(R2TailObjP, u16_1e) == 0x1e, "R2TailObjP.u16_1e offset");
_Static_assert(offsetof(R2TailObjP, u16_34) == 0x34, "R2TailObjP.u16_34 offset");
_Static_assert(sizeof(R2TailObjP) == 0x36, "R2TailObjP size");
#endif

void r2_tail_000a2628_op(u32 value, R2TailObjA *self);
u32 r2_tail_000a38b4_op(R2TailObjA *self, R2TailObjA *other);
void r2_tail_000a4b64_op(R2TailObjA *self, R2TailObjA *other);
s32 r2_tail_000a4be4_op(R2TailObjA *self, R2TailObjA *other);
void r2_tail_000a4d4c_op(R2TailObjA *self, R2TailObjA *other, R2TailObjA *third);
float r2_tail_000a4e30_op(R2TailObjA *self);
float r2_tail_000a4f34_op(R2TailObjA *self);
float r2_tail_000a4fe8_op(R2TailObjA *self);
u32 r2_tail_000a51a0_op(R2TailObjA *self);
u32 r2_tail_000a51f4_op(R2TailObjA *self);
u32 r2_tail_000a522c_op(R2TailObjA *self);
u32 r2_tail_000a5264_op(R2TailObjA *self);
u32 r2_tail_000a529c_op(R2TailObjA *self);
u32 r2_tail_000a52d0_op(R2TailObjA *self);
u32 r2_tail_000a530c_op(R2TailObjA *self);
u32 r2_tail_000a5344_op(R2TailObjA *self);
u32 r2_tail_000a537c_op(R2TailObjA *self);
u32 r2_tail_000a5410_op(R2TailObjA *self);
u32 r2_tail_000a54c8_op(R2TailObjA *self);
void r2_tail_000a55c8_op(R2TailObjB *self, R2TailObjA *other);
float r2_tail_000a56fc_op(R2TailObjB *self);
void r2_tail_000a57a0_op(R2TailObjB *self, R2TailObjA *other);
void r2_tail_000a57f8_op(R2TailObjB *self, R2TailObjB *other);
float r2_tail_000a5858_op(R2TailObjB *self);
float r2_tail_000a588c_op(R2TailObjB *self);
void r2_tail_000a5944_op(R2TailObjB *self, R2TailObjA *other);
u32 r2_tail_000a5a0c_op(R2TailObjB *self);
u32 r2_tail_000a5a50_op(void *object1);
u32 r2_tail_000a5ab4_op(void *object1);
u32 r2_tail_000a5af0_op(void *object1);
u32 r2_tail_000a5cbc_op(void *object1);
u32 r2_tail_000a5cfc_op(void *object1);
u64 r2_tail_000a5e48_op(R2TailObjB *self);
void r2_tail_000a5f98_op(R2TailObjC *self, R2TailObjA *other);
u32 r2_tail_000a615c_op(R2TailObjA *self);
void r2_tail_000a6698_op(R2TailObjA *self);
u32 r2_tail_000ac4f4_op(u32 value, u32 value_b);
void r2_tail_000affc4_op(R2TailObjD *self, s32 value);
void r2_tail_000b0080_op(R2TailObjD *self, u32 value_word);
void r2_tail_000b0100_op(R2TailObjD *self);
void r2_tail_000b02c8_op(R2TailObjD *self, s32 value);
u32 r2_tail_000b04a4_op(R2TailObjC *self);
void *r2_tail_000b0568_op(s32 value, u32 value_b);
void r2_tail_000b0740_op(R2TailObjC *self);
s32 r2_tail_000b1de0_op(R2TailObjD *self);
s32 r2_tail_000b1e24_op(R2TailObjD *self);
float r2_tail_000b7664_op(float value, R2TailObjE *self, R2TailObjE *other);
s32 r2_tail_000b7db8_op(R2TailObjF *self);
void r2_tail_000b7e4c_op(u32 value, R2TailObjF *self);
u32 r2_tail_000b89a8_op(R2TailObjG *self);
void r2_tail_000bb94c_op(u32 value_word, R2TailObjF *self);
void r2_tail_000bf858_op(R2TailObjF *self, R2TailObjC *other);
void r2_tail_000bfd5c_op(R2TailObjC *self, R2TailObjC *other, s32 value, u32 value_b_word, R2TailObjH *third);
float r2_tail_000c0b30_op(u32 value, u32 value_b);
void r2_tail_000c0d20_op(R2TailObjF *self);
void r2_tail_000c0d28_op(R2TailObjF *self);
s32 r2_tail_000c751c_op(void);
s32 r2_tail_000c7938_op(void);
void r2_tail_000c7e6c_op(void);
void r2_tail_000c95dc_op(u32 value);
void r2_tail_000caa7c_op(R2TailObjI *self, R2TailObjJ *other);
typedef struct R2TailShift {
    u8 pad_0[0x2a4];
    s32 words_2a4[0x11];
} R2TailShift;
_Static_assert(offsetof(R2TailShift, words_2a4) == 0x2a4, "R2TailShift words_2a4");
typedef struct R2TailEmbedded30 {
    u8 bytes_0[0x24];
} R2TailEmbedded30;
typedef struct R2TailInitObj {
    u8 pad_0[0x13];
    u8 byte_13;
    u8 byte_14;
    u8 pad_15[0x1b];
    R2TailEmbedded30 target_30;
    u8 byte_54;
    u8 pad_55[0x293];
} R2TailInitObj;
_Static_assert(offsetof(R2TailInitObj, byte_13) == 0x13, "R2TailInitObj byte_13");
_Static_assert(offsetof(R2TailInitObj, byte_14) == 0x14, "R2TailInitObj byte_14");
_Static_assert(offsetof(R2TailInitObj, target_30) == 0x30, "R2TailInitObj target_30");
_Static_assert(offsetof(R2TailInitObj, byte_54) == 0x54, "R2TailInitObj byte_54");
_Static_assert(sizeof(R2TailInitObj) == 0x2e8, "R2TailInitObj size");
extern void r2_ext_000cc8b0(void *target);
void r2_tail_000cde14_op(s32 value);
void r2_tail_000cdf30_op(R2TailObjD *self);
u32 r2_tail_000cdf88_op(R2TailObjK *self, u32 offset);
void r2_tail_000d0310_op(s32 value);
void r2_tail_000d035c_op(s32 value);
void r2_tail_000d03a8_op(R2TailObjL *self);
void r2_tail_000d041c_op(s32 value);
void r2_tail_000d046c_op(s32 value);
void r2_tail_000d0508_op(s32 value, u32 value_b);
void r2_tail_000d0570_op(s32 value, u32 value_b);
void r2_tail_000d064c_op(u32 value, u32 value_b, u32 value_c);
void r2_tail_000d0fd8_op(R2TailObjD *self, u32 value2, u32 value3);
void r2_tail_000d0fe4_op(R2TailObjD *self, u32 value2, u32 value3);
void *r2_tail_000d0ff0_op(R2TailObjD *self);
u32 r2_tail_000d2928_op(R2TailObjM *self, u32 value, u32 value_b_word);
u32 r2_tail_000d2958_op(R2TailObjM *self, u32 value2);
void r2_tail_000d29d0_op(R2TailObjM *self, u32 value, u32 value_b, u32 value_c);
void r2_tail_000d2ad0_op(R2TailObjM *self);
u32 r2_tail_000d2b38_op(R2TailObjM *self);
void r2_tail_000d2fb8_op(R2TailObjM *self, u32 value2, u32 value3, u32 value4);
void r2_tail_000d5c34_op(R2TailObjM *self, u32 value2, u32 value3);
u32 r2_tail_000d5c50_op(R2TailObjM *self);
u64 r2_tail_000d5c70_op(R2TailObjM *self);
u32 r2_tail_000d5ccc_op(R2TailObjM *self);
u32 r2_tail_000d5ef8_op(R2TailObjM *self);
u32 r2_tail_000d5f2c_op(R2TailObjM *self, u32 value2);
s32 r2_tail_000d5ffc_op(R2TailObjM *self, s32 value);
s32 r2_tail_000d6030_op(R2TailObjM *self, s32 value);
void r2_tail_000d62f4_op(R2TailObjM *self, u32 value, u32 value_b, s32 value_c);
u64 r2_tail_000d6394_op(R2TailObjM *self);
u32 r2_tail_000d63ec_op(R2TailObjM *self);
s32 r2_tail_000d6424_op(R2TailObjM *self, s32 value);
float r2_tail_000d6460_op(R2TailObjM *self);
void r2_tail_000d6550_op(R2TailObjM *self, s32 value, s32 value_b, u32 value_c);
void r2_tail_000d6704_op(R2TailObjM *self, s32 value);
void r2_tail_000d674c_op(R2TailObjM *self, s32 value);
s32 r2_tail_000d6880_op(R2TailObjM *self);
void r2_tail_000d6a40_op(R2TailObjM *self, s32 value, u32 value_b);
u32 r2_tail_000d6a64_op(R2TailObjM *self, s32 value);
u32 r2_tail_000d6aa4_op(R2TailObjM *self);
s32 r2_tail_000d6db4_op(R2TailObjM *self);
u32 r2_tail_000d6f90_op(R2TailObjM *self, u32 value2);
u64 r2_tail_000d7018_op(R2TailObjM *self);
s32 r2_tail_000d7208_op(R2TailObjM *self, u32 offset);
u32 r2_tail_000d72c8_op(R2TailObjM *self, u32 value2);
void r2_tail_000d74a8_op(R2TailObjM *self, u32 value_word);
u32 r2_tail_000d756c_op(R2TailObjM *self, u32 value, u32 value_b);
u32 r2_tail_000d7810_op(R2TailObjM *self, s32 value);
void r2_tail_000d7974_op(R2TailObjM *self);
void r2_tail_000d8718_op(R2TailObjM *self);
void r2_tail_000d8ef4_op(R2TailObjM *self, s32 value);
void r2_tail_000d8f58_op(u32 value, R2TailObjM *self);
s32 r2_tail_000e0b48_op(R2TailObjD *self, u32 value2);
u32 r2_tail_000e30e4_op(R2TailObjD *self);
u32 r2_tail_000e311c_op(R2TailObjD *self);
u32 r2_tail_000e31b0_op(R2TailObjD *self);
u32 r2_tail_000e3228_op(R2TailObjD *self);
u32 r2_tail_000e3284_op(R2TailObjF *self);
u32 r2_tail_000e3380_op(R2TailObjD *self);
u32 r2_tail_000e33bc_op(R2TailObjD *self);
u32 r2_tail_000e33f8_op(R2TailObjD *self);
u32 r2_tail_000e3468_op(R2TailObjD *self);
u32 r2_tail_000e34a0_op(R2TailObjD *self);
u32 r2_tail_000e350c_op(R2TailObjD *self);
u32 r2_tail_000e3568_op(R2TailObjD *self);
u32 r2_tail_000e4108_op(R2TailObjF *self);
u32 r2_tail_000e46d0_op(R2TailObjN *self, R2TailObjN *other, R2TailObjN *third);
void r2_tail_000e49cc_op(R2TailInitObj *self);
void r2_tail_000e4a0c_op(R2TailShift *base, u32 index);
void r2_tail_000e4c88_op(R2TailObjF *self);
s32 r2_tail_000e93f4_op(u32 value, u32 value_b);
void r2_tail_000eb524_op(void *object1);
u32 r2_tail_000ebd04_op(R2TailObjO *self, s32 value);
void r2_tail_000ecfbc_op(R2TailObjP *self);
float r2_tail_000ed21c_op(R2TailObjI *self);
u32 r2_tail_000ed358_op(R2TailObjI *self);
void r2_tail_000ee9a8_op(R2TailObjO *self, R2TailObjO *other);
void r2_tail_000ef254_op(u32 value, R2TailObjO *self, u32 value_b, s32 value_c);

/* Hand-written tail helpers: typed views and callee ABI declarations. */
typedef struct R2TailPoint {
    float x;
    float y;
} R2TailPoint;
struct R2TailPoly {
    R2TailPoint vertex[8];
    u32 count;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2TailPoly, count) == 0x40, "R2TailPoly.count offset");
#endif

typedef struct R2TailBuffer_000ba160 {
    u32 length;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R2TailBuffer_000ba160;
typedef struct R2TailEntry_000ba160 {
    u8 pad_0[2];
    s8 f_2;
} R2TailEntry_000ba160;
typedef struct R2TailOwner_000ba160 {
    u8 pad_0[0x1360];
    float f_1360;
} R2TailOwner_000ba160;
typedef struct R2TailState_000ba160 {
    u8 pad_0[0x10];
    u8 f_10;
    u8 f_11;
    u8 f_12;
    u8 f_13;
    u8 pad_14[4];
    float f_18;
    float f_1c;
} R2TailState_000ba160;
struct R2TailObj_000ba160 {
    u8 pad_0[4];
    GT_PTR32(R2TailOwner_000ba160) owner;
    u8 pad_8[0x14];
    u32 source;
    u8 pad_20[4];
    GT_PTR32(R2TailState_000ba160) state;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2TailObj_000ba160, owner) == 0x4, "R2TailObj_000ba160.owner offset");
_Static_assert(offsetof(R2TailObj_000ba160, source) == 0x1c, "R2TailObj_000ba160.source offset");
_Static_assert(offsetof(R2TailObj_000ba160, state) == 0x24, "R2TailObj_000ba160.state offset");
_Static_assert(offsetof(R2TailState_000ba160, f_10) == 0x10, "R2TailState_000ba160.f_10 offset");
_Static_assert(offsetof(R2TailState_000ba160, f_11) == 0x11, "R2TailState_000ba160.f_11 offset");
_Static_assert(offsetof(R2TailState_000ba160, f_12) == 0x12, "R2TailState_000ba160.f_12 offset");
_Static_assert(offsetof(R2TailState_000ba160, f_13) == 0x13, "R2TailState_000ba160.f_13 offset");
_Static_assert(offsetof(R2TailState_000ba160, f_18) == 0x18, "R2TailState_000ba160.f_18 offset");
_Static_assert(offsetof(R2TailState_000ba160, f_1c) == 0x1c, "R2TailState_000ba160.f_1c offset");
#endif

typedef struct R2TailSlotA_000c7bc8 {
    u8 pad_0[8];
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
    u32 f_1c;
    u8 pad_20[8];
} R2TailSlotA_000c7bc8;
typedef struct R2TailViewA_000c7bc8 {
    R2TailSlotA_000c7bc8 slots[36];
} R2TailViewA_000c7bc8;
typedef struct R2TailSlotB_000c7bc8 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u8 pad_c[0x1c];
} R2TailSlotB_000c7bc8;
typedef struct R2TailViewB_000c7bc8 {
    u8 pad_0[0x20];
    R2TailSlotB_000c7bc8 slots[36];
} R2TailViewB_000c7bc8;
typedef union R2TailViews_000c7bc8 {
    R2TailViewA_000c7bc8 view_a;
    R2TailViewB_000c7bc8 view_b;
} R2TailViews_000c7bc8;
typedef struct R2TailRecC_000c7bc8 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
    float f_1c;
    u32 f_20;
} R2TailRecC_000c7bc8;
struct R2TailObj_000c7bc8 {
    u8 pad_0[0x2c];
    u32 f_2c;
    R2TailViews_000c7bc8 views;
    u8 pad_5f0[0x4c];
    u32 f_63c;
    R2TailRecC_000c7bc8 rec_c[36];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2TailObj_000c7bc8, f_2c) == 0x2c, "R2TailObj_000c7bc8.f_2c offset");
_Static_assert(offsetof(R2TailObj_000c7bc8, views) == 0x30, "R2TailObj_000c7bc8.views offset");
_Static_assert(offsetof(R2TailObj_000c7bc8, f_63c) == 0x63c, "R2TailObj_000c7bc8.f_63c offset");
_Static_assert(offsetof(R2TailObj_000c7bc8, rec_c) == 0x640, "R2TailObj_000c7bc8.rec_c offset");
_Static_assert(sizeof(R2TailObj_000c7bc8) == 0xb50, "R2TailObj_000c7bc8 size");
#endif

typedef struct R2TailD1e80Inner_000d4154 {
    u8 pad_0[0x28];
    u32 f_28;
    u32 f_2c;
} R2TailD1e80Inner_000d4154;
typedef struct R2TailD1e80Arg_000d4154 {
    GT_PTR32(R2TailD1e80Inner_000d4154) f_0;
    u8 pad_4[0xc];
} R2TailD1e80Arg_000d4154;
struct R2TailObj_000d4154 {
    u32 f_0;
    R2TailD1e80Arg_000d4154 data_4;
    u32 f_14;
    u8 pad_18[0x68c];
    u8 field_6a4[0x1c];
    u64 f_6c0;
    u8 pad_6c8[4];
    u8 field_6cc[4];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2TailObj_000d4154, data_4) == 0x4, "R2TailObj_000d4154.data_4 offset");
_Static_assert(offsetof(R2TailObj_000d4154, f_14) == 0x14, "R2TailObj_000d4154.f_14 offset");
_Static_assert(offsetof(R2TailObj_000d4154, field_6a4) == 0x6a4, "R2TailObj_000d4154.field_6a4 offset");
_Static_assert(offsetof(R2TailObj_000d4154, f_6c0) == 0x6c0, "R2TailObj_000d4154.f_6c0 offset");
_Static_assert(offsetof(R2TailObj_000d4154, field_6cc) == 0x6cc, "R2TailObj_000d4154.field_6cc offset");
#endif

struct R2TailSortRec_000ef60c {
    u32 f_0;
    u32 f_4;
    float key;
    u32 f_c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2TailSortRec_000ef60c, key) == 0x8, "R2TailSortRec_000ef60c.key offset");
_Static_assert(sizeof(R2TailSortRec_000ef60c) == 0x10, "R2TailSortRec_000ef60c size");
#endif

extern void r2_fn_000b757c(void *object);
extern void r2_fn_000c10b8(void *object, u32 value2, u32 value3);
extern void *r2_fn_000c10c4(void *object, s32 value2);
extern s32 r2_fn_000c1324(void *object, s32 value2);
extern float r2_fn_000b9ee0(void *object, s32 value2);
extern u8 r2_fn_000d5fac(void *object);
extern u32 r2_fn_0015e4fc(void *object);
extern u64 r2_fn_000d1e80(void *object);
extern void r2_fn_000fa2b4(u32 value);
extern void r2_fn_00324c74(void *object);
#endif
