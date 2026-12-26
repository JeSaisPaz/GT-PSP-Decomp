/* GT PSP EBOOT (EU UCES01245 v2.00) - Range 4u props helpers. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef GT_R4U_PROPS_H
#define GT_R4U_PROPS_H
#include "../include/gt_types.h"

typedef void (*R4uCode)(void);

typedef struct R4uObj_0024a58c_value R4uObj_0024a58c_value;
typedef struct R4uObj_0024a634_value R4uObj_0024a634_value;
typedef struct R4uObj_0024a6f4_object R4uObj_0024a6f4_object;
typedef struct R4uObj_0024a6f4_tmp R4uObj_0024a6f4_tmp;
typedef struct R4uObj_0024ae1c_object2 R4uObj_0024ae1c_object2;
typedef struct R4uObj_0024ae1c_value R4uObj_0024ae1c_value;
typedef struct R4uObj_0024ae1c_tmp R4uObj_0024ae1c_tmp;
typedef struct R4uObj_0024ae1c_ptr R4uObj_0024ae1c_ptr;
typedef struct R4uObj_0024ae1c_fval R4uObj_0024ae1c_fval;
typedef struct R4uObj_0024b6ec_value R4uObj_0024b6ec_value;
typedef struct R4uObj_0024b73c_value R4uObj_0024b73c_value;
typedef struct R4uObj_0024b73c_value2 R4uObj_0024b73c_value2;
typedef struct R4uObj_0024b750_value R4uObj_0024b750_value;
typedef struct R4uObj_0024b750_value2 R4uObj_0024b750_value2;
typedef struct R4uFontRow_0024b8b4 R4uFontRow_0024b8b4;
typedef struct R4uObj_0024b8b4_tmp3 R4uObj_0024b8b4_tmp3;
typedef struct R4uObj_0024ba18_value R4uObj_0024ba18_value;
typedef struct R4uObj_0024ba18_ptr2 R4uObj_0024ba18_ptr2;
typedef struct R4uObj_0024ba18_ptr3 R4uObj_0024ba18_ptr3;
typedef struct R4uObj_0024bb80_value R4uObj_0024bb80_value;
typedef struct R4uObj_0024bc60_object R4uObj_0024bc60_object;
typedef struct R4uObj_0024bcbc_value R4uObj_0024bcbc_value;
typedef struct R4uObj_0024bd08_value R4uObj_0024bd08_value;
typedef struct R4uObj_0024bd54_object R4uObj_0024bd54_object;
typedef struct R4uObj_0024bf28_ptr4 R4uObj_0024bf28_ptr4;
typedef struct R4uObj_0024bf28_ptr3 R4uObj_0024bf28_ptr3;
typedef struct R4uObj_0024bf28_ptr2 R4uObj_0024bf28_ptr2;
typedef struct R4uObj_0024c038_object2 R4uObj_0024c038_object2;
typedef struct R4uObj_0024c0d4_value2 R4uObj_0024c0d4_value2;
typedef struct R4uObj_0024c104_ptr R4uObj_0024c104_ptr;
typedef struct R4uObj_0024c198_object2 R4uObj_0024c198_object2;
typedef struct R4uObj_0024c3c8_value R4uObj_0024c3c8_value;
typedef struct R4uObj_0024c3e4_value R4uObj_0024c3e4_value;
typedef struct R4uObj_0024c400_ptr7 R4uObj_0024c400_ptr7;
typedef struct R4uObj_0024c400_ptr8 R4uObj_0024c400_ptr8;
typedef struct R4uObj_0024c400_object R4uObj_0024c400_object;
typedef struct R4uObj_0024c58c_object R4uObj_0024c58c_object;
typedef struct R4uObj_0024c634_value2 R4uObj_0024c634_value2;
typedef struct R4uObj_0024c634_value R4uObj_0024c634_value;
typedef struct R4uObj_0024c634_tmp R4uObj_0024c634_tmp;
typedef struct R4uObjNest_0024c634_1 R4uObjNest_0024c634_1;
typedef struct R4uObjNest_0024c634_2 R4uObjNest_0024c634_2;
typedef struct R4uObjNest_0024c634_3 R4uObjNest_0024c634_3;
typedef struct R4uObj_0024c6b8_value R4uObj_0024c6b8_value;
typedef struct R4uObj_0024c6b8_tmp2 R4uObj_0024c6b8_tmp2;
typedef struct R4uObj_0024c6b8_ptr R4uObj_0024c6b8_ptr;
typedef struct R4uObj_0024c758_object R4uObj_0024c758_object;
typedef struct R4uObj_0024c758_ptr R4uObj_0024c758_ptr;
typedef struct R4uObj_0024c758_ptr2 R4uObj_0024c758_ptr2;
typedef struct R4uObj_0024c8e0_value R4uObj_0024c8e0_value;
typedef struct R4uObj_0024c8e0_tmp4 R4uObj_0024c8e0_tmp4;
typedef struct R4uObj_0024c8e0_ptr R4uObj_0024c8e0_ptr;
typedef struct R4uObj_0024ca7c_object R4uObj_0024ca7c_object;
typedef struct R4uObj_0024cac0_value R4uObj_0024cac0_value;
typedef struct R4uObj_0024cb8c_value R4uObj_0024cb8c_value;
typedef struct R4uObj_0024cec0_object R4uObj_0024cec0_object;
typedef struct R4uObj_0024cf50_value R4uObj_0024cf50_value;
typedef struct R4uObj_0024cfcc_object R4uObj_0024cfcc_object;
typedef struct R4uObj_0024d02c_object R4uObj_0024d02c_object;
typedef struct R4uObj_0024d0b4_value R4uObj_0024d0b4_value;
typedef struct R4uObj_0024d0b4_object2 R4uObj_0024d0b4_object2;
typedef struct R4uObj_0024d59c_object R4uObj_0024d59c_object;
typedef struct R4uObj_0024dd94_object2 R4uObj_0024dd94_object2;
typedef struct R4uObj_0024dee0_value3 R4uObj_0024dee0_value3;
typedef struct R4uObj_0024df5c_value2 R4uObj_0024df5c_value2;
typedef struct R4uObj_0024df5c_tmp R4uObj_0024df5c_tmp;
typedef struct R4uObj_0024df5c_object3 R4uObj_0024df5c_object3;
typedef struct R4uObj_0024dfd0_object R4uObj_0024dfd0_object;
typedef struct R4uObj_0024e424_value2 R4uObj_0024e424_value2;
typedef struct R4uObj_0024e424_tmp2 R4uObj_0024e424_tmp2;
typedef struct R4uObj_0024e424_object3 R4uObj_0024e424_object3;
typedef struct R4uObj_0024e494_object R4uObj_0024e494_object;
typedef struct R4uObj_0024e7a8_object2 R4uObj_0024e7a8_object2;
typedef struct R4uObj_0024e7e8_object R4uObj_0024e7e8_object;
typedef struct R4uObj_0024e824_object R4uObj_0024e824_object;
typedef struct R4uObj_0024e8c4_ptr R4uObj_0024e8c4_ptr;
typedef struct R4uObjNest_0024e8c4_1 R4uObjNest_0024e8c4_1;
typedef struct R4uObj_0024eab8_obj1 R4uObj_0024eab8_obj1;
typedef struct R4uObj_0024ec1c_object R4uObj_0024ec1c_object;
typedef struct R4uObj_0024ed3c_obj1 R4uObj_0024ed3c_obj1;
typedef struct R4uObj_0024ed3c_ptr R4uObj_0024ed3c_ptr;
typedef struct R4uObj_0024eec4_object4 R4uObj_0024eec4_object4;
typedef struct R4uObj_0024eec4_ptr R4uObj_0024eec4_ptr;
typedef struct R4uObj_0024ef9c_object4 R4uObj_0024ef9c_object4;
typedef struct R4uObj_0024ef9c_ptr R4uObj_0024ef9c_ptr;
typedef struct R4uObj_0024f0b8_value R4uObj_0024f0b8_value;
typedef struct R4uFrame_0024a58c R4uFrame_0024a58c;
typedef struct R4uFrame_0024a634 R4uFrame_0024a634;
typedef struct R4uFrame_0024a6f4 R4uFrame_0024a6f4;
typedef struct R4uFrame_0024ae1c R4uFrame_0024ae1c;
typedef struct R4uFrame_0024b8b4 R4uFrame_0024b8b4;
typedef struct R4uFrame_0024bb80 R4uFrame_0024bb80;
typedef struct R4uFrame_0024bc60 R4uFrame_0024bc60;
typedef struct R4uFrame_0024bcbc R4uFrame_0024bcbc;
typedef struct R4uFrame_0024bd08 R4uFrame_0024bd08;
typedef struct R4uFrame_0024bd54 R4uFrame_0024bd54;
typedef struct R4uFrame_0024bf28 R4uFrame_0024bf28;
typedef struct R4uVt_0024c104_ptr R4uVt_0024c104_ptr;
typedef struct R4uVt_0024c198_object2 R4uVt_0024c198_object2;
typedef struct R4uFrame_0024c1e4 R4uFrame_0024c1e4;
typedef struct R4uFrame_0024c400 R4uFrame_0024c400;
typedef struct R4uFrame_0024c758 R4uFrame_0024c758;
typedef struct R4uFrame_0024c8e0 R4uFrame_0024c8e0;
typedef struct R4uFrame_0024cac0 R4uFrame_0024cac0;
typedef struct R4uFrame_0024cb8c R4uFrame_0024cb8c;
typedef struct R4uFrame_0024d59c R4uFrame_0024d59c;
typedef struct R4uFrame_0024dd94 R4uFrame_0024dd94;
typedef struct R4uFrame_0024dee0 R4uFrame_0024dee0;
typedef struct R4uVt_0024df5c_object3 R4uVt_0024df5c_object3;
typedef struct R4uFrame_0024dfd0 R4uFrame_0024dfd0;
typedef struct R4uVt_0024dfd0_object R4uVt_0024dfd0_object;
typedef struct R4uVt_0024e424_object3 R4uVt_0024e424_object3;
typedef struct R4uFrame_0024e494 R4uFrame_0024e494;
typedef struct R4uVt_0024e494_object R4uVt_0024e494_object;
typedef struct R4uVt_0024e7a8_object2 R4uVt_0024e7a8_object2;
typedef struct R4uVt_0024e7e8_object R4uVt_0024e7e8_object;
typedef struct R4uVt_0024e824_object R4uVt_0024e824_object;
typedef struct R4uFrame_0024eab8 R4uFrame_0024eab8;
typedef struct R4uVt_0024eab8_obj1 R4uVt_0024eab8_obj1;
typedef struct R4uFrame_0024ec1c R4uFrame_0024ec1c;
typedef struct R4uVt_0024ec1c_object R4uVt_0024ec1c_object;
typedef struct R4uFrame_0024ed3c R4uFrame_0024ed3c;
typedef struct R4uVt_0024ed3c_obj1 R4uVt_0024ed3c_obj1;
typedef struct R4uVt_0024ed3c_ptr R4uVt_0024ed3c_ptr;
typedef struct R4uFrame_0024eec4 R4uFrame_0024eec4;
typedef struct R4uVt_0024eec4_ptr R4uVt_0024eec4_ptr;
typedef struct R4uFrame_0024ef9c R4uFrame_0024ef9c;
typedef struct R4uVt_0024ef9c_ptr R4uVt_0024ef9c_ptr;

struct R4uFrame_0024a58c {
    u8 f_40[48];
};
_Static_assert(offsetof(R4uFrame_0024a58c, f_40) == 0x0, "R4uFrame_0024a58c.f_40");

struct R4uFrame_0024a634 {
    u8 f_50[48];
};
_Static_assert(offsetof(R4uFrame_0024a634, f_50) == 0x0, "R4uFrame_0024a634.f_50");

struct R4uFrame_0024a6f4 {
    s32 f_a0;
    s32 f_9c;
    u32 f_98;
    s16 f_94;
    u8 pad_e[2];
    float f_90;
    float f_8c;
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
};
_Static_assert(offsetof(R4uFrame_0024a6f4, f_a0) == 0x0, "R4uFrame_0024a6f4.f_a0");
_Static_assert(offsetof(R4uFrame_0024a6f4, f_9c) == 0x4, "R4uFrame_0024a6f4.f_9c");
_Static_assert(offsetof(R4uFrame_0024a6f4, f_98) == 0x8, "R4uFrame_0024a6f4.f_98");
_Static_assert(offsetof(R4uFrame_0024a6f4, f_94) == 0xc, "R4uFrame_0024a6f4.f_94");
_Static_assert(offsetof(R4uFrame_0024a6f4, f_90) == 0x10, "R4uFrame_0024a6f4.f_90");
_Static_assert(offsetof(R4uFrame_0024a6f4, f_8c) == 0x14, "R4uFrame_0024a6f4.f_8c");
_Static_assert(offsetof(R4uFrame_0024a6f4, f_88) == 0x18, "R4uFrame_0024a6f4.f_88");
_Static_assert(offsetof(R4uFrame_0024a6f4, f_84) == 0x1c, "R4uFrame_0024a6f4.f_84");
_Static_assert(offsetof(R4uFrame_0024a6f4, f_80) == 0x20, "R4uFrame_0024a6f4.f_80");
_Static_assert(offsetof(R4uFrame_0024a6f4, f_7c) == 0x24, "R4uFrame_0024a6f4.f_7c");
_Static_assert(offsetof(R4uFrame_0024a6f4, f_78) == 0x28, "R4uFrame_0024a6f4.f_78");
_Static_assert(offsetof(R4uFrame_0024a6f4, f_74) == 0x2c, "R4uFrame_0024a6f4.f_74");
_Static_assert(offsetof(R4uFrame_0024a6f4, f_70) == 0x30, "R4uFrame_0024a6f4.f_70");
_Static_assert(offsetof(R4uFrame_0024a6f4, f_6c) == 0x34, "R4uFrame_0024a6f4.f_6c");
_Static_assert(offsetof(R4uFrame_0024a6f4, f_68) == 0x38, "R4uFrame_0024a6f4.f_68");
_Static_assert(offsetof(R4uFrame_0024a6f4, f_64) == 0x3c, "R4uFrame_0024a6f4.f_64");
_Static_assert(offsetof(R4uFrame_0024a6f4, f_60) == 0x40, "R4uFrame_0024a6f4.f_60");
_Static_assert(offsetof(R4uFrame_0024a6f4, f_5c) == 0x44, "R4uFrame_0024a6f4.f_5c");
_Static_assert(offsetof(R4uFrame_0024a6f4, f_58) == 0x48, "R4uFrame_0024a6f4.f_58");
_Static_assert(offsetof(R4uFrame_0024a6f4, f_54) == 0x4c, "R4uFrame_0024a6f4.f_54");

struct R4uFrame_0024ae1c {
    u8 f_40[4];
    s32 f_3c[3];
};
_Static_assert(offsetof(R4uFrame_0024ae1c, f_40) == 0x0, "R4uFrame_0024ae1c.f_40");
_Static_assert(offsetof(R4uFrame_0024ae1c, f_3c) == 0x4, "R4uFrame_0024ae1c.f_3c");

struct R4uFrame_0024b8b4 {
    s32 f_d0;
    u32 f_cc[5];
    u16 f_b8;
    u16 f_b6;
    u8 pad_1c[2];
    u16 f_b2;
    u8 frame_end[0x90];
};
_Static_assert(offsetof(R4uFrame_0024b8b4, f_d0) == 0x0, "R4uFrame_0024b8b4.f_d0");
_Static_assert(offsetof(R4uFrame_0024b8b4, f_cc) == 0x4, "R4uFrame_0024b8b4.f_cc");
_Static_assert(offsetof(R4uFrame_0024b8b4, f_b8) == 0x18, "R4uFrame_0024b8b4.f_b8");
_Static_assert(offsetof(R4uFrame_0024b8b4, f_b6) == 0x1a, "R4uFrame_0024b8b4.f_b6");
_Static_assert(offsetof(R4uFrame_0024b8b4, f_b2) == 0x1e, "R4uFrame_0024b8b4.f_b2");

struct R4uFrame_0024bb80 {
    u8 f_120[48];
    float f_f0;
    float f_ec;
    u8 pad_38[24];
    u16 f_d0;
    u8 f_ce;
    u8 rest_cd[0xbd];  /* the font info is 0x108 bytes, the frame 0x110 */
};
_Static_assert(offsetof(R4uFrame_0024bb80, f_120) == 0x0, "R4uFrame_0024bb80.f_120");
_Static_assert(offsetof(R4uFrame_0024bb80, f_f0) == 0x30, "R4uFrame_0024bb80.f_f0");
_Static_assert(offsetof(R4uFrame_0024bb80, f_ec) == 0x34, "R4uFrame_0024bb80.f_ec");
_Static_assert(offsetof(R4uFrame_0024bb80, f_d0) == 0x50, "R4uFrame_0024bb80.f_d0");
_Static_assert(offsetof(R4uFrame_0024bb80, f_ce) == 0x52, "R4uFrame_0024bb80.f_ce");

struct R4uFrame_0024bc60 {
    u8 f_20[16];
};
_Static_assert(offsetof(R4uFrame_0024bc60, f_20) == 0x0, "R4uFrame_0024bc60.f_20");

struct R4uFrame_0024bcbc {
    u8 f_20[16];
};
_Static_assert(offsetof(R4uFrame_0024bcbc, f_20) == 0x0, "R4uFrame_0024bcbc.f_20");

struct R4uFrame_0024bd08 {
    u8 f_20[16];
};
_Static_assert(offsetof(R4uFrame_0024bd08, f_20) == 0x0, "R4uFrame_0024bd08.f_20");

struct R4uFrame_0024bd54 {
    u8 f_20[16];
};
_Static_assert(offsetof(R4uFrame_0024bd54, f_20) == 0x0, "R4uFrame_0024bd54.f_20");

struct R4uFrame_0024bf28 {
    s32 f_90[16];
    u32 f_50[16];
};
_Static_assert(offsetof(R4uFrame_0024bf28, f_90) == 0x0, "R4uFrame_0024bf28.f_90");
_Static_assert(offsetof(R4uFrame_0024bf28, f_50) == 0x40, "R4uFrame_0024bf28.f_50");

typedef void (*R4uVfn_0024c104_1)(void *);

struct R4uVt_0024c104_ptr {
    u8 pad_0[4];
    GT_FNPTR32(R4uVfn_0024c104_1) f_4;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0024c104_ptr, f_4) == 0x4, "R4uVt_0024c104_ptr.f_4");
#endif

typedef void (*R4uVfn_0024c198_1)(void *);

struct R4uVt_0024c198_object2 {
    u8 pad_0[4];
    GT_FNPTR32(R4uVfn_0024c198_1) f_4;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0024c198_object2, f_4) == 0x4, "R4uVt_0024c198_object2.f_4");
#endif

struct R4uFrame_0024c1e4 {
    u32 f_20;
    s32 f_1c;
    u8 pad_end[8];
};
_Static_assert(offsetof(R4uFrame_0024c1e4, f_20) == 0x0, "R4uFrame_0024c1e4.f_20");
_Static_assert(offsetof(R4uFrame_0024c1e4, f_1c) == 0x4, "R4uFrame_0024c1e4.f_1c");

struct R4uFrame_0024c400 {
    s32 f_70;
    GT_PTR32(void) f_6c[11];
    GT_PTR32(void) f_40[12];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0024c400, f_70) == 0x0, "R4uFrame_0024c400.f_70");
_Static_assert(offsetof(R4uFrame_0024c400, f_6c) == 0x4, "R4uFrame_0024c400.f_6c");
_Static_assert(offsetof(R4uFrame_0024c400, f_40) == 0x30, "R4uFrame_0024c400.f_40");
#endif

struct R4uFrame_0024c758 {
    s32 f_40;
    GT_PTR32(R4uObj_0024c758_ptr) f_3c;
    u8 frame_end[0x18]; /* the callee fills the whole block of the EBOOT's frame */
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0024c758, f_40) == 0x0, "R4uFrame_0024c758.f_40");
_Static_assert(offsetof(R4uFrame_0024c758, f_3c) == 0x4, "R4uFrame_0024c758.f_3c");
#endif

struct R4uFrame_0024c8e0 {
    GT_PTR32(void) f_40[3];
    GT_PTR32(void) f_34;
    GT_PTR32(void) f_30;
    u32 f_2c;
    u8 pad_end[8];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0024c8e0, f_40) == 0x0, "R4uFrame_0024c8e0.f_40");
_Static_assert(offsetof(R4uFrame_0024c8e0, f_34) == 0xc, "R4uFrame_0024c8e0.f_34");
_Static_assert(offsetof(R4uFrame_0024c8e0, f_30) == 0x10, "R4uFrame_0024c8e0.f_30");
_Static_assert(offsetof(R4uFrame_0024c8e0, f_2c) == 0x14, "R4uFrame_0024c8e0.f_2c");
#endif

struct R4uFrame_0024cac0 {
    s32 f_20;
    s32 f_1c[3];
};
_Static_assert(offsetof(R4uFrame_0024cac0, f_20) == 0x0, "R4uFrame_0024cac0.f_20");
_Static_assert(offsetof(R4uFrame_0024cac0, f_1c) == 0x4, "R4uFrame_0024cac0.f_1c");

struct R4uFrame_0024cb8c {
    u8 f_20[4];
    u8 f_1c[4];
    s32 f_18;
    s32 f_14;
};
_Static_assert(offsetof(R4uFrame_0024cb8c, f_20) == 0x0, "R4uFrame_0024cb8c.f_20");
_Static_assert(offsetof(R4uFrame_0024cb8c, f_1c) == 0x4, "R4uFrame_0024cb8c.f_1c");
_Static_assert(offsetof(R4uFrame_0024cb8c, f_18) == 0x8, "R4uFrame_0024cb8c.f_18");
_Static_assert(offsetof(R4uFrame_0024cb8c, f_14) == 0xc, "R4uFrame_0024cb8c.f_14");

struct R4uFrame_0024d59c {
    u32 f_80;
    s32 f_7c;
    s32 f_78;
    u16 f_74;
    u16 f_72;
    u16 f_70;
    u16 f_6e;
    s32 f_6c;
    u8 f_68[8];
    s32 f_60;
    s32 f_5c;
    u8 frame_end[0x38];
};
_Static_assert(offsetof(R4uFrame_0024d59c, f_80) == 0x0, "R4uFrame_0024d59c.f_80");
_Static_assert(offsetof(R4uFrame_0024d59c, f_7c) == 0x4, "R4uFrame_0024d59c.f_7c");
_Static_assert(offsetof(R4uFrame_0024d59c, f_78) == 0x8, "R4uFrame_0024d59c.f_78");
_Static_assert(offsetof(R4uFrame_0024d59c, f_74) == 0xc, "R4uFrame_0024d59c.f_74");
_Static_assert(offsetof(R4uFrame_0024d59c, f_72) == 0xe, "R4uFrame_0024d59c.f_72");
_Static_assert(offsetof(R4uFrame_0024d59c, f_70) == 0x10, "R4uFrame_0024d59c.f_70");
_Static_assert(offsetof(R4uFrame_0024d59c, f_6e) == 0x12, "R4uFrame_0024d59c.f_6e");
_Static_assert(offsetof(R4uFrame_0024d59c, f_6c) == 0x14, "R4uFrame_0024d59c.f_6c");
_Static_assert(offsetof(R4uFrame_0024d59c, f_68) == 0x18, "R4uFrame_0024d59c.f_68");
_Static_assert(offsetof(R4uFrame_0024d59c, f_60) == 0x20, "R4uFrame_0024d59c.f_60");
_Static_assert(offsetof(R4uFrame_0024d59c, f_5c) == 0x24, "R4uFrame_0024d59c.f_5c");

struct R4uFrame_0024dd94 {
    s32 f_30[4];
};
_Static_assert(offsetof(R4uFrame_0024dd94, f_30) == 0x0, "R4uFrame_0024dd94.f_30");

struct R4uFrame_0024dee0 {
    u8 f_20[16];
};
_Static_assert(offsetof(R4uFrame_0024dee0, f_20) == 0x0, "R4uFrame_0024dee0.f_20");

typedef u64 (*R4uVfn_0024df5c_1)(void *);

struct R4uVt_0024df5c_object3 {
    u8 pad_0[80];
    GT_FNPTR32(R4uVfn_0024df5c_1) f_50;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0024df5c_object3, f_50) == 0x50, "R4uVt_0024df5c_object3.f_50");
#endif

struct R4uFrame_0024dfd0 {
    u8 f_20;
    u8 f_1f[3];
    GT_PTR32(u8) f_1c[3];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0024dfd0, f_20) == 0x0, "R4uFrame_0024dfd0.f_20");
_Static_assert(offsetof(R4uFrame_0024dfd0, f_1f) == 0x1, "R4uFrame_0024dfd0.f_1f");
_Static_assert(offsetof(R4uFrame_0024dfd0, f_1c) == 0x4, "R4uFrame_0024dfd0.f_1c");
#endif

typedef void (*R4uFp_0024dfd0_ptr)(void *, void *);

struct R4uVt_0024dfd0_object {
    u8 pad_0[264];
    GT_FNPTR32(R4uFp_0024dfd0_ptr) f_108;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0024dfd0_object, f_108) == 0x108, "R4uVt_0024dfd0_object.f_108");
#endif

typedef u32 (*R4uVfn_0024e424_1)(void *);

struct R4uVt_0024e424_object3 {
    u8 pad_0[76];
    GT_FNPTR32(R4uVfn_0024e424_1) f_4c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0024e424_object3, f_4c) == 0x4c, "R4uVt_0024e424_object3.f_4c");
#endif

struct R4uFrame_0024e494 {
    u8 f_20;
    u8 f_1f[3];
    GT_PTR32(u8) f_1c[3];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0024e494, f_20) == 0x0, "R4uFrame_0024e494.f_20");
_Static_assert(offsetof(R4uFrame_0024e494, f_1f) == 0x1, "R4uFrame_0024e494.f_1f");
_Static_assert(offsetof(R4uFrame_0024e494, f_1c) == 0x4, "R4uFrame_0024e494.f_1c");
#endif

typedef void (*R4uFp_0024e494_ptr)(void *, void *);

struct R4uVt_0024e494_object {
    u8 pad_0[264];
    GT_FNPTR32(R4uFp_0024e494_ptr) f_108;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0024e494_object, f_108) == 0x108, "R4uVt_0024e494_object.f_108");
#endif

typedef void (*R4uVfn_0024e7a8_1)(void *, void *, void *);

struct R4uVt_0024e7a8_object2 {
    u8 pad_0[296];
    GT_FNPTR32(R4uVfn_0024e7a8_1) f_128;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0024e7a8_object2, f_128) == 0x128, "R4uVt_0024e7a8_object2.f_128");
#endif

typedef s32 (*R4uVfn_0024e7e8_1)(void *, void *);

struct R4uVt_0024e7e8_object {
    u8 pad_0[292];
    GT_FNPTR32(R4uVfn_0024e7e8_1) f_124;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0024e7e8_object, f_124) == 0x124, "R4uVt_0024e7e8_object.f_124");
#endif

typedef s32 (*R4uVfn_0024e824_1)(void *);

struct R4uVt_0024e824_object {
    u8 pad_0[288];
    GT_FNPTR32(R4uVfn_0024e824_1) f_120;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0024e824_object, f_120) == 0x120, "R4uVt_0024e824_object.f_120");
#endif

struct R4uFrame_0024eab8 {
    GT_PTR32(void) f_50;
    GT_PTR32(void) f_4c;
    u8 f_48[4];
    GT_PTR32(s32) f_44;
    u32 f_40;
    GT_PTR32(R4uObj_0024eab8_obj1) f_3c[3];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0024eab8, f_50) == 0x0, "R4uFrame_0024eab8.f_50");
_Static_assert(offsetof(R4uFrame_0024eab8, f_4c) == 0x4, "R4uFrame_0024eab8.f_4c");
_Static_assert(offsetof(R4uFrame_0024eab8, f_48) == 0x8, "R4uFrame_0024eab8.f_48");
_Static_assert(offsetof(R4uFrame_0024eab8, f_44) == 0xc, "R4uFrame_0024eab8.f_44");
_Static_assert(offsetof(R4uFrame_0024eab8, f_40) == 0x10, "R4uFrame_0024eab8.f_40");
_Static_assert(offsetof(R4uFrame_0024eab8, f_3c) == 0x14, "R4uFrame_0024eab8.f_3c");
#endif

typedef void (*R4uVfn_0024eab8_1)(void *);

struct R4uVt_0024eab8_obj1 {
    u8 pad_0[292];
    GT_FNPTR32(R4uVfn_0024eab8_1) f_124;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0024eab8_obj1, f_124) == 0x124, "R4uVt_0024eab8_obj1.f_124");
#endif

struct R4uFrame_0024ec1c {
    u8 f_30;
    u8 f_2f[3];
    GT_PTR32(u8) f_2c[3];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0024ec1c, f_30) == 0x0, "R4uFrame_0024ec1c.f_30");
_Static_assert(offsetof(R4uFrame_0024ec1c, f_2f) == 0x1, "R4uFrame_0024ec1c.f_2f");
_Static_assert(offsetof(R4uFrame_0024ec1c, f_2c) == 0x4, "R4uFrame_0024ec1c.f_2c");
#endif

typedef void (*R4uFp_0024ec1c_ptr)(void *, void *);

struct R4uVt_0024ec1c_object {
    u8 pad_0[264];
    GT_FNPTR32(R4uFp_0024ec1c_ptr) f_108;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0024ec1c_object, f_108) == 0x108, "R4uVt_0024ec1c_object.f_108");
#endif

struct R4uFrame_0024ed3c {
    GT_PTR32(void) f_50;
    GT_PTR32(void) f_4c;
    u8 f_48[4];
    GT_PTR32(s32) f_44;
    u32 f_40;
    GT_PTR32(R4uObj_0024ed3c_ptr) f_3c[3];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0024ed3c, f_50) == 0x0, "R4uFrame_0024ed3c.f_50");
_Static_assert(offsetof(R4uFrame_0024ed3c, f_4c) == 0x4, "R4uFrame_0024ed3c.f_4c");
_Static_assert(offsetof(R4uFrame_0024ed3c, f_48) == 0x8, "R4uFrame_0024ed3c.f_48");
_Static_assert(offsetof(R4uFrame_0024ed3c, f_44) == 0xc, "R4uFrame_0024ed3c.f_44");
_Static_assert(offsetof(R4uFrame_0024ed3c, f_40) == 0x10, "R4uFrame_0024ed3c.f_40");
_Static_assert(offsetof(R4uFrame_0024ed3c, f_3c) == 0x14, "R4uFrame_0024ed3c.f_3c");
#endif

typedef void * (*R4uVfn_0024ed3c_1)(void *);

typedef void (*R4uVfn_0024ed3c_2)(void *, u32);

struct R4uVt_0024ed3c_obj1 {
    u8 pad_0[288];
    GT_FNPTR32(R4uVfn_0024ed3c_1) f_120;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0024ed3c_obj1, f_120) == 0x120, "R4uVt_0024ed3c_obj1.f_120");
#endif

struct R4uVt_0024ed3c_ptr {
    u8 pad_0[0x120];
    GT_FNPTR32(R4uVfn_0024ed3c_1) f_120;
    u8 pad_124[0x38];
    GT_FNPTR32(R4uVfn_0024ed3c_2) f_15c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0024ed3c_ptr, f_120) == 0x120, "R4uVt_0024ed3c_ptr.f_120");
_Static_assert(offsetof(R4uVt_0024ed3c_ptr, f_15c) == 0x15c, "R4uVt_0024ed3c_ptr.f_15c");
#endif

struct R4uFrame_0024eec4 {
    s32 f_30;
    u32 f_2c[3];
};
_Static_assert(offsetof(R4uFrame_0024eec4, f_30) == 0x0, "R4uFrame_0024eec4.f_30");
_Static_assert(offsetof(R4uFrame_0024eec4, f_2c) == 0x4, "R4uFrame_0024eec4.f_2c");

typedef u32 (*R4uVfn_0024eec4_1)(void *);

struct R4uVt_0024eec4_ptr {
    u8 pad_0[60];
    GT_FNPTR32(R4uVfn_0024eec4_1) f_3c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0024eec4_ptr, f_3c) == 0x3c, "R4uVt_0024eec4_ptr.f_3c");
#endif

struct R4uFrame_0024ef9c {
    s32 f_30;
    u32 f_2c[3];
};
_Static_assert(offsetof(R4uFrame_0024ef9c, f_30) == 0x0, "R4uFrame_0024ef9c.f_30");
_Static_assert(offsetof(R4uFrame_0024ef9c, f_2c) == 0x4, "R4uFrame_0024ef9c.f_2c");

typedef u32 (*R4uVfn_0024ef9c_1)(void *);

struct R4uVt_0024ef9c_ptr {
    u8 pad_0[60];
    GT_FNPTR32(R4uVfn_0024ef9c_1) f_3c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0024ef9c_ptr, f_3c) == 0x3c, "R4uVt_0024ef9c_ptr.f_3c");
#endif

struct R4uObj_0024a58c_value {
    u8 pad_0[88];
    u32 f_58;
};

_Static_assert(offsetof(R4uObj_0024a58c_value, f_58) == 0x58, "R4uObj_0024a58c_value.f_58");

struct R4uObj_0024a634_value {
    u8 pad_0[88];
    u32 f_58;
    u8 pad_5c[20];
    u32 f_70;
};

_Static_assert(offsetof(R4uObj_0024a634_value, f_58) == 0x58, "R4uObj_0024a634_value.f_58");
_Static_assert(offsetof(R4uObj_0024a634_value, f_70) == 0x70, "R4uObj_0024a634_value.f_70");

struct R4uObj_0024a6f4_object {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
    u8 pad_10[16];
    float f_20;
    float f_24;
    float f_28;
    float f_2c;
    u8 pad_30[12];
    float f_3c;
    float f_40;
    float f_44;
    float f_48;
    float f_4c;
    u8 pad_50[8];
    float f_58;
    float f_5c;
    float f_60;
    u8 pad_64[4];
    float f_68;
    u8 pad_6c[12];
    float f_78;
    u8 pad_7c[8];
    float f_84;
    u8 pad_88[4];
    float f_8c;
    u8 pad_90[8];
    float f_98;
    float f_9c;
    float f_a0;
    float f_a4;
};

_Static_assert(offsetof(R4uObj_0024a6f4_object, f_0) == 0x0, "R4uObj_0024a6f4_object.f_0");
_Static_assert(offsetof(R4uObj_0024a6f4_object, f_4) == 0x4, "R4uObj_0024a6f4_object.f_4");
_Static_assert(offsetof(R4uObj_0024a6f4_object, f_8) == 0x8, "R4uObj_0024a6f4_object.f_8");
_Static_assert(offsetof(R4uObj_0024a6f4_object, f_c) == 0xc, "R4uObj_0024a6f4_object.f_c");
_Static_assert(offsetof(R4uObj_0024a6f4_object, f_20) == 0x20, "R4uObj_0024a6f4_object.f_20");
_Static_assert(offsetof(R4uObj_0024a6f4_object, f_24) == 0x24, "R4uObj_0024a6f4_object.f_24");
_Static_assert(offsetof(R4uObj_0024a6f4_object, f_28) == 0x28, "R4uObj_0024a6f4_object.f_28");
_Static_assert(offsetof(R4uObj_0024a6f4_object, f_2c) == 0x2c, "R4uObj_0024a6f4_object.f_2c");
_Static_assert(offsetof(R4uObj_0024a6f4_object, f_3c) == 0x3c, "R4uObj_0024a6f4_object.f_3c");
_Static_assert(offsetof(R4uObj_0024a6f4_object, f_40) == 0x40, "R4uObj_0024a6f4_object.f_40");
_Static_assert(offsetof(R4uObj_0024a6f4_object, f_44) == 0x44, "R4uObj_0024a6f4_object.f_44");
_Static_assert(offsetof(R4uObj_0024a6f4_object, f_48) == 0x48, "R4uObj_0024a6f4_object.f_48");
_Static_assert(offsetof(R4uObj_0024a6f4_object, f_4c) == 0x4c, "R4uObj_0024a6f4_object.f_4c");
_Static_assert(offsetof(R4uObj_0024a6f4_object, f_58) == 0x58, "R4uObj_0024a6f4_object.f_58");
_Static_assert(offsetof(R4uObj_0024a6f4_object, f_5c) == 0x5c, "R4uObj_0024a6f4_object.f_5c");
_Static_assert(offsetof(R4uObj_0024a6f4_object, f_60) == 0x60, "R4uObj_0024a6f4_object.f_60");
_Static_assert(offsetof(R4uObj_0024a6f4_object, f_68) == 0x68, "R4uObj_0024a6f4_object.f_68");
_Static_assert(offsetof(R4uObj_0024a6f4_object, f_78) == 0x78, "R4uObj_0024a6f4_object.f_78");
_Static_assert(offsetof(R4uObj_0024a6f4_object, f_84) == 0x84, "R4uObj_0024a6f4_object.f_84");
_Static_assert(offsetof(R4uObj_0024a6f4_object, f_8c) == 0x8c, "R4uObj_0024a6f4_object.f_8c");
_Static_assert(offsetof(R4uObj_0024a6f4_object, f_98) == 0x98, "R4uObj_0024a6f4_object.f_98");
_Static_assert(offsetof(R4uObj_0024a6f4_object, f_9c) == 0x9c, "R4uObj_0024a6f4_object.f_9c");
_Static_assert(offsetof(R4uObj_0024a6f4_object, f_a0) == 0xa0, "R4uObj_0024a6f4_object.f_a0");
_Static_assert(offsetof(R4uObj_0024a6f4_object, f_a4) == 0xa4, "R4uObj_0024a6f4_object.f_a4");

struct R4uObj_0024a6f4_tmp {
    u8 pad_0[2];
    s16 f_2;
    s16 f_4;
    s16 f_6;
    s16 f_8;
};

_Static_assert(offsetof(R4uObj_0024a6f4_tmp, f_2) == 0x2, "R4uObj_0024a6f4_tmp.f_2");
_Static_assert(offsetof(R4uObj_0024a6f4_tmp, f_4) == 0x4, "R4uObj_0024a6f4_tmp.f_4");
_Static_assert(offsetof(R4uObj_0024a6f4_tmp, f_6) == 0x6, "R4uObj_0024a6f4_tmp.f_6");
_Static_assert(offsetof(R4uObj_0024a6f4_tmp, f_8) == 0x8, "R4uObj_0024a6f4_tmp.f_8");

struct R4uObj_0024ae1c_object2 {
    union {
        float f_0;
        u16 f_0_u16;
    };
    u16 f_4;
};

_Static_assert(offsetof(R4uObj_0024ae1c_object2, f_0) == 0x0, "R4uObj_0024ae1c_object2.f_0");
_Static_assert(offsetof(R4uObj_0024ae1c_object2, f_4) == 0x4, "R4uObj_0024ae1c_object2.f_4");

struct R4uObj_0024ae1c_value {
    u8 pad_0[32];
    float f_20;
    float f_24;
    float f_28;
    float f_2c;
    u8 pad_30[24];
    float f_48;
    u8 pad_4c[4];
    float f_50;
    u8 pad_54[4];
    u32 f_58;
    u8 pad_5c[8];
    float f_64;
    float f_68;
    u8 pad_6c[4];
    s32 f_70;
    u8 pad_74[4];
    u32 f_78;
    u8 pad_7c[20];
    s16 f_90;
    u8 pad_92[2];
    s16 f_94;
    u8 pad_96[2];
    GT_PTR32(R4uObj_0024ae1c_fval) f_98;
    GT_PTR32(R4uObj_0024ae1c_tmp) f_9c;
    u32 f_a0;
    s32 f_a4;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024ae1c_value, f_20) == 0x20, "R4uObj_0024ae1c_value.f_20");
_Static_assert(offsetof(R4uObj_0024ae1c_value, f_24) == 0x24, "R4uObj_0024ae1c_value.f_24");
_Static_assert(offsetof(R4uObj_0024ae1c_value, f_28) == 0x28, "R4uObj_0024ae1c_value.f_28");
_Static_assert(offsetof(R4uObj_0024ae1c_value, f_2c) == 0x2c, "R4uObj_0024ae1c_value.f_2c");
_Static_assert(offsetof(R4uObj_0024ae1c_value, f_48) == 0x48, "R4uObj_0024ae1c_value.f_48");
_Static_assert(offsetof(R4uObj_0024ae1c_value, f_50) == 0x50, "R4uObj_0024ae1c_value.f_50");
_Static_assert(offsetof(R4uObj_0024ae1c_value, f_58) == 0x58, "R4uObj_0024ae1c_value.f_58");
_Static_assert(offsetof(R4uObj_0024ae1c_value, f_64) == 0x64, "R4uObj_0024ae1c_value.f_64");
_Static_assert(offsetof(R4uObj_0024ae1c_value, f_68) == 0x68, "R4uObj_0024ae1c_value.f_68");
_Static_assert(offsetof(R4uObj_0024ae1c_value, f_70) == 0x70, "R4uObj_0024ae1c_value.f_70");
_Static_assert(offsetof(R4uObj_0024ae1c_value, f_78) == 0x78, "R4uObj_0024ae1c_value.f_78");
_Static_assert(offsetof(R4uObj_0024ae1c_value, f_90) == 0x90, "R4uObj_0024ae1c_value.f_90");
_Static_assert(offsetof(R4uObj_0024ae1c_value, f_94) == 0x94, "R4uObj_0024ae1c_value.f_94");
_Static_assert(offsetof(R4uObj_0024ae1c_value, f_98) == 0x98, "R4uObj_0024ae1c_value.f_98");
_Static_assert(offsetof(R4uObj_0024ae1c_value, f_9c) == 0x9c, "R4uObj_0024ae1c_value.f_9c");
_Static_assert(offsetof(R4uObj_0024ae1c_value, f_a0) == 0xa0, "R4uObj_0024ae1c_value.f_a0");
_Static_assert(offsetof(R4uObj_0024ae1c_value, f_a4) == 0xa4, "R4uObj_0024ae1c_value.f_a4");
#endif

struct R4uObj_0024ae1c_tmp {
    u8 pad_0[6];
    s16 f_6;
};

_Static_assert(offsetof(R4uObj_0024ae1c_tmp, f_6) == 0x6, "R4uObj_0024ae1c_tmp.f_6");

struct R4uObj_0024ae1c_ptr {
    s8 f_0;
    s8 f_1;
    s8 f_2;
    u8 pad_3[1];
    s16 f_4;
};

_Static_assert(offsetof(R4uObj_0024ae1c_ptr, f_0) == 0x0, "R4uObj_0024ae1c_ptr.f_0");
_Static_assert(offsetof(R4uObj_0024ae1c_ptr, f_1) == 0x1, "R4uObj_0024ae1c_ptr.f_1");
_Static_assert(offsetof(R4uObj_0024ae1c_ptr, f_2) == 0x2, "R4uObj_0024ae1c_ptr.f_2");
_Static_assert(offsetof(R4uObj_0024ae1c_ptr, f_4) == 0x4, "R4uObj_0024ae1c_ptr.f_4");

struct R4uObj_0024ae1c_fval {
    float f_0;
    float f_4;
    float f_8;
    u16 f_c;
};

_Static_assert(offsetof(R4uObj_0024ae1c_fval, f_0) == 0x0, "R4uObj_0024ae1c_fval.f_0");
_Static_assert(offsetof(R4uObj_0024ae1c_fval, f_4) == 0x4, "R4uObj_0024ae1c_fval.f_4");
_Static_assert(offsetof(R4uObj_0024ae1c_fval, f_8) == 0x8, "R4uObj_0024ae1c_fval.f_8");
_Static_assert(offsetof(R4uObj_0024ae1c_fval, f_c) == 0xc, "R4uObj_0024ae1c_fval.f_c");

struct R4uObj_0024b6ec_value {
    u8 pad_0[8];
    s32 f_8;
    s32 f_c;
};

_Static_assert(offsetof(R4uObj_0024b6ec_value, f_8) == 0x8, "R4uObj_0024b6ec_value.f_8");
_Static_assert(offsetof(R4uObj_0024b6ec_value, f_c) == 0xc, "R4uObj_0024b6ec_value.f_c");

struct R4uObj_0024b73c_value {
    u8 pad_0[12];
    s32 f_c;
};

_Static_assert(offsetof(R4uObj_0024b73c_value, f_c) == 0xc, "R4uObj_0024b73c_value.f_c");

struct R4uObj_0024b73c_value2 {
    u8 pad_0[2];
    u16 f_2;
};

_Static_assert(offsetof(R4uObj_0024b73c_value2, f_2) == 0x2, "R4uObj_0024b73c_value2.f_2");

struct R4uObj_0024b750_value {
    u8 pad_0[8];
    s32 f_8;
    u8 pad_c[6];
    u16 f_12;
};

_Static_assert(offsetof(R4uObj_0024b750_value, f_8) == 0x8, "R4uObj_0024b750_value.f_8");
_Static_assert(offsetof(R4uObj_0024b750_value, f_12) == 0x12, "R4uObj_0024b750_value.f_12");

struct R4uObj_0024b750_value2 {
    u8 pad_0[2];
    u16 f_2;
};

_Static_assert(offsetof(R4uObj_0024b750_value2, f_2) == 0x2, "R4uObj_0024b750_value2.f_2");

struct R4uFontRow_0024b8b4 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
};
_Static_assert(sizeof(R4uFontRow_0024b8b4) == 0x14, "R4uFontRow_0024b8b4 size");

struct R4uObj_0024b8b4_tmp3 {
    u8 pad_0[5092940];
    u32 f_4db64c;
    u32 f_4db650;
    u32 f_4db654;
    u32 f_4db658;
};

_Static_assert(offsetof(R4uObj_0024b8b4_tmp3, f_4db64c) == 0x4db64c, "R4uObj_0024b8b4_tmp3.f_4db64c");
_Static_assert(offsetof(R4uObj_0024b8b4_tmp3, f_4db650) == 0x4db650, "R4uObj_0024b8b4_tmp3.f_4db650");
_Static_assert(offsetof(R4uObj_0024b8b4_tmp3, f_4db654) == 0x4db654, "R4uObj_0024b8b4_tmp3.f_4db654");
_Static_assert(offsetof(R4uObj_0024b8b4_tmp3, f_4db658) == 0x4db658, "R4uObj_0024b8b4_tmp3.f_4db658");

struct R4uObj_0024ba18_value {
    u8 pad_0[8];
    s32 f_8;
    GT_PTR32(void) f_c;
    u16 f_10;
    u16 f_12;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024ba18_value, f_8) == 0x8, "R4uObj_0024ba18_value.f_8");
_Static_assert(offsetof(R4uObj_0024ba18_value, f_c) == 0xc, "R4uObj_0024ba18_value.f_c");
_Static_assert(offsetof(R4uObj_0024ba18_value, f_10) == 0x10, "R4uObj_0024ba18_value.f_10");
_Static_assert(offsetof(R4uObj_0024ba18_value, f_12) == 0x12, "R4uObj_0024ba18_value.f_12");
#endif

struct R4uObj_0024ba18_ptr2 {
    u8 f_0;
    u8 f_1;
    u8 f_2;
    u8 f_3;
    u16 f_4;
    u16 f_6;
};

_Static_assert(offsetof(R4uObj_0024ba18_ptr2, f_0) == 0x0, "R4uObj_0024ba18_ptr2.f_0");
_Static_assert(offsetof(R4uObj_0024ba18_ptr2, f_1) == 0x1, "R4uObj_0024ba18_ptr2.f_1");
_Static_assert(offsetof(R4uObj_0024ba18_ptr2, f_2) == 0x2, "R4uObj_0024ba18_ptr2.f_2");
_Static_assert(offsetof(R4uObj_0024ba18_ptr2, f_3) == 0x3, "R4uObj_0024ba18_ptr2.f_3");
_Static_assert(offsetof(R4uObj_0024ba18_ptr2, f_4) == 0x4, "R4uObj_0024ba18_ptr2.f_4");
_Static_assert(offsetof(R4uObj_0024ba18_ptr2, f_6) == 0x6, "R4uObj_0024ba18_ptr2.f_6");

struct R4uObj_0024ba18_ptr3 {
    u16 f_0;
    u16 f_2;
};

_Static_assert(offsetof(R4uObj_0024ba18_ptr3, f_0) == 0x0, "R4uObj_0024ba18_ptr3.f_0");
_Static_assert(offsetof(R4uObj_0024ba18_ptr3, f_2) == 0x2, "R4uObj_0024ba18_ptr3.f_2");

struct R4uObj_0024bb80_value {
    u8 pad_0[4];
    s8 f_4;
    u8 f_5;
    s8 f_6;
    s8 f_7;
    u8 pad_8[10];
    u16 f_12;
};

_Static_assert(offsetof(R4uObj_0024bb80_value, f_4) == 0x4, "R4uObj_0024bb80_value.f_4");
_Static_assert(offsetof(R4uObj_0024bb80_value, f_5) == 0x5, "R4uObj_0024bb80_value.f_5");
_Static_assert(offsetof(R4uObj_0024bb80_value, f_6) == 0x6, "R4uObj_0024bb80_value.f_6");
_Static_assert(offsetof(R4uObj_0024bb80_value, f_7) == 0x7, "R4uObj_0024bb80_value.f_7");
_Static_assert(offsetof(R4uObj_0024bb80_value, f_12) == 0x12, "R4uObj_0024bb80_value.f_12");

struct R4uObj_0024bc60_object {
    GT_PTR32(void) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024bc60_object, f_0) == 0x0, "R4uObj_0024bc60_object.f_0");
#endif

struct R4uObj_0024bcbc_value {
    u8 pad_0[4];
    u8 f_4;
    u8 f_5;
    u8 f_6;
    u8 f_7;
    u32 f_8;
    u32 f_c;
    u16 f_10;
    u16 f_12;
};

_Static_assert(offsetof(R4uObj_0024bcbc_value, f_4) == 0x4, "R4uObj_0024bcbc_value.f_4");
_Static_assert(offsetof(R4uObj_0024bcbc_value, f_5) == 0x5, "R4uObj_0024bcbc_value.f_5");
_Static_assert(offsetof(R4uObj_0024bcbc_value, f_6) == 0x6, "R4uObj_0024bcbc_value.f_6");
_Static_assert(offsetof(R4uObj_0024bcbc_value, f_7) == 0x7, "R4uObj_0024bcbc_value.f_7");
_Static_assert(offsetof(R4uObj_0024bcbc_value, f_8) == 0x8, "R4uObj_0024bcbc_value.f_8");
_Static_assert(offsetof(R4uObj_0024bcbc_value, f_c) == 0xc, "R4uObj_0024bcbc_value.f_c");
_Static_assert(offsetof(R4uObj_0024bcbc_value, f_10) == 0x10, "R4uObj_0024bcbc_value.f_10");
_Static_assert(offsetof(R4uObj_0024bcbc_value, f_12) == 0x12, "R4uObj_0024bcbc_value.f_12");

struct R4uObj_0024bd08_value {
    u8 pad_0[4];
    u8 f_4;
    u8 f_5;
    u8 f_6;
    u8 f_7;
    u32 f_8;
    u32 f_c;
    u16 f_10;
    u16 f_12;
};

_Static_assert(offsetof(R4uObj_0024bd08_value, f_4) == 0x4, "R4uObj_0024bd08_value.f_4");
_Static_assert(offsetof(R4uObj_0024bd08_value, f_5) == 0x5, "R4uObj_0024bd08_value.f_5");
_Static_assert(offsetof(R4uObj_0024bd08_value, f_6) == 0x6, "R4uObj_0024bd08_value.f_6");
_Static_assert(offsetof(R4uObj_0024bd08_value, f_7) == 0x7, "R4uObj_0024bd08_value.f_7");
_Static_assert(offsetof(R4uObj_0024bd08_value, f_8) == 0x8, "R4uObj_0024bd08_value.f_8");
_Static_assert(offsetof(R4uObj_0024bd08_value, f_c) == 0xc, "R4uObj_0024bd08_value.f_c");
_Static_assert(offsetof(R4uObj_0024bd08_value, f_10) == 0x10, "R4uObj_0024bd08_value.f_10");
_Static_assert(offsetof(R4uObj_0024bd08_value, f_12) == 0x12, "R4uObj_0024bd08_value.f_12");

struct R4uObj_0024bd54_object {
    GT_PTR32(void) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024bd54_object, f_0) == 0x0, "R4uObj_0024bd54_object.f_0");
#endif

struct R4uObj_0024bf28_ptr4 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u8 pad_10[4];
    u32 f_14;
    u32 f_18;
};

_Static_assert(offsetof(R4uObj_0024bf28_ptr4, f_0) == 0x0, "R4uObj_0024bf28_ptr4.f_0");
_Static_assert(offsetof(R4uObj_0024bf28_ptr4, f_4) == 0x4, "R4uObj_0024bf28_ptr4.f_4");
_Static_assert(offsetof(R4uObj_0024bf28_ptr4, f_8) == 0x8, "R4uObj_0024bf28_ptr4.f_8");
_Static_assert(offsetof(R4uObj_0024bf28_ptr4, f_c) == 0xc, "R4uObj_0024bf28_ptr4.f_c");
_Static_assert(offsetof(R4uObj_0024bf28_ptr4, f_14) == 0x14, "R4uObj_0024bf28_ptr4.f_14");
_Static_assert(offsetof(R4uObj_0024bf28_ptr4, f_18) == 0x18, "R4uObj_0024bf28_ptr4.f_18");

struct R4uObj_0024bf28_ptr3 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
};

_Static_assert(offsetof(R4uObj_0024bf28_ptr3, f_0) == 0x0, "R4uObj_0024bf28_ptr3.f_0");
_Static_assert(offsetof(R4uObj_0024bf28_ptr3, f_4) == 0x4, "R4uObj_0024bf28_ptr3.f_4");
_Static_assert(offsetof(R4uObj_0024bf28_ptr3, f_8) == 0x8, "R4uObj_0024bf28_ptr3.f_8");
_Static_assert(offsetof(R4uObj_0024bf28_ptr3, f_c) == 0xc, "R4uObj_0024bf28_ptr3.f_c");
_Static_assert(offsetof(R4uObj_0024bf28_ptr3, f_10) == 0x10, "R4uObj_0024bf28_ptr3.f_10");
_Static_assert(offsetof(R4uObj_0024bf28_ptr3, f_14) == 0x14, "R4uObj_0024bf28_ptr3.f_14");
_Static_assert(offsetof(R4uObj_0024bf28_ptr3, f_18) == 0x18, "R4uObj_0024bf28_ptr3.f_18");

struct R4uObj_0024bf28_ptr2 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
};

_Static_assert(offsetof(R4uObj_0024bf28_ptr2, f_0) == 0x0, "R4uObj_0024bf28_ptr2.f_0");
_Static_assert(offsetof(R4uObj_0024bf28_ptr2, f_4) == 0x4, "R4uObj_0024bf28_ptr2.f_4");
_Static_assert(offsetof(R4uObj_0024bf28_ptr2, f_8) == 0x8, "R4uObj_0024bf28_ptr2.f_8");

struct R4uObj_0024c038_object2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    s32 f_8;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024c038_object2, f_0) == 0x0, "R4uObj_0024c038_object2.f_0");
_Static_assert(offsetof(R4uObj_0024c038_object2, f_4) == 0x4, "R4uObj_0024c038_object2.f_4");
_Static_assert(offsetof(R4uObj_0024c038_object2, f_8) == 0x8, "R4uObj_0024c038_object2.f_8");
#endif

struct R4uObj_0024c0d4_value2 {
    u8 pad_0[4];
    u32 f_4;
    u32 f_8;
};

_Static_assert(offsetof(R4uObj_0024c0d4_value2, f_4) == 0x4, "R4uObj_0024c0d4_value2.f_4");
_Static_assert(offsetof(R4uObj_0024c0d4_value2, f_8) == 0x8, "R4uObj_0024c0d4_value2.f_8");

struct R4uObj_0024c104_ptr {
    GT_PTR32(R4uVt_0024c104_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024c104_ptr, f_0) == 0x0, "R4uObj_0024c104_ptr.f_0");
#endif

struct R4uObj_0024c198_object2 {
    GT_PTR32(R4uVt_0024c198_object2) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024c198_object2, f_0) == 0x0, "R4uObj_0024c198_object2.f_0");
#endif

struct R4uObj_0024c3c8_value {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024c3c8_value, f_c) == 0xc, "R4uObj_0024c3c8_value.f_c");
#endif

struct R4uObj_0024c3e4_value {
    u8 pad_0[12];
    s32 f_c;
};

_Static_assert(offsetof(R4uObj_0024c3e4_value, f_c) == 0xc, "R4uObj_0024c3e4_value.f_c");

struct R4uObj_0024c400_ptr7 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    u8 pad_10[4];
    GT_PTR32(void) f_14;
    GT_PTR32(void) f_18;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024c400_ptr7, f_0) == 0x0, "R4uObj_0024c400_ptr7.f_0");
_Static_assert(offsetof(R4uObj_0024c400_ptr7, f_4) == 0x4, "R4uObj_0024c400_ptr7.f_4");
_Static_assert(offsetof(R4uObj_0024c400_ptr7, f_8) == 0x8, "R4uObj_0024c400_ptr7.f_8");
_Static_assert(offsetof(R4uObj_0024c400_ptr7, f_c) == 0xc, "R4uObj_0024c400_ptr7.f_c");
_Static_assert(offsetof(R4uObj_0024c400_ptr7, f_14) == 0x14, "R4uObj_0024c400_ptr7.f_14");
_Static_assert(offsetof(R4uObj_0024c400_ptr7, f_18) == 0x18, "R4uObj_0024c400_ptr7.f_18");
#endif

struct R4uObj_0024c400_ptr8 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
    GT_PTR32(void) f_18;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024c400_ptr8, f_0) == 0x0, "R4uObj_0024c400_ptr8.f_0");
_Static_assert(offsetof(R4uObj_0024c400_ptr8, f_4) == 0x4, "R4uObj_0024c400_ptr8.f_4");
_Static_assert(offsetof(R4uObj_0024c400_ptr8, f_8) == 0x8, "R4uObj_0024c400_ptr8.f_8");
_Static_assert(offsetof(R4uObj_0024c400_ptr8, f_c) == 0xc, "R4uObj_0024c400_ptr8.f_c");
_Static_assert(offsetof(R4uObj_0024c400_ptr8, f_10) == 0x10, "R4uObj_0024c400_ptr8.f_10");
_Static_assert(offsetof(R4uObj_0024c400_ptr8, f_14) == 0x14, "R4uObj_0024c400_ptr8.f_14");
_Static_assert(offsetof(R4uObj_0024c400_ptr8, f_18) == 0x18, "R4uObj_0024c400_ptr8.f_18");
#endif

struct R4uObj_0024c400_object {
    u32 f_0;
    u32 f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024c400_object, f_0) == 0x0, "R4uObj_0024c400_object.f_0");
_Static_assert(offsetof(R4uObj_0024c400_object, f_4) == 0x4, "R4uObj_0024c400_object.f_4");
_Static_assert(offsetof(R4uObj_0024c400_object, f_8) == 0x8, "R4uObj_0024c400_object.f_8");
_Static_assert(offsetof(R4uObj_0024c400_object, f_c) == 0xc, "R4uObj_0024c400_object.f_c");
#endif

struct R4uObj_0024c58c_object {
    s32 f_0;
    s32 f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024c58c_object, f_0) == 0x0, "R4uObj_0024c58c_object.f_0");
_Static_assert(offsetof(R4uObj_0024c58c_object, f_4) == 0x4, "R4uObj_0024c58c_object.f_4");
_Static_assert(offsetof(R4uObj_0024c58c_object, f_8) == 0x8, "R4uObj_0024c58c_object.f_8");
_Static_assert(offsetof(R4uObj_0024c58c_object, f_c) == 0xc, "R4uObj_0024c58c_object.f_c");
#endif

struct R4uObj_0024c634_value2 {
    u8 pad_0[4];
    s16 f_4;
};

_Static_assert(offsetof(R4uObj_0024c634_value2, f_4) == 0x4, "R4uObj_0024c634_value2.f_4");

struct R4uObj_0024c634_value {
    u8 pad_0[8];
    GT_PTR32(R4uObj_0024c634_tmp) f_8;
    GT_PTR32(R4uObjNest_0024c634_2) f_c;
    GT_PTR32(R4uObjNest_0024c634_1) f_10;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024c634_value, f_8) == 0x8, "R4uObj_0024c634_value.f_8");
_Static_assert(offsetof(R4uObj_0024c634_value, f_c) == 0xc, "R4uObj_0024c634_value.f_c");
_Static_assert(offsetof(R4uObj_0024c634_value, f_10) == 0x10, "R4uObj_0024c634_value.f_10");
#endif

struct R4uObj_0024c634_tmp {
    u8 pad_0[4];
    u8 f_4;
    u8 f_5;
};

_Static_assert(offsetof(R4uObj_0024c634_tmp, f_4) == 0x4, "R4uObj_0024c634_tmp.f_4");

struct R4uObjNest_0024c634_1 {
    u8 pad_0[4];
    u8 f_4;
    u8 f_5;
};

_Static_assert(offsetof(R4uObjNest_0024c634_1, f_4) == 0x4, "R4uObjNest_0024c634_1.f_4");
_Static_assert(offsetof(R4uObjNest_0024c634_1, f_5) == 0x5, "R4uObjNest_0024c634_1.f_5");

struct R4uObjNest_0024c634_2 {
    u8 pad_0[8];
    u8 f_8;
    u8 f_9;
};

_Static_assert(offsetof(R4uObjNest_0024c634_2, f_8) == 0x8, "R4uObjNest_0024c634_2.f_8");
_Static_assert(offsetof(R4uObjNest_0024c634_2, f_9) == 0x9, "R4uObjNest_0024c634_2.f_9");

struct R4uObjNest_0024c634_3 {
    u8 pad_0[5];
    u8 f_5;
};

_Static_assert(offsetof(R4uObjNest_0024c634_3, f_5) == 0x5, "R4uObjNest_0024c634_3.f_5");

struct R4uObj_0024c6b8_value {
    u8 pad_0[8];
    u32 f_8;
    u8 pad_c[4];
    union {
        u32 f_10;
        GT_PTR32(void) f_10_ptr;
    };
    u8 pad_14[12];
    GT_PTR32(R4uObj_0024c6b8_tmp2) f_20;
    u8 pad_24[4];
    s32 f_28;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024c6b8_value, f_8) == 0x8, "R4uObj_0024c6b8_value.f_8");
_Static_assert(offsetof(R4uObj_0024c6b8_value, f_10) == 0x10, "R4uObj_0024c6b8_value.f_10");
_Static_assert(offsetof(R4uObj_0024c6b8_value, f_20) == 0x20, "R4uObj_0024c6b8_value.f_20");
_Static_assert(offsetof(R4uObj_0024c6b8_value, f_28) == 0x28, "R4uObj_0024c6b8_value.f_28");
#endif

struct R4uObj_0024c6b8_tmp2 {
    u8 pad_0[16];
    GT_PTR32(R4uObj_0024c6b8_ptr) f_10;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024c6b8_tmp2, f_10) == 0x10, "R4uObj_0024c6b8_tmp2.f_10");
#endif

struct R4uObj_0024c6b8_ptr {
    GT_PTR32(void) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024c6b8_ptr, f_0) == 0x0, "R4uObj_0024c6b8_ptr.f_0");
#endif

struct R4uObj_0024c758_object {
    u32 f_0;
    u8 pad_4[28];
    GT_PTR32(R4uObj_0024c758_ptr) f_20;
    u8 pad_24[4];
    u32 f_28;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024c758_object, f_0) == 0x0, "R4uObj_0024c758_object.f_0");
_Static_assert(offsetof(R4uObj_0024c758_object, f_20) == 0x20, "R4uObj_0024c758_object.f_20");
_Static_assert(offsetof(R4uObj_0024c758_object, f_28) == 0x28, "R4uObj_0024c758_object.f_28");
#endif

struct R4uObj_0024c758_ptr {
    u8 pad_0[16];
    GT_PTR32(R4uObj_0024c758_ptr2) f_10;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024c758_ptr, f_10) == 0x10, "R4uObj_0024c758_ptr.f_10");
#endif

struct R4uObj_0024c758_ptr2 {
    GT_PTR32(void) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024c758_ptr2, f_0) == 0x0, "R4uObj_0024c758_ptr2.f_0");
#endif

struct R4uObj_0024c8e0_value {
    u8 pad_0[28];
    u32 f_1c;
    GT_PTR32(R4uObj_0024c8e0_tmp4) f_20;
    GT_PTR32(void) f_24;
    union {
        s32 f_28;
        u32 f_28_u32;
    };
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024c8e0_value, f_1c) == 0x1c, "R4uObj_0024c8e0_value.f_1c");
_Static_assert(offsetof(R4uObj_0024c8e0_value, f_20) == 0x20, "R4uObj_0024c8e0_value.f_20");
_Static_assert(offsetof(R4uObj_0024c8e0_value, f_24) == 0x24, "R4uObj_0024c8e0_value.f_24");
_Static_assert(offsetof(R4uObj_0024c8e0_value, f_28) == 0x28, "R4uObj_0024c8e0_value.f_28");
#endif

struct R4uObj_0024c8e0_tmp4 {
    u8 pad_0[16];
    GT_PTR32(R4uObj_0024c8e0_ptr) f_10;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024c8e0_tmp4, f_10) == 0x10, "R4uObj_0024c8e0_tmp4.f_10");
#endif

struct R4uObj_0024c8e0_ptr {
    GT_PTR32(void) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024c8e0_ptr, f_0) == 0x0, "R4uObj_0024c8e0_ptr.f_0");
#endif

struct R4uObj_0024ca7c_object {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u8 pad_14[4];
    u32 f_18;
    u32 f_1c;
    GT_PTR32(void) f_20;
    GT_PTR32(void) f_24;
    u32 f_28;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024ca7c_object, f_0) == 0x0, "R4uObj_0024ca7c_object.f_0");
_Static_assert(offsetof(R4uObj_0024ca7c_object, f_4) == 0x4, "R4uObj_0024ca7c_object.f_4");
_Static_assert(offsetof(R4uObj_0024ca7c_object, f_8) == 0x8, "R4uObj_0024ca7c_object.f_8");
_Static_assert(offsetof(R4uObj_0024ca7c_object, f_c) == 0xc, "R4uObj_0024ca7c_object.f_c");
_Static_assert(offsetof(R4uObj_0024ca7c_object, f_10) == 0x10, "R4uObj_0024ca7c_object.f_10");
_Static_assert(offsetof(R4uObj_0024ca7c_object, f_18) == 0x18, "R4uObj_0024ca7c_object.f_18");
_Static_assert(offsetof(R4uObj_0024ca7c_object, f_1c) == 0x1c, "R4uObj_0024ca7c_object.f_1c");
_Static_assert(offsetof(R4uObj_0024ca7c_object, f_20) == 0x20, "R4uObj_0024ca7c_object.f_20");
_Static_assert(offsetof(R4uObj_0024ca7c_object, f_24) == 0x24, "R4uObj_0024ca7c_object.f_24");
_Static_assert(offsetof(R4uObj_0024ca7c_object, f_28) == 0x28, "R4uObj_0024ca7c_object.f_28");
#endif

struct R4uObj_0024cac0_value {
    u8 pad_0[132];
    s32 f_84;
    s32 f_88;
    s32 f_8c;
};

_Static_assert(offsetof(R4uObj_0024cac0_value, f_84) == 0x84, "R4uObj_0024cac0_value.f_84");
_Static_assert(offsetof(R4uObj_0024cac0_value, f_88) == 0x88, "R4uObj_0024cac0_value.f_88");
_Static_assert(offsetof(R4uObj_0024cac0_value, f_8c) == 0x8c, "R4uObj_0024cac0_value.f_8c");

struct R4uObj_0024cb8c_value {
    u8 pad_0[124];
    float f_7c;
    float f_80;
    u32 f_84;
    u32 f_88;
    u32 f_8c;
    u16 f_90;
};

_Static_assert(offsetof(R4uObj_0024cb8c_value, f_7c) == 0x7c, "R4uObj_0024cb8c_value.f_7c");
_Static_assert(offsetof(R4uObj_0024cb8c_value, f_80) == 0x80, "R4uObj_0024cb8c_value.f_80");
_Static_assert(offsetof(R4uObj_0024cb8c_value, f_84) == 0x84, "R4uObj_0024cb8c_value.f_84");
_Static_assert(offsetof(R4uObj_0024cb8c_value, f_88) == 0x88, "R4uObj_0024cb8c_value.f_88");
_Static_assert(offsetof(R4uObj_0024cb8c_value, f_8c) == 0x8c, "R4uObj_0024cb8c_value.f_8c");
_Static_assert(offsetof(R4uObj_0024cb8c_value, f_90) == 0x90, "R4uObj_0024cb8c_value.f_90");

struct R4uObj_0024cec0_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
    u8 f_9;
    u8 f_a;
    u8 f_b;
    u32 f_c;
    u32 f_10;
    u8 f_14;
    u8 f_15;
    u8 f_16;
    u8 f_17;
    u16 f_18;
    u16 f_1a;
    u16 f_1c;
    u16 f_1e;
    u32 f_20;
    u32 f_24;
    u32 f_28;
    u32 f_2c;
    u8 pad_30[44];
    u8 f_5c;
    u8 f_5d;
};

_Static_assert(offsetof(R4uObj_0024cec0_object, f_0) == 0x0, "R4uObj_0024cec0_object.f_0");
_Static_assert(offsetof(R4uObj_0024cec0_object, f_4) == 0x4, "R4uObj_0024cec0_object.f_4");
_Static_assert(offsetof(R4uObj_0024cec0_object, f_8) == 0x8, "R4uObj_0024cec0_object.f_8");
_Static_assert(offsetof(R4uObj_0024cec0_object, f_9) == 0x9, "R4uObj_0024cec0_object.f_9");
_Static_assert(offsetof(R4uObj_0024cec0_object, f_a) == 0xa, "R4uObj_0024cec0_object.f_a");
_Static_assert(offsetof(R4uObj_0024cec0_object, f_b) == 0xb, "R4uObj_0024cec0_object.f_b");
_Static_assert(offsetof(R4uObj_0024cec0_object, f_c) == 0xc, "R4uObj_0024cec0_object.f_c");
_Static_assert(offsetof(R4uObj_0024cec0_object, f_10) == 0x10, "R4uObj_0024cec0_object.f_10");
_Static_assert(offsetof(R4uObj_0024cec0_object, f_14) == 0x14, "R4uObj_0024cec0_object.f_14");
_Static_assert(offsetof(R4uObj_0024cec0_object, f_15) == 0x15, "R4uObj_0024cec0_object.f_15");
_Static_assert(offsetof(R4uObj_0024cec0_object, f_16) == 0x16, "R4uObj_0024cec0_object.f_16");
_Static_assert(offsetof(R4uObj_0024cec0_object, f_17) == 0x17, "R4uObj_0024cec0_object.f_17");
_Static_assert(offsetof(R4uObj_0024cec0_object, f_18) == 0x18, "R4uObj_0024cec0_object.f_18");
_Static_assert(offsetof(R4uObj_0024cec0_object, f_1a) == 0x1a, "R4uObj_0024cec0_object.f_1a");
_Static_assert(offsetof(R4uObj_0024cec0_object, f_1c) == 0x1c, "R4uObj_0024cec0_object.f_1c");
_Static_assert(offsetof(R4uObj_0024cec0_object, f_1e) == 0x1e, "R4uObj_0024cec0_object.f_1e");
_Static_assert(offsetof(R4uObj_0024cec0_object, f_20) == 0x20, "R4uObj_0024cec0_object.f_20");
_Static_assert(offsetof(R4uObj_0024cec0_object, f_24) == 0x24, "R4uObj_0024cec0_object.f_24");
_Static_assert(offsetof(R4uObj_0024cec0_object, f_28) == 0x28, "R4uObj_0024cec0_object.f_28");
_Static_assert(offsetof(R4uObj_0024cec0_object, f_2c) == 0x2c, "R4uObj_0024cec0_object.f_2c");
_Static_assert(offsetof(R4uObj_0024cec0_object, f_5c) == 0x5c, "R4uObj_0024cec0_object.f_5c");
_Static_assert(offsetof(R4uObj_0024cec0_object, f_5d) == 0x5d, "R4uObj_0024cec0_object.f_5d");

struct R4uObj_0024cf50_value {
    u8 pad_0[93];
    union {
        s8 f_5d;
        u8 f_5d_u8;
    };
};

_Static_assert(offsetof(R4uObj_0024cf50_value, f_5d) == 0x5d, "R4uObj_0024cf50_value.f_5d");

struct R4uObj_0024cfcc_object {
    s32 f_0;
    s32 f_4;
};

_Static_assert(offsetof(R4uObj_0024cfcc_object, f_0) == 0x0, "R4uObj_0024cfcc_object.f_0");
_Static_assert(offsetof(R4uObj_0024cfcc_object, f_4) == 0x4, "R4uObj_0024cfcc_object.f_4");

struct R4uObj_0024d02c_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
    u8 f_9;
    u8 f_a;
    u8 f_b;
    u32 f_c;
    u32 f_10;
    u8 f_14;
    u8 f_15;
    u8 f_16;
    u8 f_17;
    u16 f_18;
    u16 f_1a;
    u16 f_1c;
    u16 f_1e;
    u32 f_20;
    u32 f_24;
    u32 f_28;
    u32 f_2c;
    u8 pad_30[44];
    u8 f_5c;
    u8 f_5d;
};

_Static_assert(offsetof(R4uObj_0024d02c_object, f_0) == 0x0, "R4uObj_0024d02c_object.f_0");
_Static_assert(offsetof(R4uObj_0024d02c_object, f_4) == 0x4, "R4uObj_0024d02c_object.f_4");
_Static_assert(offsetof(R4uObj_0024d02c_object, f_8) == 0x8, "R4uObj_0024d02c_object.f_8");
_Static_assert(offsetof(R4uObj_0024d02c_object, f_9) == 0x9, "R4uObj_0024d02c_object.f_9");
_Static_assert(offsetof(R4uObj_0024d02c_object, f_a) == 0xa, "R4uObj_0024d02c_object.f_a");
_Static_assert(offsetof(R4uObj_0024d02c_object, f_b) == 0xb, "R4uObj_0024d02c_object.f_b");
_Static_assert(offsetof(R4uObj_0024d02c_object, f_c) == 0xc, "R4uObj_0024d02c_object.f_c");
_Static_assert(offsetof(R4uObj_0024d02c_object, f_10) == 0x10, "R4uObj_0024d02c_object.f_10");
_Static_assert(offsetof(R4uObj_0024d02c_object, f_14) == 0x14, "R4uObj_0024d02c_object.f_14");
_Static_assert(offsetof(R4uObj_0024d02c_object, f_15) == 0x15, "R4uObj_0024d02c_object.f_15");
_Static_assert(offsetof(R4uObj_0024d02c_object, f_16) == 0x16, "R4uObj_0024d02c_object.f_16");
_Static_assert(offsetof(R4uObj_0024d02c_object, f_17) == 0x17, "R4uObj_0024d02c_object.f_17");
_Static_assert(offsetof(R4uObj_0024d02c_object, f_18) == 0x18, "R4uObj_0024d02c_object.f_18");
_Static_assert(offsetof(R4uObj_0024d02c_object, f_1a) == 0x1a, "R4uObj_0024d02c_object.f_1a");
_Static_assert(offsetof(R4uObj_0024d02c_object, f_1c) == 0x1c, "R4uObj_0024d02c_object.f_1c");
_Static_assert(offsetof(R4uObj_0024d02c_object, f_1e) == 0x1e, "R4uObj_0024d02c_object.f_1e");
_Static_assert(offsetof(R4uObj_0024d02c_object, f_20) == 0x20, "R4uObj_0024d02c_object.f_20");
_Static_assert(offsetof(R4uObj_0024d02c_object, f_24) == 0x24, "R4uObj_0024d02c_object.f_24");
_Static_assert(offsetof(R4uObj_0024d02c_object, f_28) == 0x28, "R4uObj_0024d02c_object.f_28");
_Static_assert(offsetof(R4uObj_0024d02c_object, f_2c) == 0x2c, "R4uObj_0024d02c_object.f_2c");
_Static_assert(offsetof(R4uObj_0024d02c_object, f_5c) == 0x5c, "R4uObj_0024d02c_object.f_5c");
_Static_assert(offsetof(R4uObj_0024d02c_object, f_5d) == 0x5d, "R4uObj_0024d02c_object.f_5d");

struct R4uObj_0024d0b4_value {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    u8 pad_14[8];
    u16 f_1c;
    u16 f_1e;
    union {
        u32 f_20;
        GT_PTR32(void) f_20_ptr;
    };
    u8 pad_24[4];
    GT_PTR32(void) f_28;
    u8 pad_2c[49];
    u8 f_5d;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024d0b4_value, f_c) == 0xc, "R4uObj_0024d0b4_value.f_c");
_Static_assert(offsetof(R4uObj_0024d0b4_value, f_10) == 0x10, "R4uObj_0024d0b4_value.f_10");
_Static_assert(offsetof(R4uObj_0024d0b4_value, f_1c) == 0x1c, "R4uObj_0024d0b4_value.f_1c");
_Static_assert(offsetof(R4uObj_0024d0b4_value, f_1e) == 0x1e, "R4uObj_0024d0b4_value.f_1e");
_Static_assert(offsetof(R4uObj_0024d0b4_value, f_20) == 0x20, "R4uObj_0024d0b4_value.f_20");
_Static_assert(offsetof(R4uObj_0024d0b4_value, f_28) == 0x28, "R4uObj_0024d0b4_value.f_28");
_Static_assert(offsetof(R4uObj_0024d0b4_value, f_5d) == 0x5d, "R4uObj_0024d0b4_value.f_5d");
#endif

struct R4uObj_0024d0b4_object2 {
    s16 f_0;
    u8 pad_2[2];
    s16 f_4;
};

_Static_assert(offsetof(R4uObj_0024d0b4_object2, f_0) == 0x0, "R4uObj_0024d0b4_object2.f_0");
_Static_assert(offsetof(R4uObj_0024d0b4_object2, f_4) == 0x4, "R4uObj_0024d0b4_object2.f_4");

struct R4uObj_0024d59c_object {
    s32 f_0;
    s32 f_4;
    u8 f_8;
    u8 f_9;
    u8 pad_a[1];
    u8 f_b;
    s32 f_c;
    GT_PTR32(void) f_10;
    u8 pad_14[8];
    u16 f_1c;
    u16 f_1e;
    u8 pad_20[4];
    s32 f_24;
    GT_PTR32(void) f_28;
    u8 pad_2c[48];
    union {
        u8 f_5c;
        u8 pad_5d[4];
        u8 f_5c_u8;
    };
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024d59c_object, f_0) == 0x0, "R4uObj_0024d59c_object.f_0");
_Static_assert(offsetof(R4uObj_0024d59c_object, f_4) == 0x4, "R4uObj_0024d59c_object.f_4");
_Static_assert(offsetof(R4uObj_0024d59c_object, f_8) == 0x8, "R4uObj_0024d59c_object.f_8");
_Static_assert(offsetof(R4uObj_0024d59c_object, f_9) == 0x9, "R4uObj_0024d59c_object.f_9");
_Static_assert(offsetof(R4uObj_0024d59c_object, f_b) == 0xb, "R4uObj_0024d59c_object.f_b");
_Static_assert(offsetof(R4uObj_0024d59c_object, f_c) == 0xc, "R4uObj_0024d59c_object.f_c");
_Static_assert(offsetof(R4uObj_0024d59c_object, f_10) == 0x10, "R4uObj_0024d59c_object.f_10");
_Static_assert(offsetof(R4uObj_0024d59c_object, f_1c) == 0x1c, "R4uObj_0024d59c_object.f_1c");
_Static_assert(offsetof(R4uObj_0024d59c_object, f_1e) == 0x1e, "R4uObj_0024d59c_object.f_1e");
_Static_assert(offsetof(R4uObj_0024d59c_object, f_24) == 0x24, "R4uObj_0024d59c_object.f_24");
_Static_assert(offsetof(R4uObj_0024d59c_object, f_28) == 0x28, "R4uObj_0024d59c_object.f_28");
_Static_assert(offsetof(R4uObj_0024d59c_object, f_5c) == 0x5c, "R4uObj_0024d59c_object.f_5c");
#endif

struct R4uObj_0024dd94_object2 {
    GT_PTR32(void) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024dd94_object2, f_0) == 0x0, "R4uObj_0024dd94_object2.f_0");
#endif

struct R4uObj_0024dee0_value3 {
    u8 pad_0[24];
    s32 f_18;
    s32 f_1c;
};

_Static_assert(offsetof(R4uObj_0024dee0_value3, f_18) == 0x18, "R4uObj_0024dee0_value3.f_18");
_Static_assert(offsetof(R4uObj_0024dee0_value3, f_1c) == 0x1c, "R4uObj_0024dee0_value3.f_1c");

struct R4uObj_0024df5c_value2 {
    u8 pad_0[24];
    GT_PTR32(R4uObj_0024df5c_tmp) f_18;
    GT_PTR32(void) f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024df5c_value2, f_18) == 0x18, "R4uObj_0024df5c_value2.f_18");
_Static_assert(offsetof(R4uObj_0024df5c_value2, f_1c) == 0x1c, "R4uObj_0024df5c_value2.f_1c");
#endif

struct R4uObj_0024df5c_tmp {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024df5c_tmp, f_c) == 0xc, "R4uObj_0024df5c_tmp.f_c");
#endif

struct R4uObj_0024df5c_object3 {
    GT_PTR32(R4uVt_0024df5c_object3) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024df5c_object3, f_0) == 0x0, "R4uObj_0024df5c_object3.f_0");
#endif

struct R4uObj_0024dfd0_object {
    GT_PTR32(R4uVt_0024dfd0_object) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024dfd0_object, f_0) == 0x0, "R4uObj_0024dfd0_object.f_0");
_Static_assert(offsetof(R4uObj_0024dfd0_object, f_38) == 0x38, "R4uObj_0024dfd0_object.f_38");
#endif

struct R4uObj_0024e424_value2 {
    u8 pad_0[24];
    GT_PTR32(R4uObj_0024e424_tmp2) f_18;
    GT_PTR32(void) f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024e424_value2, f_18) == 0x18, "R4uObj_0024e424_value2.f_18");
_Static_assert(offsetof(R4uObj_0024e424_value2, f_1c) == 0x1c, "R4uObj_0024e424_value2.f_1c");
#endif

struct R4uObj_0024e424_tmp2 {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024e424_tmp2, f_c) == 0xc, "R4uObj_0024e424_tmp2.f_c");
#endif

struct R4uObj_0024e424_object3 {
    GT_PTR32(R4uVt_0024e424_object3) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024e424_object3, f_0) == 0x0, "R4uObj_0024e424_object3.f_0");
#endif

struct R4uObj_0024e494_object {
    GT_PTR32(R4uVt_0024e494_object) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024e494_object, f_0) == 0x0, "R4uObj_0024e494_object.f_0");
_Static_assert(offsetof(R4uObj_0024e494_object, f_38) == 0x38, "R4uObj_0024e494_object.f_38");
#endif

struct R4uObj_0024e7a8_object2 {
    GT_PTR32(R4uVt_0024e7a8_object2) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024e7a8_object2, f_0) == 0x0, "R4uObj_0024e7a8_object2.f_0");
#endif

struct R4uObj_0024e7e8_object {
    GT_PTR32(R4uVt_0024e7e8_object) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024e7e8_object, f_0) == 0x0, "R4uObj_0024e7e8_object.f_0");
#endif

struct R4uObj_0024e824_object {
    GT_PTR32(R4uVt_0024e824_object) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024e824_object, f_0) == 0x0, "R4uObj_0024e824_object.f_0");
#endif

struct R4uObj_0024e8c4_ptr {
    GT_PTR32(R4uObjNest_0024e8c4_1) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024e8c4_ptr, f_0) == 0x0, "R4uObj_0024e8c4_ptr.f_0");
#endif

struct R4uObjNest_0024e8c4_1 {
    u8 pad_0[4];
    union {
        u32 f_4;
        GT_PTR32(u8) f_4_ptr;
    };
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObjNest_0024e8c4_1, f_4) == 0x4, "R4uObjNest_0024e8c4_1.f_4");
#endif

struct R4uObj_0024eab8_obj1 {
    GT_PTR32(R4uVt_0024eab8_obj1) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024eab8_obj1, f_0) == 0x0, "R4uObj_0024eab8_obj1.f_0");
#endif

struct R4uObj_0024ec1c_object {
    GT_PTR32(R4uVt_0024ec1c_object) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024ec1c_object, f_0) == 0x0, "R4uObj_0024ec1c_object.f_0");
_Static_assert(offsetof(R4uObj_0024ec1c_object, f_38) == 0x38, "R4uObj_0024ec1c_object.f_38");
#endif

struct R4uObj_0024ed3c_obj1 {
    GT_PTR32(R4uVt_0024ed3c_obj1) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024ed3c_obj1, f_0) == 0x0, "R4uObj_0024ed3c_obj1.f_0");
#endif

struct R4uObj_0024ed3c_ptr {
    GT_PTR32(R4uVt_0024ed3c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024ed3c_ptr, f_0) == 0x0, "R4uObj_0024ed3c_ptr.f_0");
#endif

struct R4uObj_0024eec4_object4 {
    GT_PTR32(R4uObj_0024eec4_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024eec4_object4, f_0) == 0x0, "R4uObj_0024eec4_object4.f_0");
#endif

struct R4uObj_0024eec4_ptr {
    GT_PTR32(R4uVt_0024eec4_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024eec4_ptr, f_0) == 0x0, "R4uObj_0024eec4_ptr.f_0");
#endif

struct R4uObj_0024ef9c_object4 {
    GT_PTR32(R4uObj_0024ef9c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024ef9c_object4, f_0) == 0x0, "R4uObj_0024ef9c_object4.f_0");
#endif

struct R4uObj_0024ef9c_ptr {
    GT_PTR32(R4uVt_0024ef9c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024ef9c_ptr, f_0) == 0x0, "R4uObj_0024ef9c_ptr.f_0");
#endif

struct R4uObj_0024f0b8_value {
    u8 pad_0[88];
    s8 f_58;
};

_Static_assert(offsetof(R4uObj_0024f0b8_value, f_58) == 0x58, "R4uObj_0024f0b8_value.f_58");

extern float r4u_callee_00249d0c(float fvalue);
extern float r4u_callee_00249d24(float fvalue);
extern s16 r4u_arrs16_004db574[];
extern s32 r4u_arrs32_004db4f0[];
extern s32 r4u_arrs32_004db56c[];
extern s32 r4u_callee2_00331f60(u32 value, u32 value2, u32 value3);
extern s32 r4u_callee2_00331fd8(u8 *object, void *object2);
extern s32 r4u_callee2_0035c804(void *object, s32 value2);
extern s32 r4u_callee_0024b580(void);
extern s32 r4u_callee_00331f60(u32 value, u32 value2);
extern s32 r4u_callee_00331fd8(u8 *object, void *object2);
extern s32 r4u_callee_00332358(void *object, s32, void *);
extern s32 r4u_callee_0035c804(s32 *object, s32 value2);
extern s32 r4u_callee_00418dcc(u32 value, u8 *object);
extern u16 r4u_arru16_004db570[];
extern u16 r4u_arru16_004db572[];
extern u32 r4u_arru32_004f2d64[];
extern u32 r4u_arru32_004f2d80[];
extern u32 r4u_arru32_004f2d9c[];
extern u32 r4u_arru32_00571298[];
extern u32 r4u_callee2_0024a6f4(void *object, s8 value2, s8 value3);
extern u32 r4u_callee2_0024ae08(void *object, u8 value2);
extern u32 r4u_callee2_0024b8b4(u32, u32, s32);
extern u32 r4u_callee2_0024ba18(s32 value, u32 value2, u32 value3);
extern u32 r4u_callee2_0024bb80(u32 value, u32 value2, u32 value3);
extern u32 r4u_callee2_0024c634(s32 value, void *object2, void *object3, void *object4);
extern u32 r4u_callee2_0035e344(s32 value);
extern u32 r4u_callee_0024a084(void *object, u32 value2, u32 value3);
extern u32 r4u_callee_0024a198(void *object, void *);
extern u32 r4u_callee_0024b8b4(void *object, u32 value2, s32 value3);
extern u32 r4u_callee_0024ba18(void *object, u32 value2, u32 value3);
extern u32 r4u_callee_0024c328(u32 value, u32 value2);
extern u32 r4u_callee_0024dc88(void *object, u32 value2);
extern u32 r4u_callee_0024e7e8(void *, s32);
extern u32 r4u_callee_0024ed3c(void *object, u32 value2, s32 value3, u32 value4, u32 value5);
extern u32 r4u_callee_00308650(u32 value, void *object2);
extern u32 r4u_callee_00308778(void *object);
extern u32 r4u_callee_0030899c(void *object, u32 value2, u32 value3, u32 value4);
extern u32 r4u_callee_00325e00(u32 value, u32 value2, s32 value3);
extern u32 r4u_callee_00331840(u32 value, u32 value2);
extern u32 r4u_callee_00350fb8(u32 value);
extern u32 r4u_data_0024b8b4;
extern u32 r4u_data_0024d1e0;
extern u32 r4u_data_00331840;
extern u32 r4u_data_004db56c;
extern u32 r4u_func_0024eec4[];
extern u32 r4u_func_0024ef9c[];
extern u32 sceFontFindOptimumFont(u32 value, void *object2, void *object3);
extern u32 sceFontGetCharInfo(u32 value, u32 value2, void *object3);
extern u32 sceFontGetFontInfo(u32 value, void *object2);
extern u32 sceFontNewLib(void *object, void *object2);
extern u32 sceFontOpen(u32 value, u32 value2, u32 value3, void *object4);
extern u32 sceFontOpenUserFile(u32 value, u32 value2, u32 value3, void *object4);
extern u64 r4u_callee_003085c0(u32 value, u32 value2, u32 value3, u32 value4);
extern u64 r4u_callee_00418fd0(void *object, void *object2);
extern GT_PTR32(u8) r4u_tbl_004db670[];
extern R4uFontRow_0024b8b4 r4u_fontrow_004db64c[];
extern GT_PTR32(u8) r4u_tbl_004db720[];
extern GT_PTR32(u8) r4u_tbl_004db74c[];
extern u8 r4u_arru8_0048a8d0[];
extern u8 r4u_arru8_004db4a8[];
extern u8 r4u_arru8_004db4f0[];
extern u8 r4u_arru8_004f2930[];
extern u8 r4u_arru8_004f2d34[];
extern u8 r4u_arru8_004f2f14[];
extern u8 r4u_arru8_004f2f34[];
extern u8 r4u_arru8_004f2fe0[];
extern u8 r4u_arru8_00570fd0[];
extern u8 r4u_callee_00248f24(float fvalue);
extern u8 r4u_code_0024dc9c[];
extern u8 r4u_code_0024dcc0[];
extern u8 r4u_code_0024e0b0[];
extern u8 r4u_code_0024e0bc[];
extern u8 r4u_code_0024e16c[];
extern u8 r4u_code_0024e190[];
extern u8 r4u_code_0024e574[];
extern u8 r4u_code_0024e580[];
extern u8 r4u_code_0024e630[];
extern u8 r4u_code_0024e654[];
extern u8 r4u_code_0024ed30[];
extern u8 r4u_str_004ab384[];
extern u8 r4u_str_004ab3c0[];
extern u8 r4u_str_004ab3dc[];
extern u8 r4u_str_004ab428[];
extern u8 r4u_str_004ab438[];
extern u8 r4u_str_004ab454[];
extern u8 r4u_str_004ab4a0[];
extern u8 r4u_str_004ab4a8[];
extern u8 r4u_str_004ab4b0[];
extern u8 r4u_str_004ab4b8[];
extern u8 r4u_str_004ab518[];
extern GT_PTR32(u8) r4u_arru8ptr_004db700[];
extern GT_PTR32(u8) r4u_arru8ptr_004db72c[];
extern void * r4u_callee2_00249c8c(s32 value, s32 value2);
extern void * r4u_callee3_00331fd8(u8 *object, u8 *object2);
extern void * r4u_callee_00248edc(float fvalue, void *object2);
extern void * r4u_callee_00249c8c(float fvalue, s32 value2);
extern void * r4u_callee_0024bb80(void *object, u32 value2, u32 value3);
extern void * r4u_callee_0024c288(u32 value, void *object2);
extern void * r4u_callee_0024e61c(void);
extern void * r4u_callee_00257c20(u32 value, u32 value2);
extern void * r4u_callee_00272f20(s32 *object, s32 value2);
extern void * r4u_callee_00277c7c(void);
extern void * r4u_callee_00277cc0(void *self);
extern void * r4u_callee_0035b100(void *object);
extern void * r4u_callee_0035b444(void *object, void *object2);
extern void * r4u_callee_0035e344(s32 value);
extern void * r4u_callee_0036061c(u32 value);
extern void * r4u_callee_00418cd0(void *object, s32 *object2, void *object3);
extern void * r4u_callee_00418d74(void *object, s32 *object2, s32 *object3);
extern GT_PTR32(void) r4u_ptr_004db65c;
extern GT_PTR32(void) r4u_ptr_004db720;
extern GT_PTR32(void) r4u_ptr_004db74c;
extern GT_PTR32(void) r4u_ptr_004db7c4;
extern GT_PTR32(void) r4u_ptr_004db7c8;
extern GT_PTR32(void) r4u_ptr_004f28e8;
extern void r4u_callee2_0024bc60(void *object, void *object2);
extern void r4u_callee2_0024bd08(s32 value, void *object2);
extern void r4u_callee2_00252018(u32 *object, s32 value2, void *object3, u32 value4, R4uCode object5);
extern void r4u_callee2_002579ec(void *object);
extern void r4u_callee2_00257ad8(s32 *object, void *object2);
extern void r4u_callee2_00331254(void *object, void *object2);
extern void r4u_callee2_00360654(void *object);
extern void r4u_callee2_00418c2c(void *object, void *object2);
extern void r4u_callee3_0024bc60(u32 value);
extern void r4u_callee3_0024c634(s32 value, s32 value2, void *object3, void *object4);
extern void r4u_callee3_00257ad8(void *object, void *object2);
extern void r4u_callee3_00331254(void *object);
extern void r4u_callee4_0024bc60(void *object);
extern void r4u_callee4_00257ad8(void *object, s32 value2);
extern void r4u_callee_00249d3c(float fvalue);
extern void r4u_callee_00249ec8(void *object, void *object2, u8 value3);
extern void r4u_callee_00249f28(void *object);
extern void r4u_callee_0024a6f4(void *object, s8 value2, s8 value3);
extern void r4u_callee_0024ae08(void *object, u8 value2);
extern void r4u_callee_0024b4d8(void);
extern void r4u_callee_0024b6ec(void *);
extern void r4u_callee_0024b76c(void *object, s32 value2);
extern void r4u_callee_0024b784(void *object, u32 value2, u32 value3);
extern void r4u_callee_0024bc60(s32 *object);
extern void r4u_callee_0024bd08(void *object, void *object2);
extern void r4u_callee_0024c634(float fvalue, void *object2, void *object3, void *object4);
extern void r4u_callee_0024cab8(void *object, float fvalue2);
extern void r4u_callee_0024cac0(void *object, float fvalue2, void *object3);
extern void r4u_callee_0024ccf4(float fvalue, float fvalue2, float fvalue3, float fvalue4, float fvalue5, float fvalue6, float fvalue7, float fvalue8, void *object9);
extern void r4u_callee_0024cea8(float fvalue, float fvalue2, float fvalue3, float fvalue4, void *object5);
extern void r4u_callee_0024cec0(u32 *object);
extern void r4u_callee_0024cf50(s32 value);
extern void r4u_callee_0024cfcc(s32 *object);
extern void r4u_callee_0024d1e0(s32 *object, u32 value2);
extern void r4u_callee_0024d4dc(s32 *object);
extern void r4u_callee_0024ea18(void *object, u32 value2);
extern void r4u_callee_00252018(u32 *object, s32 value2, s32 value3, u32 value4, R4uCode object5);
extern void r4u_callee_00253b54(u32 value, void *object2, void *object3, u32 value4);
extern void r4u_callee_0025770c(u32 *object, void *object2, u32 value3);
extern void r4u_callee_00257930(s32 *object);
extern u32 r4u_callee_002579ec(s32 *object);
extern void r4u_callee_00257a08(void *object);
extern void r4u_callee_00257a78(s32 *object, void *object2);
extern void r4u_callee_00257ab8(void *object, void *object2);
extern void r4u_callee_00257ad8(s32 *object, s32 value2);
extern void r4u_callee_00257b7c(void *object);
extern void r4u_callee_00259ee8(void *object, u32 unused, u32 lo, u32 hi);
extern void r4u_callee_00272aa0(void *object);
extern void r4u_callee_0028e114(u32 *object, void *object2, u32 value3, void *object4, void *object5, void *object6);
extern void r4u_callee_00308c04(void *object);
extern void r4u_callee_0030c204(u32 *object, u32 value2, u8 value3);
extern void r4u_callee_00324c44(void *object);
extern void r4u_callee_00324c74(void *object);
extern void r4u_callee_00324d34(void *object);
extern void r4u_callee_003304b0(void *object);
extern void r4u_callee_003304e0(void *object);
extern u32 r4u_callee_0033057c(void *object);
extern void r4u_callee_003306b4(void *object);
extern void r4u_callee_00331254(s32 value);
extern void r4u_callee_00332018(u32 *object, u32 value2, u32 value3);
extern void r4u_callee_003504b0(void *object, void *object2, s32 value3, u32 value4);
extern void r4u_callee_00350694(u32 value, void *object2);
extern void r4u_callee_003511d0(void *object, void *object2, s32 *object3, s32 *object4);
extern void r4u_callee_00351aac(u32 value, u32 value2);
extern void r4u_callee_00351b90(void);
extern void r4u_callee_00352940(void);
extern void r4u_callee_003529a0(void);
extern void r4u_callee_00354718(float fvalue, u32 value2);
extern void *r4u_callee_00354874(u32 value);
extern void r4u_callee_00360654(s32 value);
extern void r4u_callee_00375a88(u32 *object, u32 *object2, void *object3);
extern void r4u_callee_0038142c(void *object, void *object2);
extern void r4u_callee_00381eb8(void *object, void *object2, void *object3);
extern u32 r4u_callee_00383108(void *object, void *object2, u32 value3);
extern u32 r4u_callee_0038450c(void *object, void *object2, void *object3);
extern void r4u_callee_00386004(void *object, void *object2, u32 value3);
extern void r4u_callee_0038fcd8(void *object, s32 value2, void *object3);
extern void r4u_callee_00418c2c(void *object, s32 value2);
extern void r4u_callee_00418e44(void *object, void *object2);
extern void sceFontClose(u32 value);
extern void sceFontDoneLib(u32 value);
extern void sceFontFlush(u32 value);
extern void sceFontGetCharGlyphImage_Clip(u32 value, u32 value2, void *object3, u32 value4, u32 value5, u32 value6, u32 value7);
extern void sceKernelDeleteLwMutex(void *object);

R4uObj_0024bf28_ptr2 *r4u_props_0024bf28(u32 value, u32 value2, u32 *object3);
R4uObj_0024c104_ptr *r4u_props_0024c104(u32 value, u32 value2, u32 *object3);
s32 r4u_props_0024b580(void);
s32 r4u_props_0024b73c(R4uObj_0024b73c_value *value, R4uObj_0024b73c_value2 *value2);
s32 r4u_props_0024b750(R4uObj_0024b750_value *value, R4uObj_0024b750_value2 *value2);
s32 r4u_props_0024d0b4(R4uObj_0024d0b4_value *value, R4uObj_0024d0b4_object2 *object2);
s32 r4u_props_0024e824(R4uObj_0024e824_object *object, u32 value2);
u32 fn_str_sanserif_i_0024b8b4(u32 value, u32 value2, s32 value3);
u32 r4u_props_0024a58c(R4uObj_0024a58c_value *value, u32 value2, u8 value3);
u32 r4u_props_0024a634(R4uObj_0024a634_value *value, u32 value2, u32 value3, u8 value4);
u32 r4u_props_0024ae1c(R4uObj_0024ae1c_value *value, R4uObj_0024ae1c_object2 *object2, u8 value3);
u32 r4u_props_0024ba18(R4uObj_0024ba18_value *value, u32 value2, u32 value3);
u32 r4u_props_0024bb80(R4uObj_0024bb80_value *value, u32 value2, u32 value3);
u32 r4u_props_0024bff8(u32 value, u32 *object2);
u32 r4u_props_0024c0d4(u32 value, R4uObj_0024c0d4_value2 *value2, u32 value3);
u32 r4u_props_0024c198(u32 value, R4uObj_0024c198_object2 *object2);
u32 r4u_props_0024c1e4(u32 value, s32 value2, u32 value3, u32 value4, s32 value5, u32 *object6);
u32 r4u_props_0024c250(u32 value, s32 value2, u32 value3);
u32 r4u_props_0024c6b8(R4uObj_0024c6b8_value *value, void *value2);
u32 r4u_props_0024e7a8(u32 value, R4uObj_0024e7a8_object2 *object2, u32 value3);
u32 r4u_props_0024e7e8(R4uObj_0024e7e8_object *object, s32 value2);
u32 r4u_props_0024eab8(u32 value, u32 value2, u32 value3, s32 value4, u32 value5, void *value6);
u32 r4u_props_0024ed3c(u32 value, u32 value2, s32 value3, u32 value4, void *value5);
u32 r4u_props_0024dd94(void *value, R4uObj_0024dd94_object2 *object2);
void *r4u_props_0024c038(u32 value, R4uObj_0024c038_object2 *object2, void *value3, u32 value4, s32 value5, u32 *object6);
s32 r4u_props_0024c758(R4uObj_0024c758_object *object, s8 *object2, u32 value3);
void *r4u_props_0024dee0(void *value, u32 value2, R4uObj_0024dee0_value3 *value3);
void *r4u_props_0024f0b8(R4uObj_0024f0b8_value *value);
void r4u_props_0024a6f4(R4uObj_0024a6f4_object *object, s8 value2, s8 value3);
void r4u_props_0024b4d8(void);
void r4u_props_0024b6ec(R4uObj_0024b6ec_value *value);
void r4u_props_0024b76c(u32 value, s32 value2);
void r4u_props_0024bc60(R4uObj_0024bc60_object *object);
s32 r4u_props_0024bcbc(R4uObj_0024bcbc_value *value, u32 value2);
void r4u_props_0024bd08(R4uObj_0024bd08_value *value, u32 value2);
void r4u_props_0024bd54(R4uObj_0024bd54_object *object);
void r4u_props_0024c3c8(R4uObj_0024c3c8_value *value);
void r4u_props_0024c3e4(R4uObj_0024c3e4_value *value);
void r4u_props_0024c400(R4uObj_0024c400_object *object);
void r4u_props_0024c58c(R4uObj_0024c58c_object *object);
void r4u_props_0024c634(R4uObj_0024c634_value *value, R4uObj_0024c634_value2 *value2, u32 *object3, u32 *object4);
void r4u_props_0024c8e0(R4uObj_0024c8e0_value *value, void *value2);
void r4u_props_0024ca7c(R4uObj_0024ca7c_object *object);
void r4u_props_0024cac0(R4uObj_0024cac0_value *value, u32 value2, u32 value3);
void r4u_props_0024cb8c(R4uObj_0024cb8c_value *value);
void *r4u_props_0024ccb0(void);
void r4u_props_0024cec0(R4uObj_0024cec0_object *object);
void r4u_props_0024cf50(R4uObj_0024cf50_value *value);
void r4u_props_0024cf70(s32 value, s32 value2);
u32 r4u_props_0024cfcc(R4uObj_0024cfcc_object *object);
void r4u_props_0024d02c(R4uObj_0024d02c_object *object);
void r4u_props_0024d59c(R4uObj_0024d59c_object *object);
void r4u_props_0024dccc(s32 value, s32 value2);
void r4u_props_0024df5c(u32 value, R4uObj_0024df5c_value2 *value2, GT_PTR32(R4uObj_0024df5c_object3) *object3);
u32 r4u_props_0024dfd0(R4uObj_0024dfd0_object *object);
void r4u_props_0024e19c(s32 value, s32 value2);
void r4u_props_0024e424(u32 value, R4uObj_0024e424_value2 *value2, GT_PTR32(R4uObj_0024e424_object3) *object3);
u32 r4u_props_0024e494(R4uObj_0024e494_object *object);
void r4u_props_0024e868(s32 value, s32 value2);
u32 r4u_props_0024e8c4(u32 value, u32 *object2);
u32 r4u_props_0024ec1c(R4uObj_0024ec1c_object *object);
u32 r4u_props_0024eec4(u32 *object, u32 value2, s32 value3, R4uObj_0024eec4_object4 *object4);
u32 r4u_props_0024ef9c(u32 *object, u32 value2, s32 value3, R4uObj_0024ef9c_object4 *object4);

#endif
