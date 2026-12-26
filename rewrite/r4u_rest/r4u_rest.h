/* GT PSP EBOOT (EU UCES01245 v2.00) - Range 4u rest helpers. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef GT_R4U_REST_H
#define GT_R4U_REST_H
#include "../include/gt_types.h"

typedef void (*R4uCode)(void);

typedef struct R4uObj_0024012c_object3 R4uObj_0024012c_object3;
typedef struct R4uObj_0024012c_ptr R4uObj_0024012c_ptr;
typedef struct R4uObj_002407a0_object2 R4uObj_002407a0_object2;
typedef struct R4uObj_0024e96c_object2 R4uObj_0024e96c_object2;
typedef struct R4uObj_0024f2a0_object2 R4uObj_0024f2a0_object2;
typedef struct R4uObj_0025124c_object2 R4uObj_0025124c_object2;
typedef struct R4uObj_00252b28_object2 R4uObj_00252b28_object2;
typedef struct R4uObj_00254a8c_object2 R4uObj_00254a8c_object2;
typedef struct R4uObj_00256638_object2 R4uObj_00256638_object2;
typedef struct R4uObj_00257930_object R4uObj_00257930_object;
typedef struct R4uObj_00257970_object R4uObj_00257970_object;
typedef struct R4uObj_002579ec_object R4uObj_002579ec_object;
typedef struct R4uObj_00257a08_value R4uObj_00257a08_value;
typedef struct R4uObj_00257a28_value R4uObj_00257a28_value;
typedef struct R4uObj_00257ad8_object R4uObj_00257ad8_object;
typedef struct R4uObj_00259228_object2 R4uObj_00259228_object2;
typedef struct R4uObj_002597a0_object R4uObj_002597a0_object;
typedef struct R4uObj_00259c48_object2 R4uObj_00259c48_object2;
typedef struct R4uObj_0025b800_object2 R4uObj_0025b800_object2;
typedef struct R4uObj_0025cce4_object2 R4uObj_0025cce4_object2;
typedef struct R4uObj_0025d018_value2 R4uObj_0025d018_value2;
typedef struct R4uObj_0025d018_tmp2 R4uObj_0025d018_tmp2;
typedef struct R4uObj_0025d310_object R4uObj_0025d310_object;
typedef struct R4uObj_0025d59c_value R4uObj_0025d59c_value;
typedef struct R4uObj_0025d714_value R4uObj_0025d714_value;
typedef struct R4uObj_0025d838_value2 R4uObj_0025d838_value2;
typedef struct R4uObj_0025d838_value R4uObj_0025d838_value;
typedef struct R4uObj_0025d91c_value R4uObj_0025d91c_value;
typedef struct R4uObj_0025db0c_object2 R4uObj_0025db0c_object2;
typedef struct R4uObj_0025dd78_value R4uObj_0025dd78_value;
typedef struct R4uObj_0025dd78_tmp R4uObj_0025dd78_tmp;
typedef struct R4uObjNest_0025dd78_1 R4uObjNest_0025dd78_1;
typedef struct R4uObj_0025ddd4_value R4uObj_0025ddd4_value;
typedef struct R4uObj_0025ddd4_tmp R4uObj_0025ddd4_tmp;
typedef struct R4uObjNest_0025ddd4_1 R4uObjNest_0025ddd4_1;
typedef struct R4uObjNest_0025de58_1 R4uObjNest_0025de58_1;
typedef struct R4uObj_0025dedc_value2 R4uObj_0025dedc_value2;
typedef struct R4uObj_0025dedc_value R4uObj_0025dedc_value;
typedef struct R4uObj_0025dedc_tmp3 R4uObj_0025dedc_tmp3;
typedef struct R4uObj_0025e010_object R4uObj_0025e010_object;
typedef struct R4uObj_0025e2cc_value2 R4uObj_0025e2cc_value2;
typedef struct R4uObj_0025e5e8_value2 R4uObj_0025e5e8_value2;
typedef struct R4uObj_0025e9fc_object R4uObj_0025e9fc_object;
typedef struct R4uObj_0025ec54_value R4uObj_0025ec54_value;
typedef struct R4uObjNest_0025ec54_1 R4uObjNest_0025ec54_1;
typedef struct R4uObj_0025ed08_value R4uObj_0025ed08_value;
typedef struct R4uObjNest_0025ed08_1 R4uObjNest_0025ed08_1;
typedef struct R4uObjNest_0025ed08_2 R4uObjNest_0025ed08_2;
typedef struct R4uObj_0025edc8_value R4uObj_0025edc8_value;
typedef struct R4uObj_0025edc8_tmp4 R4uObj_0025edc8_tmp4;
typedef struct R4uObj_0025edc8_tmp3 R4uObj_0025edc8_tmp3;
typedef struct R4uObj_0025edc8_tmp7 R4uObj_0025edc8_tmp7;
typedef struct R4uObj_0025edc8_tmp5 R4uObj_0025edc8_tmp5;
typedef struct R4uObj_0025edc8_tmp2 R4uObj_0025edc8_tmp2;
typedef struct R4uObjNest_0025edc8_1 R4uObjNest_0025edc8_1;
typedef struct R4uObjNest_0025edc8_2 R4uObjNest_0025edc8_2;
typedef struct R4uObjNest_0025edc8_3 R4uObjNest_0025edc8_3;
typedef struct R4uObj_0025f5e0_value2 R4uObj_0025f5e0_value2;
typedef struct R4uObj_0025f5e0_value R4uObj_0025f5e0_value;
typedef struct R4uObj_0025f5e0_tmp4 R4uObj_0025f5e0_tmp4;
typedef struct R4uObj_0025f714_value2 R4uObj_0025f714_value2;
typedef struct R4uObj_0025f714_value R4uObj_0025f714_value;
typedef struct R4uObj_0025f714_tmp4 R4uObj_0025f714_tmp4;
typedef struct R4uObj_0025f848_value2 R4uObj_0025f848_value2;
typedef struct R4uObj_0025f848_value R4uObj_0025f848_value;
typedef struct R4uObj_0025f848_tmp3 R4uObj_0025f848_tmp3;
typedef struct R4uObj_0025ff1c_value R4uObj_0025ff1c_value;
typedef struct R4uObj_0025ff1c_ptr R4uObj_0025ff1c_ptr;
typedef struct R4uFrame_0024012c R4uFrame_0024012c;
typedef struct R4uVt_0024012c_ptr R4uVt_0024012c_ptr;
typedef struct R4uFrame_002407a0 R4uFrame_002407a0;
typedef struct R4uFrame_00248848 R4uFrame_00248848;
typedef struct R4uFrame_0024e96c R4uFrame_0024e96c;
typedef struct R4uFrame_0024f2a0 R4uFrame_0024f2a0;
typedef struct R4uFrame_0025124c R4uFrame_0025124c;
typedef struct R4uFrame_00252b28 R4uFrame_00252b28;
typedef struct R4uFrame_00254a8c R4uFrame_00254a8c;
typedef struct R4uFrame_00256638 R4uFrame_00256638;
typedef struct R4uVt_00257930_object R4uVt_00257930_object;
typedef struct R4uVt_00257970_object R4uVt_00257970_object;
typedef struct R4uFrame_00259228 R4uFrame_00259228;
typedef struct R4uFrame_00259c48 R4uFrame_00259c48;
typedef struct R4uFrame_00259ee8 R4uFrame_00259ee8;
typedef struct R4uFrame_0025b800 R4uFrame_0025b800;
typedef struct R4uFrame_0025cce4 R4uFrame_0025cce4;
typedef struct R4uFrame_0025d018 R4uFrame_0025d018;
typedef struct R4uFrame_0025d310 R4uFrame_0025d310;
typedef struct R4uVt_0025d310_object R4uVt_0025d310_object;
typedef struct R4uFrame_0025db0c R4uFrame_0025db0c;
typedef struct R4uFrame_0025de58 R4uFrame_0025de58;
typedef struct R4uFrame_0025dedc R4uFrame_0025dedc;
typedef struct R4uFrame_0025e010 R4uFrame_0025e010;
typedef struct R4uVt_0025e010_object R4uVt_0025e010_object;
typedef struct R4uFrame_0025e17c R4uFrame_0025e17c;
typedef struct R4uFrame_0025e2cc R4uFrame_0025e2cc;
typedef struct R4uFrame_0025e3b8 R4uFrame_0025e3b8;
typedef struct R4uFrame_0025e468 R4uFrame_0025e468;
typedef struct R4uFrame_0025e518 R4uFrame_0025e518;
typedef struct R4uFrame_0025e5e8 R4uFrame_0025e5e8;
typedef struct R4uFrame_0025e6f8 R4uFrame_0025e6f8;
typedef struct R4uFrame_0025e7a8 R4uFrame_0025e7a8;
typedef struct R4uFrame_0025e858 R4uFrame_0025e858;
typedef struct R4uFrame_0025ec54 R4uFrame_0025ec54;
typedef struct R4uFrame_0025ed08 R4uFrame_0025ed08;
typedef struct R4uFrame_0025edc8 R4uFrame_0025edc8;
typedef struct R4uFrame_0025f5e0 R4uFrame_0025f5e0;
typedef struct R4uFrame_0025f714 R4uFrame_0025f714;
typedef struct R4uFrame_0025f848 R4uFrame_0025f848;

struct R4uFrame_0024012c {
    u32 f_40[4];
};
_Static_assert(offsetof(R4uFrame_0024012c, f_40) == 0x0, "R4uFrame_0024012c.f_40");

typedef u32 (*R4uVfn_0024012c_1)(void *, u32);

typedef u32 (*R4uVfn_0024012c_2)(void *);

struct R4uVt_0024012c_ptr {
    u8 pad_0[60];
    GT_FNPTR32(R4uVfn_0024012c_2) f_3c;
    u8 pad_40[152];
    GT_FNPTR32(R4uVfn_0024012c_2) f_d8;
    GT_FNPTR32(R4uVfn_0024012c_1) f_dc;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0024012c_ptr, f_3c) == 0x3c, "R4uVt_0024012c_ptr.f_3c");
_Static_assert(offsetof(R4uVt_0024012c_ptr, f_d8) == 0xd8, "R4uVt_0024012c_ptr.f_d8");
_Static_assert(offsetof(R4uVt_0024012c_ptr, f_dc) == 0xdc, "R4uVt_0024012c_ptr.f_dc");
#endif

struct R4uFrame_002407a0 {
    s32 f_30[4];
};
_Static_assert(offsetof(R4uFrame_002407a0, f_30) == 0x0, "R4uFrame_002407a0.f_30");

struct R4uFrame_00248848 {
    u32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_00248848, f_20) == 0x0, "R4uFrame_00248848.f_20");

struct R4uFrame_0024e96c {
    s32 f_30[4];
};
_Static_assert(offsetof(R4uFrame_0024e96c, f_30) == 0x0, "R4uFrame_0024e96c.f_30");

struct R4uFrame_0024f2a0 {
    s32 f_30[4];
};
_Static_assert(offsetof(R4uFrame_0024f2a0, f_30) == 0x0, "R4uFrame_0024f2a0.f_30");

struct R4uFrame_0025124c {
    s32 f_30[4];
};
_Static_assert(offsetof(R4uFrame_0025124c, f_30) == 0x0, "R4uFrame_0025124c.f_30");

struct R4uFrame_00252b28 {
    s32 f_30[4];
};
_Static_assert(offsetof(R4uFrame_00252b28, f_30) == 0x0, "R4uFrame_00252b28.f_30");

struct R4uFrame_00254a8c {
    s32 f_30[4];
};
_Static_assert(offsetof(R4uFrame_00254a8c, f_30) == 0x0, "R4uFrame_00254a8c.f_30");

struct R4uFrame_00256638 {
    s32 f_30[4];
};
_Static_assert(offsetof(R4uFrame_00256638, f_30) == 0x0, "R4uFrame_00256638.f_30");

typedef u32 (*R4uVfn_00257930_1)(void *);

struct R4uVt_00257930_object {
    u8 pad_0[4];
    GT_FNPTR32(R4uVfn_00257930_1) f_4;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00257930_object, f_4) == 0x4, "R4uVt_00257930_object.f_4");
#endif

typedef void (*R4uVfn_00257970_1)(void *);

struct R4uVt_00257970_object {
    u8 pad_0[8];
    GT_FNPTR32(R4uVfn_00257970_1) f_8;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00257970_object, f_8) == 0x8, "R4uVt_00257970_object.f_8");
#endif

struct R4uFrame_00259228 {
    s32 f_30[4];
};
_Static_assert(offsetof(R4uFrame_00259228, f_30) == 0x0, "R4uFrame_00259228.f_30");

struct R4uFrame_00259c48 {
    s32 f_30[4];
};
_Static_assert(offsetof(R4uFrame_00259c48, f_30) == 0x0, "R4uFrame_00259c48.f_30");

struct R4uFrame_00259ee8 {
    u32 f_30[4];
    u8 pad_10[0x10];
};
_Static_assert(offsetof(R4uFrame_00259ee8, f_30) == 0x0, "R4uFrame_00259ee8.f_30");

struct R4uFrame_0025b800 {
    s32 f_30[4];
};
_Static_assert(offsetof(R4uFrame_0025b800, f_30) == 0x0, "R4uFrame_0025b800.f_30");

struct R4uFrame_0025cce4 {
    s32 f_30[4];
};
_Static_assert(offsetof(R4uFrame_0025cce4, f_30) == 0x0, "R4uFrame_0025cce4.f_30");

struct R4uFrame_0025d018 {
    u8 f_30[16];
};
_Static_assert(offsetof(R4uFrame_0025d018, f_30) == 0x0, "R4uFrame_0025d018.f_30");

struct R4uFrame_0025d310 {
    u8 f_20;
    u8 f_1f[3];
    GT_PTR32(u8) f_1c[3];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0025d310, f_20) == 0x0, "R4uFrame_0025d310.f_20");
_Static_assert(offsetof(R4uFrame_0025d310, f_1f) == 0x1, "R4uFrame_0025d310.f_1f");
_Static_assert(offsetof(R4uFrame_0025d310, f_1c) == 0x4, "R4uFrame_0025d310.f_1c");
#endif

typedef void (*R4uFp_0025d310_ptr)(void *, void *);

struct R4uVt_0025d310_object {
    u8 pad_0[264];
    GT_FNPTR32(R4uFp_0025d310_ptr) f_108;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025d310_object, f_108) == 0x108, "R4uVt_0025d310_object.f_108");
#endif

struct R4uFrame_0025db0c {
    s32 f_30[4];
};
_Static_assert(offsetof(R4uFrame_0025db0c, f_30) == 0x0, "R4uFrame_0025db0c.f_30");

struct R4uFrame_0025de58 {
    GT_PTR32(R4uObjNest_0025de58_1) f_20;
    u32 f_1c[3];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0025de58, f_20) == 0x0, "R4uFrame_0025de58.f_20");
_Static_assert(offsetof(R4uFrame_0025de58, f_1c) == 0x4, "R4uFrame_0025de58.f_1c");
#endif

struct R4uFrame_0025dedc {
    GT_PTR32(void) f_30;
    u32 f_2c[3];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0025dedc, f_30) == 0x0, "R4uFrame_0025dedc.f_30");
_Static_assert(offsetof(R4uFrame_0025dedc, f_2c) == 0x4, "R4uFrame_0025dedc.f_2c");
#endif

struct R4uFrame_0025e010 {
    u8 f_30;
    u8 f_2f[3];
    GT_PTR32(u8) f_2c[3];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0025e010, f_30) == 0x0, "R4uFrame_0025e010.f_30");
_Static_assert(offsetof(R4uFrame_0025e010, f_2f) == 0x1, "R4uFrame_0025e010.f_2f");
_Static_assert(offsetof(R4uFrame_0025e010, f_2c) == 0x4, "R4uFrame_0025e010.f_2c");
#endif

typedef void (*R4uFp_0025e010_ptr)(void *, void *);

struct R4uVt_0025e010_object {
    u8 pad_0[264];
    GT_FNPTR32(R4uFp_0025e010_ptr) f_108;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025e010_object, f_108) == 0x108, "R4uVt_0025e010_object.f_108");
#endif

struct R4uFrame_0025e17c {
    u8 f_30[4];
    u8 f_2c[4];
    GT_PTR32(void) f_28[2];
    u8 pad_10[0x10];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0025e17c, f_30) == 0x0, "R4uFrame_0025e17c.f_30");
_Static_assert(offsetof(R4uFrame_0025e17c, f_2c) == 0x4, "R4uFrame_0025e17c.f_2c");
_Static_assert(offsetof(R4uFrame_0025e17c, f_28) == 0x8, "R4uFrame_0025e17c.f_28");
#endif

struct R4uFrame_0025e2cc {
    u8 f_40[4];
    u8 f_3c[4];
    GT_PTR32(void) f_38;
    u8 f_34[20];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0025e2cc, f_40) == 0x0, "R4uFrame_0025e2cc.f_40");
_Static_assert(offsetof(R4uFrame_0025e2cc, f_3c) == 0x4, "R4uFrame_0025e2cc.f_3c");
_Static_assert(offsetof(R4uFrame_0025e2cc, f_38) == 0x8, "R4uFrame_0025e2cc.f_38");
_Static_assert(offsetof(R4uFrame_0025e2cc, f_34) == 0xc, "R4uFrame_0025e2cc.f_34");
#endif

struct R4uFrame_0025e3b8 {
    u8 f_30[4];
    u8 f_2c[4];
    GT_PTR32(void) f_28[2];
    u8 pad_10[0x10];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0025e3b8, f_30) == 0x0, "R4uFrame_0025e3b8.f_30");
_Static_assert(offsetof(R4uFrame_0025e3b8, f_2c) == 0x4, "R4uFrame_0025e3b8.f_2c");
_Static_assert(offsetof(R4uFrame_0025e3b8, f_28) == 0x8, "R4uFrame_0025e3b8.f_28");
#endif

struct R4uFrame_0025e468 {
    u8 f_30[4];
    u8 f_2c[4];
    GT_PTR32(void) f_28[2];
    u8 pad_10[0x10];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0025e468, f_30) == 0x0, "R4uFrame_0025e468.f_30");
_Static_assert(offsetof(R4uFrame_0025e468, f_2c) == 0x4, "R4uFrame_0025e468.f_2c");
_Static_assert(offsetof(R4uFrame_0025e468, f_28) == 0x8, "R4uFrame_0025e468.f_28");
#endif

struct R4uFrame_0025e518 {
    u8 f_30[4];
    u8 f_2c[4];
    GT_PTR32(void) f_28[2];
    u8 pad_10[0x10];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0025e518, f_30) == 0x0, "R4uFrame_0025e518.f_30");
_Static_assert(offsetof(R4uFrame_0025e518, f_2c) == 0x4, "R4uFrame_0025e518.f_2c");
_Static_assert(offsetof(R4uFrame_0025e518, f_28) == 0x8, "R4uFrame_0025e518.f_28");
#endif

struct R4uFrame_0025e5e8 {
    u8 f_30[4];
    u8 f_2c[4];
    u8 f_28[4];
    GT_PTR32(void) f_24;
    u8 pad_10[0x10];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0025e5e8, f_30) == 0x0, "R4uFrame_0025e5e8.f_30");
_Static_assert(offsetof(R4uFrame_0025e5e8, f_2c) == 0x4, "R4uFrame_0025e5e8.f_2c");
_Static_assert(offsetof(R4uFrame_0025e5e8, f_28) == 0x8, "R4uFrame_0025e5e8.f_28");
_Static_assert(offsetof(R4uFrame_0025e5e8, f_24) == 0xc, "R4uFrame_0025e5e8.f_24");
#endif

struct R4uFrame_0025e6f8 {
    u8 f_30[4];
    u8 f_2c[4];
    GT_PTR32(void) f_28[2];
    u8 pad_10[0x10];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0025e6f8, f_30) == 0x0, "R4uFrame_0025e6f8.f_30");
_Static_assert(offsetof(R4uFrame_0025e6f8, f_2c) == 0x4, "R4uFrame_0025e6f8.f_2c");
_Static_assert(offsetof(R4uFrame_0025e6f8, f_28) == 0x8, "R4uFrame_0025e6f8.f_28");
#endif

struct R4uFrame_0025e7a8 {
    u8 f_30[4];
    u8 f_2c[4];
    GT_PTR32(void) f_28[2];
    u8 pad_10[0x10];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0025e7a8, f_30) == 0x0, "R4uFrame_0025e7a8.f_30");
_Static_assert(offsetof(R4uFrame_0025e7a8, f_2c) == 0x4, "R4uFrame_0025e7a8.f_2c");
_Static_assert(offsetof(R4uFrame_0025e7a8, f_28) == 0x8, "R4uFrame_0025e7a8.f_28");
#endif

struct R4uFrame_0025e858 {
    u8 f_30[4];
    u8 f_2c[4];
    GT_PTR32(void) f_28[2];
    u8 pad_10[0x10];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0025e858, f_30) == 0x0, "R4uFrame_0025e858.f_30");
_Static_assert(offsetof(R4uFrame_0025e858, f_2c) == 0x4, "R4uFrame_0025e858.f_2c");
_Static_assert(offsetof(R4uFrame_0025e858, f_28) == 0x8, "R4uFrame_0025e858.f_28");
#endif

struct R4uFrame_0025ec54 {
    GT_PTR32(void) f_20[4];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0025ec54, f_20) == 0x0, "R4uFrame_0025ec54.f_20");
#endif

struct R4uFrame_0025ed08 {
    GT_PTR32(void) f_20[4];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0025ed08, f_20) == 0x0, "R4uFrame_0025ed08.f_20");
#endif

struct R4uFrame_0025edc8 {
    u8 f_b0[4];
    u8 f_ac[4];
    u8 f_a8[4];
    u8 f_a4[4];
    u8 f_a0[4];
    u8 f_9c[4];
    u8 f_98[4];
    u8 f_94[4];
    u8 f_90[4];
    u8 f_8c[4];
    u8 f_88[4];
    u8 f_84[4];
    u8 f_80[4];
    u8 f_7c[4];
    u8 f_78[4];
    u8 f_74[4];
    u8 f_70[4];
    u32 f_6c;
    GT_PTR32(u8) f_68;
    GT_PTR32(void) f_64;
    GT_PTR32(R4uObj_0025edc8_tmp4) f_60;
    GT_PTR32(R4uObj_0025edc8_tmp4) f_5c;
    GT_PTR32(R4uObj_0025edc8_tmp4) f_58;
    GT_PTR32(void) f_54;
    GT_PTR32(R4uObj_0025edc8_tmp3) f_50;
    GT_PTR32(R4uObj_0025edc8_tmp4) f_4c;
    u32 f_48;
    s32 f_44;
    s32 f_40;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0025edc8, f_b0) == 0x0, "R4uFrame_0025edc8.f_b0");
_Static_assert(offsetof(R4uFrame_0025edc8, f_ac) == 0x4, "R4uFrame_0025edc8.f_ac");
_Static_assert(offsetof(R4uFrame_0025edc8, f_a8) == 0x8, "R4uFrame_0025edc8.f_a8");
_Static_assert(offsetof(R4uFrame_0025edc8, f_a4) == 0xc, "R4uFrame_0025edc8.f_a4");
_Static_assert(offsetof(R4uFrame_0025edc8, f_a0) == 0x10, "R4uFrame_0025edc8.f_a0");
_Static_assert(offsetof(R4uFrame_0025edc8, f_9c) == 0x14, "R4uFrame_0025edc8.f_9c");
_Static_assert(offsetof(R4uFrame_0025edc8, f_98) == 0x18, "R4uFrame_0025edc8.f_98");
_Static_assert(offsetof(R4uFrame_0025edc8, f_94) == 0x1c, "R4uFrame_0025edc8.f_94");
_Static_assert(offsetof(R4uFrame_0025edc8, f_90) == 0x20, "R4uFrame_0025edc8.f_90");
_Static_assert(offsetof(R4uFrame_0025edc8, f_8c) == 0x24, "R4uFrame_0025edc8.f_8c");
_Static_assert(offsetof(R4uFrame_0025edc8, f_88) == 0x28, "R4uFrame_0025edc8.f_88");
_Static_assert(offsetof(R4uFrame_0025edc8, f_84) == 0x2c, "R4uFrame_0025edc8.f_84");
_Static_assert(offsetof(R4uFrame_0025edc8, f_80) == 0x30, "R4uFrame_0025edc8.f_80");
_Static_assert(offsetof(R4uFrame_0025edc8, f_7c) == 0x34, "R4uFrame_0025edc8.f_7c");
_Static_assert(offsetof(R4uFrame_0025edc8, f_78) == 0x38, "R4uFrame_0025edc8.f_78");
_Static_assert(offsetof(R4uFrame_0025edc8, f_74) == 0x3c, "R4uFrame_0025edc8.f_74");
_Static_assert(offsetof(R4uFrame_0025edc8, f_70) == 0x40, "R4uFrame_0025edc8.f_70");
_Static_assert(offsetof(R4uFrame_0025edc8, f_6c) == 0x44, "R4uFrame_0025edc8.f_6c");
_Static_assert(offsetof(R4uFrame_0025edc8, f_68) == 0x48, "R4uFrame_0025edc8.f_68");
_Static_assert(offsetof(R4uFrame_0025edc8, f_64) == 0x4c, "R4uFrame_0025edc8.f_64");
_Static_assert(offsetof(R4uFrame_0025edc8, f_60) == 0x50, "R4uFrame_0025edc8.f_60");
_Static_assert(offsetof(R4uFrame_0025edc8, f_5c) == 0x54, "R4uFrame_0025edc8.f_5c");
_Static_assert(offsetof(R4uFrame_0025edc8, f_58) == 0x58, "R4uFrame_0025edc8.f_58");
_Static_assert(offsetof(R4uFrame_0025edc8, f_54) == 0x5c, "R4uFrame_0025edc8.f_54");
_Static_assert(offsetof(R4uFrame_0025edc8, f_50) == 0x60, "R4uFrame_0025edc8.f_50");
_Static_assert(offsetof(R4uFrame_0025edc8, f_4c) == 0x64, "R4uFrame_0025edc8.f_4c");
_Static_assert(offsetof(R4uFrame_0025edc8, f_48) == 0x68, "R4uFrame_0025edc8.f_48");
_Static_assert(offsetof(R4uFrame_0025edc8, f_44) == 0x6c, "R4uFrame_0025edc8.f_44");
_Static_assert(offsetof(R4uFrame_0025edc8, f_40) == 0x70, "R4uFrame_0025edc8.f_40");
#endif

struct R4uFrame_0025f5e0 {
    GT_PTR32(void) f_30;
    u32 f_2c[3];
    u8 pad_10[8];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0025f5e0, f_30) == 0x0, "R4uFrame_0025f5e0.f_30");
_Static_assert(offsetof(R4uFrame_0025f5e0, f_2c) == 0x4, "R4uFrame_0025f5e0.f_2c");
#endif

struct R4uFrame_0025f714 {
    GT_PTR32(void) f_30;
    u32 f_2c[3];
    u8 pad_10[8];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0025f714, f_30) == 0x0, "R4uFrame_0025f714.f_30");
_Static_assert(offsetof(R4uFrame_0025f714, f_2c) == 0x4, "R4uFrame_0025f714.f_2c");
#endif

struct R4uFrame_0025f848 {
    GT_PTR32(void) f_30;
    u32 f_2c[3];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0025f848, f_30) == 0x0, "R4uFrame_0025f848.f_30");
_Static_assert(offsetof(R4uFrame_0025f848, f_2c) == 0x4, "R4uFrame_0025f848.f_2c");
#endif

struct R4uObj_0024012c_object3 {
    GT_PTR32(R4uObj_0024012c_ptr) f_0;
    GT_PTR32(R4uObj_0024012c_ptr) f_4;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024012c_object3, f_0) == 0x0, "R4uObj_0024012c_object3.f_0");
_Static_assert(offsetof(R4uObj_0024012c_object3, f_4) == 0x4, "R4uObj_0024012c_object3.f_4");
#endif

struct R4uObj_0024012c_ptr {
    GT_PTR32(R4uVt_0024012c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024012c_ptr, f_0) == 0x0, "R4uObj_0024012c_ptr.f_0");
#endif

struct R4uObj_002407a0_object2 {
    GT_PTR32(void) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002407a0_object2, f_0) == 0x0, "R4uObj_002407a0_object2.f_0");
#endif

struct R4uObj_0024e96c_object2 {
    GT_PTR32(void) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024e96c_object2, f_0) == 0x0, "R4uObj_0024e96c_object2.f_0");
#endif

struct R4uObj_0024f2a0_object2 {
    GT_PTR32(void) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024f2a0_object2, f_0) == 0x0, "R4uObj_0024f2a0_object2.f_0");
#endif

struct R4uObj_0025124c_object2 {
    GT_PTR32(void) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025124c_object2, f_0) == 0x0, "R4uObj_0025124c_object2.f_0");
#endif

struct R4uObj_00252b28_object2 {
    GT_PTR32(void) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00252b28_object2, f_0) == 0x0, "R4uObj_00252b28_object2.f_0");
#endif

struct R4uObj_00254a8c_object2 {
    GT_PTR32(void) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00254a8c_object2, f_0) == 0x0, "R4uObj_00254a8c_object2.f_0");
#endif

struct R4uObj_00256638_object2 {
    GT_PTR32(void) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00256638_object2, f_0) == 0x0, "R4uObj_00256638_object2.f_0");
#endif

struct R4uObj_00257930_object {
    GT_PTR32(R4uVt_00257930_object) f_0;
    u8 pad_4[4];
    s32 f_8;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00257930_object, f_0) == 0x0, "R4uObj_00257930_object.f_0");
_Static_assert(offsetof(R4uObj_00257930_object, f_8) == 0x8, "R4uObj_00257930_object.f_8");
#endif

struct R4uObj_00257970_object {
    GT_PTR32(R4uVt_00257970_object) f_0;
    s32 f_4;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00257970_object, f_0) == 0x0, "R4uObj_00257970_object.f_0");
_Static_assert(offsetof(R4uObj_00257970_object, f_4) == 0x4, "R4uObj_00257970_object.f_4");
#endif

struct R4uObj_002579ec_object {
    GT_PTR32(void) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002579ec_object, f_0) == 0x0, "R4uObj_002579ec_object.f_0");
#endif

struct R4uObj_00257a08_value {
    u8 pad_0[8];
    s32 f_8;
};

_Static_assert(offsetof(R4uObj_00257a08_value, f_8) == 0x8, "R4uObj_00257a08_value.f_8");

struct R4uObj_00257a28_value {
    u8 pad_0[4];
    s32 f_4;
};

_Static_assert(offsetof(R4uObj_00257a28_value, f_4) == 0x4, "R4uObj_00257a28_value.f_4");

struct R4uObj_00257ad8_object {
    GT_PTR32(void) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00257ad8_object, f_0) == 0x0, "R4uObj_00257ad8_object.f_0");
#endif

struct R4uObj_00259228_object2 {
    GT_PTR32(void) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00259228_object2, f_0) == 0x0, "R4uObj_00259228_object2.f_0");
#endif

struct R4uObj_002597a0_object {
    GT_PTR32(void) f_0;
    u8 pad_4[20];
    u32 f_18;
    u32 f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002597a0_object, f_0) == 0x0, "R4uObj_002597a0_object.f_0");
_Static_assert(offsetof(R4uObj_002597a0_object, f_18) == 0x18, "R4uObj_002597a0_object.f_18");
_Static_assert(offsetof(R4uObj_002597a0_object, f_1c) == 0x1c, "R4uObj_002597a0_object.f_1c");
#endif

struct R4uObj_00259c48_object2 {
    GT_PTR32(void) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00259c48_object2, f_0) == 0x0, "R4uObj_00259c48_object2.f_0");
#endif

struct R4uObj_0025b800_object2 {
    GT_PTR32(void) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025b800_object2, f_0) == 0x0, "R4uObj_0025b800_object2.f_0");
#endif

struct R4uObj_0025cce4_object2 {
    GT_PTR32(void) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025cce4_object2, f_0) == 0x0, "R4uObj_0025cce4_object2.f_0");
#endif

struct R4uObj_0025d018_value2 {
    u8 pad_0[20];
    GT_PTR32(R4uObj_0025d018_tmp2) f_14;
    GT_PTR32(R4uObj_0025d018_tmp2) f_18;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025d018_value2, f_14) == 0x14, "R4uObj_0025d018_value2.f_14");
_Static_assert(offsetof(R4uObj_0025d018_value2, f_18) == 0x18, "R4uObj_0025d018_value2.f_18");
#endif

struct R4uObj_0025d018_tmp2 {
    u8 pad_0[8];
    u32 f_8;
};

_Static_assert(offsetof(R4uObj_0025d018_tmp2, f_8) == 0x8, "R4uObj_0025d018_tmp2.f_8");

struct R4uObj_0025d310_object {
    GT_PTR32(R4uVt_0025d310_object) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025d310_object, f_0) == 0x0, "R4uObj_0025d310_object.f_0");
_Static_assert(offsetof(R4uObj_0025d310_object, f_38) == 0x38, "R4uObj_0025d310_object.f_38");
#endif

struct R4uObj_0025d59c_value {
    u8 pad_0[60];
    GT_PTR32(void) f_3c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025d59c_value, f_3c) == 0x3c, "R4uObj_0025d59c_value.f_3c");
#endif

struct R4uObj_0025d714_value {
    u8 pad_0[8];
    u32 f_8;
};

_Static_assert(offsetof(R4uObj_0025d714_value, f_8) == 0x8, "R4uObj_0025d714_value.f_8");

struct R4uObj_0025d838_value2 {
    u8 pad_0[40];
    s32 f_28;
};

_Static_assert(offsetof(R4uObj_0025d838_value2, f_28) == 0x28, "R4uObj_0025d838_value2.f_28");

struct R4uObj_0025d838_value {
    u8 pad_0[12];
    u8 f_c;
};

_Static_assert(offsetof(R4uObj_0025d838_value, f_c) == 0xc, "R4uObj_0025d838_value.f_c");

struct R4uObj_0025d91c_value {
    u8 pad_0[8];
    u32 f_8;
};

_Static_assert(offsetof(R4uObj_0025d91c_value, f_8) == 0x8, "R4uObj_0025d91c_value.f_8");

struct R4uObj_0025db0c_object2 {
    GT_PTR32(void) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025db0c_object2, f_0) == 0x0, "R4uObj_0025db0c_object2.f_0");
#endif

struct R4uObj_0025dd78_value {
    u8 pad_0[52];
    GT_PTR32(R4uObj_0025dd78_tmp) f_34;
    s32 f_38;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025dd78_value, f_34) == 0x34, "R4uObj_0025dd78_value.f_34");
_Static_assert(offsetof(R4uObj_0025dd78_value, f_38) == 0x38, "R4uObj_0025dd78_value.f_38");
#endif

struct R4uObj_0025dd78_tmp {
    u8 pad_0[28];
    s32 f_1c;
};

_Static_assert(offsetof(R4uObj_0025dd78_tmp, f_1c) == 0x1c, "R4uObj_0025dd78_tmp.f_1c");

struct R4uObjNest_0025dd78_1 {
    u8 pad_0[48];
    s32 f_30;
};

_Static_assert(offsetof(R4uObjNest_0025dd78_1, f_30) == 0x30, "R4uObjNest_0025dd78_1.f_30");

struct R4uObj_0025ddd4_value {
    u8 pad_0[52];
    GT_PTR32(R4uObj_0025ddd4_tmp) f_34;
    GT_PTR32(R4uObj_0025ddd4_tmp) f_38;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025ddd4_value, f_34) == 0x34, "R4uObj_0025ddd4_value.f_34");
_Static_assert(offsetof(R4uObj_0025ddd4_value, f_38) == 0x38, "R4uObj_0025ddd4_value.f_38");
#endif

struct R4uObj_0025ddd4_tmp {
    u8 pad_0[28];
    GT_PTR32(R4uObj_0025ddd4_tmp) f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025ddd4_tmp, f_1c) == 0x1c, "R4uObj_0025ddd4_tmp.f_1c");
#endif

struct R4uObjNest_0025ddd4_1 {
    u8 pad_0[48];
    s32 f_30;
};

_Static_assert(offsetof(R4uObjNest_0025ddd4_1, f_30) == 0x30, "R4uObjNest_0025ddd4_1.f_30");

struct R4uObjNest_0025de58_1 {
    u8 pad_0[80];
    s32 f_50;
};

_Static_assert(offsetof(R4uObjNest_0025de58_1, f_50) == 0x50, "R4uObjNest_0025de58_1.f_50");

struct R4uObj_0025dedc_value2 {
    u8 pad_0[40];
    u32 f_28;
};

_Static_assert(offsetof(R4uObj_0025dedc_value2, f_28) == 0x28, "R4uObj_0025dedc_value2.f_28");

struct R4uObj_0025dedc_value {
    u8 pad_0[4];
    u32 f_4;
    GT_PTR32(R4uObj_0025dedc_tmp3) f_8;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025dedc_value, f_4) == 0x4, "R4uObj_0025dedc_value.f_4");
_Static_assert(offsetof(R4uObj_0025dedc_value, f_8) == 0x8, "R4uObj_0025dedc_value.f_8");
#endif

struct R4uObj_0025dedc_tmp3 {
    u8 pad_0[48];
    union {
        u32 f_30;
        GT_PTR32(void) f_30_ptr;
    };
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025dedc_tmp3, f_30) == 0x30, "R4uObj_0025dedc_tmp3.f_30");
#endif

struct R4uObj_0025e010_object {
    GT_PTR32(R4uVt_0025e010_object) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025e010_object, f_0) == 0x0, "R4uObj_0025e010_object.f_0");
_Static_assert(offsetof(R4uObj_0025e010_object, f_38) == 0x38, "R4uObj_0025e010_object.f_38");
#endif

struct R4uObj_0025e2cc_value2 {
    u8 pad_0[40];
    s32 f_28;
};

_Static_assert(offsetof(R4uObj_0025e2cc_value2, f_28) == 0x28, "R4uObj_0025e2cc_value2.f_28");

struct R4uObj_0025e5e8_value2 {
    u8 pad_0[40];
    s32 f_28;
};

_Static_assert(offsetof(R4uObj_0025e5e8_value2, f_28) == 0x28, "R4uObj_0025e5e8_value2.f_28");

struct R4uObj_0025e9fc_object {
    GT_PTR32(void) f_0;
    u8 pad_4[16];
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
    u8 pad_4c[4];
    u32 f_50;
    u8 pad_54[4];
    u8 f_58;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025e9fc_object, f_0) == 0x0, "R4uObj_0025e9fc_object.f_0");
_Static_assert(offsetof(R4uObj_0025e9fc_object, f_14) == 0x14, "R4uObj_0025e9fc_object.f_14");
_Static_assert(offsetof(R4uObj_0025e9fc_object, f_18) == 0x18, "R4uObj_0025e9fc_object.f_18");
_Static_assert(offsetof(R4uObj_0025e9fc_object, f_1c) == 0x1c, "R4uObj_0025e9fc_object.f_1c");
_Static_assert(offsetof(R4uObj_0025e9fc_object, f_20) == 0x20, "R4uObj_0025e9fc_object.f_20");
_Static_assert(offsetof(R4uObj_0025e9fc_object, f_24) == 0x24, "R4uObj_0025e9fc_object.f_24");
_Static_assert(offsetof(R4uObj_0025e9fc_object, f_28) == 0x28, "R4uObj_0025e9fc_object.f_28");
_Static_assert(offsetof(R4uObj_0025e9fc_object, f_2c) == 0x2c, "R4uObj_0025e9fc_object.f_2c");
_Static_assert(offsetof(R4uObj_0025e9fc_object, f_30) == 0x30, "R4uObj_0025e9fc_object.f_30");
_Static_assert(offsetof(R4uObj_0025e9fc_object, f_34) == 0x34, "R4uObj_0025e9fc_object.f_34");
_Static_assert(offsetof(R4uObj_0025e9fc_object, f_38) == 0x38, "R4uObj_0025e9fc_object.f_38");
_Static_assert(offsetof(R4uObj_0025e9fc_object, f_3c) == 0x3c, "R4uObj_0025e9fc_object.f_3c");
_Static_assert(offsetof(R4uObj_0025e9fc_object, f_40) == 0x40, "R4uObj_0025e9fc_object.f_40");
_Static_assert(offsetof(R4uObj_0025e9fc_object, f_44) == 0x44, "R4uObj_0025e9fc_object.f_44");
_Static_assert(offsetof(R4uObj_0025e9fc_object, f_48) == 0x48, "R4uObj_0025e9fc_object.f_48");
_Static_assert(offsetof(R4uObj_0025e9fc_object, f_50) == 0x50, "R4uObj_0025e9fc_object.f_50");
_Static_assert(offsetof(R4uObj_0025e9fc_object, f_58) == 0x58, "R4uObj_0025e9fc_object.f_58");
#endif

struct R4uObj_0025ec54_value {
    u8 pad_0[36];
    s32 f_24;
    union {
        s32 f_28;
        GT_PTR32(void) f_28_ptr;
    };
    GT_PTR32(void) f_2c;
    u32 f_30;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025ec54_value, f_24) == 0x24, "R4uObj_0025ec54_value.f_24");
_Static_assert(offsetof(R4uObj_0025ec54_value, f_28) == 0x28, "R4uObj_0025ec54_value.f_28");
_Static_assert(offsetof(R4uObj_0025ec54_value, f_2c) == 0x2c, "R4uObj_0025ec54_value.f_2c");
_Static_assert(offsetof(R4uObj_0025ec54_value, f_30) == 0x30, "R4uObj_0025ec54_value.f_30");
#endif

struct R4uObjNest_0025ec54_1 {
    u32 f_0;
};

_Static_assert(offsetof(R4uObjNest_0025ec54_1, f_0) == 0x0, "R4uObjNest_0025ec54_1.f_0");

struct R4uObj_0025ed08_value {
    u8 pad_0[36];
    s32 f_24;
    union {
        s32 f_28;
        GT_PTR32(void) f_28_ptr;
    };
    GT_PTR32(void) f_2c;
    u8 pad_30[12];
    GT_PTR32(R4uObjNest_0025ed08_1) f_3c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025ed08_value, f_24) == 0x24, "R4uObj_0025ed08_value.f_24");
_Static_assert(offsetof(R4uObj_0025ed08_value, f_28) == 0x28, "R4uObj_0025ed08_value.f_28");
_Static_assert(offsetof(R4uObj_0025ed08_value, f_2c) == 0x2c, "R4uObj_0025ed08_value.f_2c");
_Static_assert(offsetof(R4uObj_0025ed08_value, f_3c) == 0x3c, "R4uObj_0025ed08_value.f_3c");
#endif

struct R4uObjNest_0025ed08_1 {
    u8 pad_0[28];
    u32 f_1c;
};

_Static_assert(offsetof(R4uObjNest_0025ed08_1, f_1c) == 0x1c, "R4uObjNest_0025ed08_1.f_1c");

struct R4uObjNest_0025ed08_2 {
    u32 f_0;
};

_Static_assert(offsetof(R4uObjNest_0025ed08_2, f_0) == 0x0, "R4uObjNest_0025ed08_2.f_0");

struct R4uObj_0025edc8_value {
    u8 pad_0[20];
    GT_PTR32(void) f_14;
    u32 f_18;
    u8 pad_1c[8];
    s32 f_24;
    s32 f_28;
    u8 pad_2c[4];
    union {
        u32 f_30;
        GT_PTR32(void) f_30_ptr;
    };
    union {
        u32 f_34;
        GT_PTR32(void) f_34_ptr;
    };
    u32 f_38;
    GT_PTR32(void) f_3c;
    s32 f_40;
    u8 pad_44[4];
    union {
        s32 f_48;
        GT_PTR32(void) f_48_ptr;
    };
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025edc8_value, f_14) == 0x14, "R4uObj_0025edc8_value.f_14");
_Static_assert(offsetof(R4uObj_0025edc8_value, f_18) == 0x18, "R4uObj_0025edc8_value.f_18");
_Static_assert(offsetof(R4uObj_0025edc8_value, f_24) == 0x24, "R4uObj_0025edc8_value.f_24");
_Static_assert(offsetof(R4uObj_0025edc8_value, f_28) == 0x28, "R4uObj_0025edc8_value.f_28");
_Static_assert(offsetof(R4uObj_0025edc8_value, f_30) == 0x30, "R4uObj_0025edc8_value.f_30");
_Static_assert(offsetof(R4uObj_0025edc8_value, f_34) == 0x34, "R4uObj_0025edc8_value.f_34");
_Static_assert(offsetof(R4uObj_0025edc8_value, f_38) == 0x38, "R4uObj_0025edc8_value.f_38");
_Static_assert(offsetof(R4uObj_0025edc8_value, f_3c) == 0x3c, "R4uObj_0025edc8_value.f_3c");
_Static_assert(offsetof(R4uObj_0025edc8_value, f_40) == 0x40, "R4uObj_0025edc8_value.f_40");
_Static_assert(offsetof(R4uObj_0025edc8_value, f_48) == 0x48, "R4uObj_0025edc8_value.f_48");
#endif

struct R4uObj_0025edc8_tmp4 {
    u8 pad_0[4];
    union {
        s32 f_4;
        GT_PTR32(void) f_4_ptr;
    };
    u8 pad_8[4];
    u32 f_c;
    u8 pad_10[8];
    s32 f_18;
    s32 f_1c;
    u8 pad_20[4];
    GT_PTR32(R4uObj_0025edc8_tmp4) f_24;
    u8 pad_28[8];
    GT_PTR32(R4uObj_0025edc8_tmp4) f_30;
    u8 pad_34[5];
    s8 f_39;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025edc8_tmp4, f_4) == 0x4, "R4uObj_0025edc8_tmp4.f_4");
_Static_assert(offsetof(R4uObj_0025edc8_tmp4, f_c) == 0xc, "R4uObj_0025edc8_tmp4.f_c");
_Static_assert(offsetof(R4uObj_0025edc8_tmp4, f_18) == 0x18, "R4uObj_0025edc8_tmp4.f_18");
_Static_assert(offsetof(R4uObj_0025edc8_tmp4, f_1c) == 0x1c, "R4uObj_0025edc8_tmp4.f_1c");
_Static_assert(offsetof(R4uObj_0025edc8_tmp4, f_24) == 0x24, "R4uObj_0025edc8_tmp4.f_24");
_Static_assert(offsetof(R4uObj_0025edc8_tmp4, f_30) == 0x30, "R4uObj_0025edc8_tmp4.f_30");
_Static_assert(offsetof(R4uObj_0025edc8_tmp4, f_39) == 0x39, "R4uObj_0025edc8_tmp4.f_39");
#endif

struct R4uObj_0025edc8_tmp3 {
    u8 pad_0[16];
    u32 f_10;
    u8 pad_14[28];
    GT_PTR32(R4uObj_0025edc8_tmp3) f_30;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025edc8_tmp3, f_10) == 0x10, "R4uObj_0025edc8_tmp3.f_10");
_Static_assert(offsetof(R4uObj_0025edc8_tmp3, f_30) == 0x30, "R4uObj_0025edc8_tmp3.f_30");
#endif

struct R4uObj_0025edc8_tmp7 {
    u8 pad_0[24];
    GT_PTR32(void) f_18;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025edc8_tmp7, f_18) == 0x18, "R4uObj_0025edc8_tmp7.f_18");
#endif

struct R4uObj_0025edc8_tmp5 {
    u8 pad_0[20];
    GT_PTR32(void) f_14;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025edc8_tmp5, f_14) == 0x14, "R4uObj_0025edc8_tmp5.f_14");
#endif

struct R4uObj_0025edc8_tmp2 {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025edc8_tmp2, f_4) == 0x4, "R4uObj_0025edc8_tmp2.f_4");
#endif

struct R4uObjNest_0025edc8_1 {
    u32 f_0;
};

_Static_assert(offsetof(R4uObjNest_0025edc8_1, f_0) == 0x0, "R4uObjNest_0025edc8_1.f_0");

struct R4uObjNest_0025edc8_2 {
    GT_PTR32(R4uObjNest_0025edc8_3) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObjNest_0025edc8_2, f_0) == 0x0, "R4uObjNest_0025edc8_2.f_0");
#endif

struct R4uObjNest_0025edc8_3 {
    u8 pad_0[20];
    s32 f_14;
};

_Static_assert(offsetof(R4uObjNest_0025edc8_3, f_14) == 0x14, "R4uObjNest_0025edc8_3.f_14");

struct R4uObj_0025f5e0_value2 {
    u8 pad_0[40];
    u32 f_28;
};

_Static_assert(offsetof(R4uObj_0025f5e0_value2, f_28) == 0x28, "R4uObj_0025f5e0_value2.f_28");

struct R4uObj_0025f5e0_value {
    u8 pad_0[4];
    u32 f_4;
    s32 f_8;
    GT_PTR32(R4uObj_0025f5e0_tmp4) f_c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025f5e0_value, f_4) == 0x4, "R4uObj_0025f5e0_value.f_4");
_Static_assert(offsetof(R4uObj_0025f5e0_value, f_8) == 0x8, "R4uObj_0025f5e0_value.f_8");
_Static_assert(offsetof(R4uObj_0025f5e0_value, f_c) == 0xc, "R4uObj_0025f5e0_value.f_c");
#endif

struct R4uObj_0025f5e0_tmp4 {
    u8 pad_0[48];
    union {
        u32 f_30;
        GT_PTR32(void) f_30_ptr;
    };
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025f5e0_tmp4, f_30) == 0x30, "R4uObj_0025f5e0_tmp4.f_30");
#endif

struct R4uObj_0025f714_value2 {
    u8 pad_0[40];
    u32 f_28;
};

_Static_assert(offsetof(R4uObj_0025f714_value2, f_28) == 0x28, "R4uObj_0025f714_value2.f_28");

struct R4uObj_0025f714_value {
    u8 pad_0[4];
    u32 f_4;
    s32 f_8;
    GT_PTR32(R4uObj_0025f714_tmp4) f_c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025f714_value, f_4) == 0x4, "R4uObj_0025f714_value.f_4");
_Static_assert(offsetof(R4uObj_0025f714_value, f_8) == 0x8, "R4uObj_0025f714_value.f_8");
_Static_assert(offsetof(R4uObj_0025f714_value, f_c) == 0xc, "R4uObj_0025f714_value.f_c");
#endif

struct R4uObj_0025f714_tmp4 {
    u8 pad_0[48];
    union {
        u32 f_30;
        GT_PTR32(void) f_30_ptr;
    };
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025f714_tmp4, f_30) == 0x30, "R4uObj_0025f714_tmp4.f_30");
#endif

struct R4uObj_0025f848_value2 {
    u8 pad_0[40];
    u32 f_28;
};

_Static_assert(offsetof(R4uObj_0025f848_value2, f_28) == 0x28, "R4uObj_0025f848_value2.f_28");

struct R4uObj_0025f848_value {
    u8 pad_0[4];
    u32 f_4;
    GT_PTR32(R4uObj_0025f848_tmp3) f_8;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025f848_value, f_4) == 0x4, "R4uObj_0025f848_value.f_4");
_Static_assert(offsetof(R4uObj_0025f848_value, f_8) == 0x8, "R4uObj_0025f848_value.f_8");
#endif

struct R4uObj_0025f848_tmp3 {
    u8 pad_0[48];
    union {
        u32 f_30;
        GT_PTR32(void) f_30_ptr;
    };
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025f848_tmp3, f_30) == 0x30, "R4uObj_0025f848_tmp3.f_30");
#endif

struct R4uObj_0025ff1c_value {
    u8 pad_0[28];
    union {
        s32 f_1c;
        GT_PTR32(void) f_1c_ptr;
    };
    GT_PTR32(R4uObj_0025ff1c_ptr) f_20;
    s32 f_24;
    s32 f_28;
    u8 pad_2c[36];
    union {
        s32 f_50;
        u32 f_50_u32;
    };
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025ff1c_value, f_1c) == 0x1c, "R4uObj_0025ff1c_value.f_1c");
_Static_assert(offsetof(R4uObj_0025ff1c_value, f_20) == 0x20, "R4uObj_0025ff1c_value.f_20");
_Static_assert(offsetof(R4uObj_0025ff1c_value, f_24) == 0x24, "R4uObj_0025ff1c_value.f_24");
_Static_assert(offsetof(R4uObj_0025ff1c_value, f_28) == 0x28, "R4uObj_0025ff1c_value.f_28");
_Static_assert(offsetof(R4uObj_0025ff1c_value, f_50) == 0x50, "R4uObj_0025ff1c_value.f_50");
#endif

struct R4uObj_0025ff1c_ptr {
    GT_PTR32(R4uObj_0025ff1c_value) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025ff1c_ptr, f_0) == 0x0, "R4uObj_0025ff1c_ptr.f_0");
#endif

extern s32 r4u_arrs32_004f2ed8[];
extern s32 r4u_callee2_002a29a0(s32 value, void *object2);
extern s32 r4u_callee2_0035c804(s32 *object, s32 value2);
extern s32 r4u_callee3_002a29a0(void *object, void *object2);
extern s32 r4u_callee_0026e73c(void *object, u32);
extern s32 r4u_callee_0026e818(s32 value, s32 value2, s32 value3, s32 value4);
extern s32 r4u_callee_00271d88(s32 value, void *object2);
extern s32 r4u_callee_002a29a0(s32 value, u32 value2);
extern s32 r4u_callee_003263b8(s32 value);
extern s32 r4u_callee_003275e0(u32 value);
extern s32 r4u_callee_0035c804(void *object, s32 value2);
extern u32 r4u_arru32_00570fd0[];
extern u32 r4u_callee2_0026e9a4(s32 *object, void *object2, void *object3);
extern u32 r4u_callee2_002a2404(void *object, void *object2);
extern u32 r4u_callee4_00257ad8(void *object, s32 value2);
extern u32 r4u_callee_002403e0(void *object, u32 value2);
extern u32 r4u_callee_0024e61c(void *object, u32 value2);
extern u32 r4u_callee_0024f074(void *object, u32 value2);
extern u32 r4u_callee_00251140(void *object, u32 value2);
extern u32 r4u_callee_00251fec(void *object, u32 value2);
extern u32 r4u_callee_002548cc(void *object, u32 value2);
extern u32 r4u_callee_00256484(void *object, u32 value2);
extern u32 r4u_callee_00257c20(u32 value, u32 value2);
extern u32 r4u_callee_00258b28(void);
extern u32 r4u_callee_00258f74(void *object, u32 value2);
extern u32 r4u_callee_0025970c(void *object, u32 value2);
extern u32 r4u_callee_0025b374(void *object, u32 value2);
extern u32 r4u_callee_0025cbb0(void *object, u32 value2);
extern u32 r4u_callee_0025d578(void *object, u32 value2);
extern u32 r4u_callee_0025fc5c(void *object, u32 value2);
extern u32 r4u_callee_0029e330(void *object, void *object2);
extern u32 r4u_callee_0029e420(void *object, void *object2);
extern u32 r4u_callee_002a2298(u32 value, u32 value2);
extern u32 r4u_callee_002a22d4(u32 value, u32 value2);
extern u32 r4u_callee_002a2310(u32 value, u32 value2);
extern u32 r4u_callee_002a2394(u32 value, u32 value2);
extern u32 r4u_callee_002a23cc(u32 value, u32 value2);
extern u32 r4u_callee_002a2404(u32 value, u32 value2);
extern u32 r4u_callee_002a25a8(u32 value, u32 value2);
extern u32 r4u_data_00000028;
extern u8 r4u_data_0025cfb0[];
extern u8 r4u_data_0025d1c0[];
extern u8 r4u_data_0025d4a8[];
extern u32 r4u_data_0041eddc;
extern u32 r4u_data_0041eed8;
extern u32 r4u_data_004f2fe8;
extern u32 r4u_data_004f3008;
extern u8 r4u_func_0025cf70[];
extern u8 r4u_func_0025de58[];
extern u8 r4u_func_0025eb08[];
extern u8 r4u_func_00260198[];
extern u8 r4u_func_002602c8[];
extern u8 r4u_func_00260340[];
extern GT_PTR32(u8) r4u_tbl_004b4688[];
extern GT_PTR32(u8) r4u_tbl_004c7980[];
extern GT_PTR32(u8) r4u_tbl_004cf660[];
extern GT_PTR32(u8) r4u_tbl_004cf6a0[];
extern GT_PTR32(u8) r4u_tbl_004cf6c0[];
extern u8 r4u_arru8_004ac210[];
extern u8 r4u_arru8_004ac358[];
extern u8 r4u_arru8_004f2f14[];
extern u8 r4u_arru8_004f2f24[];
extern u8 r4u_arru8_004f2f34[];
extern u8 r4u_arru8_00570fd0[];
extern u8 r4u_arru8_00570fdc[];
extern u8 r4u_callee2_002a24dc(void *object);
extern u8 r4u_callee_0024e96c(void *object, s32 *object2);
extern u8 r4u_callee_0024f2a0(void *object, s32 *object2);
extern u8 r4u_callee_0025124c(void *object, s32 *object2);
extern u8 r4u_callee_00252b28(void *object, s32 *object2);
extern u8 r4u_callee_00254a8c(void *object, s32 *object2);
extern u8 r4u_callee_00256638(void *object, s32 *object2);
extern u8 r4u_callee_00259228(void *object, s32 *object2);
extern u8 r4u_callee_0025b800(void *object, s32 *object2);
extern u8 r4u_callee_0025cce4(void *object, s32 *object2);
extern u8 r4u_callee_0025db0c(void *object, s32 *object2);
extern u8 r4u_callee_002a24dc(void * value);
extern u8 r4u_callee_00326594(void * value, u32 value2, void * value3, s32 value4, u32 value5);
extern u8 r4u_str_004a9d5c[];
extern u8 r4u_str_004ac1e8[];
extern u8 r4u_str_004ac1f0[];
extern u8 r4u_str_004ac1fc[];
extern u8 r4u_str_004ac208[];
extern u8 r4u_str_004ac2a4[];
extern u8 r4u_str_004ac2d0[];
extern u8 r4u_str_004ac2f0[];
extern u8 r4u_str_004ac33c[];
extern u8 r4u_str_004ac344[];
extern u8 r4u_str_004ac350[];
extern u8 r4u_u8_004fb20c;
extern void * r4u_callee2_00257c20(u32 value, u32 value2);
extern void * r4u_callee2_0026e818(void *object, u32 value2, void *object3, s32 value4);
extern void * r4u_callee_0025d58c(void *object);
extern void * r4u_callee_0025d5c4(void *object);
extern void * r4u_callee_0025ff1c(void *object, u32 value2);
extern void * r4u_callee_00272a94(void);
extern void * r4u_callee_00272f20(s32 *object, s32 value2);
extern GT_PTR32(void) r4u_ptr_00000028;
extern void r4u_callee2_00257930(s32 *object);
extern void r4u_callee2_002579ec(s32 *object);
extern void r4u_callee2_00257a08(void *object);
extern void r4u_callee2_00257a28(void *object);
extern void r4u_callee2_00257ab8(s32 *object, void *object2);
extern void r4u_callee2_00257ad8(s32 *object, s32 value2);
extern void r4u_callee2_00271f54(u32 value, u32 value2);
extern void r4u_callee2_00272aa0(void);
extern void r4u_callee2_003815e0(void *object, u32 value2);
extern void r4u_callee2_0041eed8(void *object, u32 *object2, void *object3);
extern void r4u_callee3_00257930(void);
extern void r4u_callee3_00257ab8(void *object, void *object2);
extern void r4u_callee3_00257ad8(s32 *object, void *object2, u32 value3);
extern void r4u_call4_00257ad8(s32 *object, void *object2, u32 value3, u32 value4);
extern void r4u_callee3_0026e9a4(s32 *object, s32 value2, u32 value3);
extern void r4u_callee4_00257ab8(void *object, s32 *object2);
extern void r4u_callee_00240d9c(void *object, u32 value2, u32 value3, u32 value4_word);
extern u32 r4u_callee_00257930(void *object);
extern u32 r4u_callee_00257970(s32 *object);
extern void r4u_callee_002579ec(void *object);
extern void r4u_callee_00257a08(void *);
extern void r4u_callee_00257a28(s32 value);
extern void r4u_callee_00257a78(void *object, s32 *object2);
extern void r4u_callee_00257ab8(s32 *object, s32 *object2);
extern void r4u_callee_00257ad8(void *object, s32 value2);
extern void r4u_callee_00257b7c(void *object);
extern void r4u_callee_002597a0(u32 value, u64);
extern void r4u_callee_0025d5d4(void *object, u32 value2);
extern void r4u_callee_0025dc18(void *object, void *);
extern void r4u_callee_0025ddd4(void *object, s32 value2);
extern void r4u_callee_0025de3c(void *object, void *object2);
extern void r4u_callee_0025e17c(s32, u32);
extern void r4u_callee_00265654(void *object, void *object2);
extern void r4u_callee_00265d68(void *object);
extern void r4u_callee_0026623c(u32 value, void *object2);
extern void r4u_callee_0026e9a4(s32 *object, void *object2, void *object3);
extern void r4u_callee_00271a88(void *object);
extern void r4u_callee_00271bdc(void *object, void *object2);
extern void r4u_callee_00271f54(u32 value, void *);
extern void r4u_callee4_00271f54(s32 value, void *value2, u32 value3, void *value4);
extern void r4u_callee_00272aa0(void *object);
extern void r4u_callee_00272acc(void *source_object);
extern void r4u_callee_00280910(void *object, void *object2, void *object3, void *object4);
extern void r4u_callee_00281b1c(void *object, u32 value2);
extern void r4u_callee_0028cfe4(u32 *object, u32 value2);
extern void r4u_callee_0028d09c(void *object, void *object2);
extern void r4u_callee_00293a6c(void *object, u8 value2);
extern void r4u_callee_00294a70(void *object);
extern void r4u_callee_00294c1c(void *object, void *object2);
extern void r4u_callee_00331254(void *object, u32 value2, u32 value3);
extern void r4u_callee_00358078(void *object, void *object2);
extern void r4u_callee_00358094(void *object);
extern void r4u_callee_0038142c(void *object, void *object2);
extern void r4u_callee_003815e0(void *object, s32 *object2);
extern void r4u_callee_00381eb8(void *object, void *object2, void *object3);
extern void r4u_callee_00383108(void *object, void *object2, void *value3);
extern void r4u_callee_0038450c(void *object, void *object2, void *value3);
extern void r4u_callee_00386004(void *object, void *object2, void *value3);
extern void r4u_callee_0038951c(void *object, void *object2, void *value3, u32 value4);
extern void r4u_callee_0041eddc(void *object, u32 value2);
extern void r4u_callee_0041eed8(s32 *object, u32 *object2, void *object3);

R4uObj_0025dd78_tmp *r4u_rest_0025dd78(R4uObj_0025dd78_value *value);
s32 r4u_rest_0025ec54(R4uObj_0025ec54_value *value, u32 value2);
s32 r4u_rest_0025ed08(R4uObj_0025ed08_value *value, u32 value2);
s32 r4u_rest_0025edc8(R4uObj_0025edc8_value *value, s32 *object2, u32 value3, s32 value4, s32 value5);
u32 *r4u_rest_0025d018(u32 *object, R4uObj_0025d018_value2 *value2);
u32 r4u_rest_0025d59c(R4uObj_0025d59c_value *value, s32 value2);
u32 r4u_rest_0025ff1c(R4uObj_0025ff1c_value *value, u32 value2);
u8 r4u_rest_002407a0(void *value, R4uObj_002407a0_object2 *object2, u32 value3, u32 value4);
u8 r4u_rest_0024e96c(void *value, R4uObj_0024e96c_object2 *object2, u32 value3, u32 value4);
u8 r4u_rest_0024f2a0(void *value, R4uObj_0024f2a0_object2 *object2, u32 value3, u32 value4);
u8 r4u_rest_0025124c(void *value, R4uObj_0025124c_object2 *object2, u32 value3, u32 value4);
u8 r4u_rest_00252b28(void *value, R4uObj_00252b28_object2 *object2, u32 value3, u32 value4);
u8 r4u_rest_00254a8c(void *value, R4uObj_00254a8c_object2 *object2, u32 value3, u32 value4);
u8 r4u_rest_00256638(void *value, R4uObj_00256638_object2 *object2, u32 value3, u32 value4);
u8 r4u_rest_00259228(void *value, R4uObj_00259228_object2 *object2, u32 value3, u32 value4);
u8 r4u_rest_00259c48(void *value, R4uObj_00259c48_object2 *object2, u32 value3, u32 value4);
u8 r4u_rest_0025b800(void *value, R4uObj_0025b800_object2 *object2, u32 value3, u32 value4);
u8 r4u_rest_0025cce4(void *value, R4uObj_0025cce4_object2 *object2, u32 value3, u32 value4);
u8 r4u_rest_0025db0c(void *value, R4uObj_0025db0c_object2 *object2, u32 value3, u32 value4);
void fn_str_getcurrent_0025d310(R4uObj_0025d310_object *object);
void fn_str_is_alive_0025e010(R4uObj_0025e010_object *object);
void r4u_rest_0024012c(u8 *object, s32 value2, R4uObj_0024012c_object3 *object3);
void r4u_rest_00248848(u8 *object);
void r4u_rest_0024ea18(void *value, void *value2);
void r4u_rest_0024f34c(void *value, void *value2);
void r4u_rest_002512f8(void *value, void *value2);
void r4u_rest_00253854(void *value, void *value2);
void r4u_rest_00254b38(void *value, void *value2);
void r4u_rest_002566e4(void *value, void *value2);
u32 r4u_rest_00257930(R4uObj_00257930_object *object);
u32 r4u_rest_00257970(R4uObj_00257970_object *object);
void r4u_rest_002579ec(R4uObj_002579ec_object *object);
void r4u_rest_00257a08(R4uObj_00257a08_value *value);
void r4u_rest_00257a28(R4uObj_00257a28_value *value);
void r4u_rest_00257a78(s32 *object, s32 *object2);
void r4u_rest_00257ab8(s32 *object, s32 *object2);
void r4u_rest_00257ad8(R4uObj_00257ad8_object *object, void *value2);
void r4u_rest_002592d4(void *value, void *value2);
void r4u_rest_002597a0(R4uObj_002597a0_object *object, u32 value2, u32 value3, u32 value4);
void r4u_rest_00259ee8(void *value, u32 value2, u32 value3, u32 value4);
void r4u_rest_0025b8b0(void *value, void *value2);
void r4u_rest_0025cd90(void *value, void *value2);
void *r4u_rest_0025d62c(s32 value, u32 value2);
void r4u_rest_0025d63c(void);
void *r4u_rest_0025d644(s32 value, u32 value2);
void r4u_rest_0025d654(void);
void *r4u_rest_0025d65c(s32 value, u32 value2);
void *r4u_rest_0025d66c(s32 value, u32 value2);
void *r4u_rest_0025d67c(s32 value, u32 value2);
void *r4u_rest_0025d68c(s32 value, u32 value2);
void *r4u_rest_0025d69c(s32 value, u32 value2);
void *r4u_rest_0025d6ac(s32 value, u32 value2);
void *r4u_rest_0025d6bc(s32 value, u32 value2);
void *r4u_rest_0025d6cc(s32 value, u32 value2);
void r4u_rest_0025d6dc(s32 value, void *object2);
void r4u_rest_0025d6e4(void);
void r4u_rest_0025d6ec(void);
void r4u_rest_0025d6f4(void);
void *r4u_rest_0025d6fc(s32 value, u32 value2);
void r4u_rest_0025d70c(void);
u32 r4u_rest_0025d714(R4uObj_0025d714_value *value, u32 value2);
void *r4u_rest_0025d740(s32 value, u32 value2);
void *r4u_rest_0025d750(s32 value, u32 value2);
void r4u_rest_0025d760(void);
void *r4u_rest_0025d768(s32 value, u32 value2);
void r4u_rest_0025d778(s32 value, void *object2);
void *r4u_rest_0025d780(s32 value, u32 value2);
void r4u_rest_0025d7bc(s32 value, void *object2);
void *r4u_rest_0025d7c4(s32 value, u32 value2);
void *r4u_rest_0025d800(s32 value, u32 value2);
void *r4u_rest_0025d810(s32 value, u32 value2);
void *r4u_rest_0025d820(s32 value, u32 value2);
void r4u_rest_0025d830(void);
void r4u_rest_0025d838(R4uObj_0025d838_value *value, R4uObj_0025d838_value2 *value2);
void *r4u_rest_0025d894(s32 value, u32 value2);
void r4u_rest_0025d8a4(void);
void *r4u_rest_0025d8ac(s32 value, u32 value2);
void *r4u_rest_0025d8ec(s32 value, u32 value2);
void r4u_rest_0025d8fc(void);
void r4u_rest_0025d904(void);
void r4u_rest_0025d90c(void);
void r4u_rest_0025d914(void);
u32 r4u_rest_0025d91c(R4uObj_0025d91c_value *value, u32 value2);
void r4u_rest_0025d948(void);
void r4u_rest_0025d950(void);
void *r4u_rest_0025d958(s32 value, u32 value2);
void *r4u_rest_0025d968(s32 value, u32 value2);
void *r4u_rest_0025d978(s32 value, u32 value2);
void r4u_rest_0025d988(void);
void r4u_rest_0025d990(void);
void *r4u_rest_0025d998(s32 value, u32 value2);
void *r4u_rest_0025d9a8(s32 value, u32 value2);
void *r4u_rest_0025d9b8(s32 value, u32 value2);
void r4u_rest_0025d9dc(void);
void r4u_rest_0025dc18(void *value, void *value2);
void r4u_rest_0025ddd4(R4uObj_0025ddd4_value *value, s32 value2);
void r4u_rest_0025de3c(u8 *value, u32 *object2);
void r4u_rest_0025de58(u32 *object, void *object2);
void r4u_rest_0025dedc(R4uObj_0025dedc_value *value, R4uObj_0025dedc_value2 *value2);
void r4u_rest_0025e17c(s32 value, u32 value2);
void r4u_rest_0025e2cc(s32 value, R4uObj_0025e2cc_value2 *value2);
void r4u_rest_0025e3b8(s32 value, u32 value2);
void r4u_rest_0025e468(s32 value, u32 value2);
void r4u_rest_0025e518(s32 value, u32 value2);
void r4u_rest_0025e5e8(s32 value, R4uObj_0025e5e8_value2 *value2);
void r4u_rest_0025e6f8(s32 value, u32 value2);
void r4u_rest_0025e7a8(s32 value, u32 value2);
void r4u_rest_0025e858(s32 value, u32 value2);
void r4u_rest_0025e9fc(R4uObj_0025e9fc_object *object);
void r4u_rest_0025f5e0(R4uObj_0025f5e0_value *value, R4uObj_0025f5e0_value2 *value2);
void r4u_rest_0025f714(R4uObj_0025f714_value *value, R4uObj_0025f714_value2 *value2);
void r4u_rest_0025f848(R4uObj_0025f848_value *value, R4uObj_0025f848_value2 *value2);

#endif
