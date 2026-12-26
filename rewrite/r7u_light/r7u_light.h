/* GT PSP EBOOT (EU UCES01245 v2.00) - Range 7u light helpers. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef GT_R7U_LIGHT_H
#define GT_R7U_LIGHT_H
#include "../include/gt_types.h"

typedef void (*R7uCode)(void);

typedef struct R7uObj_00398c58_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_00398c58_object;

_Static_assert(offsetof(R7uObj_00398c58_object, f_0) == 0x0, "R7uObj_00398c58_object.f_0");
_Static_assert(offsetof(R7uObj_00398c58_object, f_4) == 0x4, "R7uObj_00398c58_object.f_4");
_Static_assert(offsetof(R7uObj_00398c58_object, f_8) == 0x8, "R7uObj_00398c58_object.f_8");

typedef struct R7uObj_00398e3c_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_00398e3c_object;

_Static_assert(offsetof(R7uObj_00398e3c_object, f_0) == 0x0, "R7uObj_00398e3c_object.f_0");
_Static_assert(offsetof(R7uObj_00398e3c_object, f_4) == 0x4, "R7uObj_00398e3c_object.f_4");
_Static_assert(offsetof(R7uObj_00398e3c_object, f_8) == 0x8, "R7uObj_00398e3c_object.f_8");

typedef struct R7uObj_00398e9c_object {
    GT_PTR32(void) f_0;
} R7uObj_00398e9c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00398e9c_object, f_0) == 0x0, "R7uObj_00398e9c_object.f_0");
#endif

typedef struct R7uObj_00398eac_object {
    GT_PTR32(void) f_0;
} R7uObj_00398eac_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00398eac_object, f_0) == 0x0, "R7uObj_00398eac_object.f_0");
#endif

typedef struct R7uObj_00398f6c_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_00398f6c_object;

_Static_assert(offsetof(R7uObj_00398f6c_object, f_0) == 0x0, "R7uObj_00398f6c_object.f_0");
_Static_assert(offsetof(R7uObj_00398f6c_object, f_4) == 0x4, "R7uObj_00398f6c_object.f_4");
_Static_assert(offsetof(R7uObj_00398f6c_object, f_8) == 0x8, "R7uObj_00398f6c_object.f_8");

typedef struct R7uObj_00398fc0_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_00398fc0_value2;

_Static_assert(offsetof(R7uObj_00398fc0_value2, f_c) == 0xc, "R7uObj_00398fc0_value2.f_c");

typedef struct R7uObj_00398fc0_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_00398fc0_object;

_Static_assert(offsetof(R7uObj_00398fc0_object, f_0) == 0x0, "R7uObj_00398fc0_object.f_0");
_Static_assert(offsetof(R7uObj_00398fc0_object, f_4) == 0x4, "R7uObj_00398fc0_object.f_4");
_Static_assert(offsetof(R7uObj_00398fc0_object, f_8) == 0x8, "R7uObj_00398fc0_object.f_8");

typedef struct R7uObj_00399000_tmp {
    u8 pad_0[4];
    u32 f_4;
} R7uObj_00399000_tmp;

_Static_assert(offsetof(R7uObj_00399000_tmp, f_4) == 0x4, "R7uObj_00399000_tmp.f_4");

typedef struct R7uObj_00399000_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_00399000_object;

_Static_assert(offsetof(R7uObj_00399000_object, f_0) == 0x0, "R7uObj_00399000_object.f_0");
_Static_assert(offsetof(R7uObj_00399000_object, f_4) == 0x4, "R7uObj_00399000_object.f_4");
_Static_assert(offsetof(R7uObj_00399000_object, f_8) == 0x8, "R7uObj_00399000_object.f_8");

typedef struct R7uObj_00399070_object {
    GT_PTR32(void) f_0;
} R7uObj_00399070_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00399070_object, f_0) == 0x0, "R7uObj_00399070_object.f_0");
#endif

typedef struct R7uObj_00399080_object {
    GT_PTR32(void) f_0;
} R7uObj_00399080_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00399080_object, f_0) == 0x0, "R7uObj_00399080_object.f_0");
#endif

typedef struct R7uObj_0039915c_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039915c_object;

_Static_assert(offsetof(R7uObj_0039915c_object, f_0) == 0x0, "R7uObj_0039915c_object.f_0");
_Static_assert(offsetof(R7uObj_0039915c_object, f_4) == 0x4, "R7uObj_0039915c_object.f_4");
_Static_assert(offsetof(R7uObj_0039915c_object, f_8) == 0x8, "R7uObj_0039915c_object.f_8");

typedef struct R7uObj_003991b0_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_003991b0_value2;

_Static_assert(offsetof(R7uObj_003991b0_value2, f_c) == 0xc, "R7uObj_003991b0_value2.f_c");

typedef struct R7uObj_003991b0_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003991b0_object;

_Static_assert(offsetof(R7uObj_003991b0_object, f_0) == 0x0, "R7uObj_003991b0_object.f_0");
_Static_assert(offsetof(R7uObj_003991b0_object, f_4) == 0x4, "R7uObj_003991b0_object.f_4");
_Static_assert(offsetof(R7uObj_003991b0_object, f_8) == 0x8, "R7uObj_003991b0_object.f_8");

typedef struct R7uObj_003991f0_tmp {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    u8 pad_c[32];
    u32 f_2c;
    u32 f_30;
} R7uObj_003991f0_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003991f0_tmp, f_8) == 0x8, "R7uObj_003991f0_tmp.f_8");
_Static_assert(offsetof(R7uObj_003991f0_tmp, f_2c) == 0x2c, "R7uObj_003991f0_tmp.f_2c");
_Static_assert(offsetof(R7uObj_003991f0_tmp, f_30) == 0x30, "R7uObj_003991f0_tmp.f_30");
#endif

typedef struct R7uObj_0039929c_object {
    GT_PTR32(void) f_0;
} R7uObj_0039929c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039929c_object, f_0) == 0x0, "R7uObj_0039929c_object.f_0");
#endif

typedef struct R7uObj_003992ac_object {
    GT_PTR32(void) f_0;
} R7uObj_003992ac_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003992ac_object, f_0) == 0x0, "R7uObj_003992ac_object.f_0");
#endif

typedef struct R7uObj_00399388_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_00399388_object;

_Static_assert(offsetof(R7uObj_00399388_object, f_0) == 0x0, "R7uObj_00399388_object.f_0");
_Static_assert(offsetof(R7uObj_00399388_object, f_4) == 0x4, "R7uObj_00399388_object.f_4");
_Static_assert(offsetof(R7uObj_00399388_object, f_8) == 0x8, "R7uObj_00399388_object.f_8");

typedef struct R7uObj_003993dc_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_003993dc_value2;

_Static_assert(offsetof(R7uObj_003993dc_value2, f_c) == 0xc, "R7uObj_003993dc_value2.f_c");

typedef struct R7uObj_003993dc_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003993dc_object;

_Static_assert(offsetof(R7uObj_003993dc_object, f_0) == 0x0, "R7uObj_003993dc_object.f_0");
_Static_assert(offsetof(R7uObj_003993dc_object, f_4) == 0x4, "R7uObj_003993dc_object.f_4");
_Static_assert(offsetof(R7uObj_003993dc_object, f_8) == 0x8, "R7uObj_003993dc_object.f_8");

typedef struct R7uObj_0039941c_tmp {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    u8 pad_c[32];
    u32 f_2c;
    u32 f_30;
} R7uObj_0039941c_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039941c_tmp, f_8) == 0x8, "R7uObj_0039941c_tmp.f_8");
_Static_assert(offsetof(R7uObj_0039941c_tmp, f_2c) == 0x2c, "R7uObj_0039941c_tmp.f_2c");
_Static_assert(offsetof(R7uObj_0039941c_tmp, f_30) == 0x30, "R7uObj_0039941c_tmp.f_30");
#endif

typedef struct R7uObj_003994c8_object {
    GT_PTR32(void) f_0;
} R7uObj_003994c8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003994c8_object, f_0) == 0x0, "R7uObj_003994c8_object.f_0");
#endif

typedef struct R7uObj_003994d8_object {
    GT_PTR32(void) f_0;
} R7uObj_003994d8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003994d8_object, f_0) == 0x0, "R7uObj_003994d8_object.f_0");
#endif

typedef struct R7uObj_003995b4_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003995b4_object;

_Static_assert(offsetof(R7uObj_003995b4_object, f_0) == 0x0, "R7uObj_003995b4_object.f_0");
_Static_assert(offsetof(R7uObj_003995b4_object, f_4) == 0x4, "R7uObj_003995b4_object.f_4");
_Static_assert(offsetof(R7uObj_003995b4_object, f_8) == 0x8, "R7uObj_003995b4_object.f_8");

typedef struct R7uObj_00399608_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_00399608_value2;

_Static_assert(offsetof(R7uObj_00399608_value2, f_c) == 0xc, "R7uObj_00399608_value2.f_c");

typedef struct R7uObj_00399608_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_00399608_object;

_Static_assert(offsetof(R7uObj_00399608_object, f_0) == 0x0, "R7uObj_00399608_object.f_0");
_Static_assert(offsetof(R7uObj_00399608_object, f_4) == 0x4, "R7uObj_00399608_object.f_4");
_Static_assert(offsetof(R7uObj_00399608_object, f_8) == 0x8, "R7uObj_00399608_object.f_8");

typedef struct R7uObj_00399648_tmp {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    u8 pad_c[32];
    u32 f_2c;
    u32 f_30;
} R7uObj_00399648_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00399648_tmp, f_8) == 0x8, "R7uObj_00399648_tmp.f_8");
_Static_assert(offsetof(R7uObj_00399648_tmp, f_2c) == 0x2c, "R7uObj_00399648_tmp.f_2c");
_Static_assert(offsetof(R7uObj_00399648_tmp, f_30) == 0x30, "R7uObj_00399648_tmp.f_30");
#endif

typedef struct R7uObj_003996f4_object {
    GT_PTR32(void) f_0;
} R7uObj_003996f4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003996f4_object, f_0) == 0x0, "R7uObj_003996f4_object.f_0");
#endif

typedef struct R7uObj_00399704_object {
    GT_PTR32(void) f_0;
} R7uObj_00399704_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00399704_object, f_0) == 0x0, "R7uObj_00399704_object.f_0");
#endif

typedef struct R7uObj_003997e0_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003997e0_object;

_Static_assert(offsetof(R7uObj_003997e0_object, f_0) == 0x0, "R7uObj_003997e0_object.f_0");
_Static_assert(offsetof(R7uObj_003997e0_object, f_4) == 0x4, "R7uObj_003997e0_object.f_4");
_Static_assert(offsetof(R7uObj_003997e0_object, f_8) == 0x8, "R7uObj_003997e0_object.f_8");

typedef struct R7uObj_00399834_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_00399834_value2;

_Static_assert(offsetof(R7uObj_00399834_value2, f_c) == 0xc, "R7uObj_00399834_value2.f_c");

typedef struct R7uObj_00399834_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_00399834_object;

_Static_assert(offsetof(R7uObj_00399834_object, f_0) == 0x0, "R7uObj_00399834_object.f_0");
_Static_assert(offsetof(R7uObj_00399834_object, f_4) == 0x4, "R7uObj_00399834_object.f_4");
_Static_assert(offsetof(R7uObj_00399834_object, f_8) == 0x8, "R7uObj_00399834_object.f_8");

typedef struct R7uObj_0039988c_tmp {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    u8 pad_c[32];
    u32 f_2c;
    u32 f_30;
} R7uObj_0039988c_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039988c_tmp, f_8) == 0x8, "R7uObj_0039988c_tmp.f_8");
_Static_assert(offsetof(R7uObj_0039988c_tmp, f_2c) == 0x2c, "R7uObj_0039988c_tmp.f_2c");
_Static_assert(offsetof(R7uObj_0039988c_tmp, f_30) == 0x30, "R7uObj_0039988c_tmp.f_30");
#endif

typedef struct R7uObj_00399938_object {
    GT_PTR32(void) f_0;
} R7uObj_00399938_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00399938_object, f_0) == 0x0, "R7uObj_00399938_object.f_0");
#endif

typedef struct R7uObj_00399948_object {
    GT_PTR32(void) f_0;
} R7uObj_00399948_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00399948_object, f_0) == 0x0, "R7uObj_00399948_object.f_0");
#endif

typedef struct R7uObj_00399a24_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_00399a24_object;

_Static_assert(offsetof(R7uObj_00399a24_object, f_0) == 0x0, "R7uObj_00399a24_object.f_0");
_Static_assert(offsetof(R7uObj_00399a24_object, f_4) == 0x4, "R7uObj_00399a24_object.f_4");
_Static_assert(offsetof(R7uObj_00399a24_object, f_8) == 0x8, "R7uObj_00399a24_object.f_8");

typedef struct R7uObj_00399a78_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_00399a78_value2;

_Static_assert(offsetof(R7uObj_00399a78_value2, f_c) == 0xc, "R7uObj_00399a78_value2.f_c");

typedef struct R7uObj_00399a78_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_00399a78_object;

_Static_assert(offsetof(R7uObj_00399a78_object, f_0) == 0x0, "R7uObj_00399a78_object.f_0");
_Static_assert(offsetof(R7uObj_00399a78_object, f_4) == 0x4, "R7uObj_00399a78_object.f_4");
_Static_assert(offsetof(R7uObj_00399a78_object, f_8) == 0x8, "R7uObj_00399a78_object.f_8");

typedef struct R7uObj_00399ab8_tmp {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    u8 pad_c[32];
    u32 f_2c;
    u32 f_30;
} R7uObj_00399ab8_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00399ab8_tmp, f_8) == 0x8, "R7uObj_00399ab8_tmp.f_8");
_Static_assert(offsetof(R7uObj_00399ab8_tmp, f_2c) == 0x2c, "R7uObj_00399ab8_tmp.f_2c");
_Static_assert(offsetof(R7uObj_00399ab8_tmp, f_30) == 0x30, "R7uObj_00399ab8_tmp.f_30");
#endif

typedef struct R7uObj_00399b64_object {
    GT_PTR32(void) f_0;
} R7uObj_00399b64_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00399b64_object, f_0) == 0x0, "R7uObj_00399b64_object.f_0");
#endif

typedef struct R7uObj_00399b74_object {
    GT_PTR32(void) f_0;
} R7uObj_00399b74_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00399b74_object, f_0) == 0x0, "R7uObj_00399b74_object.f_0");
#endif

typedef struct R7uObj_00399c50_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_00399c50_object;

_Static_assert(offsetof(R7uObj_00399c50_object, f_0) == 0x0, "R7uObj_00399c50_object.f_0");
_Static_assert(offsetof(R7uObj_00399c50_object, f_4) == 0x4, "R7uObj_00399c50_object.f_4");
_Static_assert(offsetof(R7uObj_00399c50_object, f_8) == 0x8, "R7uObj_00399c50_object.f_8");

typedef struct R7uObj_00399ca4_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_00399ca4_value2;

_Static_assert(offsetof(R7uObj_00399ca4_value2, f_c) == 0xc, "R7uObj_00399ca4_value2.f_c");

typedef struct R7uObj_00399ca4_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_00399ca4_object;

_Static_assert(offsetof(R7uObj_00399ca4_object, f_0) == 0x0, "R7uObj_00399ca4_object.f_0");
_Static_assert(offsetof(R7uObj_00399ca4_object, f_4) == 0x4, "R7uObj_00399ca4_object.f_4");
_Static_assert(offsetof(R7uObj_00399ca4_object, f_8) == 0x8, "R7uObj_00399ca4_object.f_8");

typedef struct R7uObj_00399ce4_tmp {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    u8 pad_c[32];
    u32 f_2c;
    u32 f_30;
} R7uObj_00399ce4_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00399ce4_tmp, f_8) == 0x8, "R7uObj_00399ce4_tmp.f_8");
_Static_assert(offsetof(R7uObj_00399ce4_tmp, f_2c) == 0x2c, "R7uObj_00399ce4_tmp.f_2c");
_Static_assert(offsetof(R7uObj_00399ce4_tmp, f_30) == 0x30, "R7uObj_00399ce4_tmp.f_30");
#endif

typedef struct R7uObj_00399d90_object {
    GT_PTR32(void) f_0;
} R7uObj_00399d90_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00399d90_object, f_0) == 0x0, "R7uObj_00399d90_object.f_0");
#endif

typedef struct R7uObj_00399da0_object {
    GT_PTR32(void) f_0;
} R7uObj_00399da0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00399da0_object, f_0) == 0x0, "R7uObj_00399da0_object.f_0");
#endif

typedef struct R7uObj_00399e60_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_00399e60_object;

_Static_assert(offsetof(R7uObj_00399e60_object, f_0) == 0x0, "R7uObj_00399e60_object.f_0");
_Static_assert(offsetof(R7uObj_00399e60_object, f_4) == 0x4, "R7uObj_00399e60_object.f_4");
_Static_assert(offsetof(R7uObj_00399e60_object, f_8) == 0x8, "R7uObj_00399e60_object.f_8");

typedef struct R7uObj_00399eb4_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_00399eb4_value2;

_Static_assert(offsetof(R7uObj_00399eb4_value2, f_c) == 0xc, "R7uObj_00399eb4_value2.f_c");

typedef struct R7uObj_00399eb4_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_00399eb4_object;

_Static_assert(offsetof(R7uObj_00399eb4_object, f_0) == 0x0, "R7uObj_00399eb4_object.f_0");
_Static_assert(offsetof(R7uObj_00399eb4_object, f_4) == 0x4, "R7uObj_00399eb4_object.f_4");
_Static_assert(offsetof(R7uObj_00399eb4_object, f_8) == 0x8, "R7uObj_00399eb4_object.f_8");

typedef struct R7uObj_00399ef4_tmp {
    u8 pad_0[4];
    u32 f_4;
} R7uObj_00399ef4_tmp;

_Static_assert(offsetof(R7uObj_00399ef4_tmp, f_4) == 0x4, "R7uObj_00399ef4_tmp.f_4");

typedef struct R7uObj_00399ef4_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_00399ef4_object;

_Static_assert(offsetof(R7uObj_00399ef4_object, f_0) == 0x0, "R7uObj_00399ef4_object.f_0");
_Static_assert(offsetof(R7uObj_00399ef4_object, f_4) == 0x4, "R7uObj_00399ef4_object.f_4");
_Static_assert(offsetof(R7uObj_00399ef4_object, f_8) == 0x8, "R7uObj_00399ef4_object.f_8");

typedef struct R7uObj_0039a1e8_object {
    GT_PTR32(void) f_0;
} R7uObj_0039a1e8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039a1e8_object, f_0) == 0x0, "R7uObj_0039a1e8_object.f_0");
#endif

typedef struct R7uObj_0039a1f8_object {
    GT_PTR32(void) f_0;
} R7uObj_0039a1f8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039a1f8_object, f_0) == 0x0, "R7uObj_0039a1f8_object.f_0");
#endif

typedef struct R7uObj_0039a2d4_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039a2d4_object;

_Static_assert(offsetof(R7uObj_0039a2d4_object, f_0) == 0x0, "R7uObj_0039a2d4_object.f_0");
_Static_assert(offsetof(R7uObj_0039a2d4_object, f_4) == 0x4, "R7uObj_0039a2d4_object.f_4");
_Static_assert(offsetof(R7uObj_0039a2d4_object, f_8) == 0x8, "R7uObj_0039a2d4_object.f_8");

typedef struct R7uObj_0039a328_tmp {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    u8 pad_c[32];
    u32 f_2c;
    u32 f_30;
} R7uObj_0039a328_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039a328_tmp, f_8) == 0x8, "R7uObj_0039a328_tmp.f_8");
_Static_assert(offsetof(R7uObj_0039a328_tmp, f_2c) == 0x2c, "R7uObj_0039a328_tmp.f_2c");
_Static_assert(offsetof(R7uObj_0039a328_tmp, f_30) == 0x30, "R7uObj_0039a328_tmp.f_30");
#endif

typedef struct R7uObj_0039a3b8_tmp {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    u8 pad_c[32];
    u32 f_2c;
    u32 f_30;
} R7uObj_0039a3b8_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039a3b8_tmp, f_8) == 0x8, "R7uObj_0039a3b8_tmp.f_8");
_Static_assert(offsetof(R7uObj_0039a3b8_tmp, f_2c) == 0x2c, "R7uObj_0039a3b8_tmp.f_2c");
_Static_assert(offsetof(R7uObj_0039a3b8_tmp, f_30) == 0x30, "R7uObj_0039a3b8_tmp.f_30");
#endif

typedef struct R7uObj_0039a45c_object {
    GT_PTR32(void) f_0;
} R7uObj_0039a45c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039a45c_object, f_0) == 0x0, "R7uObj_0039a45c_object.f_0");
#endif

typedef struct R7uObj_0039a46c_object {
    GT_PTR32(void) f_0;
} R7uObj_0039a46c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039a46c_object, f_0) == 0x0, "R7uObj_0039a46c_object.f_0");
#endif

typedef struct R7uObj_0039a548_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039a548_object;

_Static_assert(offsetof(R7uObj_0039a548_object, f_0) == 0x0, "R7uObj_0039a548_object.f_0");
_Static_assert(offsetof(R7uObj_0039a548_object, f_4) == 0x4, "R7uObj_0039a548_object.f_4");
_Static_assert(offsetof(R7uObj_0039a548_object, f_8) == 0x8, "R7uObj_0039a548_object.f_8");

typedef struct R7uObj_0039a59c_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_0039a59c_value2;

_Static_assert(offsetof(R7uObj_0039a59c_value2, f_c) == 0xc, "R7uObj_0039a59c_value2.f_c");

typedef struct R7uObj_0039a59c_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039a59c_object;

_Static_assert(offsetof(R7uObj_0039a59c_object, f_0) == 0x0, "R7uObj_0039a59c_object.f_0");
_Static_assert(offsetof(R7uObj_0039a59c_object, f_4) == 0x4, "R7uObj_0039a59c_object.f_4");
_Static_assert(offsetof(R7uObj_0039a59c_object, f_8) == 0x8, "R7uObj_0039a59c_object.f_8");

typedef struct R7uObj_0039a5dc_tmp {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    u8 pad_c[32];
    u32 f_2c;
    u32 f_30;
} R7uObj_0039a5dc_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039a5dc_tmp, f_8) == 0x8, "R7uObj_0039a5dc_tmp.f_8");
_Static_assert(offsetof(R7uObj_0039a5dc_tmp, f_2c) == 0x2c, "R7uObj_0039a5dc_tmp.f_2c");
_Static_assert(offsetof(R7uObj_0039a5dc_tmp, f_30) == 0x30, "R7uObj_0039a5dc_tmp.f_30");
#endif

typedef struct R7uObj_0039a688_object {
    GT_PTR32(void) f_0;
} R7uObj_0039a688_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039a688_object, f_0) == 0x0, "R7uObj_0039a688_object.f_0");
#endif

typedef struct R7uObj_0039a698_object {
    GT_PTR32(void) f_0;
} R7uObj_0039a698_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039a698_object, f_0) == 0x0, "R7uObj_0039a698_object.f_0");
#endif

typedef struct R7uObj_0039a774_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039a774_object;

_Static_assert(offsetof(R7uObj_0039a774_object, f_0) == 0x0, "R7uObj_0039a774_object.f_0");
_Static_assert(offsetof(R7uObj_0039a774_object, f_4) == 0x4, "R7uObj_0039a774_object.f_4");
_Static_assert(offsetof(R7uObj_0039a774_object, f_8) == 0x8, "R7uObj_0039a774_object.f_8");

typedef struct R7uObj_0039a7c8_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_0039a7c8_value2;

_Static_assert(offsetof(R7uObj_0039a7c8_value2, f_c) == 0xc, "R7uObj_0039a7c8_value2.f_c");

typedef struct R7uObj_0039a7c8_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039a7c8_object;

_Static_assert(offsetof(R7uObj_0039a7c8_object, f_0) == 0x0, "R7uObj_0039a7c8_object.f_0");
_Static_assert(offsetof(R7uObj_0039a7c8_object, f_4) == 0x4, "R7uObj_0039a7c8_object.f_4");
_Static_assert(offsetof(R7uObj_0039a7c8_object, f_8) == 0x8, "R7uObj_0039a7c8_object.f_8");

typedef struct R7uObj_0039a808_tmp {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    u8 pad_c[32];
    u32 f_2c;
    u32 f_30;
} R7uObj_0039a808_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039a808_tmp, f_8) == 0x8, "R7uObj_0039a808_tmp.f_8");
_Static_assert(offsetof(R7uObj_0039a808_tmp, f_2c) == 0x2c, "R7uObj_0039a808_tmp.f_2c");
_Static_assert(offsetof(R7uObj_0039a808_tmp, f_30) == 0x30, "R7uObj_0039a808_tmp.f_30");
#endif

typedef struct R7uObj_0039a8b4_object {
    GT_PTR32(void) f_0;
} R7uObj_0039a8b4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039a8b4_object, f_0) == 0x0, "R7uObj_0039a8b4_object.f_0");
#endif

typedef struct R7uObj_0039a8c4_object {
    GT_PTR32(void) f_0;
} R7uObj_0039a8c4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039a8c4_object, f_0) == 0x0, "R7uObj_0039a8c4_object.f_0");
#endif

typedef struct R7uObj_0039a984_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039a984_object;

_Static_assert(offsetof(R7uObj_0039a984_object, f_0) == 0x0, "R7uObj_0039a984_object.f_0");
_Static_assert(offsetof(R7uObj_0039a984_object, f_4) == 0x4, "R7uObj_0039a984_object.f_4");
_Static_assert(offsetof(R7uObj_0039a984_object, f_8) == 0x8, "R7uObj_0039a984_object.f_8");

typedef struct R7uObj_0039a9d8_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_0039a9d8_value2;

_Static_assert(offsetof(R7uObj_0039a9d8_value2, f_c) == 0xc, "R7uObj_0039a9d8_value2.f_c");

typedef struct R7uObj_0039a9d8_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039a9d8_object;

_Static_assert(offsetof(R7uObj_0039a9d8_object, f_0) == 0x0, "R7uObj_0039a9d8_object.f_0");
_Static_assert(offsetof(R7uObj_0039a9d8_object, f_4) == 0x4, "R7uObj_0039a9d8_object.f_4");
_Static_assert(offsetof(R7uObj_0039a9d8_object, f_8) == 0x8, "R7uObj_0039a9d8_object.f_8");

typedef struct R7uObj_0039aa18_tmp {
    u8 pad_0[4];
    u32 f_4;
} R7uObj_0039aa18_tmp;

_Static_assert(offsetof(R7uObj_0039aa18_tmp, f_4) == 0x4, "R7uObj_0039aa18_tmp.f_4");

typedef struct R7uObj_0039aa18_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039aa18_object;

_Static_assert(offsetof(R7uObj_0039aa18_object, f_0) == 0x0, "R7uObj_0039aa18_object.f_0");
_Static_assert(offsetof(R7uObj_0039aa18_object, f_4) == 0x4, "R7uObj_0039aa18_object.f_4");
_Static_assert(offsetof(R7uObj_0039aa18_object, f_8) == 0x8, "R7uObj_0039aa18_object.f_8");

typedef struct R7uObj_0039aa88_object {
    GT_PTR32(void) f_0;
} R7uObj_0039aa88_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039aa88_object, f_0) == 0x0, "R7uObj_0039aa88_object.f_0");
#endif

typedef struct R7uObj_0039aa98_object {
    GT_PTR32(void) f_0;
} R7uObj_0039aa98_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039aa98_object, f_0) == 0x0, "R7uObj_0039aa98_object.f_0");
#endif

typedef struct R7uObj_0039af34_object {
    GT_PTR32(void) f_0;
} R7uObj_0039af34_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039af34_object, f_0) == 0x0, "R7uObj_0039af34_object.f_0");
#endif

typedef struct R7uObj_0039af44_object {
    GT_PTR32(void) f_0;
} R7uObj_0039af44_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039af44_object, f_0) == 0x0, "R7uObj_0039af44_object.f_0");
#endif

typedef struct R7uObj_0039afc8_object {
    GT_PTR32(void) f_0;
} R7uObj_0039afc8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039afc8_object, f_0) == 0x0, "R7uObj_0039afc8_object.f_0");
#endif

typedef struct R7uObj_0039afd8_object {
    GT_PTR32(void) f_0;
} R7uObj_0039afd8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039afd8_object, f_0) == 0x0, "R7uObj_0039afd8_object.f_0");
#endif

typedef struct R7uObj_0039b074_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b074_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b074_object, f_0) == 0x0, "R7uObj_0039b074_object.f_0");
#endif

typedef struct R7uObj_0039b084_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b084_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b084_object, f_0) == 0x0, "R7uObj_0039b084_object.f_0");
#endif

typedef struct R7uObj_0039b118_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b118_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b118_object, f_0) == 0x0, "R7uObj_0039b118_object.f_0");
#endif

typedef struct R7uObj_0039b128_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b128_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b128_object, f_0) == 0x0, "R7uObj_0039b128_object.f_0");
#endif

typedef struct R7uObj_0039b1c4_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b1c4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b1c4_object, f_0) == 0x0, "R7uObj_0039b1c4_object.f_0");
#endif

typedef struct R7uObj_0039b1d4_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b1d4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b1d4_object, f_0) == 0x0, "R7uObj_0039b1d4_object.f_0");
#endif

typedef struct R7uObj_0039b28c_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b28c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b28c_object, f_0) == 0x0, "R7uObj_0039b28c_object.f_0");
#endif

typedef struct R7uObj_0039b29c_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b29c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b29c_object, f_0) == 0x0, "R7uObj_0039b29c_object.f_0");
#endif

typedef struct R7uObj_0039b350_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b350_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b350_object, f_0) == 0x0, "R7uObj_0039b350_object.f_0");
#endif

typedef struct R7uObj_0039b360_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b360_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b360_object, f_0) == 0x0, "R7uObj_0039b360_object.f_0");
#endif

typedef struct R7uObj_0039b414_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b414_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b414_object, f_0) == 0x0, "R7uObj_0039b414_object.f_0");
#endif

typedef struct R7uObj_0039b424_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b424_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b424_object, f_0) == 0x0, "R7uObj_0039b424_object.f_0");
#endif

typedef struct R7uObj_0039b4a8_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b4a8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b4a8_object, f_0) == 0x0, "R7uObj_0039b4a8_object.f_0");
#endif

typedef struct R7uObj_0039b4b8_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b4b8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b4b8_object, f_0) == 0x0, "R7uObj_0039b4b8_object.f_0");
#endif

typedef struct R7uObj_0039b580_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b580_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b580_object, f_0) == 0x0, "R7uObj_0039b580_object.f_0");
#endif

typedef struct R7uObj_0039b590_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b590_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b590_object, f_0) == 0x0, "R7uObj_0039b590_object.f_0");
#endif

typedef struct R7uObj_0039b614_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b614_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b614_object, f_0) == 0x0, "R7uObj_0039b614_object.f_0");
#endif

typedef struct R7uObj_0039b624_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b624_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b624_object, f_0) == 0x0, "R7uObj_0039b624_object.f_0");
#endif

typedef struct R7uObj_0039b6a8_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b6a8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b6a8_object, f_0) == 0x0, "R7uObj_0039b6a8_object.f_0");
#endif

typedef struct R7uObj_0039b6b8_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b6b8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b6b8_object, f_0) == 0x0, "R7uObj_0039b6b8_object.f_0");
#endif

typedef struct R7uObj_0039b73c_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b73c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b73c_object, f_0) == 0x0, "R7uObj_0039b73c_object.f_0");
#endif

typedef struct R7uObj_0039b74c_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b74c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b74c_object, f_0) == 0x0, "R7uObj_0039b74c_object.f_0");
#endif

typedef struct R7uObj_0039b75c_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b75c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b75c_object, f_0) == 0x0, "R7uObj_0039b75c_object.f_0");
#endif

typedef struct R7uObj_0039b76c_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b76c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b76c_object, f_0) == 0x0, "R7uObj_0039b76c_object.f_0");
#endif

typedef struct R7uObj_0039b77c_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b77c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b77c_object, f_0) == 0x0, "R7uObj_0039b77c_object.f_0");
#endif

typedef struct R7uObj_0039b78c_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b78c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b78c_object, f_0) == 0x0, "R7uObj_0039b78c_object.f_0");
#endif

typedef struct R7uObj_0039b79c_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b79c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b79c_object, f_0) == 0x0, "R7uObj_0039b79c_object.f_0");
#endif

typedef struct R7uObj_0039b7ac_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b7ac_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b7ac_object, f_0) == 0x0, "R7uObj_0039b7ac_object.f_0");
#endif

typedef struct R7uObj_0039b7bc_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b7bc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b7bc_object, f_0) == 0x0, "R7uObj_0039b7bc_object.f_0");
#endif

typedef struct R7uObj_0039b7cc_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b7cc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b7cc_object, f_0) == 0x0, "R7uObj_0039b7cc_object.f_0");
#endif

typedef struct R7uObj_0039b7dc_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b7dc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b7dc_object, f_0) == 0x0, "R7uObj_0039b7dc_object.f_0");
#endif

typedef struct R7uObj_0039b7ec_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b7ec_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b7ec_object, f_0) == 0x0, "R7uObj_0039b7ec_object.f_0");
#endif

typedef struct R7uObj_0039b7fc_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b7fc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b7fc_object, f_0) == 0x0, "R7uObj_0039b7fc_object.f_0");
#endif

typedef struct R7uObj_0039b80c_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b80c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b80c_object, f_0) == 0x0, "R7uObj_0039b80c_object.f_0");
#endif

typedef struct R7uObj_0039b81c_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b81c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b81c_object, f_0) == 0x0, "R7uObj_0039b81c_object.f_0");
#endif

typedef struct R7uObj_0039b82c_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b82c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b82c_object, f_0) == 0x0, "R7uObj_0039b82c_object.f_0");
#endif

typedef struct R7uObj_0039b83c_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b83c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b83c_object, f_0) == 0x0, "R7uObj_0039b83c_object.f_0");
#endif

typedef struct R7uObj_0039b84c_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b84c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b84c_object, f_0) == 0x0, "R7uObj_0039b84c_object.f_0");
#endif

typedef struct R7uObj_0039b85c_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b85c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b85c_object, f_0) == 0x0, "R7uObj_0039b85c_object.f_0");
#endif

typedef struct R7uObj_0039b86c_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b86c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b86c_object, f_0) == 0x0, "R7uObj_0039b86c_object.f_0");
#endif

typedef struct R7uObj_0039b87c_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b87c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b87c_object, f_0) == 0x0, "R7uObj_0039b87c_object.f_0");
#endif

typedef struct R7uObj_0039b88c_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b88c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b88c_object, f_0) == 0x0, "R7uObj_0039b88c_object.f_0");
#endif

typedef struct R7uObj_0039b89c_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b89c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b89c_object, f_0) == 0x0, "R7uObj_0039b89c_object.f_0");
#endif

typedef struct R7uObj_0039b8ac_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b8ac_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b8ac_object, f_0) == 0x0, "R7uObj_0039b8ac_object.f_0");
#endif

typedef struct R7uObj_0039b8bc_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b8bc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b8bc_object, f_0) == 0x0, "R7uObj_0039b8bc_object.f_0");
#endif

typedef struct R7uObj_0039b8cc_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b8cc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b8cc_object, f_0) == 0x0, "R7uObj_0039b8cc_object.f_0");
#endif

typedef struct R7uObj_0039b8dc_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b8dc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b8dc_object, f_0) == 0x0, "R7uObj_0039b8dc_object.f_0");
#endif

typedef struct R7uObj_0039b8ec_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b8ec_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b8ec_object, f_0) == 0x0, "R7uObj_0039b8ec_object.f_0");
#endif

typedef struct R7uObj_0039b8fc_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b8fc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b8fc_object, f_0) == 0x0, "R7uObj_0039b8fc_object.f_0");
#endif

typedef struct R7uObj_0039b90c_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b90c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b90c_object, f_0) == 0x0, "R7uObj_0039b90c_object.f_0");
#endif

typedef struct R7uObj_0039b91c_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_0039b91c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b91c_object, f_0) == 0x0, "R7uObj_0039b91c_object.f_0");
_Static_assert(offsetof(R7uObj_0039b91c_object, f_4) == 0x4, "R7uObj_0039b91c_object.f_4");
_Static_assert(offsetof(R7uObj_0039b91c_object, f_8) == 0x8, "R7uObj_0039b91c_object.f_8");
_Static_assert(offsetof(R7uObj_0039b91c_object, f_c) == 0xc, "R7uObj_0039b91c_object.f_c");
#endif

typedef struct R7uObj_0039b9ec_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b9ec_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b9ec_object, f_0) == 0x0, "R7uObj_0039b9ec_object.f_0");
#endif

typedef struct R7uObj_0039b9fc_object {
    GT_PTR32(void) f_0;
} R7uObj_0039b9fc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b9fc_object, f_0) == 0x0, "R7uObj_0039b9fc_object.f_0");
#endif

typedef struct R7uObj_0039ba0c_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_0039ba0c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039ba0c_object, f_0) == 0x0, "R7uObj_0039ba0c_object.f_0");
_Static_assert(offsetof(R7uObj_0039ba0c_object, f_4) == 0x4, "R7uObj_0039ba0c_object.f_4");
_Static_assert(offsetof(R7uObj_0039ba0c_object, f_8) == 0x8, "R7uObj_0039ba0c_object.f_8");
_Static_assert(offsetof(R7uObj_0039ba0c_object, f_c) == 0xc, "R7uObj_0039ba0c_object.f_c");
#endif

typedef struct R7uObj_0039badc_object {
    GT_PTR32(void) f_0;
} R7uObj_0039badc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039badc_object, f_0) == 0x0, "R7uObj_0039badc_object.f_0");
#endif

typedef struct R7uObj_0039baec_object {
    GT_PTR32(void) f_0;
} R7uObj_0039baec_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039baec_object, f_0) == 0x0, "R7uObj_0039baec_object.f_0");
#endif

typedef struct R7uObj_0039bafc_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_0039bafc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039bafc_object, f_0) == 0x0, "R7uObj_0039bafc_object.f_0");
_Static_assert(offsetof(R7uObj_0039bafc_object, f_4) == 0x4, "R7uObj_0039bafc_object.f_4");
_Static_assert(offsetof(R7uObj_0039bafc_object, f_8) == 0x8, "R7uObj_0039bafc_object.f_8");
_Static_assert(offsetof(R7uObj_0039bafc_object, f_c) == 0xc, "R7uObj_0039bafc_object.f_c");
#endif

typedef struct R7uObj_0039bbcc_object {
    GT_PTR32(void) f_0;
} R7uObj_0039bbcc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039bbcc_object, f_0) == 0x0, "R7uObj_0039bbcc_object.f_0");
#endif

typedef struct R7uObj_0039bbdc_object {
    GT_PTR32(void) f_0;
} R7uObj_0039bbdc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039bbdc_object, f_0) == 0x0, "R7uObj_0039bbdc_object.f_0");
#endif

typedef struct R7uObj_0039bbec_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_0039bbec_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039bbec_object, f_0) == 0x0, "R7uObj_0039bbec_object.f_0");
_Static_assert(offsetof(R7uObj_0039bbec_object, f_4) == 0x4, "R7uObj_0039bbec_object.f_4");
_Static_assert(offsetof(R7uObj_0039bbec_object, f_8) == 0x8, "R7uObj_0039bbec_object.f_8");
_Static_assert(offsetof(R7uObj_0039bbec_object, f_c) == 0xc, "R7uObj_0039bbec_object.f_c");
#endif

typedef struct R7uObj_0039bde0_object {
    GT_PTR32(void) f_0;
} R7uObj_0039bde0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039bde0_object, f_0) == 0x0, "R7uObj_0039bde0_object.f_0");
#endif

typedef struct R7uObj_0039bdf0_object {
    GT_PTR32(void) f_0;
} R7uObj_0039bdf0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039bdf0_object, f_0) == 0x0, "R7uObj_0039bdf0_object.f_0");
#endif

typedef struct R7uObj_0039be00_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_0039be00_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039be00_object, f_0) == 0x0, "R7uObj_0039be00_object.f_0");
_Static_assert(offsetof(R7uObj_0039be00_object, f_4) == 0x4, "R7uObj_0039be00_object.f_4");
_Static_assert(offsetof(R7uObj_0039be00_object, f_8) == 0x8, "R7uObj_0039be00_object.f_8");
_Static_assert(offsetof(R7uObj_0039be00_object, f_c) == 0xc, "R7uObj_0039be00_object.f_c");
#endif

typedef struct R7uObj_0039bee4_tmp {
    u8 pad_0[16];
    u32 f_10;
} R7uObj_0039bee4_tmp;

_Static_assert(offsetof(R7uObj_0039bee4_tmp, f_10) == 0x10, "R7uObj_0039bee4_tmp.f_10");

typedef struct R7uObj_0039bee4_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039bee4_object;

_Static_assert(offsetof(R7uObj_0039bee4_object, f_0) == 0x0, "R7uObj_0039bee4_object.f_0");
_Static_assert(offsetof(R7uObj_0039bee4_object, f_4) == 0x4, "R7uObj_0039bee4_object.f_4");
_Static_assert(offsetof(R7uObj_0039bee4_object, f_8) == 0x8, "R7uObj_0039bee4_object.f_8");

typedef struct R7uObj_0039bf4c_object {
    GT_PTR32(void) f_0;
} R7uObj_0039bf4c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039bf4c_object, f_0) == 0x0, "R7uObj_0039bf4c_object.f_0");
#endif

typedef struct R7uObj_0039bf5c_object {
    GT_PTR32(void) f_0;
} R7uObj_0039bf5c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039bf5c_object, f_0) == 0x0, "R7uObj_0039bf5c_object.f_0");
#endif

typedef struct R7uObj_0039bf6c_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_0039bf6c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039bf6c_object, f_0) == 0x0, "R7uObj_0039bf6c_object.f_0");
_Static_assert(offsetof(R7uObj_0039bf6c_object, f_4) == 0x4, "R7uObj_0039bf6c_object.f_4");
_Static_assert(offsetof(R7uObj_0039bf6c_object, f_8) == 0x8, "R7uObj_0039bf6c_object.f_8");
_Static_assert(offsetof(R7uObj_0039bf6c_object, f_c) == 0xc, "R7uObj_0039bf6c_object.f_c");
#endif

typedef struct R7uObj_0039bfb0_object {
    GT_PTR32(void) f_0;
} R7uObj_0039bfb0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039bfb0_object, f_0) == 0x0, "R7uObj_0039bfb0_object.f_0");
#endif

typedef struct R7uObj_0039bfc0_object {
    GT_PTR32(void) f_0;
} R7uObj_0039bfc0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039bfc0_object, f_0) == 0x0, "R7uObj_0039bfc0_object.f_0");
#endif

typedef struct R7uObj_0039bfd0_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_0039bfd0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039bfd0_object, f_0) == 0x0, "R7uObj_0039bfd0_object.f_0");
_Static_assert(offsetof(R7uObj_0039bfd0_object, f_4) == 0x4, "R7uObj_0039bfd0_object.f_4");
_Static_assert(offsetof(R7uObj_0039bfd0_object, f_8) == 0x8, "R7uObj_0039bfd0_object.f_8");
_Static_assert(offsetof(R7uObj_0039bfd0_object, f_c) == 0xc, "R7uObj_0039bfd0_object.f_c");
#endif

typedef struct R7uObj_0039c014_object {
    GT_PTR32(void) f_0;
} R7uObj_0039c014_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039c014_object, f_0) == 0x0, "R7uObj_0039c014_object.f_0");
#endif

typedef struct R7uObj_0039c024_object {
    GT_PTR32(void) f_0;
} R7uObj_0039c024_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039c024_object, f_0) == 0x0, "R7uObj_0039c024_object.f_0");
#endif

typedef struct R7uObj_0039c034_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_0039c034_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039c034_object, f_0) == 0x0, "R7uObj_0039c034_object.f_0");
_Static_assert(offsetof(R7uObj_0039c034_object, f_4) == 0x4, "R7uObj_0039c034_object.f_4");
_Static_assert(offsetof(R7uObj_0039c034_object, f_8) == 0x8, "R7uObj_0039c034_object.f_8");
_Static_assert(offsetof(R7uObj_0039c034_object, f_c) == 0xc, "R7uObj_0039c034_object.f_c");
#endif

typedef struct R7uObj_0039c078_object {
    GT_PTR32(void) f_0;
} R7uObj_0039c078_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039c078_object, f_0) == 0x0, "R7uObj_0039c078_object.f_0");
#endif

typedef struct R7uObj_0039c088_object {
    GT_PTR32(void) f_0;
} R7uObj_0039c088_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039c088_object, f_0) == 0x0, "R7uObj_0039c088_object.f_0");
#endif

typedef struct R7uObj_0039c098_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_0039c098_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039c098_object, f_0) == 0x0, "R7uObj_0039c098_object.f_0");
_Static_assert(offsetof(R7uObj_0039c098_object, f_4) == 0x4, "R7uObj_0039c098_object.f_4");
_Static_assert(offsetof(R7uObj_0039c098_object, f_8) == 0x8, "R7uObj_0039c098_object.f_8");
_Static_assert(offsetof(R7uObj_0039c098_object, f_c) == 0xc, "R7uObj_0039c098_object.f_c");
#endif

typedef struct R7uObj_0039c0dc_object {
    GT_PTR32(void) f_0;
} R7uObj_0039c0dc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039c0dc_object, f_0) == 0x0, "R7uObj_0039c0dc_object.f_0");
#endif

typedef struct R7uObj_0039c0ec_object {
    GT_PTR32(void) f_0;
} R7uObj_0039c0ec_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039c0ec_object, f_0) == 0x0, "R7uObj_0039c0ec_object.f_0");
#endif

typedef struct R7uObj_0039c0fc_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_0039c0fc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039c0fc_object, f_0) == 0x0, "R7uObj_0039c0fc_object.f_0");
_Static_assert(offsetof(R7uObj_0039c0fc_object, f_4) == 0x4, "R7uObj_0039c0fc_object.f_4");
_Static_assert(offsetof(R7uObj_0039c0fc_object, f_8) == 0x8, "R7uObj_0039c0fc_object.f_8");
_Static_assert(offsetof(R7uObj_0039c0fc_object, f_c) == 0xc, "R7uObj_0039c0fc_object.f_c");
#endif

typedef struct R7uObj_0039c1cc_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_0039c1cc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039c1cc_object, f_0) == 0x0, "R7uObj_0039c1cc_object.f_0");
_Static_assert(offsetof(R7uObj_0039c1cc_object, f_4) == 0x4, "R7uObj_0039c1cc_object.f_4");
_Static_assert(offsetof(R7uObj_0039c1cc_object, f_8) == 0x8, "R7uObj_0039c1cc_object.f_8");
_Static_assert(offsetof(R7uObj_0039c1cc_object, f_c) == 0xc, "R7uObj_0039c1cc_object.f_c");
#endif

typedef struct R7uObj_0039c29c_tmp {
    u8 pad_0[4];
    u32 f_4;
} R7uObj_0039c29c_tmp;

_Static_assert(offsetof(R7uObj_0039c29c_tmp, f_4) == 0x4, "R7uObj_0039c29c_tmp.f_4");

typedef struct R7uObj_0039c29c_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039c29c_object;

_Static_assert(offsetof(R7uObj_0039c29c_object, f_0) == 0x0, "R7uObj_0039c29c_object.f_0");
_Static_assert(offsetof(R7uObj_0039c29c_object, f_4) == 0x4, "R7uObj_0039c29c_object.f_4");
_Static_assert(offsetof(R7uObj_0039c29c_object, f_8) == 0x8, "R7uObj_0039c29c_object.f_8");

typedef struct R7uObj_0039c304_tmp {
    u8 pad_0[4];
    u32 f_4;
} R7uObj_0039c304_tmp;

_Static_assert(offsetof(R7uObj_0039c304_tmp, f_4) == 0x4, "R7uObj_0039c304_tmp.f_4");

typedef struct R7uObj_0039c304_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039c304_object;

_Static_assert(offsetof(R7uObj_0039c304_object, f_0) == 0x0, "R7uObj_0039c304_object.f_0");
_Static_assert(offsetof(R7uObj_0039c304_object, f_4) == 0x4, "R7uObj_0039c304_object.f_4");
_Static_assert(offsetof(R7uObj_0039c304_object, f_8) == 0x8, "R7uObj_0039c304_object.f_8");

typedef struct R7uObj_0039c374_object {
    GT_PTR32(void) f_0;
} R7uObj_0039c374_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039c374_object, f_0) == 0x0, "R7uObj_0039c374_object.f_0");
#endif

typedef struct R7uObj_0039c384_object {
    GT_PTR32(void) f_0;
} R7uObj_0039c384_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039c384_object, f_0) == 0x0, "R7uObj_0039c384_object.f_0");
#endif

typedef struct R7uObj_0039c494_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039c494_object;

_Static_assert(offsetof(R7uObj_0039c494_object, f_0) == 0x0, "R7uObj_0039c494_object.f_0");
_Static_assert(offsetof(R7uObj_0039c494_object, f_4) == 0x4, "R7uObj_0039c494_object.f_4");
_Static_assert(offsetof(R7uObj_0039c494_object, f_8) == 0x8, "R7uObj_0039c494_object.f_8");

typedef struct R7uObj_0039c5f4_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039c5f4_object;

_Static_assert(offsetof(R7uObj_0039c5f4_object, f_0) == 0x0, "R7uObj_0039c5f4_object.f_0");
_Static_assert(offsetof(R7uObj_0039c5f4_object, f_4) == 0x4, "R7uObj_0039c5f4_object.f_4");
_Static_assert(offsetof(R7uObj_0039c5f4_object, f_8) == 0x8, "R7uObj_0039c5f4_object.f_8");

typedef struct R7uObj_0039c754_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039c754_object;

_Static_assert(offsetof(R7uObj_0039c754_object, f_0) == 0x0, "R7uObj_0039c754_object.f_0");
_Static_assert(offsetof(R7uObj_0039c754_object, f_4) == 0x4, "R7uObj_0039c754_object.f_4");
_Static_assert(offsetof(R7uObj_0039c754_object, f_8) == 0x8, "R7uObj_0039c754_object.f_8");

typedef struct R7uObj_0039c8b4_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039c8b4_object;

_Static_assert(offsetof(R7uObj_0039c8b4_object, f_0) == 0x0, "R7uObj_0039c8b4_object.f_0");
_Static_assert(offsetof(R7uObj_0039c8b4_object, f_4) == 0x4, "R7uObj_0039c8b4_object.f_4");
_Static_assert(offsetof(R7uObj_0039c8b4_object, f_8) == 0x8, "R7uObj_0039c8b4_object.f_8");

typedef struct R7uObj_0039ca14_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039ca14_object;

_Static_assert(offsetof(R7uObj_0039ca14_object, f_0) == 0x0, "R7uObj_0039ca14_object.f_0");
_Static_assert(offsetof(R7uObj_0039ca14_object, f_4) == 0x4, "R7uObj_0039ca14_object.f_4");
_Static_assert(offsetof(R7uObj_0039ca14_object, f_8) == 0x8, "R7uObj_0039ca14_object.f_8");

typedef struct R7uObj_0039cb74_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039cb74_object;

_Static_assert(offsetof(R7uObj_0039cb74_object, f_0) == 0x0, "R7uObj_0039cb74_object.f_0");
_Static_assert(offsetof(R7uObj_0039cb74_object, f_4) == 0x4, "R7uObj_0039cb74_object.f_4");
_Static_assert(offsetof(R7uObj_0039cb74_object, f_8) == 0x8, "R7uObj_0039cb74_object.f_8");

typedef struct R7uObj_0039ccd4_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039ccd4_object;

_Static_assert(offsetof(R7uObj_0039ccd4_object, f_0) == 0x0, "R7uObj_0039ccd4_object.f_0");
_Static_assert(offsetof(R7uObj_0039ccd4_object, f_4) == 0x4, "R7uObj_0039ccd4_object.f_4");
_Static_assert(offsetof(R7uObj_0039ccd4_object, f_8) == 0x8, "R7uObj_0039ccd4_object.f_8");

typedef struct R7uObj_0039cf34_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039cf34_object;

_Static_assert(offsetof(R7uObj_0039cf34_object, f_0) == 0x0, "R7uObj_0039cf34_object.f_0");
_Static_assert(offsetof(R7uObj_0039cf34_object, f_4) == 0x4, "R7uObj_0039cf34_object.f_4");
_Static_assert(offsetof(R7uObj_0039cf34_object, f_8) == 0x8, "R7uObj_0039cf34_object.f_8");

typedef struct R7uObj_0039d094_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039d094_object;

_Static_assert(offsetof(R7uObj_0039d094_object, f_0) == 0x0, "R7uObj_0039d094_object.f_0");
_Static_assert(offsetof(R7uObj_0039d094_object, f_4) == 0x4, "R7uObj_0039d094_object.f_4");
_Static_assert(offsetof(R7uObj_0039d094_object, f_8) == 0x8, "R7uObj_0039d094_object.f_8");

typedef struct R7uObj_0039d1f4_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039d1f4_object;

_Static_assert(offsetof(R7uObj_0039d1f4_object, f_0) == 0x0, "R7uObj_0039d1f4_object.f_0");
_Static_assert(offsetof(R7uObj_0039d1f4_object, f_4) == 0x4, "R7uObj_0039d1f4_object.f_4");
_Static_assert(offsetof(R7uObj_0039d1f4_object, f_8) == 0x8, "R7uObj_0039d1f4_object.f_8");

typedef struct R7uObj_0039d354_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039d354_object;

_Static_assert(offsetof(R7uObj_0039d354_object, f_0) == 0x0, "R7uObj_0039d354_object.f_0");
_Static_assert(offsetof(R7uObj_0039d354_object, f_4) == 0x4, "R7uObj_0039d354_object.f_4");
_Static_assert(offsetof(R7uObj_0039d354_object, f_8) == 0x8, "R7uObj_0039d354_object.f_8");

typedef struct R7uObj_0039d3b4_object {
    GT_PTR32(void) f_0;
} R7uObj_0039d3b4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039d3b4_object, f_0) == 0x0, "R7uObj_0039d3b4_object.f_0");
#endif

typedef struct R7uObj_0039d3c4_object {
    GT_PTR32(void) f_0;
} R7uObj_0039d3c4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039d3c4_object, f_0) == 0x0, "R7uObj_0039d3c4_object.f_0");
#endif

typedef struct R7uObj_0039d3d4_object {
    GT_PTR32(void) f_0;
} R7uObj_0039d3d4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039d3d4_object, f_0) == 0x0, "R7uObj_0039d3d4_object.f_0");
#endif

typedef struct R7uObj_0039d3e4_object {
    GT_PTR32(void) f_0;
} R7uObj_0039d3e4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039d3e4_object, f_0) == 0x0, "R7uObj_0039d3e4_object.f_0");
#endif

typedef struct R7uObj_0039d3f4_object {
    GT_PTR32(void) f_0;
} R7uObj_0039d3f4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039d3f4_object, f_0) == 0x0, "R7uObj_0039d3f4_object.f_0");
#endif

typedef struct R7uObj_0039d404_object {
    GT_PTR32(void) f_0;
} R7uObj_0039d404_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039d404_object, f_0) == 0x0, "R7uObj_0039d404_object.f_0");
#endif

typedef struct R7uObj_0039d414_object {
    GT_PTR32(void) f_0;
} R7uObj_0039d414_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039d414_object, f_0) == 0x0, "R7uObj_0039d414_object.f_0");
#endif

typedef struct R7uObj_0039d424_object {
    GT_PTR32(void) f_0;
} R7uObj_0039d424_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039d424_object, f_0) == 0x0, "R7uObj_0039d424_object.f_0");
#endif

typedef struct R7uObj_0039d434_object {
    GT_PTR32(void) f_0;
} R7uObj_0039d434_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039d434_object, f_0) == 0x0, "R7uObj_0039d434_object.f_0");
#endif

typedef struct R7uObj_0039d444_object {
    GT_PTR32(void) f_0;
} R7uObj_0039d444_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039d444_object, f_0) == 0x0, "R7uObj_0039d444_object.f_0");
#endif

typedef struct R7uObj_0039d454_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_0039d454_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039d454_object, f_0) == 0x0, "R7uObj_0039d454_object.f_0");
_Static_assert(offsetof(R7uObj_0039d454_object, f_4) == 0x4, "R7uObj_0039d454_object.f_4");
_Static_assert(offsetof(R7uObj_0039d454_object, f_8) == 0x8, "R7uObj_0039d454_object.f_8");
_Static_assert(offsetof(R7uObj_0039d454_object, f_c) == 0xc, "R7uObj_0039d454_object.f_c");
#endif

typedef struct R7uObj_0039d524_object {
    GT_PTR32(void) f_0;
} R7uObj_0039d524_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039d524_object, f_0) == 0x0, "R7uObj_0039d524_object.f_0");
#endif

typedef struct R7uObj_0039d534_object {
    GT_PTR32(void) f_0;
} R7uObj_0039d534_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039d534_object, f_0) == 0x0, "R7uObj_0039d534_object.f_0");
#endif

typedef struct R7uObj_0039d544_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_0039d544_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039d544_object, f_0) == 0x0, "R7uObj_0039d544_object.f_0");
_Static_assert(offsetof(R7uObj_0039d544_object, f_4) == 0x4, "R7uObj_0039d544_object.f_4");
_Static_assert(offsetof(R7uObj_0039d544_object, f_8) == 0x8, "R7uObj_0039d544_object.f_8");
_Static_assert(offsetof(R7uObj_0039d544_object, f_c) == 0xc, "R7uObj_0039d544_object.f_c");
#endif

typedef struct R7uObj_0039d614_object {
    GT_PTR32(void) f_0;
} R7uObj_0039d614_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039d614_object, f_0) == 0x0, "R7uObj_0039d614_object.f_0");
#endif

typedef struct R7uObj_0039d624_object {
    GT_PTR32(void) f_0;
} R7uObj_0039d624_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039d624_object, f_0) == 0x0, "R7uObj_0039d624_object.f_0");
#endif

typedef struct R7uObj_0039d634_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_0039d634_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039d634_object, f_0) == 0x0, "R7uObj_0039d634_object.f_0");
_Static_assert(offsetof(R7uObj_0039d634_object, f_4) == 0x4, "R7uObj_0039d634_object.f_4");
_Static_assert(offsetof(R7uObj_0039d634_object, f_8) == 0x8, "R7uObj_0039d634_object.f_8");
_Static_assert(offsetof(R7uObj_0039d634_object, f_c) == 0xc, "R7uObj_0039d634_object.f_c");
#endif

typedef struct R7uObj_0039d840_object {
    GT_PTR32(void) f_0;
} R7uObj_0039d840_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039d840_object, f_0) == 0x0, "R7uObj_0039d840_object.f_0");
#endif

typedef struct R7uObj_0039d850_object {
    GT_PTR32(void) f_0;
} R7uObj_0039d850_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039d850_object, f_0) == 0x0, "R7uObj_0039d850_object.f_0");
#endif

typedef struct R7uObj_0039d860_object {
    GT_PTR32(void) f_0;
} R7uObj_0039d860_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039d860_object, f_0) == 0x0, "R7uObj_0039d860_object.f_0");
#endif

typedef struct R7uObj_0039d870_object {
    GT_PTR32(void) f_0;
} R7uObj_0039d870_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039d870_object, f_0) == 0x0, "R7uObj_0039d870_object.f_0");
#endif

typedef struct R7uObj_0039d880_object {
    GT_PTR32(void) f_0;
} R7uObj_0039d880_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039d880_object, f_0) == 0x0, "R7uObj_0039d880_object.f_0");
#endif

typedef struct R7uObj_0039d890_object {
    GT_PTR32(void) f_0;
} R7uObj_0039d890_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039d890_object, f_0) == 0x0, "R7uObj_0039d890_object.f_0");
#endif

typedef struct R7uObj_0039d8a0_object {
    GT_PTR32(void) f_0;
} R7uObj_0039d8a0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039d8a0_object, f_0) == 0x0, "R7uObj_0039d8a0_object.f_0");
#endif

typedef struct R7uObj_0039d8b0_object {
    GT_PTR32(void) f_0;
} R7uObj_0039d8b0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039d8b0_object, f_0) == 0x0, "R7uObj_0039d8b0_object.f_0");
#endif

typedef struct R7uObj_0039d8c0_object {
    GT_PTR32(void) f_0;
} R7uObj_0039d8c0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039d8c0_object, f_0) == 0x0, "R7uObj_0039d8c0_object.f_0");
#endif

typedef struct R7uObj_0039d8d0_object {
    GT_PTR32(void) f_0;
} R7uObj_0039d8d0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039d8d0_object, f_0) == 0x0, "R7uObj_0039d8d0_object.f_0");
#endif

typedef struct R7uObj_0039d8e0_object {
    GT_PTR32(void) f_0;
} R7uObj_0039d8e0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039d8e0_object, f_0) == 0x0, "R7uObj_0039d8e0_object.f_0");
#endif

typedef struct R7uObj_0039d8f0_object {
    GT_PTR32(void) f_0;
} R7uObj_0039d8f0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039d8f0_object, f_0) == 0x0, "R7uObj_0039d8f0_object.f_0");
#endif

typedef struct R7uObj_0039d900_object {
    GT_PTR32(void) f_0;
} R7uObj_0039d900_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039d900_object, f_0) == 0x0, "R7uObj_0039d900_object.f_0");
#endif

typedef struct R7uObj_0039d910_object {
    GT_PTR32(void) f_0;
} R7uObj_0039d910_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039d910_object, f_0) == 0x0, "R7uObj_0039d910_object.f_0");
#endif

typedef struct R7uObj_0039d920_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_0039d920_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039d920_object, f_0) == 0x0, "R7uObj_0039d920_object.f_0");
_Static_assert(offsetof(R7uObj_0039d920_object, f_4) == 0x4, "R7uObj_0039d920_object.f_4");
_Static_assert(offsetof(R7uObj_0039d920_object, f_8) == 0x8, "R7uObj_0039d920_object.f_8");
_Static_assert(offsetof(R7uObj_0039d920_object, f_c) == 0xc, "R7uObj_0039d920_object.f_c");
#endif

typedef struct R7uObj_0039d9f0_object {
    GT_PTR32(void) f_0;
} R7uObj_0039d9f0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039d9f0_object, f_0) == 0x0, "R7uObj_0039d9f0_object.f_0");
#endif

typedef struct R7uObj_0039da00_object {
    GT_PTR32(void) f_0;
} R7uObj_0039da00_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039da00_object, f_0) == 0x0, "R7uObj_0039da00_object.f_0");
#endif

typedef struct R7uObj_0039da10_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_0039da10_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039da10_object, f_0) == 0x0, "R7uObj_0039da10_object.f_0");
_Static_assert(offsetof(R7uObj_0039da10_object, f_4) == 0x4, "R7uObj_0039da10_object.f_4");
_Static_assert(offsetof(R7uObj_0039da10_object, f_8) == 0x8, "R7uObj_0039da10_object.f_8");
_Static_assert(offsetof(R7uObj_0039da10_object, f_c) == 0xc, "R7uObj_0039da10_object.f_c");
#endif

typedef struct R7uObj_0039da54_object {
    GT_PTR32(void) f_0;
} R7uObj_0039da54_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039da54_object, f_0) == 0x0, "R7uObj_0039da54_object.f_0");
#endif

typedef struct R7uObj_0039da64_object {
    GT_PTR32(void) f_0;
} R7uObj_0039da64_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039da64_object, f_0) == 0x0, "R7uObj_0039da64_object.f_0");
#endif

typedef struct R7uObj_0039da74_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_0039da74_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039da74_object, f_0) == 0x0, "R7uObj_0039da74_object.f_0");
_Static_assert(offsetof(R7uObj_0039da74_object, f_4) == 0x4, "R7uObj_0039da74_object.f_4");
_Static_assert(offsetof(R7uObj_0039da74_object, f_8) == 0x8, "R7uObj_0039da74_object.f_8");
_Static_assert(offsetof(R7uObj_0039da74_object, f_c) == 0xc, "R7uObj_0039da74_object.f_c");
#endif

typedef struct R7uObj_0039db44_object {
    GT_PTR32(void) f_0;
} R7uObj_0039db44_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039db44_object, f_0) == 0x0, "R7uObj_0039db44_object.f_0");
#endif

typedef struct R7uObj_0039db54_object {
    GT_PTR32(void) f_0;
} R7uObj_0039db54_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039db54_object, f_0) == 0x0, "R7uObj_0039db54_object.f_0");
#endif

typedef struct R7uObj_0039db64_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_0039db64_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039db64_object, f_0) == 0x0, "R7uObj_0039db64_object.f_0");
_Static_assert(offsetof(R7uObj_0039db64_object, f_4) == 0x4, "R7uObj_0039db64_object.f_4");
_Static_assert(offsetof(R7uObj_0039db64_object, f_8) == 0x8, "R7uObj_0039db64_object.f_8");
_Static_assert(offsetof(R7uObj_0039db64_object, f_c) == 0xc, "R7uObj_0039db64_object.f_c");
#endif

typedef struct R7uObj_0039dcc0_object {
    GT_PTR32(void) f_0;
} R7uObj_0039dcc0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039dcc0_object, f_0) == 0x0, "R7uObj_0039dcc0_object.f_0");
#endif

typedef struct R7uObj_0039dcd0_object {
    GT_PTR32(void) f_0;
} R7uObj_0039dcd0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039dcd0_object, f_0) == 0x0, "R7uObj_0039dcd0_object.f_0");
#endif

typedef struct R7uObj_0039dce0_object {
    GT_PTR32(void) f_0;
} R7uObj_0039dce0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039dce0_object, f_0) == 0x0, "R7uObj_0039dce0_object.f_0");
#endif

typedef struct R7uObj_0039dcf0_object {
    GT_PTR32(void) f_0;
} R7uObj_0039dcf0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039dcf0_object, f_0) == 0x0, "R7uObj_0039dcf0_object.f_0");
#endif

typedef struct R7uObj_0039dd00_object {
    GT_PTR32(void) f_0;
} R7uObj_0039dd00_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039dd00_object, f_0) == 0x0, "R7uObj_0039dd00_object.f_0");
#endif

typedef struct R7uObj_0039dd10_object {
    GT_PTR32(void) f_0;
} R7uObj_0039dd10_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039dd10_object, f_0) == 0x0, "R7uObj_0039dd10_object.f_0");
#endif

typedef struct R7uObj_0039dd20_object {
    GT_PTR32(void) f_0;
} R7uObj_0039dd20_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039dd20_object, f_0) == 0x0, "R7uObj_0039dd20_object.f_0");
#endif

typedef struct R7uObj_0039dd30_object {
    GT_PTR32(void) f_0;
} R7uObj_0039dd30_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039dd30_object, f_0) == 0x0, "R7uObj_0039dd30_object.f_0");
#endif

typedef struct R7uObj_0039dd40_object {
    GT_PTR32(void) f_0;
} R7uObj_0039dd40_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039dd40_object, f_0) == 0x0, "R7uObj_0039dd40_object.f_0");
#endif

typedef struct R7uObj_0039dd50_object {
    GT_PTR32(void) f_0;
} R7uObj_0039dd50_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039dd50_object, f_0) == 0x0, "R7uObj_0039dd50_object.f_0");
#endif

typedef struct R7uObj_0039dd60_object {
    GT_PTR32(void) f_0;
} R7uObj_0039dd60_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039dd60_object, f_0) == 0x0, "R7uObj_0039dd60_object.f_0");
#endif

typedef struct R7uObj_0039dd70_object {
    GT_PTR32(void) f_0;
} R7uObj_0039dd70_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039dd70_object, f_0) == 0x0, "R7uObj_0039dd70_object.f_0");
#endif

typedef struct R7uObj_0039dd80_object {
    GT_PTR32(void) f_0;
} R7uObj_0039dd80_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039dd80_object, f_0) == 0x0, "R7uObj_0039dd80_object.f_0");
#endif

typedef struct R7uObj_0039dd90_object {
    GT_PTR32(void) f_0;
} R7uObj_0039dd90_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039dd90_object, f_0) == 0x0, "R7uObj_0039dd90_object.f_0");
#endif

typedef struct R7uObj_0039dda0_object {
    GT_PTR32(void) f_0;
} R7uObj_0039dda0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039dda0_object, f_0) == 0x0, "R7uObj_0039dda0_object.f_0");
#endif

typedef struct R7uObj_0039ddb0_object {
    GT_PTR32(void) f_0;
} R7uObj_0039ddb0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039ddb0_object, f_0) == 0x0, "R7uObj_0039ddb0_object.f_0");
#endif

typedef struct R7uObj_0039ddc0_object {
    GT_PTR32(void) f_0;
} R7uObj_0039ddc0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039ddc0_object, f_0) == 0x0, "R7uObj_0039ddc0_object.f_0");
#endif

typedef struct R7uObj_0039ddd0_object {
    GT_PTR32(void) f_0;
} R7uObj_0039ddd0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039ddd0_object, f_0) == 0x0, "R7uObj_0039ddd0_object.f_0");
#endif

typedef struct R7uObj_0039dde0_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_0039dde0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039dde0_object, f_0) == 0x0, "R7uObj_0039dde0_object.f_0");
_Static_assert(offsetof(R7uObj_0039dde0_object, f_4) == 0x4, "R7uObj_0039dde0_object.f_4");
_Static_assert(offsetof(R7uObj_0039dde0_object, f_8) == 0x8, "R7uObj_0039dde0_object.f_8");
_Static_assert(offsetof(R7uObj_0039dde0_object, f_c) == 0xc, "R7uObj_0039dde0_object.f_c");
#endif

typedef struct R7uObj_0039deb0_object {
    GT_PTR32(void) f_0;
} R7uObj_0039deb0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039deb0_object, f_0) == 0x0, "R7uObj_0039deb0_object.f_0");
#endif

typedef struct R7uObj_0039dec0_object {
    GT_PTR32(void) f_0;
} R7uObj_0039dec0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039dec0_object, f_0) == 0x0, "R7uObj_0039dec0_object.f_0");
#endif

typedef struct R7uObj_0039ded0_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_0039ded0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039ded0_object, f_0) == 0x0, "R7uObj_0039ded0_object.f_0");
_Static_assert(offsetof(R7uObj_0039ded0_object, f_4) == 0x4, "R7uObj_0039ded0_object.f_4");
_Static_assert(offsetof(R7uObj_0039ded0_object, f_8) == 0x8, "R7uObj_0039ded0_object.f_8");
_Static_assert(offsetof(R7uObj_0039ded0_object, f_c) == 0xc, "R7uObj_0039ded0_object.f_c");
#endif

typedef struct R7uObj_0039dfa0_object {
    GT_PTR32(void) f_0;
} R7uObj_0039dfa0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039dfa0_object, f_0) == 0x0, "R7uObj_0039dfa0_object.f_0");
#endif

typedef struct R7uObj_0039dfb0_object {
    GT_PTR32(void) f_0;
} R7uObj_0039dfb0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039dfb0_object, f_0) == 0x0, "R7uObj_0039dfb0_object.f_0");
#endif

typedef struct R7uObj_0039dfc0_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_0039dfc0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039dfc0_object, f_0) == 0x0, "R7uObj_0039dfc0_object.f_0");
_Static_assert(offsetof(R7uObj_0039dfc0_object, f_4) == 0x4, "R7uObj_0039dfc0_object.f_4");
_Static_assert(offsetof(R7uObj_0039dfc0_object, f_8) == 0x8, "R7uObj_0039dfc0_object.f_8");
_Static_assert(offsetof(R7uObj_0039dfc0_object, f_c) == 0xc, "R7uObj_0039dfc0_object.f_c");
#endif

typedef struct R7uObj_0039e090_object {
    GT_PTR32(void) f_0;
} R7uObj_0039e090_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039e090_object, f_0) == 0x0, "R7uObj_0039e090_object.f_0");
#endif

typedef struct R7uObj_0039e0a0_object {
    GT_PTR32(void) f_0;
} R7uObj_0039e0a0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039e0a0_object, f_0) == 0x0, "R7uObj_0039e0a0_object.f_0");
#endif

typedef struct R7uObj_0039e0b0_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_0039e0b0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039e0b0_object, f_0) == 0x0, "R7uObj_0039e0b0_object.f_0");
_Static_assert(offsetof(R7uObj_0039e0b0_object, f_4) == 0x4, "R7uObj_0039e0b0_object.f_4");
_Static_assert(offsetof(R7uObj_0039e0b0_object, f_8) == 0x8, "R7uObj_0039e0b0_object.f_8");
_Static_assert(offsetof(R7uObj_0039e0b0_object, f_c) == 0xc, "R7uObj_0039e0b0_object.f_c");
#endif

typedef struct R7uObj_0039e180_object {
    GT_PTR32(void) f_0;
} R7uObj_0039e180_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039e180_object, f_0) == 0x0, "R7uObj_0039e180_object.f_0");
#endif

typedef struct R7uObj_0039e190_object {
    GT_PTR32(void) f_0;
} R7uObj_0039e190_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039e190_object, f_0) == 0x0, "R7uObj_0039e190_object.f_0");
#endif

typedef struct R7uObj_0039e1a0_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_0039e1a0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039e1a0_object, f_0) == 0x0, "R7uObj_0039e1a0_object.f_0");
_Static_assert(offsetof(R7uObj_0039e1a0_object, f_4) == 0x4, "R7uObj_0039e1a0_object.f_4");
_Static_assert(offsetof(R7uObj_0039e1a0_object, f_8) == 0x8, "R7uObj_0039e1a0_object.f_8");
_Static_assert(offsetof(R7uObj_0039e1a0_object, f_c) == 0xc, "R7uObj_0039e1a0_object.f_c");
#endif

typedef struct R7uObj_0039e270_object {
    GT_PTR32(void) f_0;
} R7uObj_0039e270_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039e270_object, f_0) == 0x0, "R7uObj_0039e270_object.f_0");
#endif

typedef struct R7uObj_0039e280_object {
    GT_PTR32(void) f_0;
} R7uObj_0039e280_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039e280_object, f_0) == 0x0, "R7uObj_0039e280_object.f_0");
#endif

typedef struct R7uObj_0039e290_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_0039e290_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039e290_object, f_0) == 0x0, "R7uObj_0039e290_object.f_0");
_Static_assert(offsetof(R7uObj_0039e290_object, f_4) == 0x4, "R7uObj_0039e290_object.f_4");
_Static_assert(offsetof(R7uObj_0039e290_object, f_8) == 0x8, "R7uObj_0039e290_object.f_8");
_Static_assert(offsetof(R7uObj_0039e290_object, f_c) == 0xc, "R7uObj_0039e290_object.f_c");
#endif

typedef struct R7uObj_0039e4cc_object {
    GT_PTR32(void) f_0;
} R7uObj_0039e4cc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039e4cc_object, f_0) == 0x0, "R7uObj_0039e4cc_object.f_0");
#endif

typedef struct R7uObj_0039e4dc_object {
    GT_PTR32(void) f_0;
} R7uObj_0039e4dc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039e4dc_object, f_0) == 0x0, "R7uObj_0039e4dc_object.f_0");
#endif

typedef struct R7uObj_0039e4ec_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_0039e4ec_value2;

_Static_assert(offsetof(R7uObj_0039e4ec_value2, f_c) == 0xc, "R7uObj_0039e4ec_value2.f_c");

typedef struct R7uObj_0039e4ec_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039e4ec_object;

_Static_assert(offsetof(R7uObj_0039e4ec_object, f_0) == 0x0, "R7uObj_0039e4ec_object.f_0");
_Static_assert(offsetof(R7uObj_0039e4ec_object, f_4) == 0x4, "R7uObj_0039e4ec_object.f_4");
_Static_assert(offsetof(R7uObj_0039e4ec_object, f_8) == 0x8, "R7uObj_0039e4ec_object.f_8");

typedef struct R7uObj_0039e534_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_0039e534_value2;

_Static_assert(offsetof(R7uObj_0039e534_value2, f_c) == 0xc, "R7uObj_0039e534_value2.f_c");

typedef struct R7uObj_0039e534_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039e534_object;

_Static_assert(offsetof(R7uObj_0039e534_object, f_0) == 0x0, "R7uObj_0039e534_object.f_0");
_Static_assert(offsetof(R7uObj_0039e534_object, f_4) == 0x4, "R7uObj_0039e534_object.f_4");
_Static_assert(offsetof(R7uObj_0039e534_object, f_8) == 0x8, "R7uObj_0039e534_object.f_8");

typedef struct R7uObj_0039e57c_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_0039e57c_value2;

_Static_assert(offsetof(R7uObj_0039e57c_value2, f_c) == 0xc, "R7uObj_0039e57c_value2.f_c");

typedef struct R7uObj_0039e57c_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039e57c_object;

_Static_assert(offsetof(R7uObj_0039e57c_object, f_0) == 0x0, "R7uObj_0039e57c_object.f_0");
_Static_assert(offsetof(R7uObj_0039e57c_object, f_4) == 0x4, "R7uObj_0039e57c_object.f_4");
_Static_assert(offsetof(R7uObj_0039e57c_object, f_8) == 0x8, "R7uObj_0039e57c_object.f_8");

typedef struct R7uObj_0039e5bc_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_0039e5bc_value2;

_Static_assert(offsetof(R7uObj_0039e5bc_value2, f_c) == 0xc, "R7uObj_0039e5bc_value2.f_c");

typedef struct R7uObj_0039e5bc_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039e5bc_object;

_Static_assert(offsetof(R7uObj_0039e5bc_object, f_0) == 0x0, "R7uObj_0039e5bc_object.f_0");
_Static_assert(offsetof(R7uObj_0039e5bc_object, f_4) == 0x4, "R7uObj_0039e5bc_object.f_4");
_Static_assert(offsetof(R7uObj_0039e5bc_object, f_8) == 0x8, "R7uObj_0039e5bc_object.f_8");

typedef struct R7uObj_0039e5fc_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_0039e5fc_value2;

_Static_assert(offsetof(R7uObj_0039e5fc_value2, f_c) == 0xc, "R7uObj_0039e5fc_value2.f_c");

typedef struct R7uObj_0039e5fc_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039e5fc_object;

_Static_assert(offsetof(R7uObj_0039e5fc_object, f_0) == 0x0, "R7uObj_0039e5fc_object.f_0");
_Static_assert(offsetof(R7uObj_0039e5fc_object, f_4) == 0x4, "R7uObj_0039e5fc_object.f_4");
_Static_assert(offsetof(R7uObj_0039e5fc_object, f_8) == 0x8, "R7uObj_0039e5fc_object.f_8");

typedef struct R7uObj_0039e63c_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_0039e63c_value2;

_Static_assert(offsetof(R7uObj_0039e63c_value2, f_c) == 0xc, "R7uObj_0039e63c_value2.f_c");

typedef struct R7uObj_0039e63c_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039e63c_object;

_Static_assert(offsetof(R7uObj_0039e63c_object, f_0) == 0x0, "R7uObj_0039e63c_object.f_0");
_Static_assert(offsetof(R7uObj_0039e63c_object, f_4) == 0x4, "R7uObj_0039e63c_object.f_4");
_Static_assert(offsetof(R7uObj_0039e63c_object, f_8) == 0x8, "R7uObj_0039e63c_object.f_8");

typedef struct R7uObj_0039e67c_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_0039e67c_value2;

_Static_assert(offsetof(R7uObj_0039e67c_value2, f_c) == 0xc, "R7uObj_0039e67c_value2.f_c");

typedef struct R7uObj_0039e67c_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039e67c_object;

_Static_assert(offsetof(R7uObj_0039e67c_object, f_0) == 0x0, "R7uObj_0039e67c_object.f_0");
_Static_assert(offsetof(R7uObj_0039e67c_object, f_4) == 0x4, "R7uObj_0039e67c_object.f_4");
_Static_assert(offsetof(R7uObj_0039e67c_object, f_8) == 0x8, "R7uObj_0039e67c_object.f_8");

typedef struct R7uObj_0039e6bc_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_0039e6bc_value2;

_Static_assert(offsetof(R7uObj_0039e6bc_value2, f_c) == 0xc, "R7uObj_0039e6bc_value2.f_c");

typedef struct R7uObj_0039e6bc_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039e6bc_object;

_Static_assert(offsetof(R7uObj_0039e6bc_object, f_0) == 0x0, "R7uObj_0039e6bc_object.f_0");
_Static_assert(offsetof(R7uObj_0039e6bc_object, f_4) == 0x4, "R7uObj_0039e6bc_object.f_4");
_Static_assert(offsetof(R7uObj_0039e6bc_object, f_8) == 0x8, "R7uObj_0039e6bc_object.f_8");

typedef struct R7uObj_0039e704_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_0039e704_value2;

_Static_assert(offsetof(R7uObj_0039e704_value2, f_c) == 0xc, "R7uObj_0039e704_value2.f_c");

typedef struct R7uObj_0039e704_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039e704_object;

_Static_assert(offsetof(R7uObj_0039e704_object, f_0) == 0x0, "R7uObj_0039e704_object.f_0");
_Static_assert(offsetof(R7uObj_0039e704_object, f_4) == 0x4, "R7uObj_0039e704_object.f_4");
_Static_assert(offsetof(R7uObj_0039e704_object, f_8) == 0x8, "R7uObj_0039e704_object.f_8");

typedef struct R7uObj_0039e74c_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_0039e74c_value2;

_Static_assert(offsetof(R7uObj_0039e74c_value2, f_c) == 0xc, "R7uObj_0039e74c_value2.f_c");

typedef struct R7uObj_0039e74c_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039e74c_object;

_Static_assert(offsetof(R7uObj_0039e74c_object, f_0) == 0x0, "R7uObj_0039e74c_object.f_0");
_Static_assert(offsetof(R7uObj_0039e74c_object, f_4) == 0x4, "R7uObj_0039e74c_object.f_4");
_Static_assert(offsetof(R7uObj_0039e74c_object, f_8) == 0x8, "R7uObj_0039e74c_object.f_8");

typedef struct R7uObj_0039e794_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_0039e794_value2;

_Static_assert(offsetof(R7uObj_0039e794_value2, f_c) == 0xc, "R7uObj_0039e794_value2.f_c");

typedef struct R7uObj_0039e794_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039e794_object;

_Static_assert(offsetof(R7uObj_0039e794_object, f_0) == 0x0, "R7uObj_0039e794_object.f_0");
_Static_assert(offsetof(R7uObj_0039e794_object, f_4) == 0x4, "R7uObj_0039e794_object.f_4");
_Static_assert(offsetof(R7uObj_0039e794_object, f_8) == 0x8, "R7uObj_0039e794_object.f_8");

typedef struct R7uObj_0039e7dc_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_0039e7dc_value2;

_Static_assert(offsetof(R7uObj_0039e7dc_value2, f_c) == 0xc, "R7uObj_0039e7dc_value2.f_c");

typedef struct R7uObj_0039e7dc_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039e7dc_object;

_Static_assert(offsetof(R7uObj_0039e7dc_object, f_0) == 0x0, "R7uObj_0039e7dc_object.f_0");
_Static_assert(offsetof(R7uObj_0039e7dc_object, f_4) == 0x4, "R7uObj_0039e7dc_object.f_4");
_Static_assert(offsetof(R7uObj_0039e7dc_object, f_8) == 0x8, "R7uObj_0039e7dc_object.f_8");

typedef struct R7uObj_0039e824_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_0039e824_value2;

_Static_assert(offsetof(R7uObj_0039e824_value2, f_c) == 0xc, "R7uObj_0039e824_value2.f_c");

typedef struct R7uObj_0039e824_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039e824_object;

_Static_assert(offsetof(R7uObj_0039e824_object, f_0) == 0x0, "R7uObj_0039e824_object.f_0");
_Static_assert(offsetof(R7uObj_0039e824_object, f_4) == 0x4, "R7uObj_0039e824_object.f_4");
_Static_assert(offsetof(R7uObj_0039e824_object, f_8) == 0x8, "R7uObj_0039e824_object.f_8");

typedef struct R7uObj_0039e86c_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_0039e86c_value2;

_Static_assert(offsetof(R7uObj_0039e86c_value2, f_c) == 0xc, "R7uObj_0039e86c_value2.f_c");

typedef struct R7uObj_0039e86c_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039e86c_object;

_Static_assert(offsetof(R7uObj_0039e86c_object, f_0) == 0x0, "R7uObj_0039e86c_object.f_0");
_Static_assert(offsetof(R7uObj_0039e86c_object, f_4) == 0x4, "R7uObj_0039e86c_object.f_4");
_Static_assert(offsetof(R7uObj_0039e86c_object, f_8) == 0x8, "R7uObj_0039e86c_object.f_8");

typedef struct R7uObj_0039e8ac_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_0039e8ac_value2;

_Static_assert(offsetof(R7uObj_0039e8ac_value2, f_c) == 0xc, "R7uObj_0039e8ac_value2.f_c");

typedef struct R7uObj_0039e8ac_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039e8ac_object;

_Static_assert(offsetof(R7uObj_0039e8ac_object, f_0) == 0x0, "R7uObj_0039e8ac_object.f_0");
_Static_assert(offsetof(R7uObj_0039e8ac_object, f_4) == 0x4, "R7uObj_0039e8ac_object.f_4");
_Static_assert(offsetof(R7uObj_0039e8ac_object, f_8) == 0x8, "R7uObj_0039e8ac_object.f_8");

typedef struct R7uObj_0039e8ec_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_0039e8ec_value2;

_Static_assert(offsetof(R7uObj_0039e8ec_value2, f_c) == 0xc, "R7uObj_0039e8ec_value2.f_c");

typedef struct R7uObj_0039e8ec_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039e8ec_object;

_Static_assert(offsetof(R7uObj_0039e8ec_object, f_0) == 0x0, "R7uObj_0039e8ec_object.f_0");
_Static_assert(offsetof(R7uObj_0039e8ec_object, f_4) == 0x4, "R7uObj_0039e8ec_object.f_4");
_Static_assert(offsetof(R7uObj_0039e8ec_object, f_8) == 0x8, "R7uObj_0039e8ec_object.f_8");

typedef struct R7uObj_0039e92c_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_0039e92c_value2;

_Static_assert(offsetof(R7uObj_0039e92c_value2, f_c) == 0xc, "R7uObj_0039e92c_value2.f_c");

typedef struct R7uObj_0039e92c_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039e92c_object;

_Static_assert(offsetof(R7uObj_0039e92c_object, f_0) == 0x0, "R7uObj_0039e92c_object.f_0");
_Static_assert(offsetof(R7uObj_0039e92c_object, f_4) == 0x4, "R7uObj_0039e92c_object.f_4");
_Static_assert(offsetof(R7uObj_0039e92c_object, f_8) == 0x8, "R7uObj_0039e92c_object.f_8");

typedef struct R7uObj_0039e974_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_0039e974_value2;

_Static_assert(offsetof(R7uObj_0039e974_value2, f_c) == 0xc, "R7uObj_0039e974_value2.f_c");

typedef struct R7uObj_0039e974_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039e974_object;

_Static_assert(offsetof(R7uObj_0039e974_object, f_0) == 0x0, "R7uObj_0039e974_object.f_0");
_Static_assert(offsetof(R7uObj_0039e974_object, f_4) == 0x4, "R7uObj_0039e974_object.f_4");
_Static_assert(offsetof(R7uObj_0039e974_object, f_8) == 0x8, "R7uObj_0039e974_object.f_8");

typedef struct R7uObj_0039e9b4_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_0039e9b4_value2;

_Static_assert(offsetof(R7uObj_0039e9b4_value2, f_c) == 0xc, "R7uObj_0039e9b4_value2.f_c");

typedef struct R7uObj_0039e9b4_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039e9b4_object;

_Static_assert(offsetof(R7uObj_0039e9b4_object, f_0) == 0x0, "R7uObj_0039e9b4_object.f_0");
_Static_assert(offsetof(R7uObj_0039e9b4_object, f_4) == 0x4, "R7uObj_0039e9b4_object.f_4");
_Static_assert(offsetof(R7uObj_0039e9b4_object, f_8) == 0x8, "R7uObj_0039e9b4_object.f_8");

typedef struct R7uObj_0039e9f4_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_0039e9f4_value2;

_Static_assert(offsetof(R7uObj_0039e9f4_value2, f_c) == 0xc, "R7uObj_0039e9f4_value2.f_c");

typedef struct R7uObj_0039e9f4_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039e9f4_object;

_Static_assert(offsetof(R7uObj_0039e9f4_object, f_0) == 0x0, "R7uObj_0039e9f4_object.f_0");
_Static_assert(offsetof(R7uObj_0039e9f4_object, f_4) == 0x4, "R7uObj_0039e9f4_object.f_4");
_Static_assert(offsetof(R7uObj_0039e9f4_object, f_8) == 0x8, "R7uObj_0039e9f4_object.f_8");

typedef struct R7uObj_0039ea34_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_0039ea34_value2;

_Static_assert(offsetof(R7uObj_0039ea34_value2, f_c) == 0xc, "R7uObj_0039ea34_value2.f_c");

typedef struct R7uObj_0039ea34_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039ea34_object;

_Static_assert(offsetof(R7uObj_0039ea34_object, f_0) == 0x0, "R7uObj_0039ea34_object.f_0");
_Static_assert(offsetof(R7uObj_0039ea34_object, f_4) == 0x4, "R7uObj_0039ea34_object.f_4");
_Static_assert(offsetof(R7uObj_0039ea34_object, f_8) == 0x8, "R7uObj_0039ea34_object.f_8");

typedef struct R7uObj_0039ea74_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_0039ea74_value2;

_Static_assert(offsetof(R7uObj_0039ea74_value2, f_c) == 0xc, "R7uObj_0039ea74_value2.f_c");

typedef struct R7uObj_0039ea74_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039ea74_object;

_Static_assert(offsetof(R7uObj_0039ea74_object, f_0) == 0x0, "R7uObj_0039ea74_object.f_0");
_Static_assert(offsetof(R7uObj_0039ea74_object, f_4) == 0x4, "R7uObj_0039ea74_object.f_4");
_Static_assert(offsetof(R7uObj_0039ea74_object, f_8) == 0x8, "R7uObj_0039ea74_object.f_8");

typedef struct R7uObj_0039eab4_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_0039eab4_value2;

_Static_assert(offsetof(R7uObj_0039eab4_value2, f_c) == 0xc, "R7uObj_0039eab4_value2.f_c");

typedef struct R7uObj_0039eab4_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039eab4_object;

_Static_assert(offsetof(R7uObj_0039eab4_object, f_0) == 0x0, "R7uObj_0039eab4_object.f_0");
_Static_assert(offsetof(R7uObj_0039eab4_object, f_4) == 0x4, "R7uObj_0039eab4_object.f_4");
_Static_assert(offsetof(R7uObj_0039eab4_object, f_8) == 0x8, "R7uObj_0039eab4_object.f_8");

typedef struct R7uObj_0039eaf4_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039eaf4_object;

_Static_assert(offsetof(R7uObj_0039eaf4_object, f_0) == 0x0, "R7uObj_0039eaf4_object.f_0");
_Static_assert(offsetof(R7uObj_0039eaf4_object, f_4) == 0x4, "R7uObj_0039eaf4_object.f_4");
_Static_assert(offsetof(R7uObj_0039eaf4_object, f_8) == 0x8, "R7uObj_0039eaf4_object.f_8");

typedef struct R7uObj_0039eb54_object {
    GT_PTR32(void) f_0;
} R7uObj_0039eb54_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039eb54_object, f_0) == 0x0, "R7uObj_0039eb54_object.f_0");
#endif

typedef struct R7uObj_0039eb64_object {
    GT_PTR32(void) f_0;
} R7uObj_0039eb64_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039eb64_object, f_0) == 0x0, "R7uObj_0039eb64_object.f_0");
#endif

typedef struct R7uObj_0039eb74_object {
    GT_PTR32(void) f_0;
} R7uObj_0039eb74_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039eb74_object, f_0) == 0x0, "R7uObj_0039eb74_object.f_0");
#endif

typedef struct R7uObj_0039eb84_object {
    GT_PTR32(void) f_0;
} R7uObj_0039eb84_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039eb84_object, f_0) == 0x0, "R7uObj_0039eb84_object.f_0");
#endif

typedef struct R7uObj_0039eb94_object {
    GT_PTR32(void) f_0;
} R7uObj_0039eb94_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039eb94_object, f_0) == 0x0, "R7uObj_0039eb94_object.f_0");
#endif

typedef struct R7uObj_0039eba4_object {
    GT_PTR32(void) f_0;
} R7uObj_0039eba4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039eba4_object, f_0) == 0x0, "R7uObj_0039eba4_object.f_0");
#endif

typedef struct R7uObj_0039ebb4_object {
    GT_PTR32(void) f_0;
} R7uObj_0039ebb4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039ebb4_object, f_0) == 0x0, "R7uObj_0039ebb4_object.f_0");
#endif

typedef struct R7uObj_0039ebc4_object {
    GT_PTR32(void) f_0;
} R7uObj_0039ebc4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039ebc4_object, f_0) == 0x0, "R7uObj_0039ebc4_object.f_0");
#endif

typedef struct R7uObj_0039ebd4_object {
    GT_PTR32(void) f_0;
} R7uObj_0039ebd4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039ebd4_object, f_0) == 0x0, "R7uObj_0039ebd4_object.f_0");
#endif

typedef struct R7uObj_0039ebe4_object {
    GT_PTR32(void) f_0;
} R7uObj_0039ebe4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039ebe4_object, f_0) == 0x0, "R7uObj_0039ebe4_object.f_0");
#endif

typedef struct R7uObj_0039ebf4_object {
    GT_PTR32(void) f_0;
} R7uObj_0039ebf4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039ebf4_object, f_0) == 0x0, "R7uObj_0039ebf4_object.f_0");
#endif

typedef struct R7uObj_0039ec04_object {
    GT_PTR32(void) f_0;
} R7uObj_0039ec04_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039ec04_object, f_0) == 0x0, "R7uObj_0039ec04_object.f_0");
#endif

typedef struct R7uObj_0039ec14_object {
    GT_PTR32(void) f_0;
} R7uObj_0039ec14_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039ec14_object, f_0) == 0x0, "R7uObj_0039ec14_object.f_0");
#endif

typedef struct R7uObj_0039ec24_object {
    GT_PTR32(void) f_0;
} R7uObj_0039ec24_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039ec24_object, f_0) == 0x0, "R7uObj_0039ec24_object.f_0");
#endif

typedef struct R7uObj_0039ec34_object {
    GT_PTR32(void) f_0;
} R7uObj_0039ec34_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039ec34_object, f_0) == 0x0, "R7uObj_0039ec34_object.f_0");
#endif

typedef struct R7uObj_0039ec44_object {
    GT_PTR32(void) f_0;
} R7uObj_0039ec44_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039ec44_object, f_0) == 0x0, "R7uObj_0039ec44_object.f_0");
#endif

typedef struct R7uObj_0039ec54_object {
    GT_PTR32(void) f_0;
} R7uObj_0039ec54_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039ec54_object, f_0) == 0x0, "R7uObj_0039ec54_object.f_0");
#endif

typedef struct R7uObj_0039ec64_object {
    GT_PTR32(void) f_0;
} R7uObj_0039ec64_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039ec64_object, f_0) == 0x0, "R7uObj_0039ec64_object.f_0");
#endif

typedef struct R7uObj_0039ec74_object {
    GT_PTR32(void) f_0;
} R7uObj_0039ec74_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039ec74_object, f_0) == 0x0, "R7uObj_0039ec74_object.f_0");
#endif

typedef struct R7uObj_0039ec84_object {
    GT_PTR32(void) f_0;
} R7uObj_0039ec84_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039ec84_object, f_0) == 0x0, "R7uObj_0039ec84_object.f_0");
#endif

typedef struct R7uObj_0039ec94_object {
    GT_PTR32(void) f_0;
} R7uObj_0039ec94_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039ec94_object, f_0) == 0x0, "R7uObj_0039ec94_object.f_0");
#endif

typedef struct R7uObj_0039eca4_object {
    GT_PTR32(void) f_0;
} R7uObj_0039eca4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039eca4_object, f_0) == 0x0, "R7uObj_0039eca4_object.f_0");
#endif

typedef struct R7uObj_0039ecb4_object {
    GT_PTR32(void) f_0;
} R7uObj_0039ecb4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039ecb4_object, f_0) == 0x0, "R7uObj_0039ecb4_object.f_0");
#endif

typedef struct R7uObj_0039ecc4_object {
    GT_PTR32(void) f_0;
} R7uObj_0039ecc4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039ecc4_object, f_0) == 0x0, "R7uObj_0039ecc4_object.f_0");
#endif

typedef struct R7uObj_0039ecd4_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_0039ecd4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039ecd4_object, f_0) == 0x0, "R7uObj_0039ecd4_object.f_0");
_Static_assert(offsetof(R7uObj_0039ecd4_object, f_4) == 0x4, "R7uObj_0039ecd4_object.f_4");
_Static_assert(offsetof(R7uObj_0039ecd4_object, f_8) == 0x8, "R7uObj_0039ecd4_object.f_8");
_Static_assert(offsetof(R7uObj_0039ecd4_object, f_c) == 0xc, "R7uObj_0039ecd4_object.f_c");
#endif

typedef struct R7uObj_0039eda4_object {
    GT_PTR32(void) f_0;
} R7uObj_0039eda4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039eda4_object, f_0) == 0x0, "R7uObj_0039eda4_object.f_0");
#endif

typedef struct R7uObj_0039edb4_object {
    GT_PTR32(void) f_0;
} R7uObj_0039edb4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039edb4_object, f_0) == 0x0, "R7uObj_0039edb4_object.f_0");
#endif

typedef struct R7uObj_0039edc4_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_0039edc4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039edc4_object, f_0) == 0x0, "R7uObj_0039edc4_object.f_0");
_Static_assert(offsetof(R7uObj_0039edc4_object, f_4) == 0x4, "R7uObj_0039edc4_object.f_4");
_Static_assert(offsetof(R7uObj_0039edc4_object, f_8) == 0x8, "R7uObj_0039edc4_object.f_8");
_Static_assert(offsetof(R7uObj_0039edc4_object, f_c) == 0xc, "R7uObj_0039edc4_object.f_c");
#endif

typedef struct R7uObj_0039ee94_object {
    GT_PTR32(void) f_0;
} R7uObj_0039ee94_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039ee94_object, f_0) == 0x0, "R7uObj_0039ee94_object.f_0");
#endif

typedef struct R7uObj_0039eea4_object {
    GT_PTR32(void) f_0;
} R7uObj_0039eea4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039eea4_object, f_0) == 0x0, "R7uObj_0039eea4_object.f_0");
#endif

typedef struct R7uObj_0039eeb4_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_0039eeb4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039eeb4_object, f_0) == 0x0, "R7uObj_0039eeb4_object.f_0");
_Static_assert(offsetof(R7uObj_0039eeb4_object, f_4) == 0x4, "R7uObj_0039eeb4_object.f_4");
_Static_assert(offsetof(R7uObj_0039eeb4_object, f_8) == 0x8, "R7uObj_0039eeb4_object.f_8");
_Static_assert(offsetof(R7uObj_0039eeb4_object, f_c) == 0xc, "R7uObj_0039eeb4_object.f_c");
#endif

typedef struct R7uObj_0039ef84_object {
    GT_PTR32(void) f_0;
} R7uObj_0039ef84_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039ef84_object, f_0) == 0x0, "R7uObj_0039ef84_object.f_0");
#endif

typedef struct R7uObj_0039ef94_object {
    GT_PTR32(void) f_0;
} R7uObj_0039ef94_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039ef94_object, f_0) == 0x0, "R7uObj_0039ef94_object.f_0");
#endif

typedef struct R7uObj_0039efa4_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_0039efa4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039efa4_object, f_0) == 0x0, "R7uObj_0039efa4_object.f_0");
_Static_assert(offsetof(R7uObj_0039efa4_object, f_4) == 0x4, "R7uObj_0039efa4_object.f_4");
_Static_assert(offsetof(R7uObj_0039efa4_object, f_8) == 0x8, "R7uObj_0039efa4_object.f_8");
_Static_assert(offsetof(R7uObj_0039efa4_object, f_c) == 0xc, "R7uObj_0039efa4_object.f_c");
#endif

typedef struct R7uObj_0039f074_object {
    GT_PTR32(void) f_0;
} R7uObj_0039f074_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039f074_object, f_0) == 0x0, "R7uObj_0039f074_object.f_0");
#endif

typedef struct R7uObj_0039f084_object {
    GT_PTR32(void) f_0;
} R7uObj_0039f084_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039f084_object, f_0) == 0x0, "R7uObj_0039f084_object.f_0");
#endif

typedef struct R7uObj_0039f094_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_0039f094_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039f094_object, f_0) == 0x0, "R7uObj_0039f094_object.f_0");
_Static_assert(offsetof(R7uObj_0039f094_object, f_4) == 0x4, "R7uObj_0039f094_object.f_4");
_Static_assert(offsetof(R7uObj_0039f094_object, f_8) == 0x8, "R7uObj_0039f094_object.f_8");
_Static_assert(offsetof(R7uObj_0039f094_object, f_c) == 0xc, "R7uObj_0039f094_object.f_c");
#endif

typedef struct R7uObj_0039f164_object {
    GT_PTR32(void) f_0;
} R7uObj_0039f164_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039f164_object, f_0) == 0x0, "R7uObj_0039f164_object.f_0");
#endif

typedef struct R7uObj_0039f174_object {
    GT_PTR32(void) f_0;
} R7uObj_0039f174_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039f174_object, f_0) == 0x0, "R7uObj_0039f174_object.f_0");
#endif

typedef struct R7uObj_0039f184_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_0039f184_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039f184_object, f_0) == 0x0, "R7uObj_0039f184_object.f_0");
_Static_assert(offsetof(R7uObj_0039f184_object, f_4) == 0x4, "R7uObj_0039f184_object.f_4");
_Static_assert(offsetof(R7uObj_0039f184_object, f_8) == 0x8, "R7uObj_0039f184_object.f_8");
_Static_assert(offsetof(R7uObj_0039f184_object, f_c) == 0xc, "R7uObj_0039f184_object.f_c");
#endif

typedef struct R7uObj_0039f268_object {
    GT_PTR32(void) f_0;
} R7uObj_0039f268_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039f268_object, f_0) == 0x0, "R7uObj_0039f268_object.f_0");
#endif

typedef struct R7uObj_0039f278_object {
    GT_PTR32(void) f_0;
} R7uObj_0039f278_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039f278_object, f_0) == 0x0, "R7uObj_0039f278_object.f_0");
#endif

typedef struct R7uObj_0039f288_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_0039f288_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039f288_object, f_0) == 0x0, "R7uObj_0039f288_object.f_0");
_Static_assert(offsetof(R7uObj_0039f288_object, f_4) == 0x4, "R7uObj_0039f288_object.f_4");
_Static_assert(offsetof(R7uObj_0039f288_object, f_8) == 0x8, "R7uObj_0039f288_object.f_8");
_Static_assert(offsetof(R7uObj_0039f288_object, f_c) == 0xc, "R7uObj_0039f288_object.f_c");
#endif

typedef struct R7uObj_0039f36c_object {
    GT_PTR32(void) f_0;
} R7uObj_0039f36c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039f36c_object, f_0) == 0x0, "R7uObj_0039f36c_object.f_0");
#endif

typedef struct R7uObj_0039f37c_object {
    GT_PTR32(void) f_0;
} R7uObj_0039f37c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039f37c_object, f_0) == 0x0, "R7uObj_0039f37c_object.f_0");
#endif

typedef struct R7uObj_0039f38c_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_0039f38c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039f38c_object, f_0) == 0x0, "R7uObj_0039f38c_object.f_0");
_Static_assert(offsetof(R7uObj_0039f38c_object, f_4) == 0x4, "R7uObj_0039f38c_object.f_4");
_Static_assert(offsetof(R7uObj_0039f38c_object, f_8) == 0x8, "R7uObj_0039f38c_object.f_8");
_Static_assert(offsetof(R7uObj_0039f38c_object, f_c) == 0xc, "R7uObj_0039f38c_object.f_c");
#endif

typedef struct R7uObj_0039f470_object {
    GT_PTR32(void) f_0;
} R7uObj_0039f470_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039f470_object, f_0) == 0x0, "R7uObj_0039f470_object.f_0");
#endif

typedef struct R7uObj_0039f480_object {
    GT_PTR32(void) f_0;
} R7uObj_0039f480_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039f480_object, f_0) == 0x0, "R7uObj_0039f480_object.f_0");
#endif

typedef struct R7uObj_0039f490_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_0039f490_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039f490_object, f_0) == 0x0, "R7uObj_0039f490_object.f_0");
_Static_assert(offsetof(R7uObj_0039f490_object, f_4) == 0x4, "R7uObj_0039f490_object.f_4");
_Static_assert(offsetof(R7uObj_0039f490_object, f_8) == 0x8, "R7uObj_0039f490_object.f_8");
_Static_assert(offsetof(R7uObj_0039f490_object, f_c) == 0xc, "R7uObj_0039f490_object.f_c");
#endif

typedef struct R7uObj_0039f574_object {
    GT_PTR32(void) f_0;
} R7uObj_0039f574_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039f574_object, f_0) == 0x0, "R7uObj_0039f574_object.f_0");
#endif

typedef struct R7uObj_0039f584_object {
    GT_PTR32(void) f_0;
} R7uObj_0039f584_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039f584_object, f_0) == 0x0, "R7uObj_0039f584_object.f_0");
#endif

typedef struct R7uObj_0039f594_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_0039f594_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039f594_object, f_0) == 0x0, "R7uObj_0039f594_object.f_0");
_Static_assert(offsetof(R7uObj_0039f594_object, f_4) == 0x4, "R7uObj_0039f594_object.f_4");
_Static_assert(offsetof(R7uObj_0039f594_object, f_8) == 0x8, "R7uObj_0039f594_object.f_8");
_Static_assert(offsetof(R7uObj_0039f594_object, f_c) == 0xc, "R7uObj_0039f594_object.f_c");
#endif

typedef struct R7uObj_0039f824_tmp {
    u8 pad_0[1020];
    u32 f_3fc;
} R7uObj_0039f824_tmp;

_Static_assert(offsetof(R7uObj_0039f824_tmp, f_3fc) == 0x3fc, "R7uObj_0039f824_tmp.f_3fc");

typedef struct R7uObj_0039f824_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_0039f824_object;

_Static_assert(offsetof(R7uObj_0039f824_object, f_0) == 0x0, "R7uObj_0039f824_object.f_0");
_Static_assert(offsetof(R7uObj_0039f824_object, f_4) == 0x4, "R7uObj_0039f824_object.f_4");
_Static_assert(offsetof(R7uObj_0039f824_object, f_8) == 0x8, "R7uObj_0039f824_object.f_8");

typedef struct R7uObj_0039fab4_object {
    GT_PTR32(void) f_0;
} R7uObj_0039fab4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039fab4_object, f_0) == 0x0, "R7uObj_0039fab4_object.f_0");
#endif

typedef struct R7uObj_0039fac4_object {
    GT_PTR32(void) f_0;
} R7uObj_0039fac4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039fac4_object, f_0) == 0x0, "R7uObj_0039fac4_object.f_0");
#endif

typedef struct R7uObj_0039fb84_value {
    u8 pad_0[8];
    u32 f_8;
} R7uObj_0039fb84_value;

_Static_assert(offsetof(R7uObj_0039fb84_value, f_8) == 0x8, "R7uObj_0039fb84_value.f_8");

typedef struct R7uObj_0039fb8c_value {
    u8 pad_0[36];
    u8 f_24;
} R7uObj_0039fb8c_value;

_Static_assert(offsetof(R7uObj_0039fb8c_value, f_24) == 0x24, "R7uObj_0039fb8c_value.f_24");

typedef struct R7uObj_0039fbc0_value {
    u8 pad_0[4];
    u32 f_4;
} R7uObj_0039fbc0_value;

_Static_assert(offsetof(R7uObj_0039fbc0_value, f_4) == 0x4, "R7uObj_0039fbc0_value.f_4");

typedef struct R7uObj_003a02b0_object {
    GT_PTR32(void) f_0;
} R7uObj_003a02b0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a02b0_object, f_0) == 0x0, "R7uObj_003a02b0_object.f_0");
#endif

typedef struct R7uObj_003a02c0_object {
    GT_PTR32(void) f_0;
} R7uObj_003a02c0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a02c0_object, f_0) == 0x0, "R7uObj_003a02c0_object.f_0");
#endif

typedef struct R7uObj_003a0510_object {
    GT_PTR32(void) f_0;
} R7uObj_003a0510_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a0510_object, f_0) == 0x0, "R7uObj_003a0510_object.f_0");
#endif

typedef struct R7uObj_003a0520_object {
    GT_PTR32(void) f_0;
} R7uObj_003a0520_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a0520_object, f_0) == 0x0, "R7uObj_003a0520_object.f_0");
#endif

typedef struct R7uObj_003a056c_object {
    GT_PTR32(void) f_0;
} R7uObj_003a056c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a056c_object, f_0) == 0x0, "R7uObj_003a056c_object.f_0");
#endif

typedef struct R7uObj_003a057c_object {
    GT_PTR32(void) f_0;
} R7uObj_003a057c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a057c_object, f_0) == 0x0, "R7uObj_003a057c_object.f_0");
#endif

typedef struct R7uObj_003a0648_object {
    GT_PTR32(void) f_0;
} R7uObj_003a0648_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a0648_object, f_0) == 0x0, "R7uObj_003a0648_object.f_0");
#endif

typedef struct R7uObj_003a0658_object {
    GT_PTR32(void) f_0;
} R7uObj_003a0658_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a0658_object, f_0) == 0x0, "R7uObj_003a0658_object.f_0");
#endif

typedef struct R7uObj_003a0668_object {
    GT_PTR32(void) f_0;
} R7uObj_003a0668_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a0668_object, f_0) == 0x0, "R7uObj_003a0668_object.f_0");
#endif

typedef struct R7uObj_003a0678_object {
    GT_PTR32(void) f_0;
} R7uObj_003a0678_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a0678_object, f_0) == 0x0, "R7uObj_003a0678_object.f_0");
#endif

typedef struct R7uObj_003a0694_value2 {
    u8 pad_0[4];
    u32 f_4;
} R7uObj_003a0694_value2;

_Static_assert(offsetof(R7uObj_003a0694_value2, f_4) == 0x4, "R7uObj_003a0694_value2.f_4");

typedef struct R7uObj_003a06a4_object {
    GT_PTR32(void) f_0;
} R7uObj_003a06a4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a06a4_object, f_0) == 0x0, "R7uObj_003a06a4_object.f_0");
#endif

typedef struct R7uObj_003a06b4_object {
    GT_PTR32(void) f_0;
} R7uObj_003a06b4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a06b4_object, f_0) == 0x0, "R7uObj_003a06b4_object.f_0");
#endif

typedef struct R7uObj_003a0798_object {
    GT_PTR32(void) f_0;
} R7uObj_003a0798_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a0798_object, f_0) == 0x0, "R7uObj_003a0798_object.f_0");
#endif

typedef struct R7uObj_003a07a8_object {
    GT_PTR32(void) f_0;
} R7uObj_003a07a8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a07a8_object, f_0) == 0x0, "R7uObj_003a07a8_object.f_0");
#endif

typedef struct R7uObj_003a07c0_object {
    GT_PTR32(void) f_0;
} R7uObj_003a07c0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a07c0_object, f_0) == 0x0, "R7uObj_003a07c0_object.f_0");
#endif

typedef struct R7uObj_003a07d0_object {
    GT_PTR32(void) f_0;
} R7uObj_003a07d0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a07d0_object, f_0) == 0x0, "R7uObj_003a07d0_object.f_0");
#endif

typedef struct R7uObj_003a080c_value {
    u8 pad_0[80];
    u32 f_50;
} R7uObj_003a080c_value;

_Static_assert(offsetof(R7uObj_003a080c_value, f_50) == 0x50, "R7uObj_003a080c_value.f_50");

typedef struct R7uObj_003a0814_value {
    u8 pad_0[84];
    u32 f_54;
} R7uObj_003a0814_value;

_Static_assert(offsetof(R7uObj_003a0814_value, f_54) == 0x54, "R7uObj_003a0814_value.f_54");

typedef struct R7uObj_003a08e0_object {
    GT_PTR32(void) f_0;
} R7uObj_003a08e0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a08e0_object, f_0) == 0x0, "R7uObj_003a08e0_object.f_0");
#endif

typedef struct R7uObj_003a08f0_object {
    GT_PTR32(void) f_0;
} R7uObj_003a08f0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a08f0_object, f_0) == 0x0, "R7uObj_003a08f0_object.f_0");
#endif

typedef struct R7uObj_003a0a08_object {
    GT_PTR32(void) f_0;
} R7uObj_003a0a08_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a0a08_object, f_0) == 0x0, "R7uObj_003a0a08_object.f_0");
#endif

typedef struct R7uObj_003a0a18_object {
    GT_PTR32(void) f_0;
} R7uObj_003a0a18_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a0a18_object, f_0) == 0x0, "R7uObj_003a0a18_object.f_0");
#endif

typedef struct R7uObj_003a0a28_object {
    GT_PTR32(void) f_0;
} R7uObj_003a0a28_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a0a28_object, f_0) == 0x0, "R7uObj_003a0a28_object.f_0");
#endif

typedef struct R7uObj_003a0a38_object {
    GT_PTR32(void) f_0;
} R7uObj_003a0a38_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a0a38_object, f_0) == 0x0, "R7uObj_003a0a38_object.f_0");
#endif

typedef struct R7uObj_003a0a58_object {
    GT_PTR32(void) f_0;
} R7uObj_003a0a58_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a0a58_object, f_0) == 0x0, "R7uObj_003a0a58_object.f_0");
#endif

typedef struct R7uObj_003a0a68_object {
    GT_PTR32(void) f_0;
} R7uObj_003a0a68_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a0a68_object, f_0) == 0x0, "R7uObj_003a0a68_object.f_0");
#endif

typedef struct R7uObj_003a0c44_value {
    u8 pad_0[8];
    u64 f_8;
} R7uObj_003a0c44_value;

_Static_assert(offsetof(R7uObj_003a0c44_value, f_8) == 0x8, "R7uObj_003a0c44_value.f_8");

typedef struct R7uObj_003a0cf8_object {
    GT_PTR32(void) f_0;
} R7uObj_003a0cf8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a0cf8_object, f_0) == 0x0, "R7uObj_003a0cf8_object.f_0");
#endif

typedef struct R7uObj_003a0d30_object {
    GT_PTR32(void) f_0;
} R7uObj_003a0d30_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a0d30_object, f_0) == 0x0, "R7uObj_003a0d30_object.f_0");
#endif

typedef struct R7uObj_003a0d40_object {
    GT_PTR32(void) f_0;
} R7uObj_003a0d40_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a0d40_object, f_0) == 0x0, "R7uObj_003a0d40_object.f_0");
#endif

typedef struct R7uObj_003a0dec_object {
    GT_PTR32(void) f_0;
} R7uObj_003a0dec_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a0dec_object, f_0) == 0x0, "R7uObj_003a0dec_object.f_0");
#endif

typedef struct R7uObj_003a0dfc_object {
    GT_PTR32(void) f_0;
} R7uObj_003a0dfc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a0dfc_object, f_0) == 0x0, "R7uObj_003a0dfc_object.f_0");
#endif

typedef struct R7uObj_003a0e0c_object {
    GT_PTR32(void) f_0;
} R7uObj_003a0e0c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a0e0c_object, f_0) == 0x0, "R7uObj_003a0e0c_object.f_0");
#endif

typedef struct R7uObj_003a0e1c_object {
    GT_PTR32(void) f_0;
} R7uObj_003a0e1c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a0e1c_object, f_0) == 0x0, "R7uObj_003a0e1c_object.f_0");
#endif

typedef struct R7uObj_003a0e2c_object {
    GT_PTR32(void) f_0;
} R7uObj_003a0e2c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a0e2c_object, f_0) == 0x0, "R7uObj_003a0e2c_object.f_0");
#endif

typedef struct R7uObj_003a0e3c_object {
    GT_PTR32(void) f_0;
} R7uObj_003a0e3c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a0e3c_object, f_0) == 0x0, "R7uObj_003a0e3c_object.f_0");
#endif

typedef struct R7uObj_003a0e4c_object {
    GT_PTR32(void) f_0;
} R7uObj_003a0e4c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a0e4c_object, f_0) == 0x0, "R7uObj_003a0e4c_object.f_0");
#endif

typedef struct R7uObj_003a0e5c_object {
    GT_PTR32(void) f_0;
} R7uObj_003a0e5c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a0e5c_object, f_0) == 0x0, "R7uObj_003a0e5c_object.f_0");
#endif

typedef struct R7uObj_003a0e6c_object {
    GT_PTR32(void) f_0;
} R7uObj_003a0e6c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a0e6c_object, f_0) == 0x0, "R7uObj_003a0e6c_object.f_0");
#endif

typedef struct R7uObj_003a1134_object {
    GT_PTR32(void) f_0;
} R7uObj_003a1134_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a1134_object, f_0) == 0x0, "R7uObj_003a1134_object.f_0");
#endif

typedef struct R7uObj_003a1144_object {
    GT_PTR32(void) f_0;
} R7uObj_003a1144_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a1144_object, f_0) == 0x0, "R7uObj_003a1144_object.f_0");
#endif

typedef struct R7uObj_003a11a0_object {
    GT_PTR32(void) f_0;
} R7uObj_003a11a0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a11a0_object, f_0) == 0x0, "R7uObj_003a11a0_object.f_0");
#endif

typedef struct R7uObj_003a11b0_object {
    GT_PTR32(void) f_0;
} R7uObj_003a11b0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a11b0_object, f_0) == 0x0, "R7uObj_003a11b0_object.f_0");
#endif

typedef struct R7uObj_003a1388_value {
    u8 pad_0[80];
    s32 f_50;
    s32 f_54;
} R7uObj_003a1388_value;

_Static_assert(offsetof(R7uObj_003a1388_value, f_50) == 0x50, "R7uObj_003a1388_value.f_50");
_Static_assert(offsetof(R7uObj_003a1388_value, f_54) == 0x54, "R7uObj_003a1388_value.f_54");

typedef struct R7uObj_003a140c_object {
    GT_PTR32(void) f_0;
} R7uObj_003a140c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a140c_object, f_0) == 0x0, "R7uObj_003a140c_object.f_0");
#endif

typedef struct R7uObj_003a141c_object {
    GT_PTR32(void) f_0;
} R7uObj_003a141c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a141c_object, f_0) == 0x0, "R7uObj_003a141c_object.f_0");
#endif

typedef struct R7uObj_003a16c0_value {
    u8 pad_0[80];
    s32 f_50;
    s32 f_54;
} R7uObj_003a16c0_value;

_Static_assert(offsetof(R7uObj_003a16c0_value, f_50) == 0x50, "R7uObj_003a16c0_value.f_50");
_Static_assert(offsetof(R7uObj_003a16c0_value, f_54) == 0x54, "R7uObj_003a16c0_value.f_54");

typedef struct R7uObj_003a1934_object {
    GT_PTR32(void) f_0;
} R7uObj_003a1934_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a1934_object, f_0) == 0x0, "R7uObj_003a1934_object.f_0");
#endif

typedef struct R7uObj_003a1944_object {
    GT_PTR32(void) f_0;
} R7uObj_003a1944_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a1944_object, f_0) == 0x0, "R7uObj_003a1944_object.f_0");
#endif

typedef struct R7uObj_003a1ebc_value {
    u8 pad_0[16];
    u32 f_10;
    u32 f_14;
} R7uObj_003a1ebc_value;

_Static_assert(offsetof(R7uObj_003a1ebc_value, f_10) == 0x10, "R7uObj_003a1ebc_value.f_10");
_Static_assert(offsetof(R7uObj_003a1ebc_value, f_14) == 0x14, "R7uObj_003a1ebc_value.f_14");

typedef struct R7uObj_003a1f5c_object {
    GT_PTR32(void) f_0;
} R7uObj_003a1f5c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a1f5c_object, f_0) == 0x0, "R7uObj_003a1f5c_object.f_0");
#endif

typedef struct R7uObj_003a2068_object {
    GT_PTR32(void) f_0;
} R7uObj_003a2068_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a2068_object, f_0) == 0x0, "R7uObj_003a2068_object.f_0");
#endif

typedef struct R7uObj_003a20c4_value {
    u8 pad_0[8];
    u32 f_8;
} R7uObj_003a20c4_value;

_Static_assert(offsetof(R7uObj_003a20c4_value, f_8) == 0x8, "R7uObj_003a20c4_value.f_8");

typedef struct R7uObj_003a20cc_value {
    u8 pad_0[36];
    u8 f_24;
} R7uObj_003a20cc_value;

_Static_assert(offsetof(R7uObj_003a20cc_value, f_24) == 0x24, "R7uObj_003a20cc_value.f_24");

typedef struct R7uObj_003a20d4_value {
    u8 pad_0[4];
    u32 f_4;
} R7uObj_003a20d4_value;

_Static_assert(offsetof(R7uObj_003a20d4_value, f_4) == 0x4, "R7uObj_003a20d4_value.f_4");

typedef struct R7uObj_003a2b60_object {
    GT_PTR32(void) f_0;
} R7uObj_003a2b60_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a2b60_object, f_0) == 0x0, "R7uObj_003a2b60_object.f_0");
#endif

typedef struct R7uObj_003a2c1c_object {
    GT_PTR32(void) f_0;
} R7uObj_003a2c1c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a2c1c_object, f_0) == 0x0, "R7uObj_003a2c1c_object.f_0");
#endif

typedef struct R7uObj_003a33e4_object {
    GT_PTR32(void) f_0;
} R7uObj_003a33e4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a33e4_object, f_0) == 0x0, "R7uObj_003a33e4_object.f_0");
#endif

typedef struct R7uObj_003a33f4_object {
    GT_PTR32(void) f_0;
} R7uObj_003a33f4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a33f4_object, f_0) == 0x0, "R7uObj_003a33f4_object.f_0");
#endif

typedef struct R7uObj_003a3650_object {
    GT_PTR32(void) f_0;
} R7uObj_003a3650_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3650_object, f_0) == 0x0, "R7uObj_003a3650_object.f_0");
#endif

typedef struct R7uObj_003a3660_object {
    GT_PTR32(void) f_0;
} R7uObj_003a3660_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3660_object, f_0) == 0x0, "R7uObj_003a3660_object.f_0");
#endif

typedef struct R7uObj_003a3678_object {
    GT_PTR32(void) f_0;
} R7uObj_003a3678_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3678_object, f_0) == 0x0, "R7uObj_003a3678_object.f_0");
#endif

typedef struct R7uObj_003a3688_object {
    GT_PTR32(void) f_0;
} R7uObj_003a3688_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3688_object, f_0) == 0x0, "R7uObj_003a3688_object.f_0");
#endif

typedef struct R7uObj_003a6388_object {
    GT_PTR32(void) f_0;
} R7uObj_003a6388_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a6388_object, f_0) == 0x0, "R7uObj_003a6388_object.f_0");
#endif

typedef struct R7uObj_003a6398_object {
    GT_PTR32(void) f_0;
} R7uObj_003a6398_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a6398_object, f_0) == 0x0, "R7uObj_003a6398_object.f_0");
#endif

typedef struct R7uObj_003a63bc_value {
    u8 pad_0[272];
    s32 f_110;
} R7uObj_003a63bc_value;

_Static_assert(offsetof(R7uObj_003a63bc_value, f_110) == 0x110, "R7uObj_003a63bc_value.f_110");

typedef struct R7uObj_003a63dc_value {
    u8 pad_0[276];
    s32 f_114;
} R7uObj_003a63dc_value;

_Static_assert(offsetof(R7uObj_003a63dc_value, f_114) == 0x114, "R7uObj_003a63dc_value.f_114");

typedef struct R7uObj_003a63fc_value {
    u8 pad_0[276];
    s32 f_114;
} R7uObj_003a63fc_value;

_Static_assert(offsetof(R7uObj_003a63fc_value, f_114) == 0x114, "R7uObj_003a63fc_value.f_114");

typedef struct R7uObj_003a641c_value {
    u8 pad_0[280];
    s32 f_118;
} R7uObj_003a641c_value;

_Static_assert(offsetof(R7uObj_003a641c_value, f_118) == 0x118, "R7uObj_003a641c_value.f_118");

typedef struct R7uObj_003a6504_object {
    GT_PTR32(void) f_0;
} R7uObj_003a6504_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a6504_object, f_0) == 0x0, "R7uObj_003a6504_object.f_0");
#endif

typedef struct R7uObj_003a6514_object {
    GT_PTR32(void) f_0;
} R7uObj_003a6514_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a6514_object, f_0) == 0x0, "R7uObj_003a6514_object.f_0");
#endif

typedef struct R7uObj_003a6524_object {
    GT_PTR32(void) f_0;
} R7uObj_003a6524_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a6524_object, f_0) == 0x0, "R7uObj_003a6524_object.f_0");
#endif

typedef struct R7uObj_003a6534_object {
    GT_PTR32(void) f_0;
} R7uObj_003a6534_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a6534_object, f_0) == 0x0, "R7uObj_003a6534_object.f_0");
#endif

typedef struct R7uObj_003a6a28_object {
    GT_PTR32(void) f_0;
} R7uObj_003a6a28_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a6a28_object, f_0) == 0x0, "R7uObj_003a6a28_object.f_0");
#endif

typedef struct R7uObj_003a6a38_object {
    GT_PTR32(void) f_0;
} R7uObj_003a6a38_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a6a38_object, f_0) == 0x0, "R7uObj_003a6a38_object.f_0");
#endif

typedef struct R7uObj_003a6a48_object {
    GT_PTR32(void) f_0;
} R7uObj_003a6a48_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a6a48_object, f_0) == 0x0, "R7uObj_003a6a48_object.f_0");
#endif

typedef struct R7uObj_003a6a58_object {
    GT_PTR32(void) f_0;
} R7uObj_003a6a58_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a6a58_object, f_0) == 0x0, "R7uObj_003a6a58_object.f_0");
#endif

typedef struct R7uObj_003a7624_object {
    GT_PTR32(void) f_0;
} R7uObj_003a7624_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a7624_object, f_0) == 0x0, "R7uObj_003a7624_object.f_0");
#endif

typedef struct R7uObj_003a7634_object {
    GT_PTR32(void) f_0;
} R7uObj_003a7634_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a7634_object, f_0) == 0x0, "R7uObj_003a7634_object.f_0");
#endif

typedef struct R7uObj_003a77c4_object {
    GT_PTR32(void) f_0;
} R7uObj_003a77c4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a77c4_object, f_0) == 0x0, "R7uObj_003a77c4_object.f_0");
#endif

typedef struct R7uObj_003a77d4_object {
    GT_PTR32(void) f_0;
} R7uObj_003a77d4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a77d4_object, f_0) == 0x0, "R7uObj_003a77d4_object.f_0");
#endif

typedef struct R7uObj_003a78b8_object {
    GT_PTR32(void) f_0;
} R7uObj_003a78b8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a78b8_object, f_0) == 0x0, "R7uObj_003a78b8_object.f_0");
#endif

typedef struct R7uObj_003a78c8_object {
    GT_PTR32(void) f_0;
} R7uObj_003a78c8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a78c8_object, f_0) == 0x0, "R7uObj_003a78c8_object.f_0");
#endif

typedef struct R7uObj_003a78d8_object {
    GT_PTR32(void) f_0;
} R7uObj_003a78d8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a78d8_object, f_0) == 0x0, "R7uObj_003a78d8_object.f_0");
#endif

typedef struct R7uObj_003a78e8_object {
    GT_PTR32(void) f_0;
} R7uObj_003a78e8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a78e8_object, f_0) == 0x0, "R7uObj_003a78e8_object.f_0");
#endif

typedef struct R7uObj_003a79cc_object {
    GT_PTR32(void) f_0;
} R7uObj_003a79cc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a79cc_object, f_0) == 0x0, "R7uObj_003a79cc_object.f_0");
#endif

typedef struct R7uObj_003a79dc_object {
    GT_PTR32(void) f_0;
} R7uObj_003a79dc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a79dc_object, f_0) == 0x0, "R7uObj_003a79dc_object.f_0");
#endif

typedef struct R7uObj_003a79ec_object {
    GT_PTR32(void) f_0;
} R7uObj_003a79ec_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a79ec_object, f_0) == 0x0, "R7uObj_003a79ec_object.f_0");
#endif

typedef struct R7uObj_003a79fc_object {
    GT_PTR32(void) f_0;
} R7uObj_003a79fc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a79fc_object, f_0) == 0x0, "R7uObj_003a79fc_object.f_0");
#endif

typedef struct R7uObj_003a7ac8_object {
    GT_PTR32(void) f_0;
} R7uObj_003a7ac8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a7ac8_object, f_0) == 0x0, "R7uObj_003a7ac8_object.f_0");
#endif

typedef struct R7uObj_003a7ad8_object {
    GT_PTR32(void) f_0;
} R7uObj_003a7ad8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a7ad8_object, f_0) == 0x0, "R7uObj_003a7ad8_object.f_0");
#endif

typedef struct R7uObj_003a7ae8_object {
    GT_PTR32(void) f_0;
} R7uObj_003a7ae8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a7ae8_object, f_0) == 0x0, "R7uObj_003a7ae8_object.f_0");
#endif

typedef struct R7uObj_003a7af8_object {
    GT_PTR32(void) f_0;
} R7uObj_003a7af8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a7af8_object, f_0) == 0x0, "R7uObj_003a7af8_object.f_0");
#endif

typedef struct R7uObj_003a7b88_object {
    GT_PTR32(void) f_0;
} R7uObj_003a7b88_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a7b88_object, f_0) == 0x0, "R7uObj_003a7b88_object.f_0");
#endif

typedef struct R7uObj_003a7b98_object {
    GT_PTR32(void) f_0;
} R7uObj_003a7b98_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a7b98_object, f_0) == 0x0, "R7uObj_003a7b98_object.f_0");
#endif

typedef struct R7uObj_003a7ba8_object {
    GT_PTR32(void) f_0;
} R7uObj_003a7ba8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a7ba8_object, f_0) == 0x0, "R7uObj_003a7ba8_object.f_0");
#endif

typedef struct R7uObj_003a7bb8_object {
    GT_PTR32(void) f_0;
} R7uObj_003a7bb8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a7bb8_object, f_0) == 0x0, "R7uObj_003a7bb8_object.f_0");
#endif

typedef struct R7uObj_003a7c48_object {
    GT_PTR32(void) f_0;
} R7uObj_003a7c48_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a7c48_object, f_0) == 0x0, "R7uObj_003a7c48_object.f_0");
#endif

typedef struct R7uObj_003a7c58_object {
    GT_PTR32(void) f_0;
} R7uObj_003a7c58_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a7c58_object, f_0) == 0x0, "R7uObj_003a7c58_object.f_0");
#endif

typedef struct R7uObj_003a7c88_value {
    u8 pad_0[80];
    u8 f_50;
} R7uObj_003a7c88_value;

_Static_assert(offsetof(R7uObj_003a7c88_value, f_50) == 0x50, "R7uObj_003a7c88_value.f_50");

typedef struct R7uObj_003a7cbc_object2 {
    s8 f_0;
} R7uObj_003a7cbc_object2;

_Static_assert(offsetof(R7uObj_003a7cbc_object2, f_0) == 0x0, "R7uObj_003a7cbc_object2.f_0");

typedef struct R7uObj_003a7cf4_object2 {
    s8 f_0;
} R7uObj_003a7cf4_object2;

_Static_assert(offsetof(R7uObj_003a7cf4_object2, f_0) == 0x0, "R7uObj_003a7cf4_object2.f_0");

typedef struct R7uObj_003a7d2c_object2 {
    s16 f_0;
} R7uObj_003a7d2c_object2;

_Static_assert(offsetof(R7uObj_003a7d2c_object2, f_0) == 0x0, "R7uObj_003a7d2c_object2.f_0");

typedef struct R7uObj_003a7d64_object {
    GT_PTR32(void) f_0;
} R7uObj_003a7d64_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a7d64_object, f_0) == 0x0, "R7uObj_003a7d64_object.f_0");
#endif

typedef struct R7uObj_003a7d74_object {
    GT_PTR32(void) f_0;
} R7uObj_003a7d74_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a7d74_object, f_0) == 0x0, "R7uObj_003a7d74_object.f_0");
#endif

typedef struct R7uObj_003a7e04_object {
    GT_PTR32(void) f_0;
} R7uObj_003a7e04_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a7e04_object, f_0) == 0x0, "R7uObj_003a7e04_object.f_0");
#endif

typedef struct R7uObj_003a7e14_object {
    GT_PTR32(void) f_0;
} R7uObj_003a7e14_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a7e14_object, f_0) == 0x0, "R7uObj_003a7e14_object.f_0");
#endif

typedef struct R7uObj_003a7e24_value {
    u8 pad_0[252];
    u32 f_fc;
} R7uObj_003a7e24_value;

_Static_assert(offsetof(R7uObj_003a7e24_value, f_fc) == 0xfc, "R7uObj_003a7e24_value.f_fc");

typedef struct R7uObj_003a7e2c_value {
    u8 pad_0[252];
    u32 f_fc;
} R7uObj_003a7e2c_value;

_Static_assert(offsetof(R7uObj_003a7e2c_value, f_fc) == 0xfc, "R7uObj_003a7e2c_value.f_fc");

typedef struct R7uObj_003a7e34_object {
    GT_PTR32(void) f_0;
} R7uObj_003a7e34_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a7e34_object, f_0) == 0x0, "R7uObj_003a7e34_object.f_0");
#endif

typedef struct R7uObj_003a7e44_object {
    GT_PTR32(void) f_0;
} R7uObj_003a7e44_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a7e44_object, f_0) == 0x0, "R7uObj_003a7e44_object.f_0");
#endif

typedef struct R7uObj_003a7ed4_object {
    GT_PTR32(void) f_0;
} R7uObj_003a7ed4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a7ed4_object, f_0) == 0x0, "R7uObj_003a7ed4_object.f_0");
#endif

typedef struct R7uObj_003a7ee4_object {
    GT_PTR32(void) f_0;
} R7uObj_003a7ee4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a7ee4_object, f_0) == 0x0, "R7uObj_003a7ee4_object.f_0");
#endif

typedef struct R7uObj_003a7f80_object {
    GT_PTR32(void) f_0;
} R7uObj_003a7f80_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a7f80_object, f_0) == 0x0, "R7uObj_003a7f80_object.f_0");
#endif

typedef struct R7uObj_003a7f90_object {
    GT_PTR32(void) f_0;
} R7uObj_003a7f90_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a7f90_object, f_0) == 0x0, "R7uObj_003a7f90_object.f_0");
#endif

typedef struct R7uObj_003a7ff8_object {
    GT_PTR32(void) f_0;
} R7uObj_003a7ff8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a7ff8_object, f_0) == 0x0, "R7uObj_003a7ff8_object.f_0");
#endif

typedef struct R7uObj_003a8008_object {
    GT_PTR32(void) f_0;
} R7uObj_003a8008_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a8008_object, f_0) == 0x0, "R7uObj_003a8008_object.f_0");
#endif

typedef struct R7uObj_003a8018_object {
    GT_PTR32(void) f_0;
} R7uObj_003a8018_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a8018_object, f_0) == 0x0, "R7uObj_003a8018_object.f_0");
#endif

typedef struct R7uObj_003a8028_object {
    GT_PTR32(void) f_0;
} R7uObj_003a8028_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a8028_object, f_0) == 0x0, "R7uObj_003a8028_object.f_0");
#endif

typedef struct R7uObj_003a8048_object {
    GT_PTR32(void) f_0;
} R7uObj_003a8048_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a8048_object, f_0) == 0x0, "R7uObj_003a8048_object.f_0");
#endif

typedef struct R7uObj_003a8058_object {
    GT_PTR32(void) f_0;
} R7uObj_003a8058_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a8058_object, f_0) == 0x0, "R7uObj_003a8058_object.f_0");
#endif

typedef struct R7uObj_003a8068_object {
    GT_PTR32(void) f_0;
} R7uObj_003a8068_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a8068_object, f_0) == 0x0, "R7uObj_003a8068_object.f_0");
#endif

typedef struct R7uObj_003a8078_object {
    GT_PTR32(void) f_0;
} R7uObj_003a8078_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a8078_object, f_0) == 0x0, "R7uObj_003a8078_object.f_0");
#endif

typedef struct R7uObj_003a8088_value {
    u8 pad_0[60];
    u32 f_3c;
} R7uObj_003a8088_value;

_Static_assert(offsetof(R7uObj_003a8088_value, f_3c) == 0x3c, "R7uObj_003a8088_value.f_3c");

typedef struct R7uObj_003a8090_object {
    GT_PTR32(void) f_0;
} R7uObj_003a8090_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a8090_object, f_0) == 0x0, "R7uObj_003a8090_object.f_0");
#endif

typedef struct R7uObj_003a80a0_object {
    GT_PTR32(void) f_0;
} R7uObj_003a80a0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a80a0_object, f_0) == 0x0, "R7uObj_003a80a0_object.f_0");
#endif

typedef struct R7uObj_003a80b0_object {
    GT_PTR32(void) f_0;
} R7uObj_003a80b0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a80b0_object, f_0) == 0x0, "R7uObj_003a80b0_object.f_0");
#endif

typedef struct R7uObj_003a80c0_object {
    GT_PTR32(void) f_0;
} R7uObj_003a80c0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a80c0_object, f_0) == 0x0, "R7uObj_003a80c0_object.f_0");
#endif

typedef struct R7uObj_003a8104_object {
    GT_PTR32(void) f_0;
} R7uObj_003a8104_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a8104_object, f_0) == 0x0, "R7uObj_003a8104_object.f_0");
#endif

typedef struct R7uObj_003a8148_object {
    GT_PTR32(void) f_0;
} R7uObj_003a8148_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a8148_object, f_0) == 0x0, "R7uObj_003a8148_object.f_0");
#endif

typedef struct R7uObj_003a818c_object {
    GT_PTR32(void) f_0;
} R7uObj_003a818c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a818c_object, f_0) == 0x0, "R7uObj_003a818c_object.f_0");
#endif

typedef struct R7uObj_003a8284_object2 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
} R7uObj_003a8284_object2;

_Static_assert(offsetof(R7uObj_003a8284_object2, f_0) == 0x0, "R7uObj_003a8284_object2.f_0");
_Static_assert(offsetof(R7uObj_003a8284_object2, f_4) == 0x4, "R7uObj_003a8284_object2.f_4");
_Static_assert(offsetof(R7uObj_003a8284_object2, f_8) == 0x8, "R7uObj_003a8284_object2.f_8");
_Static_assert(offsetof(R7uObj_003a8284_object2, f_c) == 0xc, "R7uObj_003a8284_object2.f_c");

typedef struct R7uObj_003a8284_object3 {
    float f_0;
    float f_4;
    float f_8;
} R7uObj_003a8284_object3;

_Static_assert(offsetof(R7uObj_003a8284_object3, f_0) == 0x0, "R7uObj_003a8284_object3.f_0");
_Static_assert(offsetof(R7uObj_003a8284_object3, f_4) == 0x4, "R7uObj_003a8284_object3.f_4");
_Static_assert(offsetof(R7uObj_003a8284_object3, f_8) == 0x8, "R7uObj_003a8284_object3.f_8");

typedef struct R7uObj_003a8284_object {
    float f_0;
    float f_4;
    float f_8;
} R7uObj_003a8284_object;

_Static_assert(offsetof(R7uObj_003a8284_object, f_0) == 0x0, "R7uObj_003a8284_object.f_0");
_Static_assert(offsetof(R7uObj_003a8284_object, f_4) == 0x4, "R7uObj_003a8284_object.f_4");
_Static_assert(offsetof(R7uObj_003a8284_object, f_8) == 0x8, "R7uObj_003a8284_object.f_8");

typedef struct R7uObj_003a86f4_object {
    GT_PTR32(void) f_0;
} R7uObj_003a86f4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a86f4_object, f_0) == 0x0, "R7uObj_003a86f4_object.f_0");
#endif

typedef struct R7uObj_003a8704_object {
    GT_PTR32(void) f_0;
} R7uObj_003a8704_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a8704_object, f_0) == 0x0, "R7uObj_003a8704_object.f_0");
#endif

typedef struct R7uObj_003a8ae8_object {
    GT_PTR32(void) f_0;
} R7uObj_003a8ae8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a8ae8_object, f_0) == 0x0, "R7uObj_003a8ae8_object.f_0");
#endif

typedef struct R7uObj_003a8af8_object {
    GT_PTR32(void) f_0;
} R7uObj_003a8af8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a8af8_object, f_0) == 0x0, "R7uObj_003a8af8_object.f_0");
#endif

typedef struct R7uObj_003a8b08_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003a8b08_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a8b08_object, f_0) == 0x0, "R7uObj_003a8b08_object.f_0");
_Static_assert(offsetof(R7uObj_003a8b08_object, f_4) == 0x4, "R7uObj_003a8b08_object.f_4");
_Static_assert(offsetof(R7uObj_003a8b08_object, f_8) == 0x8, "R7uObj_003a8b08_object.f_8");
#endif

typedef struct R7uObj_003a8b20_object {
    GT_PTR32(void) f_0;
} R7uObj_003a8b20_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a8b20_object, f_0) == 0x0, "R7uObj_003a8b20_object.f_0");
#endif

typedef struct R7uObj_003a8f28_object {
    GT_PTR32(void) f_0;
} R7uObj_003a8f28_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a8f28_object, f_0) == 0x0, "R7uObj_003a8f28_object.f_0");
#endif

typedef struct R7uObj_003a8f6c_object {
    GT_PTR32(void) f_0;
} R7uObj_003a8f6c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a8f6c_object, f_0) == 0x0, "R7uObj_003a8f6c_object.f_0");
#endif

extern s32 r7u_callee_000844d4(s32);
extern s32 r7u_callee_00090d88(s32 value);
extern s32 r7u_callee_000f5538(s32);
extern s32 r7u_callee_003987d4(void *);
extern s32 r7u_callee_0039c394(void *);
extern s32 r7u_callee_0039c4f4(void *);
extern s32 r7u_callee_0039c654(void *);
extern s32 r7u_callee_0039c7b4(void *);
extern s32 r7u_callee_0039c914(void *);
extern s32 r7u_callee_0039ca74(void *);
extern s32 r7u_callee_0039cbd4(void *);
extern s32 r7u_callee_0039cd34(void *);
extern s32 r7u_callee_0039ce34(void *);
extern s32 r7u_callee_0039cf94(void *);
extern s32 r7u_callee_0039d0f4(void *);
extern s32 r7u_callee_0039d254(void *);
extern u32 r7u_callee2_00397cb8(void);
extern u32 r7u_callee_000830c0(u32, s32);
extern u32 r7u_callee_000842c0(u32, s32);
extern u32 r7u_callee_00084578(u32, s32);
extern u32 r7u_callee_000ca544(void *);
extern u32 r7u_callee_002f426c(float);
extern u32 r7u_callee_0036041c(void *);
extern u32 r7u_callee_00396da8(void);
extern u32 r7u_callee_00397de0(void);
extern u32 r7u_callee_00397ed0(void);
extern u32 r7u_callee_00398ebc(void);
extern u32 r7u_callee_00399090(void);
extern u32 r7u_callee_003992bc(void);
extern u32 r7u_callee_003994e8(void);
extern u32 r7u_callee_00399714(void);
extern u32 r7u_callee_00399958(void);
extern u32 r7u_callee_00399b84(void);
extern u32 r7u_callee_00399db0(void);
extern u32 r7u_callee_0039a208(void);
extern u32 r7u_callee_0039a47c(void);
extern u32 r7u_callee_0039a6a8(void);
extern u32 r7u_callee_0039a8d4(void);
extern u32 r7u_data_0057124c;
extern u32 r7u_data_005712a8;
extern u32 r7u_data_005717dc;
extern u32 r7u_data_005717e0;
extern u32 r7u_data_005717e4;
extern u32 r7u_data_005717e8;
extern u32 r7u_data_005717ec;
extern u32 r7u_data_005717f0;
extern u32 r7u_data_005717f4;
extern u32 r7u_data_005717f8;
extern u32 r7u_data_005717fc;
extern u32 r7u_data_00571800;
extern u32 r7u_data_00571804;
extern u32 r7u_data_00571808;
extern u32 r7u_data_0057180c;
extern u32 r7u_data_00571810;
extern u32 r7u_data_00571814;
extern u32 r7u_data_00571818;
extern u32 r7u_data_0057181c;
extern u32 r7u_data_00571820;
extern u32 r7u_data_00571824;
extern u32 r7u_data_00571828;
extern u32 r7u_data_0057182c;
extern u32 r7u_data_00571830;
extern u32 r7u_data_00571834;
extern u32 r7u_data_00571838;
extern u32 r7u_data_0057183c;
extern u32 r7u_data_00571840;
extern u32 r7u_data_00571844;
extern u32 r7u_data_00571848;
extern u32 r7u_data_0057184c;
extern u32 r7u_data_00571850;
extern u32 r7u_data_00571854;
extern u32 r7u_data_00571858;
extern u32 r7u_data_0057185c;
extern u32 r7u_data_00571860;
extern u32 r7u_data_00571864;
extern u32 r7u_data_00571868;
extern u32 r7u_data_0057186c;
extern u32 r7u_data_00571870;
extern u32 r7u_data_00571874;
extern u32 r7u_data_00571bcc;
extern u32 r7u_data_00571be0;
extern u32 r7u_data_00571c44;
extern u32 r7u_data_00571d58;
extern u32 r7u_data_00571d6c;
extern u32 r7u_data_00571d80;
extern u32 r7u_data_00571d94;
extern u32 r7u_data_00571da8;
extern u32 r7u_data_00571dbc;
extern u32 r7u_data_00571dd0;
extern u32 r7u_data_00571dd4;
extern u32 r7u_data_00571e58;
extern u8 r7u_data_0049c12c;
extern u8 r7u_data_0049c130;
extern u8 r7u_data_0049c164;
extern u8 r7u_data_0049c198;
extern u8 r7u_data_0049c1b0;
extern u8 r7u_data_0049c1b8;
extern u8 r7u_data_0049c1c0;
extern u8 r7u_data_0049c1c4;
extern u8 r7u_data_0049c1cc;
extern u8 r7u_data_0049c1e4;
extern u8 r7u_data_0049c1e8;
extern u8 r7u_data_0049c2ac;
extern u8 r7u_data_0049c380;
extern u8 r7u_data_0049c384;
extern u8 r7u_data_0049c388;
extern u8 r7u_data_004bb5c0;
extern u8 r7u_data_004bb670;
extern u8 r7u_data_004bcfd8;
extern u8 r7u_data_004bd850;
extern u8 r7u_data_00570ff0;
extern u8 r7u_data_005710d0;
extern u8 r7u_data_005710d8;
extern u8 r7u_data_005710e0;
extern u8 r7u_data_005710e8;
extern u8 r7u_data_005710f0;
extern u8 r7u_data_00571258;
extern u8 r7u_data_005712b4;
extern u8 r7u_data_00571408;
extern u8 r7u_data_00571410;
extern u8 r7u_data_00571418;
extern u8 r7u_data_00571420;
extern u8 r7u_data_00571428;
extern u8 r7u_data_00571430;
extern u8 r7u_data_00571438;
extern u8 r7u_data_00571448;
extern u8 r7u_data_00571450;
extern u8 r7u_data_00571458;
extern u8 r7u_data_00571460;
extern u8 r7u_data_00571468;
extern u8 r7u_data_00571470;
extern u8 r7u_data_00571478;
extern u8 r7u_data_00571480;
extern u8 r7u_data_00571488;
extern u8 r7u_data_00571490;
extern u8 r7u_data_00571498;
extern u8 r7u_data_005714a0;
extern u8 r7u_data_005714a8;
extern u8 r7u_data_005714b0;
extern u8 r7u_data_005714e8;
extern u8 r7u_data_005714f0;
extern u8 r7u_data_005714f8;
extern u8 r7u_data_00571508;
extern u8 r7u_data_00571510;
extern u8 r7u_data_00571518;
extern u8 r7u_data_00571520;
extern u8 r7u_data_00571528;
extern u8 r7u_data_00571530;
extern u8 r7u_data_00571538;
extern u8 r7u_data_00571640;
extern u8 r7u_data_00571648;
extern u8 r7u_data_00571678;
extern u8 r7u_data_00571680;
extern u8 r7u_data_00571688;
extern u8 r7u_data_00571690;
extern u8 r7u_data_00571698;
extern u8 r7u_data_005716a0;
extern u8 r7u_data_005716a8;
extern u8 r7u_data_005716b0;
extern u8 r7u_data_005716b8;
extern u8 r7u_data_005716c0;
extern u8 r7u_data_00571700;
extern u8 r7u_data_00571708;
extern u8 r7u_data_00571758;
extern u8 r7u_data_00571760;
extern u8 r7u_data_00571768;
extern u8 r7u_data_00571770;
extern u8 r7u_data_00571778;
extern u8 r7u_data_00571780;
extern u8 r7u_data_00571788;
extern u8 r7u_data_00571790;
extern u8 r7u_data_00571798;
extern u8 r7u_data_005717b8;
extern u8 r7u_data_005717c0;
extern u8 r7u_data_005717c8;
extern u8 r7u_data_00571de8;
extern u8 r7u_data_00571df8;
extern u8 r7u_data_00571e08;
extern u8 r7u_data_00571e38;
extern u8 r7u_data_00571e70;
extern u8 r7u_data_00571e78;
extern u8 r7u_data_00571e88;
extern u8 r7u_data_00571e98;
extern u8 r7u_data_00571ea8;
extern u8 r7u_str_0049c104[];
extern u8 r7u_str_0049c110[];
extern u8 r7u_str_0049c118[];
extern u8 r7u_str_0049c124[];
extern u8 r7u_str_0049c134[];
extern u8 r7u_str_0049c148[];
extern u8 r7u_str_0049c15c[];
extern u8 r7u_str_0049c16c[];
extern u8 r7u_str_0049c184[];
extern u8 r7u_str_0049c18c[];
extern u8 r7u_str_0049c19c[];
extern u8 r7u_str_0049c1a8[];
extern u8 r7u_str_0049c1d4[];
extern u8 r7u_str_0049c1ec[];
extern u8 r7u_str_0049c1f4[];
extern u8 r7u_str_0049c208[];
extern u8 r7u_str_0049c214[];
extern u8 r7u_str_0049c224[];
extern u8 r7u_str_0049c230[];
extern u8 r7u_str_0049c240[];
extern u8 r7u_str_0049c24c[];
extern u8 r7u_str_0049c264[];
extern u8 r7u_str_0049c278[];
extern u8 r7u_str_0049c290[];
extern u8 r7u_str_0049c29c[];
extern u8 r7u_str_0049c2b4[];
extern u8 r7u_str_0049c2bc[];
extern u8 r7u_str_0049c2c8[];
extern u8 r7u_str_0049c2d0[];
extern u8 r7u_str_0049c2d8[];
extern u8 r7u_str_0049c2e4[];
extern void * r7u_callee2_0036041c(void *);
extern void * r7u_callee2_00399090(void);
extern void * r7u_callee2_003992bc(void);
extern void * r7u_callee2_003994e8(void);
extern void * r7u_callee2_00399714(void);
extern void * r7u_callee2_00399958(void);
extern void * r7u_callee2_00399b84(void);
extern void * r7u_callee2_0039a208(void);
extern void * r7u_callee2_0039a47c(void);
extern void * r7u_callee2_0039a6a8(void);
extern void * r7u_callee_0035e344(s32);
extern void * r7u_callee_00397cb8(void);
extern GT_PTR32(void) r7u_ptr_0049c38c;
extern GT_PTR32(void) r7u_ptr_0049c390;
extern GT_PTR32(void) r7u_ptr_0049c394;
extern GT_PTR32(void) r7u_ptr_0049c3b4;
extern GT_PTR32(void) r7u_ptr_004bb368;
extern GT_PTR32(void) r7u_ptr_004bb428;
extern GT_PTR32(void) r7u_ptr_004bb488;
extern GT_PTR32(void) r7u_ptr_004bbf70;
extern GT_PTR32(void) r7u_ptr_004bbf88;
extern GT_PTR32(void) r7u_ptr_004bbfb8;
extern GT_PTR32(void) r7u_ptr_004bc070;
extern GT_PTR32(void) r7u_ptr_004bc0c0;
extern GT_PTR32(void) r7u_ptr_004bc0e8;
extern GT_PTR32(void) r7u_ptr_004bc158;
extern GT_PTR32(void) r7u_ptr_004bc1a8;
extern GT_PTR32(void) r7u_ptr_004bc218;
extern GT_PTR32(void) r7u_ptr_004bc268;
extern GT_PTR32(void) r7u_ptr_004bc320;
extern GT_PTR32(void) r7u_ptr_004bc370;
extern GT_PTR32(void) r7u_ptr_004bc398;
extern GT_PTR32(void) r7u_ptr_004bc3c0;
extern GT_PTR32(void) r7u_ptr_004bc3e8;
extern GT_PTR32(void) r7u_ptr_004bc410;
extern GT_PTR32(void) r7u_ptr_004bc438;
extern GT_PTR32(void) r7u_ptr_004bc460;
extern GT_PTR32(void) r7u_ptr_004bc488;
extern GT_PTR32(void) r7u_ptr_004bc4b0;
extern GT_PTR32(void) r7u_ptr_004bc4d8;
extern GT_PTR32(void) r7u_ptr_004bc500;
extern GT_PTR32(void) r7u_ptr_004bc528;
extern GT_PTR32(void) r7u_ptr_004bc550;
extern GT_PTR32(void) r7u_ptr_004bc578;
extern GT_PTR32(void) r7u_ptr_004bc5a0;
extern GT_PTR32(void) r7u_ptr_004bc610;
extern GT_PTR32(void) r7u_ptr_004bc660;
extern GT_PTR32(void) r7u_ptr_004bc688;
extern GT_PTR32(void) r7u_ptr_004bc6b0;
extern GT_PTR32(void) r7u_ptr_004bc6d8;
extern GT_PTR32(void) r7u_ptr_004bc700;
extern GT_PTR32(void) r7u_ptr_004bc728;
extern GT_PTR32(void) r7u_ptr_004bc750;
extern GT_PTR32(void) r7u_ptr_004bc778;
extern GT_PTR32(void) r7u_ptr_004bc7a0;
extern GT_PTR32(void) r7u_ptr_004bc810;
extern GT_PTR32(void) r7u_ptr_004bc860;
extern GT_PTR32(void) r7u_ptr_004bc888;
extern GT_PTR32(void) r7u_ptr_004bc8b0;
extern GT_PTR32(void) r7u_ptr_004bc8d8;
extern GT_PTR32(void) r7u_ptr_004bc900;
extern GT_PTR32(void) r7u_ptr_004bc928;
extern GT_PTR32(void) r7u_ptr_004bc950;
extern GT_PTR32(void) r7u_ptr_004bc978;
extern GT_PTR32(void) r7u_ptr_004bc9a0;
extern GT_PTR32(void) r7u_ptr_004bc9c8;
extern GT_PTR32(void) r7u_ptr_004bc9f0;
extern GT_PTR32(void) r7u_ptr_004bca18;
extern GT_PTR32(void) r7u_ptr_004bca40;
extern GT_PTR32(void) r7u_ptr_004bca68;
extern GT_PTR32(void) r7u_ptr_004bca90;
extern GT_PTR32(void) r7u_ptr_004bcab8;
extern GT_PTR32(void) r7u_ptr_004bcae0;
extern GT_PTR32(void) r7u_ptr_004bcb08;
extern GT_PTR32(void) r7u_ptr_004bcb30;
extern GT_PTR32(void) r7u_ptr_004bcb58;
extern GT_PTR32(void) r7u_ptr_004bcb80;
extern GT_PTR32(void) r7u_ptr_004bcba8;
extern GT_PTR32(void) r7u_ptr_004bcbd0;
extern GT_PTR32(void) r7u_ptr_004bcc40;
extern GT_PTR32(void) r7u_ptr_004bcc90;
extern GT_PTR32(void) r7u_ptr_004bccb8;
extern GT_PTR32(void) r7u_ptr_004bcce0;
extern GT_PTR32(void) r7u_ptr_004bcd50;
extern GT_PTR32(void) r7u_ptr_004bcda0;
extern GT_PTR32(void) r7u_ptr_004bce10;
extern GT_PTR32(void) r7u_ptr_004bce60;
extern GT_PTR32(void) r7u_ptr_004bced0;
extern GT_PTR32(void) r7u_ptr_004bcef8;
extern GT_PTR32(void) r7u_ptr_004bcf20;
extern GT_PTR32(void) r7u_ptr_004bd100;
extern GT_PTR32(void) r7u_ptr_004bd118;
extern GT_PTR32(void) r7u_ptr_004bd180;
extern GT_PTR32(void) r7u_ptr_004bd198;
extern GT_PTR32(void) r7u_ptr_004bd1b0;
extern GT_PTR32(void) r7u_ptr_004bd238;
extern GT_PTR32(void) r7u_ptr_004bd270;
extern GT_PTR32(void) r7u_ptr_004bd288;
extern GT_PTR32(void) r7u_ptr_004bd390;
extern GT_PTR32(void) r7u_ptr_004bd4c0;
extern GT_PTR32(void) r7u_ptr_004bd4d8;
extern GT_PTR32(void) r7u_ptr_004bd6a0;
extern GT_PTR32(void) r7u_ptr_004bd730;
extern GT_PTR32(void) r7u_ptr_004bd798;
extern GT_PTR32(void) r7u_ptr_004bdaa8;
extern GT_PTR32(void) r7u_ptr_004bdb18;
extern GT_PTR32(void) r7u_ptr_004bdb30;
extern GT_PTR32(void) r7u_ptr_004bdb48;
extern GT_PTR32(void) r7u_ptr_004bdb60;
extern GT_PTR32(void) r7u_ptr_004bdc48;
extern GT_PTR32(void) r7u_ptr_004bdd18;
extern GT_PTR32(void) r7u_ptr_004bdd30;
extern GT_PTR32(void) r7u_ptr_004bdd48;
extern GT_PTR32(void) r7u_ptr_004bdd60;
extern GT_PTR32(void) r7u_ptr_004bdd78;
extern GT_PTR32(void) r7u_ptr_004bdd90;
extern GT_PTR32(void) r7u_ptr_004bddc0;
extern GT_PTR32(void) r7u_ptr_004bddf0;
extern GT_PTR32(void) r7u_ptr_004bdf48;
extern GT_PTR32(void) r7u_ptr_004be008;
extern GT_PTR32(void) r7u_ptr_004be0e8;
extern GT_PTR32(void) r7u_ptr_004be128;
extern GT_PTR32(void) r7u_ptr_004be140;
extern GT_PTR32(void) r7u_ptr_004be158;
extern GT_PTR32(void) r7u_ptr_004be170;
extern GT_PTR32(void) r7u_ptr_004be260;
extern GT_PTR32(void) r7u_ptr_004be288;
extern GT_PTR32(void) r7u_ptr_004be2b0;
extern GT_PTR32(void) r7u_ptr_004be2d8;
extern GT_PTR32(void) r7u_ptr_004be3e0;
extern GT_PTR32(void) r7u_ptr_00571250;
extern GT_PTR32(void) r7u_ptr_00571254;
extern GT_PTR32(void) r7u_ptr_005712ac;
extern GT_PTR32(void) r7u_ptr_005712b0;
extern GT_PTR32(void) r7u_ptr_00571b8c;
extern GT_PTR32(void) r7u_ptr_00571b9c;
extern GT_PTR32(void) r7u_ptr_00571bac;
extern GT_PTR32(void) r7u_ptr_00571bbc;
extern GT_PTR32(void) r7u_ptr_00571bd0;
extern GT_PTR32(void) r7u_ptr_00571be4;
extern GT_PTR32(void) r7u_ptr_00571bf4;
extern GT_PTR32(void) r7u_ptr_00571c04;
extern GT_PTR32(void) r7u_ptr_00571c14;
extern GT_PTR32(void) r7u_ptr_00571c24;
extern GT_PTR32(void) r7u_ptr_00571c34;
extern GT_PTR32(void) r7u_ptr_00571c48;
extern GT_PTR32(void) r7u_ptr_00571c58;
extern GT_PTR32(void) r7u_ptr_00571c68;
extern GT_PTR32(void) r7u_ptr_00571c78;
extern GT_PTR32(void) r7u_ptr_00571c88;
extern GT_PTR32(void) r7u_ptr_00571c98;
extern GT_PTR32(void) r7u_ptr_00571ca8;
extern GT_PTR32(void) r7u_ptr_00571cb8;
extern GT_PTR32(void) r7u_ptr_00571cc8;
extern GT_PTR32(void) r7u_ptr_00571cd8;
extern GT_PTR32(void) r7u_ptr_00571ce8;
extern GT_PTR32(void) r7u_ptr_00571cf8;
extern GT_PTR32(void) r7u_ptr_00571d08;
extern GT_PTR32(void) r7u_ptr_00571d18;
extern GT_PTR32(void) r7u_ptr_00571d28;
extern GT_PTR32(void) r7u_ptr_00571d38;
extern GT_PTR32(void) r7u_ptr_00571d48;
extern GT_PTR32(void) r7u_ptr_00571d5c;
extern GT_PTR32(void) r7u_ptr_00571d70;
extern GT_PTR32(void) r7u_ptr_00571d84;
extern GT_PTR32(void) r7u_ptr_00571d98;
extern GT_PTR32(void) r7u_ptr_00571dac;
extern GT_PTR32(void) r7u_ptr_00571dc0;
extern GT_PTR32(void) r7u_ptr_00571dd8;
extern GT_PTR32(void) r7u_ptr_00571ddc;
extern GT_PTR32(void) r7u_ptr_00571de0;
extern GT_PTR32(void) r7u_ptr_00571df0;
extern GT_PTR32(void) r7u_ptr_00571e00;
extern GT_PTR32(void) r7u_ptr_00571e10;
extern GT_PTR32(void) r7u_ptr_00571e40;
extern GT_PTR32(void) r7u_ptr_00571e5c;
extern GT_PTR32(void) r7u_ptr_00571e60;
extern GT_PTR32(void) r7u_ptr_00571e64;
extern GT_PTR32(void) r7u_ptr_00571e80;
extern GT_PTR32(void) r7u_ptr_00571e84;
extern GT_PTR32(void) r7u_ptr_00571e90;
extern GT_PTR32(void) r7u_ptr_00571ea0;
extern GT_PTR32(void) r7u_ptr_00571eb0;
extern void r7u_callee2_0006bca4(u32, u32, u32, float);
extern void r7u_callee2_0006d04c(u32, u32, u32, float);
extern void r7u_callee2_00080b0c(u32);
extern void r7u_callee2_00360654(void *);
extern void r7u_callee2_00397d70(void *, void *, u32);
extern void r7u_callee2_00398f6c(void *, void *, u32);
extern void r7u_callee2_003995b4(void *, void *, u32);
extern void r7u_callee2_00399e60(void *, void *, u32);
extern void r7u_callee2_0039a548(void *, void *, u32);
extern void r7u_callee2_0039a774(void *, void *, u32);
extern void r7u_callee2_0039a984(void *, void *, u32);
extern void r7u_callee3_00360654(s32);
extern void r7u_callee_0006baf8(u32, u32, u32, float);
extern void r7u_callee_0006bca4(void *, u32, u32, float);
extern void r7u_callee_0006be50(u32, u32, u32, float);
extern void r7u_callee_0006d04c(void *, u32, u32, float);
extern void r7u_callee_00078da4(void *);
extern void r7u_callee_0007b458(u32);
extern void r7u_callee_0007bbe0(u32);
extern void r7u_callee_0007c980(void *, u32, u32, float);
extern void r7u_callee_0007cbac(s32);
extern void r7u_callee_0007e9a0(s32);
extern void r7u_callee_0007eb20(u32, u32, void *);
extern void r7u_callee_0007edc0(void *);
extern void r7u_callee_00080b0c(void *);
extern void r7u_callee_00081eb0(u32);
extern void r7u_callee_000835cc(void *);
extern void *r7u_callee_000845e4(u32, u32, u32);
extern void *r7u_callee_00084694(u32, u32, u32);
extern void r7u_callee_0008479c(void *);
extern void r7u_callee_0008aa68(s32);
extern void r7u_callee_0008fcc0(u32);
extern void r7u_callee_00090028(u32);
extern void r7u_callee_00090cc8(s32, s32);
extern void r7u_callee_000d1cf0(u32);
extern void *r7u_callee_002ee0e8(void *);
extern u32 r7u_callee_002f46dc(void *);
extern void r7u_callee_00314dc4(s32, void *);
extern void r7u_callee_00314dfc(s32);
extern void r7u_callee_0034a734(void *, u32);
extern void r7u_callee_00360494(void *);
extern void r7u_callee_00360654(s32);
extern void r7u_callee_00397d70(void *, u32, u32);
extern void r7u_callee_00398f6c(void *, u32, u32);
extern void r7u_callee_0039915c(void *, u32, u32);
extern void r7u_callee_003991f0(void);
extern void r7u_callee_00399388(void *, u32, u32);
extern void r7u_callee_0039941c(void);
extern void r7u_callee_003995b4(void *, u32, u32);
extern void r7u_callee_00399648(void);
extern void r7u_callee_003997e0(void *, u32, u32);
extern void r7u_callee_0039988c(void);
extern void r7u_callee_00399a24(void *, u32, u32);
extern void r7u_callee_00399ab8(void);
extern void r7u_callee_00399c50(void *, u32, u32);
extern void r7u_callee_00399ce4(void);
extern void r7u_callee_00399e60(void *, u32, u32);
extern void r7u_callee_0039a2d4(void *, u32, u32);
extern void r7u_callee_0039a328(void);
extern void r7u_callee_0039a3b8(void);
extern void r7u_callee_0039a548(void *, u32, u32);
extern void r7u_callee_0039a5dc(void);
extern void r7u_callee_0039a774(void *, u32, u32);
extern void r7u_callee_0039a808(void);
extern void r7u_callee_0039a984(void *, u32, u32);
extern void r7u_callee_0039b91c(void *, void *, u32);
extern void r7u_callee_0039ba0c(void *, void *, u32);
extern void r7u_callee_0039bafc(void *, void *, u32);
extern void r7u_callee_0039bbec(void *, void *, u32);
extern void r7u_callee_0039be00(void *, void *, u32);
extern void r7u_callee_0039be44(void *);
extern void r7u_callee_0039bf6c(void *, void *, u32);
extern void r7u_callee_0039bfd0(void *, void *, u32);
extern void r7u_callee_0039c034(void *, void *, u32);
extern void r7u_callee_0039c098(void *, void *, u32);
extern void r7u_callee_0039c0fc(void *, void *, u32);
extern void r7u_callee_0039c140(void *);
extern void r7u_callee_0039c1cc(void *, void *, u32);
extern void r7u_callee_0039c210(void *);
extern void r7u_callee_0039d454(void *, void *, u32);
extern void r7u_callee_0039d544(void *, void *, u32);
extern void r7u_callee_0039d634(void *, void *, u32);
extern void r7u_callee_0039d920(void *, void *, u32);
extern void r7u_callee_0039da10(void *, void *, u32);
extern void r7u_callee_0039da74(void *, void *, u32);
extern void r7u_callee_0039db64(void *, void *, u32);
extern void r7u_callee_0039dde0(void *, void *, u32);
extern void r7u_callee_0039ded0(void *, void *, u32);
extern void r7u_callee_0039dfc0(void *, void *, u32);
extern void r7u_callee_0039e0b0(void *, void *, u32);
extern void r7u_callee_0039e1a0(void *, void *, u32);
extern void r7u_callee_0039e290(void *, void *, u32);
extern void r7u_callee_0039ecd4(void *, void *, u32);
extern void r7u_callee_0039ed18(u32);
extern void r7u_callee_0039edc4(void *, void *, u32);
extern void r7u_callee_0039ee08(u32);
extern void r7u_callee_0039eeb4(void *, void *, u32);
extern void r7u_callee_0039eef8(u32);
extern void r7u_callee_0039efa4(void *, void *, u32);
extern void r7u_callee_0039efe8(u32);
extern void r7u_callee_0039f094(void *, void *, u32);
extern void r7u_callee_0039f0d8(u32);
extern void r7u_callee_0039f184(void *, void *, u32);
extern void r7u_callee_0039f1c8(u32);
extern void r7u_callee_0039f288(void *, void *, u32);
extern void r7u_callee_0039f2cc(u32);
extern void r7u_callee_0039f38c(void *, void *, u32);
extern void r7u_callee_0039f3d0(u32);
extern void r7u_callee_0039f490(void *, void *, u32);
extern void r7u_callee_0039f4d4(u32);
extern void r7u_callee_0039f594(void *, void *, u32);
extern void r7u_callee_0039f5d8(u32);
extern void r7u_callee_0039f678(u32);
extern void *r7u_callee_003a0f74(void);
extern void *r7u_callee_003a1d8c(void);
extern void *r7u_callee_003a306c(void);
extern void r7u_callee_00324dc4(u32);

R7uObj_00398c58_object *r7u_light_00398c58(R7uObj_00398c58_object *object, u32 value2);
R7uObj_00398e3c_object *r7u_light_00398e3c(R7uObj_00398e3c_object *object, u32 value2, void *value3);
R7uObj_00398fc0_object *r7u_light_00398fc0(R7uObj_00398fc0_object *object, R7uObj_00398fc0_value2 *value2, s32 value3);
R7uObj_00399000_object *r7u_light_00399000(R7uObj_00399000_object *object);
R7uObj_003991b0_object *r7u_light_003991b0(R7uObj_003991b0_object *object, R7uObj_003991b0_value2 *value2, s32 value3);
R7uObj_003993dc_object *r7u_light_003993dc(R7uObj_003993dc_object *object, R7uObj_003993dc_value2 *value2, s32 value3);
R7uObj_00399608_object *r7u_light_00399608(R7uObj_00399608_object *object, R7uObj_00399608_value2 *value2, s32 value3);
R7uObj_00399834_object *r7u_light_00399834(R7uObj_00399834_object *object, R7uObj_00399834_value2 *value2, s32 value3, s32 value4);
R7uObj_00399a78_object *r7u_light_00399a78(R7uObj_00399a78_object *object, R7uObj_00399a78_value2 *value2, s32 value3);
R7uObj_00399ca4_object *r7u_light_00399ca4(R7uObj_00399ca4_object *object, R7uObj_00399ca4_value2 *value2, s32 value3);
R7uObj_00399eb4_object *r7u_light_00399eb4(R7uObj_00399eb4_object *object, R7uObj_00399eb4_value2 *value2, s32 value3);
R7uObj_00399ef4_object *r7u_light_00399ef4(R7uObj_00399ef4_object *object);
R7uObj_0039a59c_object *r7u_light_0039a59c(R7uObj_0039a59c_object *object, R7uObj_0039a59c_value2 *value2, s32 value3);
R7uObj_0039a7c8_object *r7u_light_0039a7c8(R7uObj_0039a7c8_object *object, R7uObj_0039a7c8_value2 *value2, s32 value3);
R7uObj_0039a9d8_object *r7u_light_0039a9d8(R7uObj_0039a9d8_object *object, R7uObj_0039a9d8_value2 *value2, s32 value3);
R7uObj_0039aa18_object *r7u_light_0039aa18(R7uObj_0039aa18_object *object);
R7uObj_0039bee4_object *r7u_light_0039bee4(R7uObj_0039bee4_object *object);
R7uObj_0039c29c_object *r7u_light_0039c29c(R7uObj_0039c29c_object *object);
R7uObj_0039c304_object *r7u_light_0039c304(R7uObj_0039c304_object *object);
R7uObj_0039c494_object *r7u_light_0039c494(R7uObj_0039c494_object *object, u32 value2, void *value3);
R7uObj_0039c5f4_object *r7u_light_0039c5f4(R7uObj_0039c5f4_object *object, u32 value2, void *value3);
R7uObj_0039c754_object *r7u_light_0039c754(R7uObj_0039c754_object *object, u32 value2, void *value3);
R7uObj_0039c8b4_object *r7u_light_0039c8b4(R7uObj_0039c8b4_object *object, u32 value2, void *value3);
R7uObj_0039ca14_object *r7u_light_0039ca14(R7uObj_0039ca14_object *object, u32 value2, void *value3);
R7uObj_0039cb74_object *r7u_light_0039cb74(R7uObj_0039cb74_object *object, u32 value2, void *value3);
R7uObj_0039ccd4_object *r7u_light_0039ccd4(R7uObj_0039ccd4_object *object, u32 value2, void *value3);
R7uObj_0039cf34_object *r7u_light_0039cf34(R7uObj_0039cf34_object *object, u32 value2, void *value3);
R7uObj_0039d094_object *r7u_light_0039d094(R7uObj_0039d094_object *object, u32 value2, void *value3);
R7uObj_0039d1f4_object *r7u_light_0039d1f4(R7uObj_0039d1f4_object *object, u32 value2, void *value3);
R7uObj_0039d354_object *r7u_light_0039d354(R7uObj_0039d354_object *object, u32 value2, void *value3);
R7uObj_0039e4ec_object *r7u_light_0039e4ec(R7uObj_0039e4ec_object *object, R7uObj_0039e4ec_value2 *value2, s32 value3, s32 value4);
R7uObj_0039e534_object *r7u_light_0039e534(R7uObj_0039e534_object *object, R7uObj_0039e534_value2 *value2, s32 value3, s32 value4);
R7uObj_0039e57c_object *r7u_light_0039e57c(R7uObj_0039e57c_object *object, R7uObj_0039e57c_value2 *value2, s32 value3);
R7uObj_0039e5bc_object *r7u_light_0039e5bc(R7uObj_0039e5bc_object *object, R7uObj_0039e5bc_value2 *value2, s32 value3);
R7uObj_0039e5fc_object *r7u_light_0039e5fc(R7uObj_0039e5fc_object *object, R7uObj_0039e5fc_value2 *value2, s32 value3);
R7uObj_0039e63c_object *r7u_light_0039e63c(R7uObj_0039e63c_object *object, R7uObj_0039e63c_value2 *value2, s32 value3);
R7uObj_0039e67c_object *r7u_light_0039e67c(R7uObj_0039e67c_object *object, R7uObj_0039e67c_value2 *value2, s32 value3);
R7uObj_0039e6bc_object *r7u_light_0039e6bc(R7uObj_0039e6bc_object *object, R7uObj_0039e6bc_value2 *value2, s32 value3, s32 value4);
R7uObj_0039e704_object *r7u_light_0039e704(R7uObj_0039e704_object *object, R7uObj_0039e704_value2 *value2, s32 value3, s32 value4);
R7uObj_0039e74c_object *r7u_light_0039e74c(R7uObj_0039e74c_object *object, R7uObj_0039e74c_value2 *value2, s32 value3, s32 value4);
R7uObj_0039e794_object *r7u_light_0039e794(R7uObj_0039e794_object *object, R7uObj_0039e794_value2 *value2, s32 value3, s32 value4);
R7uObj_0039e7dc_object *r7u_light_0039e7dc(R7uObj_0039e7dc_object *object, R7uObj_0039e7dc_value2 *value2, s32 value3, s32 value4);
R7uObj_0039e824_object *r7u_light_0039e824(R7uObj_0039e824_object *object, R7uObj_0039e824_value2 *value2, s32 value3, s32 value4);
R7uObj_0039e86c_object *r7u_light_0039e86c(R7uObj_0039e86c_object *object, R7uObj_0039e86c_value2 *value2, s32 value3);
R7uObj_0039e8ac_object *r7u_light_0039e8ac(R7uObj_0039e8ac_object *object, R7uObj_0039e8ac_value2 *value2, s32 value3);
R7uObj_0039e8ec_object *r7u_light_0039e8ec(R7uObj_0039e8ec_object *object, R7uObj_0039e8ec_value2 *value2, s32 value3);
R7uObj_0039e92c_object *r7u_light_0039e92c(R7uObj_0039e92c_object *object, R7uObj_0039e92c_value2 *value2, s32 value3, s32 value4);
R7uObj_0039e974_object *r7u_light_0039e974(R7uObj_0039e974_object *object, R7uObj_0039e974_value2 *value2, s32 value3);
R7uObj_0039e9b4_object *r7u_light_0039e9b4(R7uObj_0039e9b4_object *object, R7uObj_0039e9b4_value2 *value2, s32 value3);
R7uObj_0039e9f4_object *r7u_light_0039e9f4(R7uObj_0039e9f4_object *object, R7uObj_0039e9f4_value2 *value2, s32 value3);
R7uObj_0039ea34_object *r7u_light_0039ea34(R7uObj_0039ea34_object *object, R7uObj_0039ea34_value2 *value2, s32 value3);
R7uObj_0039ea74_object *r7u_light_0039ea74(R7uObj_0039ea74_object *object, R7uObj_0039ea74_value2 *value2, s32 value3);
R7uObj_0039eab4_object *r7u_light_0039eab4(R7uObj_0039eab4_object *object, R7uObj_0039eab4_value2 *value2, s32 value3);
R7uObj_0039eaf4_object *r7u_light_0039eaf4(R7uObj_0039eaf4_object *object, u32 value2, void *value3);
R7uObj_0039f824_object *r7u_light_0039f824(R7uObj_0039f824_object *object);
s32 r7u_light_003a1388(R7uObj_003a1388_value *value);
s32 r7u_light_003a16c0(R7uObj_003a16c0_value *value);
s32 r7u_light_003a1ee4(s32 value);
u32 *r7u_light_00398130(void);
u32 *r7u_light_00398194(void);
u32 *r7u_light_003981f8(void);
u32 *r7u_light_0039825c(void);
u32 *r7u_light_003982c0(void);
u32 *r7u_light_00398324(void);
u32 *r7u_light_00398388(void);
u32 *r7u_light_003983ec(void);
u32 *r7u_light_00398450(void);
u32 *r7u_light_003984b4(void);
u32 *r7u_light_00398518(void);
u32 *r7u_light_0039857c(void);
u32 *r7u_light_003985e0(void);
u32 *r7u_light_00398644(void);
u32 *r7u_light_003986a8(void);
u32 *r7u_light_0039870c(void);
u32 *r7u_light_00398770(void);
u32 *r7u_light_003988d4(void);
u32 *r7u_light_00398938(void);
u32 *r7u_light_0039899c(void);
u32 *r7u_light_00398a00(void);
u32 *r7u_light_00398a64(void);
u32 *r7u_light_00398ac8(void);
u32 *r7u_light_00398b2c(void);
u32 *r7u_light_00398b90(void);
u32 *r7u_light_00398bf4(void);
u32 *r7u_light_003a0064(void);
u32 *r7u_light_003a0f74(void);
u32 *r7u_light_003a1d8c(void);
u32 *r7u_light_003a2a68(void);
u32 *r7u_light_003a306c(void);
u32 r7u_light_0039fb84(R7uObj_0039fb84_value *value);
u32 r7u_light_0039fb94(void);
u32 r7u_light_0039fb9c(void);
u32 r7u_light_0039fbb8(void);
u32 r7u_light_0039fbc0(R7uObj_0039fbc0_value *value);
u32 r7u_light_003a0694(u32 value, R7uObj_003a0694_value2 *value2, void *object3);
u32 r7u_light_003a080c(R7uObj_003a080c_value *value);
u32 r7u_light_003a0814(R7uObj_003a0814_value *value);
u32 r7u_light_003a0bcc(u32 value);
u32 r7u_light_003a0bd4(void);
u32 r7u_light_003a0bdc(u32 value);
u32 r7u_light_003a0be4(void);
u32 r7u_light_003a0bec(void);
u32 r7u_light_003a0bf4(void);
u32 r7u_light_003a0bfc(void);
u32 r7u_light_003a0c04(void);
u32 r7u_light_003a0c0c(void);
u32 r7u_light_003a0c14(void);
u32 r7u_light_003a0c1c(void);
u32 r7u_light_003a0c24(void);
u32 r7u_light_003a0c2c(void);
u32 r7u_light_003a0c34(void);
u32 r7u_light_003a0c3c(void);
u32 r7u_light_003a0c50(void);
u32 r7u_light_003a0c58(void);
u32 r7u_light_003a0c60(void);
u32 r7u_light_003a0c68(void);
u32 r7u_light_003a0c70(void);
u32 r7u_light_003a0c78(void);
u32 r7u_light_003a0c80(void);
u32 r7u_light_003a0c88(void);
u32 r7u_light_003a0c9c(void);
u32 r7u_light_003a0ca4(void);
u32 r7u_light_003a0cac(void);
u32 r7u_light_003a0cb4(void);
u32 r7u_light_003a0cbc(void);
u32 r7u_light_003a0cc4(void);
u32 r7u_light_003a0ccc(void);
u32 r7u_light_003a0cd4(void);
u32 r7u_light_003a0cdc(void);
u32 r7u_light_003a0cf0(void);
u32 r7u_light_003a1154(u32 value);
u32 r7u_light_003a115c(u32 value);
u32 r7u_light_003a1164(u32 value);
u32 r7u_light_003a116c(void);
u32 r7u_light_003a1d7c(u32 value);
u32 r7u_light_003a1d84(void);
u32 r7u_light_003a1e8c(u32 value);
u32 r7u_light_003a1e94(void);
u32 r7u_light_003a1ebc(R7uObj_003a1ebc_value *value, float fvalue2);
u32 r7u_light_003a1edc(void);
u32 r7u_light_003a20c4(R7uObj_003a20c4_value *value);
u32 r7u_light_003a20d4(R7uObj_003a20d4_value *value);
u32 r7u_light_003a20dc(void);
u32 r7u_light_003a20e4(void);
u32 r7u_light_003a2100(void);
u32 r7u_light_003a3670(void);
u32 r7u_light_003a6378(void);
u32 r7u_light_003a6380(void);
u32 r7u_light_003a63bc(R7uObj_003a63bc_value *value, u32 value2);
u32 r7u_light_003a63dc(R7uObj_003a63dc_value *value, u32 value2);
u32 r7u_light_003a63fc(R7uObj_003a63fc_value *value, u32 value2);
u32 r7u_light_003a641c(R7uObj_003a641c_value *value);
u32 r7u_light_003a643c(void);
u32 r7u_light_003a764c(void);
u32 r7u_light_003a7c68(void);
u32 r7u_light_003a7e24(R7uObj_003a7e24_value *value);
u32 r7u_light_003a7fa0(void);
u32 r7u_light_003a7fa8(void);
u32 r7u_light_003a7fb0(void);
u32 r7u_light_003a7fb8(void);
u32 r7u_light_003a7fc8(void);
u32 r7u_light_003a7fd0(void);
float r7u_light_003a7fe0(void);
u32 r7u_light_003a7fe8(void);
float r7u_light_003a8038(void);
u32 r7u_light_003a8088(R7uObj_003a8088_value *value);
u64 r7u_light_003a0c44(R7uObj_003a0c44_value *value);
u64 r7u_light_003a0c90(void);
u64 r7u_light_003a0ce4(void);
u64 r7u_light_003a0d08(void);
u8 *r7u_light_003a0530(void);
u8 *r7u_light_003a053c(void);
u8 *r7u_light_003a0548(void);
u32 r7u_light_0039fb8c(R7uObj_0039fb8c_value *value);
u32 r7u_light_003a20cc(R7uObj_003a20cc_value *value);
u32 r7u_light_003a7c88(R7uObj_003a7c88_value *value);
GT_PTR32(void) *r7u_light_003a0554(void);
GT_PTR32(void) *r7u_light_003a0560(void);
GT_PTR32(void) *r7u_light_003a05d0(void);
GT_PTR32(void) *r7u_light_003a0688(void);
GT_PTR32(void) *r7u_light_003a0720(void);
GT_PTR32(void) *r7u_light_003a081c(void);
GT_PTR32(void) *r7u_light_003a096c(void);
GT_PTR32(void) *r7u_light_003a1310(void);
GT_PTR32(void) *r7u_light_003a661c(void);
GT_PTR32(void) *r7u_light_003a6694(void);
GT_PTR32(void) *r7u_light_003a7840(void);
GT_PTR32(void) *r7u_light_003a7954(void);
GT_PTR32(void) *r7u_light_003a7a50(void);
void *r7u_light_003a07e0(void *value, s32 value2);
void *r7u_light_003a13a0(void *value, s32 value2);
void fn_str_ambientrgba_0039be44(void);
void fn_str_basenear_0039e360(void);
void fn_str_brakeglowrate_0039e004(void);
void fn_str_carlodbase_0039df14(void);
void fn_str_clearbeforemakeenvmap_0039b960(void);
void fn_str_clearcolor_0039bb40(void);
void fn_str_constant_attenuation_0039eef8(void);
void fn_str_envmaprate_0039e0f4(void);
void fn_str_extraset_003991f0(void);
void fn_str_lightemissionrate_0039de24(void);
void fn_str_linear_attenuation_0039ee08(void);
void fn_str_nearadjcurve_0039e2d4(void);
void fn_str_parametersetdata_0039a3b8(void);
void fn_str_position_0039f678(void);
void fn_str_quadratic_attenuation_0039ed18(void);
void fn_str_simpleparameterset_0039a328(void);
void fn_str_specular_0039f3d0(void);
void fn_str_spot_cutoff_0039efe8(void);
void fn_str_spot_exponent_0039f0d8(void);
void fn_str_worldcarlight_0039d964(void);
void fn_str_worldlight_00399648(void);
void r7u_light_00398e9c(R7uObj_00398e9c_object *object);
void r7u_light_00398eac(R7uObj_00398eac_object *object);
void *r7u_light_00398f6c(R7uObj_00398f6c_object *object, u32 value2);
void r7u_light_00399070(R7uObj_00399070_object *object);
void r7u_light_00399080(R7uObj_00399080_object *object);
void *r7u_light_0039915c(R7uObj_0039915c_object *object, u32 value2);
void r7u_light_0039929c(R7uObj_0039929c_object *object);
void r7u_light_003992ac(R7uObj_003992ac_object *object);
void *r7u_light_00399388(R7uObj_00399388_object *object, u32 value2);
void r7u_light_0039941c(void);
void r7u_light_003994c8(R7uObj_003994c8_object *object);
void r7u_light_003994d8(R7uObj_003994d8_object *object);
void *r7u_light_003995b4(R7uObj_003995b4_object *object, u32 value2);
void r7u_light_003996f4(R7uObj_003996f4_object *object);
void r7u_light_00399704(R7uObj_00399704_object *object);
void *r7u_light_003997e0(R7uObj_003997e0_object *object, u32 value2);
void r7u_light_0039988c(void);
void r7u_light_00399938(R7uObj_00399938_object *object);
void r7u_light_00399948(R7uObj_00399948_object *object);
void *r7u_light_00399a24(R7uObj_00399a24_object *object, u32 value2);
void r7u_light_00399ab8(void);
void r7u_light_00399b64(R7uObj_00399b64_object *object);
void r7u_light_00399b74(R7uObj_00399b74_object *object);
void *r7u_light_00399c50(R7uObj_00399c50_object *object, u32 value2);
void r7u_light_00399ce4(void);
void r7u_light_00399d90(R7uObj_00399d90_object *object);
void r7u_light_00399da0(R7uObj_00399da0_object *object);
void *r7u_light_00399e60(R7uObj_00399e60_object *object, u32 value2);
void r7u_light_0039a1e8(R7uObj_0039a1e8_object *object);
void r7u_light_0039a1f8(R7uObj_0039a1f8_object *object);
void *r7u_light_0039a2d4(R7uObj_0039a2d4_object *object, u32 value2);
void r7u_light_0039a45c(R7uObj_0039a45c_object *object);
void r7u_light_0039a46c(R7uObj_0039a46c_object *object);
void *r7u_light_0039a548(R7uObj_0039a548_object *object, u32 value2);
void r7u_light_0039a5dc(void);
void r7u_light_0039a688(R7uObj_0039a688_object *object);
void r7u_light_0039a698(R7uObj_0039a698_object *object);
void *r7u_light_0039a774(R7uObj_0039a774_object *object, u32 value2);
void r7u_light_0039a808(void);
void r7u_light_0039a8b4(R7uObj_0039a8b4_object *object);
void r7u_light_0039a8c4(R7uObj_0039a8c4_object *object);
void *r7u_light_0039a984(R7uObj_0039a984_object *object, u32 value2);
void r7u_light_0039aa88(R7uObj_0039aa88_object *object);
void r7u_light_0039aa98(R7uObj_0039aa98_object *object);
void r7u_light_0039af34(R7uObj_0039af34_object *object);
void r7u_light_0039af44(R7uObj_0039af44_object *object);
void r7u_light_0039afc8(R7uObj_0039afc8_object *object);
void r7u_light_0039afd8(R7uObj_0039afd8_object *object);
void r7u_light_0039b074(R7uObj_0039b074_object *object);
void r7u_light_0039b084(R7uObj_0039b084_object *object);
void r7u_light_0039b118(R7uObj_0039b118_object *object);
void r7u_light_0039b128(R7uObj_0039b128_object *object);
void r7u_light_0039b1c4(R7uObj_0039b1c4_object *object);
void r7u_light_0039b1d4(R7uObj_0039b1d4_object *object);
void r7u_light_0039b28c(R7uObj_0039b28c_object *object);
void r7u_light_0039b29c(R7uObj_0039b29c_object *object);
void r7u_light_0039b350(R7uObj_0039b350_object *object);
void r7u_light_0039b360(R7uObj_0039b360_object *object);
void r7u_light_0039b414(R7uObj_0039b414_object *object);
void r7u_light_0039b424(R7uObj_0039b424_object *object);
void r7u_light_0039b4a8(R7uObj_0039b4a8_object *object);
void r7u_light_0039b4b8(R7uObj_0039b4b8_object *object);
void r7u_light_0039b580(R7uObj_0039b580_object *object);
void r7u_light_0039b590(R7uObj_0039b590_object *object);
void r7u_light_0039b614(R7uObj_0039b614_object *object);
void r7u_light_0039b624(R7uObj_0039b624_object *object);
void r7u_light_0039b6a8(R7uObj_0039b6a8_object *object);
void r7u_light_0039b6b8(R7uObj_0039b6b8_object *object);
void r7u_light_0039b73c(R7uObj_0039b73c_object *object);
void r7u_light_0039b74c(R7uObj_0039b74c_object *object);
void r7u_light_0039b75c(R7uObj_0039b75c_object *object);
void r7u_light_0039b76c(R7uObj_0039b76c_object *object);
void r7u_light_0039b77c(R7uObj_0039b77c_object *object);
void r7u_light_0039b78c(R7uObj_0039b78c_object *object);
void r7u_light_0039b79c(R7uObj_0039b79c_object *object);
void r7u_light_0039b7ac(R7uObj_0039b7ac_object *object);
void r7u_light_0039b7bc(R7uObj_0039b7bc_object *object);
void r7u_light_0039b7cc(R7uObj_0039b7cc_object *object);
void r7u_light_0039b7dc(R7uObj_0039b7dc_object *object);
void r7u_light_0039b7ec(R7uObj_0039b7ec_object *object);
void r7u_light_0039b7fc(R7uObj_0039b7fc_object *object);
void r7u_light_0039b80c(R7uObj_0039b80c_object *object);
void r7u_light_0039b81c(R7uObj_0039b81c_object *object);
void r7u_light_0039b82c(R7uObj_0039b82c_object *object);
void r7u_light_0039b83c(R7uObj_0039b83c_object *object);
void r7u_light_0039b84c(R7uObj_0039b84c_object *object);
void r7u_light_0039b85c(R7uObj_0039b85c_object *object);
void r7u_light_0039b86c(R7uObj_0039b86c_object *object);
void r7u_light_0039b87c(R7uObj_0039b87c_object *object);
void r7u_light_0039b88c(R7uObj_0039b88c_object *object);
void r7u_light_0039b89c(R7uObj_0039b89c_object *object);
void r7u_light_0039b8ac(R7uObj_0039b8ac_object *object);
void r7u_light_0039b8bc(R7uObj_0039b8bc_object *object);
void r7u_light_0039b8cc(R7uObj_0039b8cc_object *object);
void r7u_light_0039b8dc(R7uObj_0039b8dc_object *object);
void r7u_light_0039b8ec(R7uObj_0039b8ec_object *object);
void r7u_light_0039b8fc(R7uObj_0039b8fc_object *object);
void r7u_light_0039b90c(R7uObj_0039b90c_object *object);
void r7u_light_0039b91c(R7uObj_0039b91c_object *object, u32 value2, u32 value3);
void r7u_light_0039b9ec(R7uObj_0039b9ec_object *object);
void r7u_light_0039b9fc(R7uObj_0039b9fc_object *object);
void r7u_light_0039ba0c(R7uObj_0039ba0c_object *object, u32 value2, u32 value3);
void r7u_light_0039ba50(void);
void r7u_light_0039badc(R7uObj_0039badc_object *object);
void r7u_light_0039baec(R7uObj_0039baec_object *object);
void r7u_light_0039bafc(R7uObj_0039bafc_object *object, u32 value2, u32 value3);
void r7u_light_0039bbcc(R7uObj_0039bbcc_object *object);
void r7u_light_0039bbdc(R7uObj_0039bbdc_object *object);
void r7u_light_0039bbec(R7uObj_0039bbec_object *object, u32 value2, u32 value3);
void r7u_light_0039bc30(void);
void r7u_light_0039bde0(R7uObj_0039bde0_object *object);
void r7u_light_0039bdf0(R7uObj_0039bdf0_object *object);
void r7u_light_0039be00(R7uObj_0039be00_object *object, u32 value2, u32 value3);
void r7u_light_0039bf4c(R7uObj_0039bf4c_object *object);
void r7u_light_0039bf5c(R7uObj_0039bf5c_object *object);
void r7u_light_0039bf6c(R7uObj_0039bf6c_object *object, u32 value2, u32 value3);
void r7u_light_0039bfb0(R7uObj_0039bfb0_object *object);
void r7u_light_0039bfc0(R7uObj_0039bfc0_object *object);
void r7u_light_0039bfd0(R7uObj_0039bfd0_object *object, u32 value2, u32 value3);
void r7u_light_0039c014(R7uObj_0039c014_object *object);
void r7u_light_0039c024(R7uObj_0039c024_object *object);
void r7u_light_0039c034(R7uObj_0039c034_object *object, u32 value2, u32 value3);
void r7u_light_0039c078(R7uObj_0039c078_object *object);
void r7u_light_0039c088(R7uObj_0039c088_object *object);
void r7u_light_0039c098(R7uObj_0039c098_object *object, u32 value2, u32 value3);
void r7u_light_0039c0dc(R7uObj_0039c0dc_object *object);
void r7u_light_0039c0ec(R7uObj_0039c0ec_object *object);
void r7u_light_0039c0fc(R7uObj_0039c0fc_object *object, u32 value2, u32 value3);
void r7u_light_0039c140(void);
void r7u_light_0039c1cc(R7uObj_0039c1cc_object *object, u32 value2, u32 value3);
void r7u_light_0039c210(void);
void r7u_light_0039c374(R7uObj_0039c374_object *object);
void r7u_light_0039c384(R7uObj_0039c384_object *object);
void r7u_light_0039d3b4(R7uObj_0039d3b4_object *object);
void r7u_light_0039d3c4(R7uObj_0039d3c4_object *object);
void r7u_light_0039d3d4(R7uObj_0039d3d4_object *object);
void r7u_light_0039d3e4(R7uObj_0039d3e4_object *object);
void r7u_light_0039d3f4(R7uObj_0039d3f4_object *object);
void r7u_light_0039d404(R7uObj_0039d404_object *object);
void r7u_light_0039d414(R7uObj_0039d414_object *object);
void r7u_light_0039d424(R7uObj_0039d424_object *object);
void r7u_light_0039d434(R7uObj_0039d434_object *object);
void r7u_light_0039d444(R7uObj_0039d444_object *object);
void r7u_light_0039d454(R7uObj_0039d454_object *object, u32 value2, u32 value3);
void r7u_light_0039d498(void);
void r7u_light_0039d524(R7uObj_0039d524_object *object);
void r7u_light_0039d534(R7uObj_0039d534_object *object);
void r7u_light_0039d544(R7uObj_0039d544_object *object, u32 value2, u32 value3);
void r7u_light_0039d588(void);
void r7u_light_0039d614(R7uObj_0039d614_object *object);
void r7u_light_0039d624(R7uObj_0039d624_object *object);
void r7u_light_0039d634(R7uObj_0039d634_object *object, u32 value2, u32 value3);
void r7u_light_0039d678(void);
void r7u_light_0039d704(void);
void r7u_light_0039d840(R7uObj_0039d840_object *object);
void r7u_light_0039d850(R7uObj_0039d850_object *object);
void r7u_light_0039d860(R7uObj_0039d860_object *object);
void r7u_light_0039d870(R7uObj_0039d870_object *object);
void r7u_light_0039d880(R7uObj_0039d880_object *object);
void r7u_light_0039d890(R7uObj_0039d890_object *object);
void r7u_light_0039d8a0(R7uObj_0039d8a0_object *object);
void r7u_light_0039d8b0(R7uObj_0039d8b0_object *object);
void r7u_light_0039d8c0(R7uObj_0039d8c0_object *object);
void r7u_light_0039d8d0(R7uObj_0039d8d0_object *object);
void r7u_light_0039d8e0(R7uObj_0039d8e0_object *object);
void r7u_light_0039d8f0(R7uObj_0039d8f0_object *object);
void r7u_light_0039d900(R7uObj_0039d900_object *object);
void r7u_light_0039d910(R7uObj_0039d910_object *object);
void r7u_light_0039d920(R7uObj_0039d920_object *object, u32 value2, u32 value3);
void r7u_light_0039d9f0(R7uObj_0039d9f0_object *object);
void r7u_light_0039da00(R7uObj_0039da00_object *object);
void r7u_light_0039da10(R7uObj_0039da10_object *object, u32 value2, u32 value3);
void r7u_light_0039da54(R7uObj_0039da54_object *object);
void r7u_light_0039da64(R7uObj_0039da64_object *object);
void r7u_light_0039da74(R7uObj_0039da74_object *object, u32 value2, u32 value3);
void r7u_light_0039dab8(void);
void r7u_light_0039db44(R7uObj_0039db44_object *object);
void r7u_light_0039db54(R7uObj_0039db54_object *object);
void r7u_light_0039db64(R7uObj_0039db64_object *object, u32 value2, u32 value3);
void r7u_light_0039dba8(void);
void r7u_light_0039dc34(void);
void r7u_light_0039dcc0(R7uObj_0039dcc0_object *object);
void r7u_light_0039dcd0(R7uObj_0039dcd0_object *object);
void r7u_light_0039dce0(R7uObj_0039dce0_object *object);
void r7u_light_0039dcf0(R7uObj_0039dcf0_object *object);
void r7u_light_0039dd00(R7uObj_0039dd00_object *object);
void r7u_light_0039dd10(R7uObj_0039dd10_object *object);
void r7u_light_0039dd20(R7uObj_0039dd20_object *object);
void r7u_light_0039dd30(R7uObj_0039dd30_object *object);
void r7u_light_0039dd40(R7uObj_0039dd40_object *object);
void r7u_light_0039dd50(R7uObj_0039dd50_object *object);
void r7u_light_0039dd60(R7uObj_0039dd60_object *object);
void r7u_light_0039dd70(R7uObj_0039dd70_object *object);
void r7u_light_0039dd80(R7uObj_0039dd80_object *object);
void r7u_light_0039dd90(R7uObj_0039dd90_object *object);
void r7u_light_0039dda0(R7uObj_0039dda0_object *object);
void r7u_light_0039ddb0(R7uObj_0039ddb0_object *object);
void r7u_light_0039ddc0(R7uObj_0039ddc0_object *object);
void r7u_light_0039ddd0(R7uObj_0039ddd0_object *object);
void r7u_light_0039dde0(R7uObj_0039dde0_object *object, u32 value2, u32 value3);
void r7u_light_0039deb0(R7uObj_0039deb0_object *object);
void r7u_light_0039dec0(R7uObj_0039dec0_object *object);
void r7u_light_0039ded0(R7uObj_0039ded0_object *object, u32 value2, u32 value3);
void r7u_light_0039dfa0(R7uObj_0039dfa0_object *object);
void r7u_light_0039dfb0(R7uObj_0039dfb0_object *object);
void r7u_light_0039dfc0(R7uObj_0039dfc0_object *object, u32 value2, u32 value3);
void r7u_light_0039e090(R7uObj_0039e090_object *object);
void r7u_light_0039e0a0(R7uObj_0039e0a0_object *object);
void r7u_light_0039e0b0(R7uObj_0039e0b0_object *object, u32 value2, u32 value3);
void r7u_light_0039e180(R7uObj_0039e180_object *object);
void r7u_light_0039e190(R7uObj_0039e190_object *object);
void r7u_light_0039e1a0(R7uObj_0039e1a0_object *object, u32 value2, u32 value3);
void r7u_light_0039e1e4(void);
void r7u_light_0039e270(R7uObj_0039e270_object *object);
void r7u_light_0039e280(R7uObj_0039e280_object *object);
void r7u_light_0039e290(R7uObj_0039e290_object *object, u32 value2, u32 value3);
void r7u_light_0039e4cc(R7uObj_0039e4cc_object *object);
void r7u_light_0039e4dc(R7uObj_0039e4dc_object *object);
void r7u_light_0039eb54(R7uObj_0039eb54_object *object);
void r7u_light_0039eb64(R7uObj_0039eb64_object *object);
void r7u_light_0039eb74(R7uObj_0039eb74_object *object);
void r7u_light_0039eb84(R7uObj_0039eb84_object *object);
void r7u_light_0039eb94(R7uObj_0039eb94_object *object);
void r7u_light_0039eba4(R7uObj_0039eba4_object *object);
void r7u_light_0039ebb4(R7uObj_0039ebb4_object *object);
void r7u_light_0039ebc4(R7uObj_0039ebc4_object *object);
void r7u_light_0039ebd4(R7uObj_0039ebd4_object *object);
void r7u_light_0039ebe4(R7uObj_0039ebe4_object *object);
void r7u_light_0039ebf4(R7uObj_0039ebf4_object *object);
void r7u_light_0039ec04(R7uObj_0039ec04_object *object);
void r7u_light_0039ec14(R7uObj_0039ec14_object *object);
void r7u_light_0039ec24(R7uObj_0039ec24_object *object);
void r7u_light_0039ec34(R7uObj_0039ec34_object *object);
void r7u_light_0039ec44(R7uObj_0039ec44_object *object);
void r7u_light_0039ec54(R7uObj_0039ec54_object *object);
void r7u_light_0039ec64(R7uObj_0039ec64_object *object);
void r7u_light_0039ec74(R7uObj_0039ec74_object *object);
void r7u_light_0039ec84(R7uObj_0039ec84_object *object);
void r7u_light_0039ec94(R7uObj_0039ec94_object *object);
void r7u_light_0039eca4(R7uObj_0039eca4_object *object);
void r7u_light_0039ecb4(R7uObj_0039ecb4_object *object);
void r7u_light_0039ecc4(R7uObj_0039ecc4_object *object);
void r7u_light_0039ecd4(R7uObj_0039ecd4_object *object, u32 value2, u32 value3);
void r7u_light_0039eda4(R7uObj_0039eda4_object *object);
void r7u_light_0039edb4(R7uObj_0039edb4_object *object);
void r7u_light_0039edc4(R7uObj_0039edc4_object *object, u32 value2, u32 value3);
void r7u_light_0039ee94(R7uObj_0039ee94_object *object);
void r7u_light_0039eea4(R7uObj_0039eea4_object *object);
void r7u_light_0039eeb4(R7uObj_0039eeb4_object *object, u32 value2, u32 value3);
void r7u_light_0039ef84(R7uObj_0039ef84_object *object);
void r7u_light_0039ef94(R7uObj_0039ef94_object *object);
void r7u_light_0039efa4(R7uObj_0039efa4_object *object, u32 value2, u32 value3);
void r7u_light_0039f074(R7uObj_0039f074_object *object);
void r7u_light_0039f084(R7uObj_0039f084_object *object);
void r7u_light_0039f094(R7uObj_0039f094_object *object, u32 value2, u32 value3);
void r7u_light_0039f164(R7uObj_0039f164_object *object);
void r7u_light_0039f174(R7uObj_0039f174_object *object);
void r7u_light_0039f184(R7uObj_0039f184_object *object, u32 value2, u32 value3);
void r7u_light_0039f1c8(void);
void r7u_light_0039f268(R7uObj_0039f268_object *object);
void r7u_light_0039f278(R7uObj_0039f278_object *object);
void r7u_light_0039f288(R7uObj_0039f288_object *object, u32 value2, u32 value3);
void r7u_light_0039f2cc(void);
void r7u_light_0039f36c(R7uObj_0039f36c_object *object);
void r7u_light_0039f37c(R7uObj_0039f37c_object *object);
void r7u_light_0039f38c(R7uObj_0039f38c_object *object, u32 value2, u32 value3);
void r7u_light_0039f470(R7uObj_0039f470_object *object);
void r7u_light_0039f480(R7uObj_0039f480_object *object);
void r7u_light_0039f490(R7uObj_0039f490_object *object, u32 value2, u32 value3);
void r7u_light_0039f4d4(void);
void r7u_light_0039f574(R7uObj_0039f574_object *object);
void r7u_light_0039f584(R7uObj_0039f584_object *object);
void r7u_light_0039f594(R7uObj_0039f594_object *object, u32 value2, u32 value3);
void r7u_light_0039f5d8(void);
void r7u_light_0039f718(s32 value);
void r7u_light_0039fab4(R7uObj_0039fab4_object *object);
void r7u_light_0039fac4(R7uObj_0039fac4_object *object);
void r7u_light_003a02b0(R7uObj_003a02b0_object *object);
void r7u_light_003a02c0(R7uObj_003a02c0_object *object);
void r7u_light_003a0510(R7uObj_003a0510_object *object);
void r7u_light_003a0520(R7uObj_003a0520_object *object);
void r7u_light_003a056c(R7uObj_003a056c_object *object);
void r7u_light_003a057c(R7uObj_003a057c_object *object);
void r7u_light_003a058c(u32 value, void *value2, u32 value3, float fvalue4);
void r7u_light_003a0648(R7uObj_003a0648_object *object);
void r7u_light_003a0658(R7uObj_003a0658_object *object);
void r7u_light_003a0668(R7uObj_003a0668_object *object);
void r7u_light_003a0678(R7uObj_003a0678_object *object);
void r7u_light_003a06a4(R7uObj_003a06a4_object *object);
void r7u_light_003a06b4(R7uObj_003a06b4_object *object);
void r7u_light_003a06c4(u32 value, void *value2);
void r7u_light_003a0798(R7uObj_003a0798_object *object);
void r7u_light_003a07a8(R7uObj_003a07a8_object *object);
void r7u_light_003a07b8(s32 value);
void r7u_light_003a07c0(R7uObj_003a07c0_object *object);
void r7u_light_003a07d0(R7uObj_003a07d0_object *object);
void r7u_light_003a08e0(R7uObj_003a08e0_object *object);
void r7u_light_003a08f0(R7uObj_003a08f0_object *object);
void r7u_light_003a0900(u32 value, s32 value2, u32 value3, float fvalue4);
void r7u_light_003a0a08(R7uObj_003a0a08_object *object);
void r7u_light_003a0a18(R7uObj_003a0a18_object *object);
void r7u_light_003a0a28(R7uObj_003a0a28_object *object);
void r7u_light_003a0a38(R7uObj_003a0a38_object *object);
void r7u_light_003a0a50(s32 value);
void r7u_light_003a0a58(R7uObj_003a0a58_object *object);
void r7u_light_003a0a68(R7uObj_003a0a68_object *object);
void r7u_light_003a0cf8(R7uObj_003a0cf8_object *object);
void r7u_light_003a0d30(R7uObj_003a0d30_object *object);
void r7u_light_003a0d40(R7uObj_003a0d40_object *object);
void r7u_light_003a0dec(R7uObj_003a0dec_object *object);
void r7u_light_003a0dfc(R7uObj_003a0dfc_object *object);
void r7u_light_003a0e0c(R7uObj_003a0e0c_object *object);
void r7u_light_003a0e1c(R7uObj_003a0e1c_object *object);
void r7u_light_003a0e2c(R7uObj_003a0e2c_object *object);
void r7u_light_003a0e3c(R7uObj_003a0e3c_object *object);
void r7u_light_003a0e4c(R7uObj_003a0e4c_object *object);
void r7u_light_003a0e5c(R7uObj_003a0e5c_object *object);
void r7u_light_003a0e6c(R7uObj_003a0e6c_object *object);
void *r7u_light_003a0fe8(void);
void r7u_light_003a10f0(u32 value, s32 value2);
void r7u_light_003a1134(R7uObj_003a1134_object *object);
void r7u_light_003a1144(R7uObj_003a1144_object *object);
void r7u_light_003a11a0(R7uObj_003a11a0_object *object);
void r7u_light_003a11b0(R7uObj_003a11b0_object *object);
void r7u_light_003a140c(R7uObj_003a140c_object *object);
void r7u_light_003a141c(R7uObj_003a141c_object *object);
void r7u_light_003a142c(u32 value, s32 value2);
void r7u_light_003a1934(R7uObj_003a1934_object *object);
void r7u_light_003a1944(R7uObj_003a1944_object *object);
void *r7u_light_003a1e84(void);
u32 r7u_light_003a1f5c(R7uObj_003a1f5c_object *object);
void *r7u_light_003a2068(R7uObj_003a2068_object *object);
void r7u_light_003a20bc(void);
void *r7u_light_003a2b60(R7uObj_003a2b60_object *object);
void *r7u_light_003a2c1c(R7uObj_003a2c1c_object *object);
void *r7u_light_003a3164(void);
void r7u_light_003a33e4(R7uObj_003a33e4_object *object);
void r7u_light_003a33f4(R7uObj_003a33f4_object *object);
void r7u_light_003a3650(R7uObj_003a3650_object *object);
void r7u_light_003a3660(R7uObj_003a3660_object *object);
void r7u_light_003a3678(R7uObj_003a3678_object *object);
void r7u_light_003a3688(R7uObj_003a3688_object *object);
void r7u_light_003a3698(void);
void r7u_light_003a36a0(void);
void r7u_light_003a36a8(void);
void r7u_light_003a36b0(void);
void r7u_light_003a3ac8(void *value, void *value2);
void r7u_light_003a4d78(void);
u32 r7u_light_003a4d80(s32 value);
u32 r7u_light_003a4d88(s32 value);
void *r7u_light_003a4e48(u32 value, s32 value2, u32 value3);
void *r7u_light_003a4e58(u32 value, s32 value2, u32 value3);
void r7u_light_003a4f6c(void *value, void *value2);
void r7u_light_003a6388(R7uObj_003a6388_object *object);
void r7u_light_003a6398(R7uObj_003a6398_object *object);
u32 r7u_light_003a64ac(void *object1);
void r7u_light_003a6504(R7uObj_003a6504_object *object);
void r7u_light_003a6514(R7uObj_003a6514_object *object);
void r7u_light_003a6524(R7uObj_003a6524_object *object);
void r7u_light_003a6534(R7uObj_003a6534_object *object);
void r7u_light_003a6564(u32 value, u32 value2);
void r7u_light_003a6a28(R7uObj_003a6a28_object *object);
void r7u_light_003a6a38(R7uObj_003a6a38_object *object);
void r7u_light_003a6a48(R7uObj_003a6a48_object *object);
void r7u_light_003a6a58(R7uObj_003a6a58_object *object);
void r7u_light_003a7624(R7uObj_003a7624_object *object);
void r7u_light_003a7634(R7uObj_003a7634_object *object);
void r7u_light_003a7644(void);
void r7u_light_003a7654(void);
void r7u_light_003a765c(void);
void r7u_light_003a7664(void);
void r7u_light_003a766c(void);
void r7u_light_003a7674(void);
void r7u_light_003a767c(void);
void r7u_light_003a7684(void);
void r7u_light_003a768c(void);
void r7u_light_003a7694(void);
void r7u_light_003a769c(void);
void r7u_light_003a76a4(void);
void r7u_light_003a76ac(void);
void r7u_light_003a76b4(void);
void r7u_light_003a76bc(void);
void r7u_light_003a76c4(void);
void r7u_light_003a76cc(void);
void r7u_light_003a76d4(void);
void r7u_light_003a76dc(void);
void r7u_light_003a76e4(void);
void r7u_light_003a76ec(void);
void r7u_light_003a76f4(void);
void r7u_light_003a76fc(void);
void r7u_light_003a7704(void);
void r7u_light_003a770c(void);
void r7u_light_003a7714(void);
void r7u_light_003a771c(void);
void r7u_light_003a7724(void);
void r7u_light_003a772c(void);
void r7u_light_003a7734(void);
void r7u_light_003a773c(void);
void r7u_light_003a7744(void);
void r7u_light_003a774c(void);
void r7u_light_003a7754(void);
void r7u_light_003a775c(void);
void r7u_light_003a7764(void);
void r7u_light_003a776c(void);
void r7u_light_003a7774(void);
void r7u_light_003a777c(void);
void r7u_light_003a7784(void);
void r7u_light_003a778c(void);
void r7u_light_003a7794(void);
void r7u_light_003a779c(void);
void r7u_light_003a77a4(void);
void r7u_light_003a77ac(void);
void r7u_light_003a77b4(void);
void r7u_light_003a77bc(void);
void r7u_light_003a77c4(R7uObj_003a77c4_object *object);
void r7u_light_003a77d4(R7uObj_003a77d4_object *object);
void r7u_light_003a77e4(u32 value, s32 value2);
void r7u_light_003a78b8(R7uObj_003a78b8_object *object);
void r7u_light_003a78c8(R7uObj_003a78c8_object *object);
void r7u_light_003a78d8(R7uObj_003a78d8_object *object);
void r7u_light_003a78e8(R7uObj_003a78e8_object *object);
void r7u_light_003a79cc(R7uObj_003a79cc_object *object);
void r7u_light_003a79dc(R7uObj_003a79dc_object *object);
void r7u_light_003a79ec(R7uObj_003a79ec_object *object);
void r7u_light_003a79fc(R7uObj_003a79fc_object *object);
void r7u_light_003a7a0c(u32 value, s32 value2);
void r7u_light_003a7ac8(R7uObj_003a7ac8_object *object);
void r7u_light_003a7ad8(R7uObj_003a7ad8_object *object);
void r7u_light_003a7ae8(R7uObj_003a7ae8_object *object);
void r7u_light_003a7af8(R7uObj_003a7af8_object *object);
void r7u_light_003a7b08(u32 value, u32 value2);
void r7u_light_003a7b88(R7uObj_003a7b88_object *object);
void r7u_light_003a7b98(R7uObj_003a7b98_object *object);
void r7u_light_003a7ba8(R7uObj_003a7ba8_object *object);
void r7u_light_003a7bb8(R7uObj_003a7bb8_object *object);
void r7u_light_003a7bc8(u32 value, u32 value2);
void r7u_light_003a7c48(R7uObj_003a7c48_object *object);
void r7u_light_003a7c58(R7uObj_003a7c58_object *object);
void r7u_light_003a7c70(void);
void r7u_light_003a7c78(void);
void r7u_light_003a7c80(void);
void r7u_light_003a7c90(u32 value, u32 value2, u32 value3);
void r7u_light_003a7ca0(u32 value, s32 value2_word, s32 value3_word);
void r7u_light_003a7cb0(u32 value, s16 value2, s16 value3);
void r7u_light_003a7cbc(u32 value, R7uObj_003a7cbc_object2 *object2);
void r7u_light_003a7cf4(u32 value, R7uObj_003a7cf4_object2 *object2);
void r7u_light_003a7d2c(u32 value, R7uObj_003a7d2c_object2 *object2);
void r7u_light_003a7d64(R7uObj_003a7d64_object *object);
void r7u_light_003a7d74(R7uObj_003a7d74_object *object);
void r7u_light_003a7d84(u32 value, u32 value2);
void r7u_light_003a7e04(R7uObj_003a7e04_object *object);
void r7u_light_003a7e14(R7uObj_003a7e14_object *object);
void r7u_light_003a7e2c(R7uObj_003a7e2c_value *value);
void r7u_light_003a7e34(R7uObj_003a7e34_object *object);
void r7u_light_003a7e44(R7uObj_003a7e44_object *object);
void r7u_light_003a7e54(u32 value, u32 value2);
void r7u_light_003a7ed4(R7uObj_003a7ed4_object *object);
void r7u_light_003a7ee4(R7uObj_003a7ee4_object *object);
void r7u_light_003a7ef4(void);
void r7u_light_003a7f80(R7uObj_003a7f80_object *object);
void r7u_light_003a7f90(R7uObj_003a7f90_object *object);
void r7u_light_003a7fc0(void);
void r7u_light_003a7fd8(void);
void r7u_light_003a7ff0(void);
void r7u_light_003a7ff8(R7uObj_003a7ff8_object *object);
void r7u_light_003a8008(R7uObj_003a8008_object *object);
void r7u_light_003a8018(R7uObj_003a8018_object *object);
void r7u_light_003a8028(R7uObj_003a8028_object *object);
void r7u_light_003a8048(R7uObj_003a8048_object *object);
void r7u_light_003a8058(R7uObj_003a8058_object *object);
void r7u_light_003a8068(R7uObj_003a8068_object *object);
void r7u_light_003a8078(R7uObj_003a8078_object *object);
void r7u_light_003a8090(R7uObj_003a8090_object *object);
void r7u_light_003a80a0(R7uObj_003a80a0_object *object);
void r7u_light_003a80b0(R7uObj_003a80b0_object *object);
void r7u_light_003a80c0(R7uObj_003a80c0_object *object);
u32 r7u_light_003a8104(R7uObj_003a8104_object *object);
u32 r7u_light_003a8148(R7uObj_003a8148_object *object);
u32 r7u_light_003a818c(R7uObj_003a818c_object *object);
void r7u_light_003a8284(R7uObj_003a8284_object *object, R7uObj_003a8284_object2 *object2, R7uObj_003a8284_object3 *object3);
void r7u_light_003a86f4(R7uObj_003a86f4_object *object);
void r7u_light_003a8704(R7uObj_003a8704_object *object);
void r7u_light_003a8ae8(R7uObj_003a8ae8_object *object);
void r7u_light_003a8af8(R7uObj_003a8af8_object *object);
void r7u_light_003a8b08(R7uObj_003a8b08_object *object, u32 value2);
void *r7u_light_003a8b20(R7uObj_003a8b20_object *object);
void *r7u_light_003a8f28(R7uObj_003a8f28_object *object);
void *r7u_light_003a8f6c(R7uObj_003a8f6c_object *object);

typedef void (*R7uFn_void_void)(u32, void *, void *, void *, void *, void *, float, float, float, float);
typedef void (*R7uFn_void_vp)(void *, void *, void *, void *, u32, float, float, u32, float, float);
typedef void * (*R7uFn_vp_void)(void *, void *, void *, void *, void *, void *, float, float);
typedef void (*R7uFn_void_vp_vp)(void *, void *);
typedef void (*R7uFn_void_u32_vp)(u32, void *);
typedef void * (*R7uFn_vp_vp)(void *);

typedef struct R7uObj_00398038_object {
    GT_PTR32(void) f_0;
} R7uObj_00398038_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00398038_object, f_0) == 0x0, "R7uObj_00398038_object.f_0");
#endif

typedef struct R7uObj_00398078_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_00398078_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00398078_ptr2, f_0) == 0x0, "R7uObj_00398078_ptr2.f_0");
#endif

typedef struct R7uObj_00398078_ptr5 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u8 pad_10[4];
    u32 f_14;
    u32 f_18;
} R7uObj_00398078_ptr5;

_Static_assert(offsetof(R7uObj_00398078_ptr5, f_0) == 0x0, "R7uObj_00398078_ptr5.f_0");
_Static_assert(offsetof(R7uObj_00398078_ptr5, f_4) == 0x4, "R7uObj_00398078_ptr5.f_4");
_Static_assert(offsetof(R7uObj_00398078_ptr5, f_8) == 0x8, "R7uObj_00398078_ptr5.f_8");
_Static_assert(offsetof(R7uObj_00398078_ptr5, f_c) == 0xc, "R7uObj_00398078_ptr5.f_c");
_Static_assert(offsetof(R7uObj_00398078_ptr5, f_14) == 0x14, "R7uObj_00398078_ptr5.f_14");
_Static_assert(offsetof(R7uObj_00398078_ptr5, f_18) == 0x18, "R7uObj_00398078_ptr5.f_18");

typedef struct R7uObj_00398078_ptr4 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
    GT_PTR32(void) f_18;
} R7uObj_00398078_ptr4;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00398078_ptr4, f_0) == 0x0, "R7uObj_00398078_ptr4.f_0");
_Static_assert(offsetof(R7uObj_00398078_ptr4, f_4) == 0x4, "R7uObj_00398078_ptr4.f_4");
_Static_assert(offsetof(R7uObj_00398078_ptr4, f_8) == 0x8, "R7uObj_00398078_ptr4.f_8");
_Static_assert(offsetof(R7uObj_00398078_ptr4, f_c) == 0xc, "R7uObj_00398078_ptr4.f_c");
_Static_assert(offsetof(R7uObj_00398078_ptr4, f_10) == 0x10, "R7uObj_00398078_ptr4.f_10");
_Static_assert(offsetof(R7uObj_00398078_ptr4, f_14) == 0x14, "R7uObj_00398078_ptr4.f_14");
_Static_assert(offsetof(R7uObj_00398078_ptr4, f_18) == 0x18, "R7uObj_00398078_ptr4.f_18");
#endif

typedef struct R7uObj_00398078_ptr6 {
    u32 f_0;
} R7uObj_00398078_ptr6;

_Static_assert(offsetof(R7uObj_00398078_ptr6, f_0) == 0x0, "R7uObj_00398078_ptr6.f_0");

typedef struct R7uObj_00398078_object2 {
    GT_PTR32(void) f_0;
} R7uObj_00398078_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00398078_object2, f_0) == 0x0, "R7uObj_00398078_object2.f_0");
#endif

typedef struct R7uObj_00398078_ptr3 {
    GT_PTR32(void) f_0;
} R7uObj_00398078_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00398078_ptr3, f_0) == 0x0, "R7uObj_00398078_ptr3.f_0");
#endif

typedef struct R7uObj_0039aaa8_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_0039aaa8_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039aaa8_ptr2, f_0) == 0x0, "R7uObj_0039aaa8_ptr2.f_0");
#endif

typedef struct R7uObj_0039aaa8_ptr4 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u8 pad_10[4];
    u32 f_14;
    u32 f_18;
} R7uObj_0039aaa8_ptr4;

_Static_assert(offsetof(R7uObj_0039aaa8_ptr4, f_0) == 0x0, "R7uObj_0039aaa8_ptr4.f_0");
_Static_assert(offsetof(R7uObj_0039aaa8_ptr4, f_4) == 0x4, "R7uObj_0039aaa8_ptr4.f_4");
_Static_assert(offsetof(R7uObj_0039aaa8_ptr4, f_8) == 0x8, "R7uObj_0039aaa8_ptr4.f_8");
_Static_assert(offsetof(R7uObj_0039aaa8_ptr4, f_c) == 0xc, "R7uObj_0039aaa8_ptr4.f_c");
_Static_assert(offsetof(R7uObj_0039aaa8_ptr4, f_14) == 0x14, "R7uObj_0039aaa8_ptr4.f_14");
_Static_assert(offsetof(R7uObj_0039aaa8_ptr4, f_18) == 0x18, "R7uObj_0039aaa8_ptr4.f_18");

typedef struct R7uObj_0039aaa8_ptr3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
    GT_PTR32(void) f_18;
} R7uObj_0039aaa8_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039aaa8_ptr3, f_0) == 0x0, "R7uObj_0039aaa8_ptr3.f_0");
_Static_assert(offsetof(R7uObj_0039aaa8_ptr3, f_4) == 0x4, "R7uObj_0039aaa8_ptr3.f_4");
_Static_assert(offsetof(R7uObj_0039aaa8_ptr3, f_8) == 0x8, "R7uObj_0039aaa8_ptr3.f_8");
_Static_assert(offsetof(R7uObj_0039aaa8_ptr3, f_c) == 0xc, "R7uObj_0039aaa8_ptr3.f_c");
_Static_assert(offsetof(R7uObj_0039aaa8_ptr3, f_10) == 0x10, "R7uObj_0039aaa8_ptr3.f_10");
_Static_assert(offsetof(R7uObj_0039aaa8_ptr3, f_14) == 0x14, "R7uObj_0039aaa8_ptr3.f_14");
_Static_assert(offsetof(R7uObj_0039aaa8_ptr3, f_18) == 0x18, "R7uObj_0039aaa8_ptr3.f_18");
#endif

typedef struct R7uObj_0039aaa8_ptr5 {
    u32 f_0;
} R7uObj_0039aaa8_ptr5;

_Static_assert(offsetof(R7uObj_0039aaa8_ptr5, f_0) == 0x0, "R7uObj_0039aaa8_ptr5.f_0");

typedef struct R7uObj_0039ab34_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
} R7uObj_0039ab34_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039ab34_ptr, f_0) == 0x0, "R7uObj_0039ab34_ptr.f_0");
_Static_assert(offsetof(R7uObj_0039ab34_ptr, f_4) == 0x4, "R7uObj_0039ab34_ptr.f_4");
_Static_assert(offsetof(R7uObj_0039ab34_ptr, f_8) == 0x8, "R7uObj_0039ab34_ptr.f_8");
_Static_assert(offsetof(R7uObj_0039ab34_ptr, f_c) == 0xc, "R7uObj_0039ab34_ptr.f_c");
_Static_assert(offsetof(R7uObj_0039ab34_ptr, f_10) == 0x10, "R7uObj_0039ab34_ptr.f_10");
#endif

typedef struct R7uObj_0039ab34_value {
    u8 pad_0[4];
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u8 f_10;
} R7uObj_0039ab34_value;

_Static_assert(offsetof(R7uObj_0039ab34_value, f_4) == 0x4, "R7uObj_0039ab34_value.f_4");
_Static_assert(offsetof(R7uObj_0039ab34_value, f_8) == 0x8, "R7uObj_0039ab34_value.f_8");
_Static_assert(offsetof(R7uObj_0039ab34_value, f_c) == 0xc, "R7uObj_0039ab34_value.f_c");
_Static_assert(offsetof(R7uObj_0039ab34_value, f_10) == 0x10, "R7uObj_0039ab34_value.f_10");

typedef struct R7uObj_0039ab88_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_0039ab88_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039ab88_ptr2, f_0) == 0x0, "R7uObj_0039ab88_ptr2.f_0");
#endif

typedef struct R7uObj_0039ab88_ptr4 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u8 pad_10[4];
    u32 f_14;
    u32 f_18;
} R7uObj_0039ab88_ptr4;

_Static_assert(offsetof(R7uObj_0039ab88_ptr4, f_0) == 0x0, "R7uObj_0039ab88_ptr4.f_0");
_Static_assert(offsetof(R7uObj_0039ab88_ptr4, f_4) == 0x4, "R7uObj_0039ab88_ptr4.f_4");
_Static_assert(offsetof(R7uObj_0039ab88_ptr4, f_8) == 0x8, "R7uObj_0039ab88_ptr4.f_8");
_Static_assert(offsetof(R7uObj_0039ab88_ptr4, f_c) == 0xc, "R7uObj_0039ab88_ptr4.f_c");
_Static_assert(offsetof(R7uObj_0039ab88_ptr4, f_14) == 0x14, "R7uObj_0039ab88_ptr4.f_14");
_Static_assert(offsetof(R7uObj_0039ab88_ptr4, f_18) == 0x18, "R7uObj_0039ab88_ptr4.f_18");

typedef struct R7uObj_0039ab88_ptr3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
    GT_PTR32(void) f_18;
} R7uObj_0039ab88_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039ab88_ptr3, f_0) == 0x0, "R7uObj_0039ab88_ptr3.f_0");
_Static_assert(offsetof(R7uObj_0039ab88_ptr3, f_4) == 0x4, "R7uObj_0039ab88_ptr3.f_4");
_Static_assert(offsetof(R7uObj_0039ab88_ptr3, f_8) == 0x8, "R7uObj_0039ab88_ptr3.f_8");
_Static_assert(offsetof(R7uObj_0039ab88_ptr3, f_c) == 0xc, "R7uObj_0039ab88_ptr3.f_c");
_Static_assert(offsetof(R7uObj_0039ab88_ptr3, f_10) == 0x10, "R7uObj_0039ab88_ptr3.f_10");
_Static_assert(offsetof(R7uObj_0039ab88_ptr3, f_14) == 0x14, "R7uObj_0039ab88_ptr3.f_14");
_Static_assert(offsetof(R7uObj_0039ab88_ptr3, f_18) == 0x18, "R7uObj_0039ab88_ptr3.f_18");
#endif

typedef struct R7uObj_0039ab88_ptr5 {
    u32 f_0;
} R7uObj_0039ab88_ptr5;

_Static_assert(offsetof(R7uObj_0039ab88_ptr5, f_0) == 0x0, "R7uObj_0039ab88_ptr5.f_0");

typedef struct R7uObj_0039ac14_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R7uObj_0039ac14_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039ac14_ptr, f_0) == 0x0, "R7uObj_0039ac14_ptr.f_0");
_Static_assert(offsetof(R7uObj_0039ac14_ptr, f_4) == 0x4, "R7uObj_0039ac14_ptr.f_4");
_Static_assert(offsetof(R7uObj_0039ac14_ptr, f_8) == 0x8, "R7uObj_0039ac14_ptr.f_8");
_Static_assert(offsetof(R7uObj_0039ac14_ptr, f_c) == 0xc, "R7uObj_0039ac14_ptr.f_c");
#endif

typedef struct R7uObj_0039ac14_value {
    u8 pad_0[4];
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_0039ac14_value;

_Static_assert(offsetof(R7uObj_0039ac14_value, f_4) == 0x4, "R7uObj_0039ac14_value.f_4");
_Static_assert(offsetof(R7uObj_0039ac14_value, f_8) == 0x8, "R7uObj_0039ac14_value.f_8");
_Static_assert(offsetof(R7uObj_0039ac14_value, f_c) == 0xc, "R7uObj_0039ac14_value.f_c");

typedef struct R7uObj_0039ac60_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
} R7uObj_0039ac60_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039ac60_ptr, f_0) == 0x0, "R7uObj_0039ac60_ptr.f_0");
_Static_assert(offsetof(R7uObj_0039ac60_ptr, f_4) == 0x4, "R7uObj_0039ac60_ptr.f_4");
_Static_assert(offsetof(R7uObj_0039ac60_ptr, f_8) == 0x8, "R7uObj_0039ac60_ptr.f_8");
_Static_assert(offsetof(R7uObj_0039ac60_ptr, f_c) == 0xc, "R7uObj_0039ac60_ptr.f_c");
_Static_assert(offsetof(R7uObj_0039ac60_ptr, f_10) == 0x10, "R7uObj_0039ac60_ptr.f_10");
#endif

typedef struct R7uObj_0039ac60_value {
    u8 pad_0[4];
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
} R7uObj_0039ac60_value;

_Static_assert(offsetof(R7uObj_0039ac60_value, f_4) == 0x4, "R7uObj_0039ac60_value.f_4");
_Static_assert(offsetof(R7uObj_0039ac60_value, f_8) == 0x8, "R7uObj_0039ac60_value.f_8");
_Static_assert(offsetof(R7uObj_0039ac60_value, f_c) == 0xc, "R7uObj_0039ac60_value.f_c");
_Static_assert(offsetof(R7uObj_0039ac60_value, f_10) == 0x10, "R7uObj_0039ac60_value.f_10");

typedef struct R7uObj_0039acb4_ptr {
    GT_PTR32(void) f_0;
} R7uObj_0039acb4_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039acb4_ptr, f_0) == 0x0, "R7uObj_0039acb4_ptr.f_0");
#endif

typedef struct R7uObj_0039acb4_ptr4 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_0039acb4_ptr4;

_Static_assert(offsetof(R7uObj_0039acb4_ptr4, f_0) == 0x0, "R7uObj_0039acb4_ptr4.f_0");
_Static_assert(offsetof(R7uObj_0039acb4_ptr4, f_4) == 0x4, "R7uObj_0039acb4_ptr4.f_4");
_Static_assert(offsetof(R7uObj_0039acb4_ptr4, f_8) == 0x8, "R7uObj_0039acb4_ptr4.f_8");
_Static_assert(offsetof(R7uObj_0039acb4_ptr4, f_c) == 0xc, "R7uObj_0039acb4_ptr4.f_c");

typedef struct R7uObj_0039acb4_ptr2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R7uObj_0039acb4_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039acb4_ptr2, f_0) == 0x0, "R7uObj_0039acb4_ptr2.f_0");
_Static_assert(offsetof(R7uObj_0039acb4_ptr2, f_4) == 0x4, "R7uObj_0039acb4_ptr2.f_4");
_Static_assert(offsetof(R7uObj_0039acb4_ptr2, f_8) == 0x8, "R7uObj_0039acb4_ptr2.f_8");
_Static_assert(offsetof(R7uObj_0039acb4_ptr2, f_c) == 0xc, "R7uObj_0039acb4_ptr2.f_c");
#endif

typedef struct R7uObj_0039acb4_ptr3 {
    GT_PTR32(void) f_0;
} R7uObj_0039acb4_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039acb4_ptr3, f_0) == 0x0, "R7uObj_0039acb4_ptr3.f_0");
#endif

typedef struct R7uObj_0039ad30_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
    GT_PTR32(void) f_18;
    GT_PTR32(void) f_1c;
} R7uObj_0039ad30_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039ad30_ptr, f_0) == 0x0, "R7uObj_0039ad30_ptr.f_0");
_Static_assert(offsetof(R7uObj_0039ad30_ptr, f_4) == 0x4, "R7uObj_0039ad30_ptr.f_4");
_Static_assert(offsetof(R7uObj_0039ad30_ptr, f_8) == 0x8, "R7uObj_0039ad30_ptr.f_8");
_Static_assert(offsetof(R7uObj_0039ad30_ptr, f_c) == 0xc, "R7uObj_0039ad30_ptr.f_c");
_Static_assert(offsetof(R7uObj_0039ad30_ptr, f_10) == 0x10, "R7uObj_0039ad30_ptr.f_10");
_Static_assert(offsetof(R7uObj_0039ad30_ptr, f_14) == 0x14, "R7uObj_0039ad30_ptr.f_14");
_Static_assert(offsetof(R7uObj_0039ad30_ptr, f_18) == 0x18, "R7uObj_0039ad30_ptr.f_18");
_Static_assert(offsetof(R7uObj_0039ad30_ptr, f_1c) == 0x1c, "R7uObj_0039ad30_ptr.f_1c");
#endif

typedef struct R7uObj_0039ad30_value {
    u8 pad_0[4];
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
    u32 f_1c;
} R7uObj_0039ad30_value;

_Static_assert(offsetof(R7uObj_0039ad30_value, f_4) == 0x4, "R7uObj_0039ad30_value.f_4");
_Static_assert(offsetof(R7uObj_0039ad30_value, f_8) == 0x8, "R7uObj_0039ad30_value.f_8");
_Static_assert(offsetof(R7uObj_0039ad30_value, f_c) == 0xc, "R7uObj_0039ad30_value.f_c");
_Static_assert(offsetof(R7uObj_0039ad30_value, f_10) == 0x10, "R7uObj_0039ad30_value.f_10");
_Static_assert(offsetof(R7uObj_0039ad30_value, f_14) == 0x14, "R7uObj_0039ad30_value.f_14");
_Static_assert(offsetof(R7uObj_0039ad30_value, f_18) == 0x18, "R7uObj_0039ad30_value.f_18");
_Static_assert(offsetof(R7uObj_0039ad30_value, f_1c) == 0x1c, "R7uObj_0039ad30_value.f_1c");

typedef struct R7uObj_0039ad9c_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
    GT_PTR32(void) f_18;
    GT_PTR32(void) f_1c;
} R7uObj_0039ad9c_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039ad9c_ptr, f_0) == 0x0, "R7uObj_0039ad9c_ptr.f_0");
_Static_assert(offsetof(R7uObj_0039ad9c_ptr, f_4) == 0x4, "R7uObj_0039ad9c_ptr.f_4");
_Static_assert(offsetof(R7uObj_0039ad9c_ptr, f_8) == 0x8, "R7uObj_0039ad9c_ptr.f_8");
_Static_assert(offsetof(R7uObj_0039ad9c_ptr, f_c) == 0xc, "R7uObj_0039ad9c_ptr.f_c");
_Static_assert(offsetof(R7uObj_0039ad9c_ptr, f_10) == 0x10, "R7uObj_0039ad9c_ptr.f_10");
_Static_assert(offsetof(R7uObj_0039ad9c_ptr, f_14) == 0x14, "R7uObj_0039ad9c_ptr.f_14");
_Static_assert(offsetof(R7uObj_0039ad9c_ptr, f_18) == 0x18, "R7uObj_0039ad9c_ptr.f_18");
_Static_assert(offsetof(R7uObj_0039ad9c_ptr, f_1c) == 0x1c, "R7uObj_0039ad9c_ptr.f_1c");
#endif

typedef struct R7uObj_0039ad9c_value {
    u8 pad_0[4];
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
    u32 f_1c;
} R7uObj_0039ad9c_value;

_Static_assert(offsetof(R7uObj_0039ad9c_value, f_4) == 0x4, "R7uObj_0039ad9c_value.f_4");
_Static_assert(offsetof(R7uObj_0039ad9c_value, f_8) == 0x8, "R7uObj_0039ad9c_value.f_8");
_Static_assert(offsetof(R7uObj_0039ad9c_value, f_c) == 0xc, "R7uObj_0039ad9c_value.f_c");
_Static_assert(offsetof(R7uObj_0039ad9c_value, f_10) == 0x10, "R7uObj_0039ad9c_value.f_10");
_Static_assert(offsetof(R7uObj_0039ad9c_value, f_14) == 0x14, "R7uObj_0039ad9c_value.f_14");
_Static_assert(offsetof(R7uObj_0039ad9c_value, f_18) == 0x18, "R7uObj_0039ad9c_value.f_18");
_Static_assert(offsetof(R7uObj_0039ad9c_value, f_1c) == 0x1c, "R7uObj_0039ad9c_value.f_1c");

typedef struct R7uObj_0039ae08_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_0039ae08_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039ae08_ptr, f_0) == 0x0, "R7uObj_0039ae08_ptr.f_0");
_Static_assert(offsetof(R7uObj_0039ae08_ptr, f_4) == 0x4, "R7uObj_0039ae08_ptr.f_4");
#endif

typedef struct R7uObj_0039ae08_value {
    u8 pad_0[4];
    u32 f_4;
} R7uObj_0039ae08_value;

_Static_assert(offsetof(R7uObj_0039ae08_value, f_4) == 0x4, "R7uObj_0039ae08_value.f_4");

typedef struct R7uObj_0039ae44_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_0039ae44_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039ae44_ptr, f_0) == 0x0, "R7uObj_0039ae44_ptr.f_0");
_Static_assert(offsetof(R7uObj_0039ae44_ptr, f_4) == 0x4, "R7uObj_0039ae44_ptr.f_4");
#endif

typedef struct R7uObj_0039ae44_value {
    u8 pad_0[4];
    u32 f_4;
} R7uObj_0039ae44_value;

_Static_assert(offsetof(R7uObj_0039ae44_value, f_4) == 0x4, "R7uObj_0039ae44_value.f_4");

typedef struct R7uObj_0039ae80_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_0039ae80_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039ae80_ptr, f_0) == 0x0, "R7uObj_0039ae80_ptr.f_0");
_Static_assert(offsetof(R7uObj_0039ae80_ptr, f_4) == 0x4, "R7uObj_0039ae80_ptr.f_4");
#endif

typedef struct R7uObj_0039ae80_value {
    u8 pad_0[4];
    u32 f_4;
} R7uObj_0039ae80_value;

_Static_assert(offsetof(R7uObj_0039ae80_value, f_4) == 0x4, "R7uObj_0039ae80_value.f_4");

typedef struct R7uObj_0039aebc_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_0039aebc_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039aebc_ptr, f_0) == 0x0, "R7uObj_0039aebc_ptr.f_0");
_Static_assert(offsetof(R7uObj_0039aebc_ptr, f_4) == 0x4, "R7uObj_0039aebc_ptr.f_4");
#endif

typedef struct R7uObj_0039aebc_value {
    u8 pad_0[4];
    u32 f_4;
} R7uObj_0039aebc_value;

_Static_assert(offsetof(R7uObj_0039aebc_value, f_4) == 0x4, "R7uObj_0039aebc_value.f_4");

typedef struct R7uObj_0039aef8_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_0039aef8_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039aef8_ptr, f_0) == 0x0, "R7uObj_0039aef8_ptr.f_0");
_Static_assert(offsetof(R7uObj_0039aef8_ptr, f_4) == 0x4, "R7uObj_0039aef8_ptr.f_4");
#endif

typedef struct R7uObj_0039aef8_value {
    u8 pad_0[4];
    u8 f_4;
} R7uObj_0039aef8_value;

_Static_assert(offsetof(R7uObj_0039aef8_value, f_4) == 0x4, "R7uObj_0039aef8_value.f_4");

typedef struct R7uObj_0039af54_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_0039af54_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039af54_ptr, f_0) == 0x0, "R7uObj_0039af54_ptr.f_0");
_Static_assert(offsetof(R7uObj_0039af54_ptr, f_4) == 0x4, "R7uObj_0039af54_ptr.f_4");
#endif

typedef struct R7uObj_0039af54_object3 {
    u8 f_0;
} R7uObj_0039af54_object3;

_Static_assert(offsetof(R7uObj_0039af54_object3, f_0) == 0x0, "R7uObj_0039af54_object3.f_0");

typedef struct R7uObj_0039af54_object2 {
    GT_PTR32(void) f_0;
} R7uObj_0039af54_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039af54_object2, f_0) == 0x0, "R7uObj_0039af54_object2.f_0");
#endif

typedef struct R7uObj_0039af54_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_0039af54_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039af54_ptr2, f_0) == 0x0, "R7uObj_0039af54_ptr2.f_0");
#endif

typedef struct R7uObj_0039afe8_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
} R7uObj_0039afe8_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039afe8_ptr, f_0) == 0x0, "R7uObj_0039afe8_ptr.f_0");
_Static_assert(offsetof(R7uObj_0039afe8_ptr, f_4) == 0x4, "R7uObj_0039afe8_ptr.f_4");
_Static_assert(offsetof(R7uObj_0039afe8_ptr, f_8) == 0x8, "R7uObj_0039afe8_ptr.f_8");
_Static_assert(offsetof(R7uObj_0039afe8_ptr, f_c) == 0xc, "R7uObj_0039afe8_ptr.f_c");
_Static_assert(offsetof(R7uObj_0039afe8_ptr, f_10) == 0x10, "R7uObj_0039afe8_ptr.f_10");
#endif

typedef struct R7uObj_0039afe8_object3 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u8 f_c;
} R7uObj_0039afe8_object3;

_Static_assert(offsetof(R7uObj_0039afe8_object3, f_0) == 0x0, "R7uObj_0039afe8_object3.f_0");
_Static_assert(offsetof(R7uObj_0039afe8_object3, f_4) == 0x4, "R7uObj_0039afe8_object3.f_4");
_Static_assert(offsetof(R7uObj_0039afe8_object3, f_8) == 0x8, "R7uObj_0039afe8_object3.f_8");
_Static_assert(offsetof(R7uObj_0039afe8_object3, f_c) == 0xc, "R7uObj_0039afe8_object3.f_c");

typedef struct R7uObj_0039afe8_object2 {
    GT_PTR32(void) f_0;
} R7uObj_0039afe8_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039afe8_object2, f_0) == 0x0, "R7uObj_0039afe8_object2.f_0");
#endif

typedef struct R7uObj_0039afe8_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_0039afe8_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039afe8_ptr2, f_0) == 0x0, "R7uObj_0039afe8_ptr2.f_0");
#endif

typedef struct R7uObj_0039b094_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R7uObj_0039b094_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b094_ptr, f_0) == 0x0, "R7uObj_0039b094_ptr.f_0");
_Static_assert(offsetof(R7uObj_0039b094_ptr, f_4) == 0x4, "R7uObj_0039b094_ptr.f_4");
_Static_assert(offsetof(R7uObj_0039b094_ptr, f_8) == 0x8, "R7uObj_0039b094_ptr.f_8");
_Static_assert(offsetof(R7uObj_0039b094_ptr, f_c) == 0xc, "R7uObj_0039b094_ptr.f_c");
#endif

typedef struct R7uObj_0039b094_object3 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
} R7uObj_0039b094_object3;

_Static_assert(offsetof(R7uObj_0039b094_object3, f_0) == 0x0, "R7uObj_0039b094_object3.f_0");
_Static_assert(offsetof(R7uObj_0039b094_object3, f_4) == 0x4, "R7uObj_0039b094_object3.f_4");
_Static_assert(offsetof(R7uObj_0039b094_object3, f_8) == 0x8, "R7uObj_0039b094_object3.f_8");

typedef struct R7uObj_0039b094_object2 {
    GT_PTR32(void) f_0;
} R7uObj_0039b094_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b094_object2, f_0) == 0x0, "R7uObj_0039b094_object2.f_0");
#endif

typedef struct R7uObj_0039b094_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_0039b094_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b094_ptr2, f_0) == 0x0, "R7uObj_0039b094_ptr2.f_0");
#endif

typedef struct R7uObj_0039b138_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
} R7uObj_0039b138_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b138_ptr, f_0) == 0x0, "R7uObj_0039b138_ptr.f_0");
_Static_assert(offsetof(R7uObj_0039b138_ptr, f_4) == 0x4, "R7uObj_0039b138_ptr.f_4");
_Static_assert(offsetof(R7uObj_0039b138_ptr, f_8) == 0x8, "R7uObj_0039b138_ptr.f_8");
_Static_assert(offsetof(R7uObj_0039b138_ptr, f_c) == 0xc, "R7uObj_0039b138_ptr.f_c");
_Static_assert(offsetof(R7uObj_0039b138_ptr, f_10) == 0x10, "R7uObj_0039b138_ptr.f_10");
#endif

typedef struct R7uObj_0039b138_object3 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_0039b138_object3;

_Static_assert(offsetof(R7uObj_0039b138_object3, f_0) == 0x0, "R7uObj_0039b138_object3.f_0");
_Static_assert(offsetof(R7uObj_0039b138_object3, f_4) == 0x4, "R7uObj_0039b138_object3.f_4");
_Static_assert(offsetof(R7uObj_0039b138_object3, f_8) == 0x8, "R7uObj_0039b138_object3.f_8");
_Static_assert(offsetof(R7uObj_0039b138_object3, f_c) == 0xc, "R7uObj_0039b138_object3.f_c");

typedef struct R7uObj_0039b138_object2 {
    GT_PTR32(void) f_0;
} R7uObj_0039b138_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b138_object2, f_0) == 0x0, "R7uObj_0039b138_object2.f_0");
#endif

typedef struct R7uObj_0039b138_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_0039b138_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b138_ptr2, f_0) == 0x0, "R7uObj_0039b138_ptr2.f_0");
#endif

typedef struct R7uObj_0039b1e4_ptr {
    GT_PTR32(void) f_0;
} R7uObj_0039b1e4_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b1e4_ptr, f_0) == 0x0, "R7uObj_0039b1e4_ptr.f_0");
#endif

typedef struct R7uObj_0039b1e4_object3 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_0039b1e4_object3;

_Static_assert(offsetof(R7uObj_0039b1e4_object3, f_0) == 0x0, "R7uObj_0039b1e4_object3.f_0");
_Static_assert(offsetof(R7uObj_0039b1e4_object3, f_4) == 0x4, "R7uObj_0039b1e4_object3.f_4");
_Static_assert(offsetof(R7uObj_0039b1e4_object3, f_8) == 0x8, "R7uObj_0039b1e4_object3.f_8");
_Static_assert(offsetof(R7uObj_0039b1e4_object3, f_c) == 0xc, "R7uObj_0039b1e4_object3.f_c");

typedef struct R7uObj_0039b1e4_ptr3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R7uObj_0039b1e4_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b1e4_ptr3, f_0) == 0x0, "R7uObj_0039b1e4_ptr3.f_0");
_Static_assert(offsetof(R7uObj_0039b1e4_ptr3, f_4) == 0x4, "R7uObj_0039b1e4_ptr3.f_4");
_Static_assert(offsetof(R7uObj_0039b1e4_ptr3, f_8) == 0x8, "R7uObj_0039b1e4_ptr3.f_8");
_Static_assert(offsetof(R7uObj_0039b1e4_ptr3, f_c) == 0xc, "R7uObj_0039b1e4_ptr3.f_c");
#endif

typedef struct R7uObj_0039b1e4_ptr4 {
    GT_PTR32(void) f_0;
} R7uObj_0039b1e4_ptr4;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b1e4_ptr4, f_0) == 0x0, "R7uObj_0039b1e4_ptr4.f_0");
#endif

typedef struct R7uObj_0039b1e4_object2 {
    GT_PTR32(void) f_0;
} R7uObj_0039b1e4_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b1e4_object2, f_0) == 0x0, "R7uObj_0039b1e4_object2.f_0");
#endif

typedef struct R7uObj_0039b1e4_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_0039b1e4_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b1e4_ptr2, f_0) == 0x0, "R7uObj_0039b1e4_ptr2.f_0");
#endif

typedef struct R7uObj_0039b2ac_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
    GT_PTR32(void) f_18;
    GT_PTR32(void) f_1c;
} R7uObj_0039b2ac_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b2ac_ptr, f_0) == 0x0, "R7uObj_0039b2ac_ptr.f_0");
_Static_assert(offsetof(R7uObj_0039b2ac_ptr, f_4) == 0x4, "R7uObj_0039b2ac_ptr.f_4");
_Static_assert(offsetof(R7uObj_0039b2ac_ptr, f_8) == 0x8, "R7uObj_0039b2ac_ptr.f_8");
_Static_assert(offsetof(R7uObj_0039b2ac_ptr, f_c) == 0xc, "R7uObj_0039b2ac_ptr.f_c");
_Static_assert(offsetof(R7uObj_0039b2ac_ptr, f_10) == 0x10, "R7uObj_0039b2ac_ptr.f_10");
_Static_assert(offsetof(R7uObj_0039b2ac_ptr, f_14) == 0x14, "R7uObj_0039b2ac_ptr.f_14");
_Static_assert(offsetof(R7uObj_0039b2ac_ptr, f_18) == 0x18, "R7uObj_0039b2ac_ptr.f_18");
_Static_assert(offsetof(R7uObj_0039b2ac_ptr, f_1c) == 0x1c, "R7uObj_0039b2ac_ptr.f_1c");
#endif

typedef struct R7uObj_0039b2ac_object3 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
} R7uObj_0039b2ac_object3;

_Static_assert(offsetof(R7uObj_0039b2ac_object3, f_0) == 0x0, "R7uObj_0039b2ac_object3.f_0");
_Static_assert(offsetof(R7uObj_0039b2ac_object3, f_4) == 0x4, "R7uObj_0039b2ac_object3.f_4");
_Static_assert(offsetof(R7uObj_0039b2ac_object3, f_8) == 0x8, "R7uObj_0039b2ac_object3.f_8");
_Static_assert(offsetof(R7uObj_0039b2ac_object3, f_c) == 0xc, "R7uObj_0039b2ac_object3.f_c");
_Static_assert(offsetof(R7uObj_0039b2ac_object3, f_10) == 0x10, "R7uObj_0039b2ac_object3.f_10");
_Static_assert(offsetof(R7uObj_0039b2ac_object3, f_14) == 0x14, "R7uObj_0039b2ac_object3.f_14");
_Static_assert(offsetof(R7uObj_0039b2ac_object3, f_18) == 0x18, "R7uObj_0039b2ac_object3.f_18");

typedef struct R7uObj_0039b2ac_object2 {
    GT_PTR32(void) f_0;
} R7uObj_0039b2ac_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b2ac_object2, f_0) == 0x0, "R7uObj_0039b2ac_object2.f_0");
#endif

typedef struct R7uObj_0039b2ac_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_0039b2ac_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b2ac_ptr2, f_0) == 0x0, "R7uObj_0039b2ac_ptr2.f_0");
#endif

typedef struct R7uObj_0039b370_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
    GT_PTR32(void) f_18;
    GT_PTR32(void) f_1c;
} R7uObj_0039b370_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b370_ptr, f_0) == 0x0, "R7uObj_0039b370_ptr.f_0");
_Static_assert(offsetof(R7uObj_0039b370_ptr, f_4) == 0x4, "R7uObj_0039b370_ptr.f_4");
_Static_assert(offsetof(R7uObj_0039b370_ptr, f_8) == 0x8, "R7uObj_0039b370_ptr.f_8");
_Static_assert(offsetof(R7uObj_0039b370_ptr, f_c) == 0xc, "R7uObj_0039b370_ptr.f_c");
_Static_assert(offsetof(R7uObj_0039b370_ptr, f_10) == 0x10, "R7uObj_0039b370_ptr.f_10");
_Static_assert(offsetof(R7uObj_0039b370_ptr, f_14) == 0x14, "R7uObj_0039b370_ptr.f_14");
_Static_assert(offsetof(R7uObj_0039b370_ptr, f_18) == 0x18, "R7uObj_0039b370_ptr.f_18");
_Static_assert(offsetof(R7uObj_0039b370_ptr, f_1c) == 0x1c, "R7uObj_0039b370_ptr.f_1c");
#endif

typedef struct R7uObj_0039b370_object3 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
} R7uObj_0039b370_object3;

_Static_assert(offsetof(R7uObj_0039b370_object3, f_0) == 0x0, "R7uObj_0039b370_object3.f_0");
_Static_assert(offsetof(R7uObj_0039b370_object3, f_4) == 0x4, "R7uObj_0039b370_object3.f_4");
_Static_assert(offsetof(R7uObj_0039b370_object3, f_8) == 0x8, "R7uObj_0039b370_object3.f_8");
_Static_assert(offsetof(R7uObj_0039b370_object3, f_c) == 0xc, "R7uObj_0039b370_object3.f_c");
_Static_assert(offsetof(R7uObj_0039b370_object3, f_10) == 0x10, "R7uObj_0039b370_object3.f_10");
_Static_assert(offsetof(R7uObj_0039b370_object3, f_14) == 0x14, "R7uObj_0039b370_object3.f_14");
_Static_assert(offsetof(R7uObj_0039b370_object3, f_18) == 0x18, "R7uObj_0039b370_object3.f_18");

typedef struct R7uObj_0039b370_object2 {
    GT_PTR32(void) f_0;
} R7uObj_0039b370_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b370_object2, f_0) == 0x0, "R7uObj_0039b370_object2.f_0");
#endif

typedef struct R7uObj_0039b370_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_0039b370_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b370_ptr2, f_0) == 0x0, "R7uObj_0039b370_ptr2.f_0");
#endif

typedef struct R7uObj_0039b434_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_0039b434_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b434_ptr, f_0) == 0x0, "R7uObj_0039b434_ptr.f_0");
_Static_assert(offsetof(R7uObj_0039b434_ptr, f_4) == 0x4, "R7uObj_0039b434_ptr.f_4");
#endif

typedef struct R7uObj_0039b434_object3 {
    u32 f_0;
} R7uObj_0039b434_object3;

_Static_assert(offsetof(R7uObj_0039b434_object3, f_0) == 0x0, "R7uObj_0039b434_object3.f_0");

typedef struct R7uObj_0039b434_object2 {
    GT_PTR32(void) f_0;
} R7uObj_0039b434_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b434_object2, f_0) == 0x0, "R7uObj_0039b434_object2.f_0");
#endif

typedef struct R7uObj_0039b434_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_0039b434_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b434_ptr2, f_0) == 0x0, "R7uObj_0039b434_ptr2.f_0");
#endif

typedef struct R7uObj_0039b4c8_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_0039b4c8_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b4c8_ptr2, f_0) == 0x0, "R7uObj_0039b4c8_ptr2.f_0");
#endif

typedef struct R7uObj_0039b4c8_ptr5 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u8 pad_10[4];
    u32 f_14;
    u32 f_18;
} R7uObj_0039b4c8_ptr5;

_Static_assert(offsetof(R7uObj_0039b4c8_ptr5, f_0) == 0x0, "R7uObj_0039b4c8_ptr5.f_0");
_Static_assert(offsetof(R7uObj_0039b4c8_ptr5, f_4) == 0x4, "R7uObj_0039b4c8_ptr5.f_4");
_Static_assert(offsetof(R7uObj_0039b4c8_ptr5, f_8) == 0x8, "R7uObj_0039b4c8_ptr5.f_8");
_Static_assert(offsetof(R7uObj_0039b4c8_ptr5, f_c) == 0xc, "R7uObj_0039b4c8_ptr5.f_c");
_Static_assert(offsetof(R7uObj_0039b4c8_ptr5, f_14) == 0x14, "R7uObj_0039b4c8_ptr5.f_14");
_Static_assert(offsetof(R7uObj_0039b4c8_ptr5, f_18) == 0x18, "R7uObj_0039b4c8_ptr5.f_18");

typedef struct R7uObj_0039b4c8_ptr4 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
    GT_PTR32(void) f_18;
} R7uObj_0039b4c8_ptr4;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b4c8_ptr4, f_0) == 0x0, "R7uObj_0039b4c8_ptr4.f_0");
_Static_assert(offsetof(R7uObj_0039b4c8_ptr4, f_4) == 0x4, "R7uObj_0039b4c8_ptr4.f_4");
_Static_assert(offsetof(R7uObj_0039b4c8_ptr4, f_8) == 0x8, "R7uObj_0039b4c8_ptr4.f_8");
_Static_assert(offsetof(R7uObj_0039b4c8_ptr4, f_c) == 0xc, "R7uObj_0039b4c8_ptr4.f_c");
_Static_assert(offsetof(R7uObj_0039b4c8_ptr4, f_10) == 0x10, "R7uObj_0039b4c8_ptr4.f_10");
_Static_assert(offsetof(R7uObj_0039b4c8_ptr4, f_14) == 0x14, "R7uObj_0039b4c8_ptr4.f_14");
_Static_assert(offsetof(R7uObj_0039b4c8_ptr4, f_18) == 0x18, "R7uObj_0039b4c8_ptr4.f_18");
#endif

typedef struct R7uObj_0039b4c8_ptr6 {
    u32 f_0;
} R7uObj_0039b4c8_ptr6;

_Static_assert(offsetof(R7uObj_0039b4c8_ptr6, f_0) == 0x0, "R7uObj_0039b4c8_ptr6.f_0");

typedef struct R7uObj_0039b4c8_object2 {
    GT_PTR32(void) f_0;
} R7uObj_0039b4c8_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b4c8_object2, f_0) == 0x0, "R7uObj_0039b4c8_object2.f_0");
#endif

typedef struct R7uObj_0039b4c8_ptr3 {
    GT_PTR32(void) f_0;
} R7uObj_0039b4c8_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b4c8_ptr3, f_0) == 0x0, "R7uObj_0039b4c8_ptr3.f_0");
#endif

typedef struct R7uObj_0039b5a0_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_0039b5a0_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b5a0_ptr, f_0) == 0x0, "R7uObj_0039b5a0_ptr.f_0");
_Static_assert(offsetof(R7uObj_0039b5a0_ptr, f_4) == 0x4, "R7uObj_0039b5a0_ptr.f_4");
#endif

typedef struct R7uObj_0039b5a0_object3 {
    u32 f_0;
} R7uObj_0039b5a0_object3;

_Static_assert(offsetof(R7uObj_0039b5a0_object3, f_0) == 0x0, "R7uObj_0039b5a0_object3.f_0");

typedef struct R7uObj_0039b5a0_object2 {
    GT_PTR32(void) f_0;
} R7uObj_0039b5a0_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b5a0_object2, f_0) == 0x0, "R7uObj_0039b5a0_object2.f_0");
#endif

typedef struct R7uObj_0039b5a0_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_0039b5a0_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b5a0_ptr2, f_0) == 0x0, "R7uObj_0039b5a0_ptr2.f_0");
#endif

typedef struct R7uObj_0039b634_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_0039b634_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b634_ptr, f_0) == 0x0, "R7uObj_0039b634_ptr.f_0");
_Static_assert(offsetof(R7uObj_0039b634_ptr, f_4) == 0x4, "R7uObj_0039b634_ptr.f_4");
#endif

typedef struct R7uObj_0039b634_object3 {
    u32 f_0;
} R7uObj_0039b634_object3;

_Static_assert(offsetof(R7uObj_0039b634_object3, f_0) == 0x0, "R7uObj_0039b634_object3.f_0");

typedef struct R7uObj_0039b634_object2 {
    GT_PTR32(void) f_0;
} R7uObj_0039b634_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b634_object2, f_0) == 0x0, "R7uObj_0039b634_object2.f_0");
#endif

typedef struct R7uObj_0039b634_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_0039b634_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b634_ptr2, f_0) == 0x0, "R7uObj_0039b634_ptr2.f_0");
#endif

typedef struct R7uObj_0039b6c8_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_0039b6c8_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b6c8_ptr, f_0) == 0x0, "R7uObj_0039b6c8_ptr.f_0");
_Static_assert(offsetof(R7uObj_0039b6c8_ptr, f_4) == 0x4, "R7uObj_0039b6c8_ptr.f_4");
#endif

typedef struct R7uObj_0039b6c8_object3 {
    u32 f_0;
} R7uObj_0039b6c8_object3;

_Static_assert(offsetof(R7uObj_0039b6c8_object3, f_0) == 0x0, "R7uObj_0039b6c8_object3.f_0");

typedef struct R7uObj_0039b6c8_object2 {
    GT_PTR32(void) f_0;
} R7uObj_0039b6c8_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b6c8_object2, f_0) == 0x0, "R7uObj_0039b6c8_object2.f_0");
#endif

typedef struct R7uObj_0039b6c8_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_0039b6c8_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039b6c8_ptr2, f_0) == 0x0, "R7uObj_0039b6c8_ptr2.f_0");
#endif

typedef struct R7uObj_0039bcd0_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R7uObj_0039bcd0_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039bcd0_ptr, f_0) == 0x0, "R7uObj_0039bcd0_ptr.f_0");
_Static_assert(offsetof(R7uObj_0039bcd0_ptr, f_4) == 0x4, "R7uObj_0039bcd0_ptr.f_4");
_Static_assert(offsetof(R7uObj_0039bcd0_ptr, f_8) == 0x8, "R7uObj_0039bcd0_ptr.f_8");
_Static_assert(offsetof(R7uObj_0039bcd0_ptr, f_c) == 0xc, "R7uObj_0039bcd0_ptr.f_c");
#endif

typedef struct R7uObj_0039bcd0_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_0039bcd0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039bcd0_object, f_0) == 0x0, "R7uObj_0039bcd0_object.f_0");
_Static_assert(offsetof(R7uObj_0039bcd0_object, f_4) == 0x4, "R7uObj_0039bcd0_object.f_4");
_Static_assert(offsetof(R7uObj_0039bcd0_object, f_8) == 0x8, "R7uObj_0039bcd0_object.f_8");
#endif

typedef struct R7uObj_0039bd44_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    u8 f_c;
    u8 pad_d[3];
    GT_PTR32(void) f_10;
} R7uObj_0039bd44_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039bd44_ptr, f_0) == 0x0, "R7uObj_0039bd44_ptr.f_0");
_Static_assert(offsetof(R7uObj_0039bd44_ptr, f_4) == 0x4, "R7uObj_0039bd44_ptr.f_4");
_Static_assert(offsetof(R7uObj_0039bd44_ptr, f_8) == 0x8, "R7uObj_0039bd44_ptr.f_8");
_Static_assert(offsetof(R7uObj_0039bd44_ptr, f_c) == 0xc, "R7uObj_0039bd44_ptr.f_c");
_Static_assert(offsetof(R7uObj_0039bd44_ptr, f_10) == 0x10, "R7uObj_0039bd44_ptr.f_10");
#endif

typedef struct R7uObj_0039bd44_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_0039bd44_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039bd44_object, f_0) == 0x0, "R7uObj_0039bd44_object.f_0");
_Static_assert(offsetof(R7uObj_0039bd44_object, f_4) == 0x4, "R7uObj_0039bd44_object.f_4");
_Static_assert(offsetof(R7uObj_0039bd44_object, f_8) == 0x8, "R7uObj_0039bd44_object.f_8");
#endif

typedef struct R7uObj_0039d7a4_tmp {
    u8 pad_0[16];
    u32 f_10;
    u32 f_14;
    GT_PTR32(void) f_18;
    GT_PTR32(void) f_1c;
} R7uObj_0039d7a4_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039d7a4_tmp, f_10) == 0x10, "R7uObj_0039d7a4_tmp.f_10");
_Static_assert(offsetof(R7uObj_0039d7a4_tmp, f_14) == 0x14, "R7uObj_0039d7a4_tmp.f_14");
_Static_assert(offsetof(R7uObj_0039d7a4_tmp, f_18) == 0x18, "R7uObj_0039d7a4_tmp.f_18");
_Static_assert(offsetof(R7uObj_0039d7a4_tmp, f_1c) == 0x1c, "R7uObj_0039d7a4_tmp.f_1c");
#endif

typedef struct R7uObj_0039d7a4_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_0039d7a4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039d7a4_object, f_0) == 0x0, "R7uObj_0039d7a4_object.f_0");
_Static_assert(offsetof(R7uObj_0039d7a4_object, f_4) == 0x4, "R7uObj_0039d7a4_object.f_4");
_Static_assert(offsetof(R7uObj_0039d7a4_object, f_8) == 0x8, "R7uObj_0039d7a4_object.f_8");
#endif

typedef struct R7uObj_0039e3ec_ptr {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    GT_PTR32(void) f_10;
    u32 f_14;
    GT_PTR32(void) f_18;
    GT_PTR32(void) f_1c;
} R7uObj_0039e3ec_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039e3ec_ptr, f_0) == 0x0, "R7uObj_0039e3ec_ptr.f_0");
_Static_assert(offsetof(R7uObj_0039e3ec_ptr, f_4) == 0x4, "R7uObj_0039e3ec_ptr.f_4");
_Static_assert(offsetof(R7uObj_0039e3ec_ptr, f_8) == 0x8, "R7uObj_0039e3ec_ptr.f_8");
_Static_assert(offsetof(R7uObj_0039e3ec_ptr, f_c) == 0xc, "R7uObj_0039e3ec_ptr.f_c");
_Static_assert(offsetof(R7uObj_0039e3ec_ptr, f_10) == 0x10, "R7uObj_0039e3ec_ptr.f_10");
_Static_assert(offsetof(R7uObj_0039e3ec_ptr, f_14) == 0x14, "R7uObj_0039e3ec_ptr.f_14");
_Static_assert(offsetof(R7uObj_0039e3ec_ptr, f_18) == 0x18, "R7uObj_0039e3ec_ptr.f_18");
_Static_assert(offsetof(R7uObj_0039e3ec_ptr, f_1c) == 0x1c, "R7uObj_0039e3ec_ptr.f_1c");
#endif

typedef struct R7uObj_0039e3ec_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_0039e3ec_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039e3ec_object, f_0) == 0x0, "R7uObj_0039e3ec_object.f_0");
_Static_assert(offsetof(R7uObj_0039e3ec_object, f_4) == 0x4, "R7uObj_0039e3ec_object.f_4");
_Static_assert(offsetof(R7uObj_0039e3ec_object, f_8) == 0x8, "R7uObj_0039e3ec_object.f_8");
#endif

typedef struct R7uObj_0039f88c_tmp {
    u8 pad_0[4];
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    GT_PTR32(void) f_14;
    u32 f_18;
    GT_PTR32(void) f_1c;
    u8 pad_20[16];
    u32 f_30;
    u32 f_34;
    GT_PTR32(void) f_38;
    u8 pad_3c[944];
    GT_PTR32(void) f_3ec;
} R7uObj_0039f88c_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039f88c_tmp, f_4) == 0x4, "R7uObj_0039f88c_tmp.f_4");
_Static_assert(offsetof(R7uObj_0039f88c_tmp, f_8) == 0x8, "R7uObj_0039f88c_tmp.f_8");
_Static_assert(offsetof(R7uObj_0039f88c_tmp, f_c) == 0xc, "R7uObj_0039f88c_tmp.f_c");
_Static_assert(offsetof(R7uObj_0039f88c_tmp, f_10) == 0x10, "R7uObj_0039f88c_tmp.f_10");
_Static_assert(offsetof(R7uObj_0039f88c_tmp, f_14) == 0x14, "R7uObj_0039f88c_tmp.f_14");
_Static_assert(offsetof(R7uObj_0039f88c_tmp, f_18) == 0x18, "R7uObj_0039f88c_tmp.f_18");
_Static_assert(offsetof(R7uObj_0039f88c_tmp, f_1c) == 0x1c, "R7uObj_0039f88c_tmp.f_1c");
_Static_assert(offsetof(R7uObj_0039f88c_tmp, f_30) == 0x30, "R7uObj_0039f88c_tmp.f_30");
_Static_assert(offsetof(R7uObj_0039f88c_tmp, f_34) == 0x34, "R7uObj_0039f88c_tmp.f_34");
_Static_assert(offsetof(R7uObj_0039f88c_tmp, f_38) == 0x38, "R7uObj_0039f88c_tmp.f_38");
_Static_assert(offsetof(R7uObj_0039f88c_tmp, f_3ec) == 0x3ec, "R7uObj_0039f88c_tmp.f_3ec");
#endif

typedef struct R7uObj_0039f88c_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_0039f88c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039f88c_object, f_0) == 0x0, "R7uObj_0039f88c_object.f_0");
_Static_assert(offsetof(R7uObj_0039f88c_object, f_4) == 0x4, "R7uObj_0039f88c_object.f_4");
_Static_assert(offsetof(R7uObj_0039f88c_object, f_8) == 0x8, "R7uObj_0039f88c_object.f_8");
#endif

typedef struct R7uObj_0039f9fc_tmp {
    u8 pad_0[116];
    GT_PTR32(void) f_74;
} R7uObj_0039f9fc_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039f9fc_tmp, f_74) == 0x74, "R7uObj_0039f9fc_tmp.f_74");
#endif

typedef struct R7uObj_0039f9fc_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_0039f9fc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039f9fc_object, f_0) == 0x0, "R7uObj_0039f9fc_object.f_0");
_Static_assert(offsetof(R7uObj_0039f9fc_object, f_4) == 0x4, "R7uObj_0039f9fc_object.f_4");
_Static_assert(offsetof(R7uObj_0039f9fc_object, f_8) == 0x8, "R7uObj_0039f9fc_object.f_8");
#endif

typedef struct R7uObj_0039fad4_object {
    GT_PTR32(void) f_0;
} R7uObj_0039fad4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039fad4_object, f_0) == 0x0, "R7uObj_0039fad4_object.f_0");
#endif

typedef struct R7uObj_0039fad4_value2 {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_0039fad4_value2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039fad4_value2, f_4) == 0x4, "R7uObj_0039fad4_value2.f_4");
_Static_assert(offsetof(R7uObj_0039fad4_value2, f_8) == 0x8, "R7uObj_0039fad4_value2.f_8");
#endif

typedef struct R7uObj_0039fad4_ptr {
    GT_PTR32(void) f_0;
} R7uObj_0039fad4_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039fad4_ptr, f_0) == 0x0, "R7uObj_0039fad4_ptr.f_0");
#endif

typedef struct R7uObj_0039fad4_ptr2 {
    s32 f_0;
} R7uObj_0039fad4_ptr2;

_Static_assert(offsetof(R7uObj_0039fad4_ptr2, f_0) == 0x0, "R7uObj_0039fad4_ptr2.f_0");

typedef struct R7uObj_0039fbd8_value {
    u8 pad_0[37];
    u8 f_25;
} R7uObj_0039fbd8_value;

_Static_assert(offsetof(R7uObj_0039fbd8_value, f_25) == 0x25, "R7uObj_0039fbd8_value.f_25");

typedef struct R7uObj_0039fbd8_tmp {
    u8 pad_0[4];
    u32 f_4;
} R7uObj_0039fbd8_tmp;

_Static_assert(offsetof(R7uObj_0039fbd8_tmp, f_4) == 0x4, "R7uObj_0039fbd8_tmp.f_4");

typedef struct R7uObj_0039fc00_value {
    u8 pad_0[37];
    u8 f_25;
} R7uObj_0039fc00_value;

_Static_assert(offsetof(R7uObj_0039fc00_value, f_25) == 0x25, "R7uObj_0039fc00_value.f_25");

typedef struct R7uObj_0039fc00_tmp {
    u8 pad_0[4];
    u32 f_4;
} R7uObj_0039fc00_tmp;

_Static_assert(offsetof(R7uObj_0039fc00_tmp, f_4) == 0x4, "R7uObj_0039fc00_tmp.f_4");

typedef struct R7uObj_0039fc2c_value {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
} R7uObj_0039fc2c_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039fc2c_value, f_c) == 0xc, "R7uObj_0039fc2c_value.f_c");
#endif

typedef struct R7uObj_0039fc2c_ptr {
    GT_PTR32(void) f_0;
} R7uObj_0039fc2c_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039fc2c_ptr, f_0) == 0x0, "R7uObj_0039fc2c_ptr.f_0");
#endif

typedef struct R7uObj_0039fc50_value {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
} R7uObj_0039fc50_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039fc50_value, f_c) == 0xc, "R7uObj_0039fc50_value.f_c");
#endif

typedef struct R7uObj_0039fc50_ptr {
    GT_PTR32(void) f_0;
} R7uObj_0039fc50_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039fc50_ptr, f_0) == 0x0, "R7uObj_0039fc50_ptr.f_0");
#endif

typedef struct R7uObj_0039feec_object2 {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_0039feec_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039feec_object2, f_0) == 0x0, "R7uObj_0039feec_object2.f_0");
_Static_assert(offsetof(R7uObj_0039feec_object2, f_4) == 0x4, "R7uObj_0039feec_object2.f_4");
#endif

typedef struct R7uObj_0039feec_value {
    u8 pad_0[20];
    GT_PTR32(void) f_14;
    GT_PTR32(void) f_18;
    u8 pad_1c[9];
    u8 f_25;
} R7uObj_0039feec_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039feec_value, f_14) == 0x14, "R7uObj_0039feec_value.f_14");
_Static_assert(offsetof(R7uObj_0039feec_value, f_18) == 0x18, "R7uObj_0039feec_value.f_18");
_Static_assert(offsetof(R7uObj_0039feec_value, f_25) == 0x25, "R7uObj_0039feec_value.f_25");
#endif

typedef struct R7uObj_0039feec_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_0039feec_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039feec_ptr, f_0) == 0x0, "R7uObj_0039feec_ptr.f_0");
_Static_assert(offsetof(R7uObj_0039feec_ptr, f_4) == 0x4, "R7uObj_0039feec_ptr.f_4");
_Static_assert(offsetof(R7uObj_0039feec_ptr, f_8) == 0x8, "R7uObj_0039feec_ptr.f_8");
#endif

typedef struct R7uObj_0039feec_ptr3 {
    GT_PTR32(void) f_0;
} R7uObj_0039feec_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039feec_ptr3, f_0) == 0x0, "R7uObj_0039feec_ptr3.f_0");
#endif

typedef struct R7uObj_0039feec_ptr2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_0039feec_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039feec_ptr2, f_0) == 0x0, "R7uObj_0039feec_ptr2.f_0");
_Static_assert(offsetof(R7uObj_0039feec_ptr2, f_4) == 0x4, "R7uObj_0039feec_ptr2.f_4");
_Static_assert(offsetof(R7uObj_0039feec_ptr2, f_8) == 0x8, "R7uObj_0039feec_ptr2.f_8");
#endif

typedef struct R7uObj_003a015c_object {
    GT_PTR32(void) f_0;
} R7uObj_003a015c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a015c_object, f_0) == 0x0, "R7uObj_003a015c_object.f_0");
#endif

typedef struct R7uObj_003a02d0_ptr3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    s32 f_8;
    GT_PTR32(void) f_c;
} R7uObj_003a02d0_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a02d0_ptr3, f_0) == 0x0, "R7uObj_003a02d0_ptr3.f_0");
_Static_assert(offsetof(R7uObj_003a02d0_ptr3, f_4) == 0x4, "R7uObj_003a02d0_ptr3.f_4");
_Static_assert(offsetof(R7uObj_003a02d0_ptr3, f_8) == 0x8, "R7uObj_003a02d0_ptr3.f_8");
_Static_assert(offsetof(R7uObj_003a02d0_ptr3, f_c) == 0xc, "R7uObj_003a02d0_ptr3.f_c");
#endif

typedef struct R7uObj_003a02d0_object {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a02d0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a02d0_object, f_0) == 0x0, "R7uObj_003a02d0_object.f_0");
_Static_assert(offsetof(R7uObj_003a02d0_object, f_4) == 0x4, "R7uObj_003a02d0_object.f_4");
#endif

typedef struct R7uObj_003a02d0_ptr4 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a02d0_ptr4;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a02d0_ptr4, f_0) == 0x0, "R7uObj_003a02d0_ptr4.f_0");
_Static_assert(offsetof(R7uObj_003a02d0_ptr4, f_4) == 0x4, "R7uObj_003a02d0_ptr4.f_4");
#endif

typedef struct R7uObj_003a02d0_ptr2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    s32 f_8;
    GT_PTR32(void) f_c;
} R7uObj_003a02d0_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a02d0_ptr2, f_0) == 0x0, "R7uObj_003a02d0_ptr2.f_0");
_Static_assert(offsetof(R7uObj_003a02d0_ptr2, f_4) == 0x4, "R7uObj_003a02d0_ptr2.f_4");
_Static_assert(offsetof(R7uObj_003a02d0_ptr2, f_8) == 0x8, "R7uObj_003a02d0_ptr2.f_8");
_Static_assert(offsetof(R7uObj_003a02d0_ptr2, f_c) == 0xc, "R7uObj_003a02d0_ptr2.f_c");
#endif

typedef struct R7uObj_003a02d0_ptr {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
} R7uObj_003a02d0_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a02d0_ptr, f_0) == 0x0, "R7uObj_003a02d0_ptr.f_0");
_Static_assert(offsetof(R7uObj_003a02d0_ptr, f_8) == 0x8, "R7uObj_003a02d0_ptr.f_8");
#endif

typedef struct R7uObj_003a069c_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003a069c_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a069c_ptr2, f_0) == 0x0, "R7uObj_003a069c_ptr2.f_0");
#endif

typedef struct R7uObj_003a069c_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003a069c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a069c_object, f_0) == 0x0, "R7uObj_003a069c_object.f_0");
_Static_assert(offsetof(R7uObj_003a069c_object, f_4) == 0x4, "R7uObj_003a069c_object.f_4");
_Static_assert(offsetof(R7uObj_003a069c_object, f_8) == 0x8, "R7uObj_003a069c_object.f_8");
#endif

typedef struct R7uObj_003a069c_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003a069c_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a069c_ptr, f_0) == 0x0, "R7uObj_003a069c_ptr.f_0");
#endif

typedef struct R7uObj_003a0828_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003a0828_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a0828_ptr2, f_0) == 0x0, "R7uObj_003a0828_ptr2.f_0");
#endif

typedef struct R7uObj_003a0828_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003a0828_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a0828_object, f_0) == 0x0, "R7uObj_003a0828_object.f_0");
_Static_assert(offsetof(R7uObj_003a0828_object, f_4) == 0x4, "R7uObj_003a0828_object.f_4");
_Static_assert(offsetof(R7uObj_003a0828_object, f_8) == 0x8, "R7uObj_003a0828_object.f_8");
#endif

typedef struct R7uObj_003a0828_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003a0828_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a0828_ptr, f_0) == 0x0, "R7uObj_003a0828_ptr.f_0");
#endif

typedef struct R7uObj_003a0830_object {
    GT_PTR32(void) f_0;
} R7uObj_003a0830_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a0830_object, f_0) == 0x0, "R7uObj_003a0830_object.f_0");
#endif

typedef struct R7uObj_003a0830_value2 {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003a0830_value2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a0830_value2, f_4) == 0x4, "R7uObj_003a0830_value2.f_4");
_Static_assert(offsetof(R7uObj_003a0830_value2, f_8) == 0x8, "R7uObj_003a0830_value2.f_8");
#endif

typedef struct R7uObj_003a0830_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003a0830_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a0830_ptr, f_0) == 0x0, "R7uObj_003a0830_ptr.f_0");
#endif

typedef struct R7uObj_003a0830_ptr2 {
    s32 f_0;
} R7uObj_003a0830_ptr2;

_Static_assert(offsetof(R7uObj_003a0830_ptr2, f_0) == 0x0, "R7uObj_003a0830_ptr2.f_0");

typedef struct R7uObj_003a09e4_value {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
} R7uObj_003a09e4_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a09e4_value, f_c) == 0xc, "R7uObj_003a09e4_value.f_c");
#endif

typedef struct R7uObj_003a09e4_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003a09e4_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a09e4_ptr, f_0) == 0x0, "R7uObj_003a09e4_ptr.f_0");
#endif

typedef struct R7uObj_003a0a48_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003a0a48_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a0a48_ptr, f_0) == 0x0, "R7uObj_003a0a48_ptr.f_0");
#endif

typedef struct R7uObj_003a0a48_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a0a48_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a0a48_object, f_0) == 0x0, "R7uObj_003a0a48_object.f_0");
_Static_assert(offsetof(R7uObj_003a0a48_object, f_4) == 0x4, "R7uObj_003a0a48_object.f_4");
#endif

typedef struct R7uObj_003a0a48_ptr2 {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    GT_PTR32(void) f_c;
} R7uObj_003a0a48_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a0a48_ptr2, f_0) == 0x0, "R7uObj_003a0a48_ptr2.f_0");
_Static_assert(offsetof(R7uObj_003a0a48_ptr2, f_4) == 0x4, "R7uObj_003a0a48_ptr2.f_4");
_Static_assert(offsetof(R7uObj_003a0a48_ptr2, f_8) == 0x8, "R7uObj_003a0a48_ptr2.f_8");
_Static_assert(offsetof(R7uObj_003a0a48_ptr2, f_c) == 0xc, "R7uObj_003a0a48_ptr2.f_c");
#endif

typedef struct R7uObj_003a0a48_value2 {
    u8 pad_0[4];
    s32 f_4;
} R7uObj_003a0a48_value2;

_Static_assert(offsetof(R7uObj_003a0a48_value2, f_4) == 0x4, "R7uObj_003a0a48_value2.f_4");

typedef struct R7uObj_003a0a48_tmp {
    u8 pad_0[80];
    GT_PTR32(void) f_50;
} R7uObj_003a0a48_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a0a48_tmp, f_50) == 0x50, "R7uObj_003a0a48_tmp.f_50");
#endif

typedef struct R7uObj_003a0a78_object {
    GT_PTR32(void) f_0;
} R7uObj_003a0a78_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a0a78_object, f_0) == 0x0, "R7uObj_003a0a78_object.f_0");
#endif

typedef struct R7uObj_003a0dc8_value {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
} R7uObj_003a0dc8_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a0dc8_value, f_c) == 0xc, "R7uObj_003a0dc8_value.f_c");
#endif

typedef struct R7uObj_003a0dc8_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003a0dc8_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a0dc8_ptr, f_0) == 0x0, "R7uObj_003a0dc8_ptr.f_0");
#endif

typedef struct R7uObj_003a11c0_value {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003a11c0_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a11c0_value, f_4) == 0x4, "R7uObj_003a11c0_value.f_4");
#endif

typedef struct R7uObj_003a1264_object3 {
    GT_PTR32(void) f_0;
} R7uObj_003a1264_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a1264_object3, f_0) == 0x0, "R7uObj_003a1264_object3.f_0");
#endif

typedef struct R7uObj_003a1264_object {
    u32 f_0;
} R7uObj_003a1264_object;

_Static_assert(offsetof(R7uObj_003a1264_object, f_0) == 0x0, "R7uObj_003a1264_object.f_0");

typedef struct R7uObj_003a1290_object {
    GT_PTR32(void) f_0;
} R7uObj_003a1290_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a1290_object, f_0) == 0x0, "R7uObj_003a1290_object.f_0");
#endif

typedef struct R7uObj_003a1290_object3 {
    u32 f_0;
} R7uObj_003a1290_object3;

_Static_assert(offsetof(R7uObj_003a1290_object3, f_0) == 0x0, "R7uObj_003a1290_object3.f_0");

typedef struct R7uObj_003a12b8_object3 {
    GT_PTR32(void) f_0;
} R7uObj_003a12b8_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a12b8_object3, f_0) == 0x0, "R7uObj_003a12b8_object3.f_0");
#endif

typedef struct R7uObj_003a12b8_object {
    u32 f_0;
} R7uObj_003a12b8_object;

_Static_assert(offsetof(R7uObj_003a12b8_object, f_0) == 0x0, "R7uObj_003a12b8_object.f_0");

typedef struct R7uObj_003a12e8_object {
    GT_PTR32(void) f_0;
} R7uObj_003a12e8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a12e8_object, f_0) == 0x0, "R7uObj_003a12e8_object.f_0");
#endif

typedef struct R7uObj_003a12e8_object3 {
    u32 f_0;
} R7uObj_003a12e8_object3;

_Static_assert(offsetof(R7uObj_003a12e8_object3, f_0) == 0x0, "R7uObj_003a12e8_object3.f_0");

typedef struct R7uObj_003a13e8_value {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
} R7uObj_003a13e8_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a13e8_value, f_c) == 0xc, "R7uObj_003a13e8_value.f_c");
#endif

typedef struct R7uObj_003a13e8_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003a13e8_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a13e8_ptr, f_0) == 0x0, "R7uObj_003a13e8_ptr.f_0");
#endif

typedef struct R7uObj_003a16ec_object {
    GT_PTR32(void) f_0;
    u8 pad_4[76];
    u32 f_50;
    u32 f_54;
} R7uObj_003a16ec_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a16ec_object, f_0) == 0x0, "R7uObj_003a16ec_object.f_0");
_Static_assert(offsetof(R7uObj_003a16ec_object, f_50) == 0x50, "R7uObj_003a16ec_object.f_50");
_Static_assert(offsetof(R7uObj_003a16ec_object, f_54) == 0x54, "R7uObj_003a16ec_object.f_54");
#endif

typedef struct R7uObj_003a1748_object {
    GT_PTR32(void) f_0;
    u8 pad_4[76];
    u32 f_50;
    u32 f_54;
} R7uObj_003a1748_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a1748_object, f_0) == 0x0, "R7uObj_003a1748_object.f_0");
_Static_assert(offsetof(R7uObj_003a1748_object, f_50) == 0x50, "R7uObj_003a1748_object.f_50");
_Static_assert(offsetof(R7uObj_003a1748_object, f_54) == 0x54, "R7uObj_003a1748_object.f_54");
#endif

typedef struct R7uObj_003a17ac_object {
    GT_PTR32(void) f_0;
} R7uObj_003a17ac_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a17ac_object, f_0) == 0x0, "R7uObj_003a17ac_object.f_0");
#endif

typedef struct R7uObj_003a17d0_object {
    GT_PTR32(void) f_0;
} R7uObj_003a17d0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a17d0_object, f_0) == 0x0, "R7uObj_003a17d0_object.f_0");
#endif

typedef struct R7uObj_003a18ec_object {
    GT_PTR32(void) f_0;
} R7uObj_003a18ec_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a18ec_object, f_0) == 0x0, "R7uObj_003a18ec_object.f_0");
#endif

typedef struct R7uObj_003a1910_object {
    GT_PTR32(void) f_0;
} R7uObj_003a1910_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a1910_object, f_0) == 0x0, "R7uObj_003a1910_object.f_0");
#endif

typedef struct R7uObj_003a1e9c_value {
    u8 pad_0[20];
    s32 f_14;
} R7uObj_003a1e9c_value;

_Static_assert(offsetof(R7uObj_003a1e9c_value, f_14) == 0x14, "R7uObj_003a1e9c_value.f_14");

typedef struct R7uObj_003a1eec_object {
    GT_PTR32(void) f_0;
    u8 pad_4[144];
    s32 f_94;
} R7uObj_003a1eec_object;

typedef u32 (*R7uFn_003a1eec)(R7uObj_003a1eec_object *, u32, u32, u32, u32, u32, float, float, float, float);

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a1eec_object, f_0) == 0x0, "R7uObj_003a1eec_object.f_0");
_Static_assert(offsetof(R7uObj_003a1eec_object, f_94) == 0x94, "R7uObj_003a1eec_object.f_94");
#endif

typedef struct R7uObj_003a1f14_object {
    GT_PTR32(void) f_0;
    u8 pad_4[144];
    s32 f_94;
} R7uObj_003a1f14_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a1f14_object, f_0) == 0x0, "R7uObj_003a1f14_object.f_0");
_Static_assert(offsetof(R7uObj_003a1f14_object, f_94) == 0x94, "R7uObj_003a1f14_object.f_94");
#endif

typedef struct R7uObj_003a1fa0_value {
    u8 pad_0[14];
    u16 f_e;
} R7uObj_003a1fa0_value;

_Static_assert(offsetof(R7uObj_003a1fa0_value, f_e) == 0xe, "R7uObj_003a1fa0_value.f_e");

typedef struct R7uObj_003a2000_value {
    u8 pad_0[14];
    u16 f_e;
    u8 pad_10[88];
    u32 f_68;
} R7uObj_003a2000_value;

_Static_assert(offsetof(R7uObj_003a2000_value, f_e) == 0xe, "R7uObj_003a2000_value.f_e");
_Static_assert(offsetof(R7uObj_003a2000_value, f_68) == 0x68, "R7uObj_003a2000_value.f_68");

typedef struct R7uObj_003a2108_value {
    u8 pad_0[37];
    u8 f_25;
} R7uObj_003a2108_value;

_Static_assert(offsetof(R7uObj_003a2108_value, f_25) == 0x25, "R7uObj_003a2108_value.f_25");

typedef struct R7uObj_003a2108_tmp {
    u8 pad_0[4];
    u32 f_4;
} R7uObj_003a2108_tmp;

_Static_assert(offsetof(R7uObj_003a2108_tmp, f_4) == 0x4, "R7uObj_003a2108_tmp.f_4");

typedef struct R7uObj_003a2130_value {
    u8 pad_0[37];
    u8 f_25;
} R7uObj_003a2130_value;

_Static_assert(offsetof(R7uObj_003a2130_value, f_25) == 0x25, "R7uObj_003a2130_value.f_25");

typedef struct R7uObj_003a2130_tmp {
    u8 pad_0[4];
    u32 f_4;
} R7uObj_003a2130_tmp;

_Static_assert(offsetof(R7uObj_003a2130_tmp, f_4) == 0x4, "R7uObj_003a2130_tmp.f_4");

typedef struct R7uObj_003a216c_value {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    u8 pad_c[4];
    u32 f_10;
} R7uObj_003a216c_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a216c_value, f_8) == 0x8, "R7uObj_003a216c_value.f_8");
_Static_assert(offsetof(R7uObj_003a216c_value, f_10) == 0x10, "R7uObj_003a216c_value.f_10");
#endif

typedef struct R7uObj_003a216c_tmp2 {
    u8 pad_0[104];
    GT_PTR32(void) f_68;
} R7uObj_003a216c_tmp2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a216c_tmp2, f_68) == 0x68, "R7uObj_003a216c_tmp2.f_68");
#endif

typedef struct R7uObj_003a21dc_value {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    u32 f_c;
    GT_PTR32(void) f_10;
} R7uObj_003a21dc_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a21dc_value, f_8) == 0x8, "R7uObj_003a21dc_value.f_8");
_Static_assert(offsetof(R7uObj_003a21dc_value, f_c) == 0xc, "R7uObj_003a21dc_value.f_c");
_Static_assert(offsetof(R7uObj_003a21dc_value, f_10) == 0x10, "R7uObj_003a21dc_value.f_10");
#endif

typedef struct R7uObj_003a21dc_tmp {
    u8 pad_0[4];
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003a21dc_tmp;

_Static_assert(offsetof(R7uObj_003a21dc_tmp, f_4) == 0x4, "R7uObj_003a21dc_tmp.f_4");
_Static_assert(offsetof(R7uObj_003a21dc_tmp, f_8) == 0x8, "R7uObj_003a21dc_tmp.f_8");
_Static_assert(offsetof(R7uObj_003a21dc_tmp, f_c) == 0xc, "R7uObj_003a21dc_tmp.f_c");

typedef struct R7uObj_003a21dc_object2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003a21dc_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a21dc_object2, f_0) == 0x0, "R7uObj_003a21dc_object2.f_0");
_Static_assert(offsetof(R7uObj_003a21dc_object2, f_4) == 0x4, "R7uObj_003a21dc_object2.f_4");
_Static_assert(offsetof(R7uObj_003a21dc_object2, f_8) == 0x8, "R7uObj_003a21dc_object2.f_8");
#endif

typedef struct R7uObj_003a22a8_value {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
} R7uObj_003a22a8_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a22a8_value, f_c) == 0xc, "R7uObj_003a22a8_value.f_c");
#endif

typedef struct R7uObj_003a22a8_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003a22a8_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a22a8_ptr, f_0) == 0x0, "R7uObj_003a22a8_ptr.f_0");
#endif

typedef struct R7uObj_003a22cc_value {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
} R7uObj_003a22cc_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a22cc_value, f_c) == 0xc, "R7uObj_003a22cc_value.f_c");
#endif

typedef struct R7uObj_003a22cc_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003a22cc_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a22cc_ptr, f_0) == 0x0, "R7uObj_003a22cc_ptr.f_0");
#endif

typedef struct R7uObj_003a22f0_value {
    u8 pad_0[12];
    u32 f_c;
    GT_PTR32(void) f_10;
    u8 pad_14[8];
    s32 f_1c;
} R7uObj_003a22f0_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a22f0_value, f_c) == 0xc, "R7uObj_003a22f0_value.f_c");
_Static_assert(offsetof(R7uObj_003a22f0_value, f_10) == 0x10, "R7uObj_003a22f0_value.f_10");
_Static_assert(offsetof(R7uObj_003a22f0_value, f_1c) == 0x1c, "R7uObj_003a22f0_value.f_1c");
#endif

typedef struct R7uObj_003a22f0_tmp {
    u8 pad_0[4];
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003a22f0_tmp;

_Static_assert(offsetof(R7uObj_003a22f0_tmp, f_4) == 0x4, "R7uObj_003a22f0_tmp.f_4");
_Static_assert(offsetof(R7uObj_003a22f0_tmp, f_8) == 0x8, "R7uObj_003a22f0_tmp.f_8");
_Static_assert(offsetof(R7uObj_003a22f0_tmp, f_c) == 0xc, "R7uObj_003a22f0_tmp.f_c");

typedef struct R7uObj_003a22f0_object2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003a22f0_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a22f0_object2, f_0) == 0x0, "R7uObj_003a22f0_object2.f_0");
_Static_assert(offsetof(R7uObj_003a22f0_object2, f_4) == 0x4, "R7uObj_003a22f0_object2.f_4");
_Static_assert(offsetof(R7uObj_003a22f0_object2, f_8) == 0x8, "R7uObj_003a22f0_object2.f_8");
#endif

typedef struct R7uObj_003a237c_value {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    GT_PTR32(void) f_18;
} R7uObj_003a237c_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a237c_value, f_8) == 0x8, "R7uObj_003a237c_value.f_8");
_Static_assert(offsetof(R7uObj_003a237c_value, f_c) == 0xc, "R7uObj_003a237c_value.f_c");
_Static_assert(offsetof(R7uObj_003a237c_value, f_10) == 0x10, "R7uObj_003a237c_value.f_10");
_Static_assert(offsetof(R7uObj_003a237c_value, f_14) == 0x14, "R7uObj_003a237c_value.f_14");
_Static_assert(offsetof(R7uObj_003a237c_value, f_18) == 0x18, "R7uObj_003a237c_value.f_18");
#endif

typedef struct R7uObj_003a237c_tmp2 {
    u8 pad_0[64];
    GT_PTR32(void) f_40;
    u8 pad_44[4];
    GT_PTR32(void) f_48;
    u8 pad_4c[78];
    s16 f_9a;
} R7uObj_003a237c_tmp2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a237c_tmp2, f_40) == 0x40, "R7uObj_003a237c_tmp2.f_40");
_Static_assert(offsetof(R7uObj_003a237c_tmp2, f_48) == 0x48, "R7uObj_003a237c_tmp2.f_48");
_Static_assert(offsetof(R7uObj_003a237c_tmp2, f_9a) == 0x9a, "R7uObj_003a237c_tmp2.f_9a");
#endif

typedef struct R7uObj_003a237c_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003a237c_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a237c_ptr, f_0) == 0x0, "R7uObj_003a237c_ptr.f_0");
#endif

typedef struct R7uObj_003a2470_value {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    u8 pad_c[4];
    u32 f_10;
    u32 f_14;
} R7uObj_003a2470_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a2470_value, f_8) == 0x8, "R7uObj_003a2470_value.f_8");
_Static_assert(offsetof(R7uObj_003a2470_value, f_10) == 0x10, "R7uObj_003a2470_value.f_10");
_Static_assert(offsetof(R7uObj_003a2470_value, f_14) == 0x14, "R7uObj_003a2470_value.f_14");
#endif

typedef struct R7uObj_003a2470_tmp3 {
    u8 pad_0[64];
    GT_PTR32(void) f_40;
    u8 pad_44[4];
    GT_PTR32(void) f_48;
} R7uObj_003a2470_tmp3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a2470_tmp3, f_40) == 0x40, "R7uObj_003a2470_tmp3.f_40");
_Static_assert(offsetof(R7uObj_003a2470_tmp3, f_48) == 0x48, "R7uObj_003a2470_tmp3.f_48");
#endif

typedef struct R7uObj_003a2470_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003a2470_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a2470_ptr, f_0) == 0x0, "R7uObj_003a2470_ptr.f_0");
#endif

typedef struct R7uObj_003a2544_value {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    GT_PTR32(void) f_18;
    u32 f_1c;
} R7uObj_003a2544_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a2544_value, f_8) == 0x8, "R7uObj_003a2544_value.f_8");
_Static_assert(offsetof(R7uObj_003a2544_value, f_c) == 0xc, "R7uObj_003a2544_value.f_c");
_Static_assert(offsetof(R7uObj_003a2544_value, f_10) == 0x10, "R7uObj_003a2544_value.f_10");
_Static_assert(offsetof(R7uObj_003a2544_value, f_14) == 0x14, "R7uObj_003a2544_value.f_14");
_Static_assert(offsetof(R7uObj_003a2544_value, f_18) == 0x18, "R7uObj_003a2544_value.f_18");
_Static_assert(offsetof(R7uObj_003a2544_value, f_1c) == 0x1c, "R7uObj_003a2544_value.f_1c");
#endif

typedef struct R7uObj_003a2614_object {
    GT_PTR32(void) f_0;
} R7uObj_003a2614_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a2614_object, f_0) == 0x0, "R7uObj_003a2614_object.f_0");
#endif

typedef struct R7uObj_003a2614_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
    u32 f_18;
} R7uObj_003a2614_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a2614_ptr, f_0) == 0x0, "R7uObj_003a2614_ptr.f_0");
_Static_assert(offsetof(R7uObj_003a2614_ptr, f_4) == 0x4, "R7uObj_003a2614_ptr.f_4");
_Static_assert(offsetof(R7uObj_003a2614_ptr, f_8) == 0x8, "R7uObj_003a2614_ptr.f_8");
_Static_assert(offsetof(R7uObj_003a2614_ptr, f_c) == 0xc, "R7uObj_003a2614_ptr.f_c");
_Static_assert(offsetof(R7uObj_003a2614_ptr, f_10) == 0x10, "R7uObj_003a2614_ptr.f_10");
_Static_assert(offsetof(R7uObj_003a2614_ptr, f_14) == 0x14, "R7uObj_003a2614_ptr.f_14");
_Static_assert(offsetof(R7uObj_003a2614_ptr, f_18) == 0x18, "R7uObj_003a2614_ptr.f_18");
#endif

typedef struct R7uObj_003a2614_tmp {
    u8 pad_0[64];
    u32 f_40;
    u32 f_44;
} R7uObj_003a2614_tmp;

_Static_assert(offsetof(R7uObj_003a2614_tmp, f_40) == 0x40, "R7uObj_003a2614_tmp.f_40");
_Static_assert(offsetof(R7uObj_003a2614_tmp, f_44) == 0x44, "R7uObj_003a2614_tmp.f_44");

typedef struct R7uObj_003a28f0_object2 {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a28f0_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a28f0_object2, f_0) == 0x0, "R7uObj_003a28f0_object2.f_0");
_Static_assert(offsetof(R7uObj_003a28f0_object2, f_4) == 0x4, "R7uObj_003a28f0_object2.f_4");
#endif

typedef struct R7uObj_003a28f0_value {
    u8 pad_0[20];
    GT_PTR32(void) f_14;
    GT_PTR32(void) f_18;
    u8 pad_1c[9];
    u8 f_25;
} R7uObj_003a28f0_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a28f0_value, f_14) == 0x14, "R7uObj_003a28f0_value.f_14");
_Static_assert(offsetof(R7uObj_003a28f0_value, f_18) == 0x18, "R7uObj_003a28f0_value.f_18");
_Static_assert(offsetof(R7uObj_003a28f0_value, f_25) == 0x25, "R7uObj_003a28f0_value.f_25");
#endif

typedef struct R7uObj_003a28f0_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003a28f0_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a28f0_ptr, f_0) == 0x0, "R7uObj_003a28f0_ptr.f_0");
_Static_assert(offsetof(R7uObj_003a28f0_ptr, f_4) == 0x4, "R7uObj_003a28f0_ptr.f_4");
_Static_assert(offsetof(R7uObj_003a28f0_ptr, f_8) == 0x8, "R7uObj_003a28f0_ptr.f_8");
#endif

typedef struct R7uObj_003a28f0_ptr3 {
    GT_PTR32(void) f_0;
} R7uObj_003a28f0_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a28f0_ptr3, f_0) == 0x0, "R7uObj_003a28f0_ptr3.f_0");
#endif

typedef struct R7uObj_003a28f0_ptr2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003a28f0_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a28f0_ptr2, f_0) == 0x0, "R7uObj_003a28f0_ptr2.f_0");
_Static_assert(offsetof(R7uObj_003a28f0_ptr2, f_4) == 0x4, "R7uObj_003a28f0_ptr2.f_4");
_Static_assert(offsetof(R7uObj_003a28f0_ptr2, f_8) == 0x8, "R7uObj_003a28f0_ptr2.f_8");
#endif

typedef struct R7uObj_003a2ba4_object {
    GT_PTR32(void) f_0;
} R7uObj_003a2ba4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a2ba4_object, f_0) == 0x0, "R7uObj_003a2ba4_object.f_0");
#endif

typedef struct R7uObj_003a2ba4_object2 {
    u32 f_0;
} R7uObj_003a2ba4_object2;

_Static_assert(offsetof(R7uObj_003a2ba4_object2, f_0) == 0x0, "R7uObj_003a2ba4_object2.f_0");

typedef struct R7uObj_003a2ba4_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
    u32 f_18;
    GT_PTR32(void) f_1c;
} R7uObj_003a2ba4_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a2ba4_ptr, f_0) == 0x0, "R7uObj_003a2ba4_ptr.f_0");
_Static_assert(offsetof(R7uObj_003a2ba4_ptr, f_4) == 0x4, "R7uObj_003a2ba4_ptr.f_4");
_Static_assert(offsetof(R7uObj_003a2ba4_ptr, f_8) == 0x8, "R7uObj_003a2ba4_ptr.f_8");
_Static_assert(offsetof(R7uObj_003a2ba4_ptr, f_c) == 0xc, "R7uObj_003a2ba4_ptr.f_c");
_Static_assert(offsetof(R7uObj_003a2ba4_ptr, f_10) == 0x10, "R7uObj_003a2ba4_ptr.f_10");
_Static_assert(offsetof(R7uObj_003a2ba4_ptr, f_14) == 0x14, "R7uObj_003a2ba4_ptr.f_14");
_Static_assert(offsetof(R7uObj_003a2ba4_ptr, f_18) == 0x18, "R7uObj_003a2ba4_ptr.f_18");
_Static_assert(offsetof(R7uObj_003a2ba4_ptr, f_1c) == 0x1c, "R7uObj_003a2ba4_ptr.f_1c");
#endif

typedef struct R7uObj_003a2ba4_tmp {
    u8 pad_0[64];
    u32 f_40;
    u32 f_44;
} R7uObj_003a2ba4_tmp;

_Static_assert(offsetof(R7uObj_003a2ba4_tmp, f_40) == 0x40, "R7uObj_003a2ba4_tmp.f_40");
_Static_assert(offsetof(R7uObj_003a2ba4_tmp, f_44) == 0x44, "R7uObj_003a2ba4_tmp.f_44");

typedef struct R7uObj_003a2c60_object {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    u32 f_8;
    GT_PTR32(void) f_c;
    u8 pad_10[4];
    GT_PTR32(void) f_14;
    u8 pad_18[8];
    GT_PTR32(void) f_20;
    u8 pad_24[4];
    GT_PTR32(void) f_28;
} R7uObj_003a2c60_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a2c60_object, f_0) == 0x0, "R7uObj_003a2c60_object.f_0");
_Static_assert(offsetof(R7uObj_003a2c60_object, f_8) == 0x8, "R7uObj_003a2c60_object.f_8");
_Static_assert(offsetof(R7uObj_003a2c60_object, f_c) == 0xc, "R7uObj_003a2c60_object.f_c");
_Static_assert(offsetof(R7uObj_003a2c60_object, f_14) == 0x14, "R7uObj_003a2c60_object.f_14");
_Static_assert(offsetof(R7uObj_003a2c60_object, f_20) == 0x20, "R7uObj_003a2c60_object.f_20");
_Static_assert(offsetof(R7uObj_003a2c60_object, f_28) == 0x28, "R7uObj_003a2c60_object.f_28");
#endif

typedef struct R7uObj_003a2c60_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003a2c60_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a2c60_ptr, f_0) == 0x0, "R7uObj_003a2c60_ptr.f_0");
_Static_assert(offsetof(R7uObj_003a2c60_ptr, f_4) == 0x4, "R7uObj_003a2c60_ptr.f_4");
_Static_assert(offsetof(R7uObj_003a2c60_ptr, f_8) == 0x8, "R7uObj_003a2c60_ptr.f_8");
#endif

typedef struct R7uObj_003a2e6c_object {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    u32 f_8;
    GT_PTR32(void) f_c;
    u8 pad_10[4];
    GT_PTR32(void) f_14;
    u8 pad_18[8];
    GT_PTR32(void) f_20;
    u8 pad_24[4];
    GT_PTR32(void) f_28;
} R7uObj_003a2e6c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a2e6c_object, f_0) == 0x0, "R7uObj_003a2e6c_object.f_0");
_Static_assert(offsetof(R7uObj_003a2e6c_object, f_8) == 0x8, "R7uObj_003a2e6c_object.f_8");
_Static_assert(offsetof(R7uObj_003a2e6c_object, f_c) == 0xc, "R7uObj_003a2e6c_object.f_c");
_Static_assert(offsetof(R7uObj_003a2e6c_object, f_14) == 0x14, "R7uObj_003a2e6c_object.f_14");
_Static_assert(offsetof(R7uObj_003a2e6c_object, f_20) == 0x20, "R7uObj_003a2e6c_object.f_20");
_Static_assert(offsetof(R7uObj_003a2e6c_object, f_28) == 0x28, "R7uObj_003a2e6c_object.f_28");
#endif

typedef struct R7uObj_003a2e6c_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003a2e6c_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a2e6c_ptr, f_0) == 0x0, "R7uObj_003a2e6c_ptr.f_0");
_Static_assert(offsetof(R7uObj_003a2e6c_ptr, f_4) == 0x4, "R7uObj_003a2e6c_ptr.f_4");
_Static_assert(offsetof(R7uObj_003a2e6c_ptr, f_8) == 0x8, "R7uObj_003a2e6c_ptr.f_8");
#endif

typedef struct R7uObj_003a3404_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003a3404_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3404_ptr2, f_0) == 0x0, "R7uObj_003a3404_ptr2.f_0");
#endif

typedef struct R7uObj_003a3404_ptr5 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    s32 f_8;
    GT_PTR32(void) f_c;
} R7uObj_003a3404_ptr5;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3404_ptr5, f_0) == 0x0, "R7uObj_003a3404_ptr5.f_0");
_Static_assert(offsetof(R7uObj_003a3404_ptr5, f_4) == 0x4, "R7uObj_003a3404_ptr5.f_4");
_Static_assert(offsetof(R7uObj_003a3404_ptr5, f_8) == 0x8, "R7uObj_003a3404_ptr5.f_8");
_Static_assert(offsetof(R7uObj_003a3404_ptr5, f_c) == 0xc, "R7uObj_003a3404_ptr5.f_c");
#endif

typedef struct R7uObj_003a3404_object {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a3404_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3404_object, f_0) == 0x0, "R7uObj_003a3404_object.f_0");
_Static_assert(offsetof(R7uObj_003a3404_object, f_4) == 0x4, "R7uObj_003a3404_object.f_4");
#endif

typedef struct R7uObj_003a3404_ptr6 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a3404_ptr6;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3404_ptr6, f_0) == 0x0, "R7uObj_003a3404_ptr6.f_0");
_Static_assert(offsetof(R7uObj_003a3404_ptr6, f_4) == 0x4, "R7uObj_003a3404_ptr6.f_4");
#endif

typedef struct R7uObj_003a3404_ptr3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    s32 f_8;
    GT_PTR32(void) f_c;
} R7uObj_003a3404_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3404_ptr3, f_0) == 0x0, "R7uObj_003a3404_ptr3.f_0");
_Static_assert(offsetof(R7uObj_003a3404_ptr3, f_4) == 0x4, "R7uObj_003a3404_ptr3.f_4");
_Static_assert(offsetof(R7uObj_003a3404_ptr3, f_8) == 0x8, "R7uObj_003a3404_ptr3.f_8");
_Static_assert(offsetof(R7uObj_003a3404_ptr3, f_c) == 0xc, "R7uObj_003a3404_ptr3.f_c");
#endif

typedef struct R7uObj_003a3404_ptr {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
} R7uObj_003a3404_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3404_ptr, f_0) == 0x0, "R7uObj_003a3404_ptr.f_0");
_Static_assert(offsetof(R7uObj_003a3404_ptr, f_8) == 0x8, "R7uObj_003a3404_ptr.f_8");
#endif

typedef struct R7uObj_003a36b8_value {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
    u8 pad_8[4];
    GT_PTR32(void) f_c;
} R7uObj_003a36b8_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a36b8_value, f_4) == 0x4, "R7uObj_003a36b8_value.f_4");
_Static_assert(offsetof(R7uObj_003a36b8_value, f_c) == 0xc, "R7uObj_003a36b8_value.f_c");
#endif

typedef struct R7uObj_003a36b8_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003a36b8_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a36b8_ptr, f_0) == 0x0, "R7uObj_003a36b8_ptr.f_0");
_Static_assert(offsetof(R7uObj_003a36b8_ptr, f_4) == 0x4, "R7uObj_003a36b8_ptr.f_4");
_Static_assert(offsetof(R7uObj_003a36b8_ptr, f_8) == 0x8, "R7uObj_003a36b8_ptr.f_8");
#endif

typedef struct R7uObj_003a3770_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a3770_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3770_object, f_0) == 0x0, "R7uObj_003a3770_object.f_0");
_Static_assert(offsetof(R7uObj_003a3770_object, f_4) == 0x4, "R7uObj_003a3770_object.f_4");
#endif

typedef struct R7uObj_003a3770_object3 {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a3770_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3770_object3, f_0) == 0x0, "R7uObj_003a3770_object3.f_0");
_Static_assert(offsetof(R7uObj_003a3770_object3, f_4) == 0x4, "R7uObj_003a3770_object3.f_4");
#endif

typedef struct R7uObj_003a3770_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003a3770_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3770_ptr2, f_0) == 0x0, "R7uObj_003a3770_ptr2.f_0");
#endif

typedef struct R7uObj_003a3770_tmp2 {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003a3770_tmp2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3770_tmp2, f_4) == 0x4, "R7uObj_003a3770_tmp2.f_4");
#endif

typedef struct R7uObj_003a3770_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003a3770_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3770_ptr, f_0) == 0x0, "R7uObj_003a3770_ptr.f_0");
_Static_assert(offsetof(R7uObj_003a3770_ptr, f_4) == 0x4, "R7uObj_003a3770_ptr.f_4");
_Static_assert(offsetof(R7uObj_003a3770_ptr, f_8) == 0x8, "R7uObj_003a3770_ptr.f_8");
#endif

typedef struct R7uObj_003a3880_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a3880_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3880_object, f_0) == 0x0, "R7uObj_003a3880_object.f_0");
_Static_assert(offsetof(R7uObj_003a3880_object, f_4) == 0x4, "R7uObj_003a3880_object.f_4");
#endif

typedef struct R7uObj_003a3880_object3 {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a3880_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3880_object3, f_0) == 0x0, "R7uObj_003a3880_object3.f_0");
_Static_assert(offsetof(R7uObj_003a3880_object3, f_4) == 0x4, "R7uObj_003a3880_object3.f_4");
#endif

typedef struct R7uObj_003a3880_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003a3880_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3880_ptr2, f_0) == 0x0, "R7uObj_003a3880_ptr2.f_0");
#endif

typedef struct R7uObj_003a3880_tmp2 {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003a3880_tmp2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3880_tmp2, f_4) == 0x4, "R7uObj_003a3880_tmp2.f_4");
#endif

typedef struct R7uObj_003a3880_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003a3880_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3880_ptr, f_0) == 0x0, "R7uObj_003a3880_ptr.f_0");
_Static_assert(offsetof(R7uObj_003a3880_ptr, f_4) == 0x4, "R7uObj_003a3880_ptr.f_4");
_Static_assert(offsetof(R7uObj_003a3880_ptr, f_8) == 0x8, "R7uObj_003a3880_ptr.f_8");
#endif

typedef struct R7uObj_003a3990_object {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    u32 f_8;
    u32 f_c;
    u8 pad_10[12];
    GT_PTR32(void) f_1c;
} R7uObj_003a3990_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3990_object, f_0) == 0x0, "R7uObj_003a3990_object.f_0");
_Static_assert(offsetof(R7uObj_003a3990_object, f_8) == 0x8, "R7uObj_003a3990_object.f_8");
_Static_assert(offsetof(R7uObj_003a3990_object, f_c) == 0xc, "R7uObj_003a3990_object.f_c");
_Static_assert(offsetof(R7uObj_003a3990_object, f_1c) == 0x1c, "R7uObj_003a3990_object.f_1c");
#endif

typedef struct R7uObj_003a3990_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003a3990_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3990_ptr, f_0) == 0x0, "R7uObj_003a3990_ptr.f_0");
_Static_assert(offsetof(R7uObj_003a3990_ptr, f_4) == 0x4, "R7uObj_003a3990_ptr.f_4");
_Static_assert(offsetof(R7uObj_003a3990_ptr, f_8) == 0x8, "R7uObj_003a3990_ptr.f_8");
#endif

typedef struct R7uObj_003a3b0c_value {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003a3b0c_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3b0c_value, f_4) == 0x4, "R7uObj_003a3b0c_value.f_4");
#endif

typedef struct R7uObj_003a3b0c_ptr2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a3b0c_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3b0c_ptr2, f_0) == 0x0, "R7uObj_003a3b0c_ptr2.f_0");
_Static_assert(offsetof(R7uObj_003a3b0c_ptr2, f_4) == 0x4, "R7uObj_003a3b0c_ptr2.f_4");
#endif

typedef struct R7uObj_003a3b0c_object3 {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a3b0c_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3b0c_object3, f_0) == 0x0, "R7uObj_003a3b0c_object3.f_0");
_Static_assert(offsetof(R7uObj_003a3b0c_object3, f_4) == 0x4, "R7uObj_003a3b0c_object3.f_4");
#endif

typedef struct R7uObj_003a3b0c_ptr3 {
    GT_PTR32(void) f_0;
} R7uObj_003a3b0c_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3b0c_ptr3, f_0) == 0x0, "R7uObj_003a3b0c_ptr3.f_0");
#endif

typedef struct R7uObj_003a3b0c_tmp3 {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003a3b0c_tmp3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3b0c_tmp3, f_4) == 0x4, "R7uObj_003a3b0c_tmp3.f_4");
#endif

typedef struct R7uObj_003a3b0c_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003a3b0c_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3b0c_ptr, f_0) == 0x0, "R7uObj_003a3b0c_ptr.f_0");
_Static_assert(offsetof(R7uObj_003a3b0c_ptr, f_4) == 0x4, "R7uObj_003a3b0c_ptr.f_4");
_Static_assert(offsetof(R7uObj_003a3b0c_ptr, f_8) == 0x8, "R7uObj_003a3b0c_ptr.f_8");
#endif

typedef struct R7uObj_003a3c74_value {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003a3c74_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3c74_value, f_4) == 0x4, "R7uObj_003a3c74_value.f_4");
#endif

typedef struct R7uObj_003a3c74_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003a3c74_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3c74_ptr, f_0) == 0x0, "R7uObj_003a3c74_ptr.f_0");
_Static_assert(offsetof(R7uObj_003a3c74_ptr, f_4) == 0x4, "R7uObj_003a3c74_ptr.f_4");
_Static_assert(offsetof(R7uObj_003a3c74_ptr, f_8) == 0x8, "R7uObj_003a3c74_ptr.f_8");
#endif

typedef struct R7uObj_003a3d2c_value {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003a3d2c_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3d2c_value, f_4) == 0x4, "R7uObj_003a3d2c_value.f_4");
#endif

typedef struct R7uObj_003a3d2c_ptr2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a3d2c_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3d2c_ptr2, f_0) == 0x0, "R7uObj_003a3d2c_ptr2.f_0");
_Static_assert(offsetof(R7uObj_003a3d2c_ptr2, f_4) == 0x4, "R7uObj_003a3d2c_ptr2.f_4");
#endif

typedef struct R7uObj_003a3d2c_object3 {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a3d2c_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3d2c_object3, f_0) == 0x0, "R7uObj_003a3d2c_object3.f_0");
_Static_assert(offsetof(R7uObj_003a3d2c_object3, f_4) == 0x4, "R7uObj_003a3d2c_object3.f_4");
#endif

typedef struct R7uObj_003a3d2c_ptr3 {
    GT_PTR32(void) f_0;
} R7uObj_003a3d2c_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3d2c_ptr3, f_0) == 0x0, "R7uObj_003a3d2c_ptr3.f_0");
#endif

typedef struct R7uObj_003a3d2c_tmp3 {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003a3d2c_tmp3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3d2c_tmp3, f_4) == 0x4, "R7uObj_003a3d2c_tmp3.f_4");
#endif

typedef struct R7uObj_003a3d2c_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003a3d2c_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3d2c_ptr, f_0) == 0x0, "R7uObj_003a3d2c_ptr.f_0");
_Static_assert(offsetof(R7uObj_003a3d2c_ptr, f_4) == 0x4, "R7uObj_003a3d2c_ptr.f_4");
_Static_assert(offsetof(R7uObj_003a3d2c_ptr, f_8) == 0x8, "R7uObj_003a3d2c_ptr.f_8");
#endif

typedef struct R7uObj_003a3e94_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a3e94_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3e94_object, f_0) == 0x0, "R7uObj_003a3e94_object.f_0");
_Static_assert(offsetof(R7uObj_003a3e94_object, f_4) == 0x4, "R7uObj_003a3e94_object.f_4");
#endif

typedef struct R7uObj_003a3e94_object3 {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a3e94_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3e94_object3, f_0) == 0x0, "R7uObj_003a3e94_object3.f_0");
_Static_assert(offsetof(R7uObj_003a3e94_object3, f_4) == 0x4, "R7uObj_003a3e94_object3.f_4");
#endif

typedef struct R7uObj_003a3e94_tmp {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003a3e94_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3e94_tmp, f_4) == 0x4, "R7uObj_003a3e94_tmp.f_4");
#endif

typedef struct R7uObj_003a3ee4_object3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a3ee4_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3ee4_object3, f_0) == 0x0, "R7uObj_003a3ee4_object3.f_0");
_Static_assert(offsetof(R7uObj_003a3ee4_object3, f_4) == 0x4, "R7uObj_003a3ee4_object3.f_4");
#endif

typedef struct R7uObj_003a3ee4_object {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a3ee4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3ee4_object, f_0) == 0x0, "R7uObj_003a3ee4_object.f_0");
_Static_assert(offsetof(R7uObj_003a3ee4_object, f_4) == 0x4, "R7uObj_003a3ee4_object.f_4");
#endif

typedef struct R7uObj_003a3ee4_tmp {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003a3ee4_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3ee4_tmp, f_4) == 0x4, "R7uObj_003a3ee4_tmp.f_4");
#endif

typedef struct R7uObj_003a3f34_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a3f34_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3f34_object, f_0) == 0x0, "R7uObj_003a3f34_object.f_0");
_Static_assert(offsetof(R7uObj_003a3f34_object, f_4) == 0x4, "R7uObj_003a3f34_object.f_4");
#endif

typedef struct R7uObj_003a3f34_object3 {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a3f34_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3f34_object3, f_0) == 0x0, "R7uObj_003a3f34_object3.f_0");
_Static_assert(offsetof(R7uObj_003a3f34_object3, f_4) == 0x4, "R7uObj_003a3f34_object3.f_4");
#endif

typedef struct R7uObj_003a3f34_tmp {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003a3f34_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3f34_tmp, f_4) == 0x4, "R7uObj_003a3f34_tmp.f_4");
#endif

typedef struct R7uObj_003a3f84_object3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a3f84_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3f84_object3, f_0) == 0x0, "R7uObj_003a3f84_object3.f_0");
_Static_assert(offsetof(R7uObj_003a3f84_object3, f_4) == 0x4, "R7uObj_003a3f84_object3.f_4");
#endif

typedef struct R7uObj_003a3f84_object {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a3f84_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3f84_object, f_0) == 0x0, "R7uObj_003a3f84_object.f_0");
_Static_assert(offsetof(R7uObj_003a3f84_object, f_4) == 0x4, "R7uObj_003a3f84_object.f_4");
#endif

typedef struct R7uObj_003a3f84_tmp {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003a3f84_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3f84_tmp, f_4) == 0x4, "R7uObj_003a3f84_tmp.f_4");
#endif

typedef struct R7uObj_003a3fd4_object3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a3fd4_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3fd4_object3, f_0) == 0x0, "R7uObj_003a3fd4_object3.f_0");
_Static_assert(offsetof(R7uObj_003a3fd4_object3, f_4) == 0x4, "R7uObj_003a3fd4_object3.f_4");
#endif

typedef struct R7uObj_003a3fd4_object {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a3fd4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3fd4_object, f_0) == 0x0, "R7uObj_003a3fd4_object.f_0");
_Static_assert(offsetof(R7uObj_003a3fd4_object, f_4) == 0x4, "R7uObj_003a3fd4_object.f_4");
#endif

typedef struct R7uObj_003a3fd4_tmp {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003a3fd4_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a3fd4_tmp, f_4) == 0x4, "R7uObj_003a3fd4_tmp.f_4");
#endif

typedef struct R7uObj_003a4024_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a4024_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a4024_object, f_0) == 0x0, "R7uObj_003a4024_object.f_0");
_Static_assert(offsetof(R7uObj_003a4024_object, f_4) == 0x4, "R7uObj_003a4024_object.f_4");
#endif

typedef struct R7uObj_003a4024_object3 {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a4024_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a4024_object3, f_0) == 0x0, "R7uObj_003a4024_object3.f_0");
_Static_assert(offsetof(R7uObj_003a4024_object3, f_4) == 0x4, "R7uObj_003a4024_object3.f_4");
#endif

typedef struct R7uObj_003a4024_tmp {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003a4024_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a4024_tmp, f_4) == 0x4, "R7uObj_003a4024_tmp.f_4");
#endif

typedef struct R7uObj_003a4074_object3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a4074_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a4074_object3, f_0) == 0x0, "R7uObj_003a4074_object3.f_0");
_Static_assert(offsetof(R7uObj_003a4074_object3, f_4) == 0x4, "R7uObj_003a4074_object3.f_4");
#endif

typedef struct R7uObj_003a4074_object {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a4074_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a4074_object, f_0) == 0x0, "R7uObj_003a4074_object.f_0");
_Static_assert(offsetof(R7uObj_003a4074_object, f_4) == 0x4, "R7uObj_003a4074_object.f_4");
#endif

typedef struct R7uObj_003a4074_tmp {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003a4074_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a4074_tmp, f_4) == 0x4, "R7uObj_003a4074_tmp.f_4");
#endif

typedef struct R7uObj_003a40c4_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a40c4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a40c4_object, f_0) == 0x0, "R7uObj_003a40c4_object.f_0");
_Static_assert(offsetof(R7uObj_003a40c4_object, f_4) == 0x4, "R7uObj_003a40c4_object.f_4");
#endif

typedef struct R7uObj_003a40c4_object3 {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a40c4_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a40c4_object3, f_0) == 0x0, "R7uObj_003a40c4_object3.f_0");
_Static_assert(offsetof(R7uObj_003a40c4_object3, f_4) == 0x4, "R7uObj_003a40c4_object3.f_4");
#endif

typedef struct R7uObj_003a40c4_tmp {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003a40c4_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a40c4_tmp, f_4) == 0x4, "R7uObj_003a40c4_tmp.f_4");
#endif

typedef struct R7uObj_003a4114_object3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a4114_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a4114_object3, f_0) == 0x0, "R7uObj_003a4114_object3.f_0");
_Static_assert(offsetof(R7uObj_003a4114_object3, f_4) == 0x4, "R7uObj_003a4114_object3.f_4");
#endif

typedef struct R7uObj_003a4114_object {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a4114_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a4114_object, f_0) == 0x0, "R7uObj_003a4114_object.f_0");
_Static_assert(offsetof(R7uObj_003a4114_object, f_4) == 0x4, "R7uObj_003a4114_object.f_4");
#endif

typedef struct R7uObj_003a4114_tmp {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003a4114_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a4114_tmp, f_4) == 0x4, "R7uObj_003a4114_tmp.f_4");
#endif

typedef struct R7uObj_003a4164_object3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a4164_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a4164_object3, f_0) == 0x0, "R7uObj_003a4164_object3.f_0");
_Static_assert(offsetof(R7uObj_003a4164_object3, f_4) == 0x4, "R7uObj_003a4164_object3.f_4");
#endif

typedef struct R7uObj_003a4164_object {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a4164_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a4164_object, f_0) == 0x0, "R7uObj_003a4164_object.f_0");
_Static_assert(offsetof(R7uObj_003a4164_object, f_4) == 0x4, "R7uObj_003a4164_object.f_4");
#endif

typedef struct R7uObj_003a4164_tmp {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003a4164_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a4164_tmp, f_4) == 0x4, "R7uObj_003a4164_tmp.f_4");
#endif

typedef struct R7uObj_003a4aa8_object {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    u32 f_8;
    u32 f_c;
    u8 pad_10[12];
    GT_PTR32(void) f_1c;
} R7uObj_003a4aa8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a4aa8_object, f_0) == 0x0, "R7uObj_003a4aa8_object.f_0");
_Static_assert(offsetof(R7uObj_003a4aa8_object, f_8) == 0x8, "R7uObj_003a4aa8_object.f_8");
_Static_assert(offsetof(R7uObj_003a4aa8_object, f_c) == 0xc, "R7uObj_003a4aa8_object.f_c");
_Static_assert(offsetof(R7uObj_003a4aa8_object, f_1c) == 0x1c, "R7uObj_003a4aa8_object.f_1c");
#endif

typedef struct R7uObj_003a4aa8_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003a4aa8_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a4aa8_ptr, f_0) == 0x0, "R7uObj_003a4aa8_ptr.f_0");
_Static_assert(offsetof(R7uObj_003a4aa8_ptr, f_4) == 0x4, "R7uObj_003a4aa8_ptr.f_4");
_Static_assert(offsetof(R7uObj_003a4aa8_ptr, f_8) == 0x8, "R7uObj_003a4aa8_ptr.f_8");
#endif

typedef struct R7uObj_003a4b74_object {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    u32 f_8;
    u32 f_c;
    u8 pad_10[12];
    GT_PTR32(void) f_1c;
} R7uObj_003a4b74_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a4b74_object, f_0) == 0x0, "R7uObj_003a4b74_object.f_0");
_Static_assert(offsetof(R7uObj_003a4b74_object, f_8) == 0x8, "R7uObj_003a4b74_object.f_8");
_Static_assert(offsetof(R7uObj_003a4b74_object, f_c) == 0xc, "R7uObj_003a4b74_object.f_c");
_Static_assert(offsetof(R7uObj_003a4b74_object, f_1c) == 0x1c, "R7uObj_003a4b74_object.f_1c");
#endif

typedef struct R7uObj_003a4b74_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003a4b74_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a4b74_ptr, f_0) == 0x0, "R7uObj_003a4b74_ptr.f_0");
_Static_assert(offsetof(R7uObj_003a4b74_ptr, f_4) == 0x4, "R7uObj_003a4b74_ptr.f_4");
_Static_assert(offsetof(R7uObj_003a4b74_ptr, f_8) == 0x8, "R7uObj_003a4b74_ptr.f_8");
#endif

typedef struct R7uObj_003a4c48_object {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    u32 f_8;
    u32 f_c;
    u8 pad_10[12];
    GT_PTR32(void) f_1c;
} R7uObj_003a4c48_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a4c48_object, f_0) == 0x0, "R7uObj_003a4c48_object.f_0");
_Static_assert(offsetof(R7uObj_003a4c48_object, f_8) == 0x8, "R7uObj_003a4c48_object.f_8");
_Static_assert(offsetof(R7uObj_003a4c48_object, f_c) == 0xc, "R7uObj_003a4c48_object.f_c");
_Static_assert(offsetof(R7uObj_003a4c48_object, f_1c) == 0x1c, "R7uObj_003a4c48_object.f_1c");
#endif

typedef struct R7uObj_003a4c48_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003a4c48_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a4c48_ptr, f_0) == 0x0, "R7uObj_003a4c48_ptr.f_0");
_Static_assert(offsetof(R7uObj_003a4c48_ptr, f_4) == 0x4, "R7uObj_003a4c48_ptr.f_4");
_Static_assert(offsetof(R7uObj_003a4c48_ptr, f_8) == 0x8, "R7uObj_003a4c48_ptr.f_8");
#endif

typedef struct R7uObj_003a4d90_value {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
    u8 pad_8[4];
    GT_PTR32(void) f_c;
} R7uObj_003a4d90_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a4d90_value, f_4) == 0x4, "R7uObj_003a4d90_value.f_4");
_Static_assert(offsetof(R7uObj_003a4d90_value, f_c) == 0xc, "R7uObj_003a4d90_value.f_c");
#endif

typedef struct R7uObj_003a4d90_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003a4d90_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a4d90_ptr, f_0) == 0x0, "R7uObj_003a4d90_ptr.f_0");
_Static_assert(offsetof(R7uObj_003a4d90_ptr, f_4) == 0x4, "R7uObj_003a4d90_ptr.f_4");
_Static_assert(offsetof(R7uObj_003a4d90_ptr, f_8) == 0x8, "R7uObj_003a4d90_ptr.f_8");
#endif

typedef struct R7uObj_003a4e68_object {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
    u32 f_c;
    u32 f_10;
} R7uObj_003a4e68_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a4e68_object, f_0) == 0x0, "R7uObj_003a4e68_object.f_0");
_Static_assert(offsetof(R7uObj_003a4e68_object, f_8) == 0x8, "R7uObj_003a4e68_object.f_8");
_Static_assert(offsetof(R7uObj_003a4e68_object, f_c) == 0xc, "R7uObj_003a4e68_object.f_c");
_Static_assert(offsetof(R7uObj_003a4e68_object, f_10) == 0x10, "R7uObj_003a4e68_object.f_10");
#endif

typedef struct R7uObj_003a4e68_ptr {
    s32 f_0;
    s32 f_4;
} R7uObj_003a4e68_ptr;

_Static_assert(offsetof(R7uObj_003a4e68_ptr, f_0) == 0x0, "R7uObj_003a4e68_ptr.f_0");
_Static_assert(offsetof(R7uObj_003a4e68_ptr, f_4) == 0x4, "R7uObj_003a4e68_ptr.f_4");

typedef struct R7uObj_003a4fb0_value {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003a4fb0_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a4fb0_value, f_4) == 0x4, "R7uObj_003a4fb0_value.f_4");
#endif

typedef struct R7uObj_003a4fb0_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003a4fb0_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a4fb0_ptr, f_0) == 0x0, "R7uObj_003a4fb0_ptr.f_0");
_Static_assert(offsetof(R7uObj_003a4fb0_ptr, f_4) == 0x4, "R7uObj_003a4fb0_ptr.f_4");
_Static_assert(offsetof(R7uObj_003a4fb0_ptr, f_8) == 0x8, "R7uObj_003a4fb0_ptr.f_8");
#endif

typedef struct R7uObj_003a5068_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a5068_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a5068_object, f_0) == 0x0, "R7uObj_003a5068_object.f_0");
_Static_assert(offsetof(R7uObj_003a5068_object, f_4) == 0x4, "R7uObj_003a5068_object.f_4");
#endif

typedef struct R7uObj_003a5068_object3 {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a5068_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a5068_object3, f_0) == 0x0, "R7uObj_003a5068_object3.f_0");
_Static_assert(offsetof(R7uObj_003a5068_object3, f_4) == 0x4, "R7uObj_003a5068_object3.f_4");
#endif

typedef struct R7uObj_003a5068_tmp {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003a5068_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a5068_tmp, f_4) == 0x4, "R7uObj_003a5068_tmp.f_4");
#endif

typedef struct R7uObj_003a50b8_object3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a50b8_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a50b8_object3, f_0) == 0x0, "R7uObj_003a50b8_object3.f_0");
_Static_assert(offsetof(R7uObj_003a50b8_object3, f_4) == 0x4, "R7uObj_003a50b8_object3.f_4");
#endif

typedef struct R7uObj_003a50b8_object {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a50b8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a50b8_object, f_0) == 0x0, "R7uObj_003a50b8_object.f_0");
_Static_assert(offsetof(R7uObj_003a50b8_object, f_4) == 0x4, "R7uObj_003a50b8_object.f_4");
#endif

typedef struct R7uObj_003a50b8_tmp {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003a50b8_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a50b8_tmp, f_4) == 0x4, "R7uObj_003a50b8_tmp.f_4");
#endif

typedef struct R7uObj_003a5108_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a5108_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a5108_object, f_0) == 0x0, "R7uObj_003a5108_object.f_0");
_Static_assert(offsetof(R7uObj_003a5108_object, f_4) == 0x4, "R7uObj_003a5108_object.f_4");
#endif

typedef struct R7uObj_003a5108_object3 {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a5108_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a5108_object3, f_0) == 0x0, "R7uObj_003a5108_object3.f_0");
_Static_assert(offsetof(R7uObj_003a5108_object3, f_4) == 0x4, "R7uObj_003a5108_object3.f_4");
#endif

typedef struct R7uObj_003a5108_tmp {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003a5108_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a5108_tmp, f_4) == 0x4, "R7uObj_003a5108_tmp.f_4");
#endif

typedef struct R7uObj_003a5158_object3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a5158_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a5158_object3, f_0) == 0x0, "R7uObj_003a5158_object3.f_0");
_Static_assert(offsetof(R7uObj_003a5158_object3, f_4) == 0x4, "R7uObj_003a5158_object3.f_4");
#endif

typedef struct R7uObj_003a5158_object {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a5158_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a5158_object, f_0) == 0x0, "R7uObj_003a5158_object.f_0");
_Static_assert(offsetof(R7uObj_003a5158_object, f_4) == 0x4, "R7uObj_003a5158_object.f_4");
#endif

typedef struct R7uObj_003a5158_tmp {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003a5158_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a5158_tmp, f_4) == 0x4, "R7uObj_003a5158_tmp.f_4");
#endif

typedef struct R7uObj_003a51a8_object3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a51a8_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a51a8_object3, f_0) == 0x0, "R7uObj_003a51a8_object3.f_0");
_Static_assert(offsetof(R7uObj_003a51a8_object3, f_4) == 0x4, "R7uObj_003a51a8_object3.f_4");
#endif

typedef struct R7uObj_003a51a8_object {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a51a8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a51a8_object, f_0) == 0x0, "R7uObj_003a51a8_object.f_0");
_Static_assert(offsetof(R7uObj_003a51a8_object, f_4) == 0x4, "R7uObj_003a51a8_object.f_4");
#endif

typedef struct R7uObj_003a51a8_tmp {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003a51a8_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a51a8_tmp, f_4) == 0x4, "R7uObj_003a51a8_tmp.f_4");
#endif

typedef struct R7uObj_003a51f8_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a51f8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a51f8_object, f_0) == 0x0, "R7uObj_003a51f8_object.f_0");
_Static_assert(offsetof(R7uObj_003a51f8_object, f_4) == 0x4, "R7uObj_003a51f8_object.f_4");
#endif

typedef struct R7uObj_003a51f8_object3 {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a51f8_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a51f8_object3, f_0) == 0x0, "R7uObj_003a51f8_object3.f_0");
_Static_assert(offsetof(R7uObj_003a51f8_object3, f_4) == 0x4, "R7uObj_003a51f8_object3.f_4");
#endif

typedef struct R7uObj_003a51f8_tmp {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003a51f8_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a51f8_tmp, f_4) == 0x4, "R7uObj_003a51f8_tmp.f_4");
#endif

typedef struct R7uObj_003a5248_object3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a5248_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a5248_object3, f_0) == 0x0, "R7uObj_003a5248_object3.f_0");
_Static_assert(offsetof(R7uObj_003a5248_object3, f_4) == 0x4, "R7uObj_003a5248_object3.f_4");
#endif

typedef struct R7uObj_003a5248_object {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a5248_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a5248_object, f_0) == 0x0, "R7uObj_003a5248_object.f_0");
_Static_assert(offsetof(R7uObj_003a5248_object, f_4) == 0x4, "R7uObj_003a5248_object.f_4");
#endif

typedef struct R7uObj_003a5248_tmp {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003a5248_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a5248_tmp, f_4) == 0x4, "R7uObj_003a5248_tmp.f_4");
#endif

typedef struct R7uObj_003a5298_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a5298_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a5298_object, f_0) == 0x0, "R7uObj_003a5298_object.f_0");
_Static_assert(offsetof(R7uObj_003a5298_object, f_4) == 0x4, "R7uObj_003a5298_object.f_4");
#endif

typedef struct R7uObj_003a5298_object3 {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a5298_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a5298_object3, f_0) == 0x0, "R7uObj_003a5298_object3.f_0");
_Static_assert(offsetof(R7uObj_003a5298_object3, f_4) == 0x4, "R7uObj_003a5298_object3.f_4");
#endif

typedef struct R7uObj_003a5298_tmp {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003a5298_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a5298_tmp, f_4) == 0x4, "R7uObj_003a5298_tmp.f_4");
#endif

typedef struct R7uObj_003a52e8_object3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a52e8_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a52e8_object3, f_0) == 0x0, "R7uObj_003a52e8_object3.f_0");
_Static_assert(offsetof(R7uObj_003a52e8_object3, f_4) == 0x4, "R7uObj_003a52e8_object3.f_4");
#endif

typedef struct R7uObj_003a52e8_object {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a52e8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a52e8_object, f_0) == 0x0, "R7uObj_003a52e8_object.f_0");
_Static_assert(offsetof(R7uObj_003a52e8_object, f_4) == 0x4, "R7uObj_003a52e8_object.f_4");
#endif

typedef struct R7uObj_003a52e8_tmp {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003a52e8_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a52e8_tmp, f_4) == 0x4, "R7uObj_003a52e8_tmp.f_4");
#endif

typedef struct R7uObj_003a5338_object3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a5338_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a5338_object3, f_0) == 0x0, "R7uObj_003a5338_object3.f_0");
_Static_assert(offsetof(R7uObj_003a5338_object3, f_4) == 0x4, "R7uObj_003a5338_object3.f_4");
#endif

typedef struct R7uObj_003a5338_object {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a5338_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a5338_object, f_0) == 0x0, "R7uObj_003a5338_object.f_0");
_Static_assert(offsetof(R7uObj_003a5338_object, f_4) == 0x4, "R7uObj_003a5338_object.f_4");
#endif

typedef struct R7uObj_003a5338_tmp {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003a5338_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a5338_tmp, f_4) == 0x4, "R7uObj_003a5338_tmp.f_4");
#endif

typedef struct R7uObj_003a5388_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a5388_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a5388_object, f_0) == 0x0, "R7uObj_003a5388_object.f_0");
_Static_assert(offsetof(R7uObj_003a5388_object, f_4) == 0x4, "R7uObj_003a5388_object.f_4");
#endif

typedef struct R7uObj_003a5388_object3 {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a5388_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a5388_object3, f_0) == 0x0, "R7uObj_003a5388_object3.f_0");
_Static_assert(offsetof(R7uObj_003a5388_object3, f_4) == 0x4, "R7uObj_003a5388_object3.f_4");
#endif

typedef struct R7uObj_003a5388_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003a5388_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a5388_ptr2, f_0) == 0x0, "R7uObj_003a5388_ptr2.f_0");
#endif

typedef struct R7uObj_003a5388_tmp2 {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003a5388_tmp2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a5388_tmp2, f_4) == 0x4, "R7uObj_003a5388_tmp2.f_4");
#endif

typedef struct R7uObj_003a5388_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003a5388_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a5388_ptr, f_0) == 0x0, "R7uObj_003a5388_ptr.f_0");
_Static_assert(offsetof(R7uObj_003a5388_ptr, f_4) == 0x4, "R7uObj_003a5388_ptr.f_4");
_Static_assert(offsetof(R7uObj_003a5388_ptr, f_8) == 0x8, "R7uObj_003a5388_ptr.f_8");
#endif

typedef struct R7uObj_003a5498_value {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003a5498_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a5498_value, f_4) == 0x4, "R7uObj_003a5498_value.f_4");
#endif

typedef struct R7uObj_003a5498_ptr2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a5498_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a5498_ptr2, f_0) == 0x0, "R7uObj_003a5498_ptr2.f_0");
_Static_assert(offsetof(R7uObj_003a5498_ptr2, f_4) == 0x4, "R7uObj_003a5498_ptr2.f_4");
#endif

typedef struct R7uObj_003a5498_object3 {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a5498_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a5498_object3, f_0) == 0x0, "R7uObj_003a5498_object3.f_0");
_Static_assert(offsetof(R7uObj_003a5498_object3, f_4) == 0x4, "R7uObj_003a5498_object3.f_4");
#endif

typedef struct R7uObj_003a5498_ptr3 {
    GT_PTR32(void) f_0;
} R7uObj_003a5498_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a5498_ptr3, f_0) == 0x0, "R7uObj_003a5498_ptr3.f_0");
#endif

typedef struct R7uObj_003a5498_tmp3 {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003a5498_tmp3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a5498_tmp3, f_4) == 0x4, "R7uObj_003a5498_tmp3.f_4");
#endif

typedef struct R7uObj_003a5498_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003a5498_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a5498_ptr, f_0) == 0x0, "R7uObj_003a5498_ptr.f_0");
_Static_assert(offsetof(R7uObj_003a5498_ptr, f_4) == 0x4, "R7uObj_003a5498_ptr.f_4");
_Static_assert(offsetof(R7uObj_003a5498_ptr, f_8) == 0x8, "R7uObj_003a5498_ptr.f_8");
#endif

typedef struct R7uObj_003a5600_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a5600_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a5600_object, f_0) == 0x0, "R7uObj_003a5600_object.f_0");
_Static_assert(offsetof(R7uObj_003a5600_object, f_4) == 0x4, "R7uObj_003a5600_object.f_4");
#endif

typedef struct R7uObj_003a5600_object3 {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a5600_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a5600_object3, f_0) == 0x0, "R7uObj_003a5600_object3.f_0");
_Static_assert(offsetof(R7uObj_003a5600_object3, f_4) == 0x4, "R7uObj_003a5600_object3.f_4");
#endif

typedef struct R7uObj_003a5600_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003a5600_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a5600_ptr2, f_0) == 0x0, "R7uObj_003a5600_ptr2.f_0");
#endif

typedef struct R7uObj_003a5600_tmp2 {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003a5600_tmp2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a5600_tmp2, f_4) == 0x4, "R7uObj_003a5600_tmp2.f_4");
#endif

typedef struct R7uObj_003a5600_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003a5600_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a5600_ptr, f_0) == 0x0, "R7uObj_003a5600_ptr.f_0");
_Static_assert(offsetof(R7uObj_003a5600_ptr, f_4) == 0x4, "R7uObj_003a5600_ptr.f_4");
_Static_assert(offsetof(R7uObj_003a5600_ptr, f_8) == 0x8, "R7uObj_003a5600_ptr.f_8");
#endif

typedef struct R7uObj_003a5710_value {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003a5710_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a5710_value, f_4) == 0x4, "R7uObj_003a5710_value.f_4");
#endif

typedef struct R7uObj_003a5710_ptr2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a5710_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a5710_ptr2, f_0) == 0x0, "R7uObj_003a5710_ptr2.f_0");
_Static_assert(offsetof(R7uObj_003a5710_ptr2, f_4) == 0x4, "R7uObj_003a5710_ptr2.f_4");
#endif

typedef struct R7uObj_003a5710_object3 {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a5710_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a5710_object3, f_0) == 0x0, "R7uObj_003a5710_object3.f_0");
_Static_assert(offsetof(R7uObj_003a5710_object3, f_4) == 0x4, "R7uObj_003a5710_object3.f_4");
#endif

typedef struct R7uObj_003a5710_ptr3 {
    GT_PTR32(void) f_0;
} R7uObj_003a5710_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a5710_ptr3, f_0) == 0x0, "R7uObj_003a5710_ptr3.f_0");
#endif

typedef struct R7uObj_003a5710_tmp3 {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003a5710_tmp3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a5710_tmp3, f_4) == 0x4, "R7uObj_003a5710_tmp3.f_4");
#endif

typedef struct R7uObj_003a5710_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003a5710_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a5710_ptr, f_0) == 0x0, "R7uObj_003a5710_ptr.f_0");
_Static_assert(offsetof(R7uObj_003a5710_ptr, f_4) == 0x4, "R7uObj_003a5710_ptr.f_4");
_Static_assert(offsetof(R7uObj_003a5710_ptr, f_8) == 0x8, "R7uObj_003a5710_ptr.f_8");
#endif

typedef struct R7uObj_003a617c_object {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
    u32 f_c;
    u32 f_10;
} R7uObj_003a617c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a617c_object, f_0) == 0x0, "R7uObj_003a617c_object.f_0");
_Static_assert(offsetof(R7uObj_003a617c_object, f_8) == 0x8, "R7uObj_003a617c_object.f_8");
_Static_assert(offsetof(R7uObj_003a617c_object, f_c) == 0xc, "R7uObj_003a617c_object.f_c");
_Static_assert(offsetof(R7uObj_003a617c_object, f_10) == 0x10, "R7uObj_003a617c_object.f_10");
#endif

typedef struct R7uObj_003a61f8_object {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
    u32 f_c;
    u32 f_10;
} R7uObj_003a61f8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a61f8_object, f_0) == 0x0, "R7uObj_003a61f8_object.f_0");
_Static_assert(offsetof(R7uObj_003a61f8_object, f_8) == 0x8, "R7uObj_003a61f8_object.f_8");
_Static_assert(offsetof(R7uObj_003a61f8_object, f_c) == 0xc, "R7uObj_003a61f8_object.f_c");
_Static_assert(offsetof(R7uObj_003a61f8_object, f_10) == 0x10, "R7uObj_003a61f8_object.f_10");
#endif

typedef struct R7uObj_003a627c_object {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
    u32 f_c;
    u32 f_10;
} R7uObj_003a627c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a627c_object, f_0) == 0x0, "R7uObj_003a627c_object.f_0");
_Static_assert(offsetof(R7uObj_003a627c_object, f_8) == 0x8, "R7uObj_003a627c_object.f_8");
_Static_assert(offsetof(R7uObj_003a627c_object, f_c) == 0xc, "R7uObj_003a627c_object.f_c");
_Static_assert(offsetof(R7uObj_003a627c_object, f_10) == 0x10, "R7uObj_003a627c_object.f_10");
#endif

typedef struct R7uObj_003a627c_ptr {
    s32 f_0;
    s32 f_4;
} R7uObj_003a627c_ptr;

_Static_assert(offsetof(R7uObj_003a627c_ptr, f_0) == 0x0, "R7uObj_003a627c_ptr.f_0");
_Static_assert(offsetof(R7uObj_003a627c_ptr, f_4) == 0x4, "R7uObj_003a627c_ptr.f_4");

typedef struct R7uObj_003a64e0_value {
    u8 pad_0[164];
    GT_PTR32(void) f_a4;
    u8 pad_a8[168];
    GT_PTR32(void) f_150;
} R7uObj_003a64e0_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a64e0_value, f_a4) == 0xa4, "R7uObj_003a64e0_value.f_a4");
_Static_assert(offsetof(R7uObj_003a64e0_value, f_150) == 0x150, "R7uObj_003a64e0_value.f_150");
#endif

typedef struct R7uObj_003a6544_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003a6544_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a6544_object2, f_0) == 0x0, "R7uObj_003a6544_object2.f_0");
#endif

typedef struct R7uObj_003a656c_object {
    s32 f_0;
} R7uObj_003a656c_object;

_Static_assert(offsetof(R7uObj_003a656c_object, f_0) == 0x0, "R7uObj_003a656c_object.f_0");

typedef struct R7uObj_003a656c_object2 {
    s32 f_0;
} R7uObj_003a656c_object2;

_Static_assert(offsetof(R7uObj_003a656c_object2, f_0) == 0x0, "R7uObj_003a656c_object2.f_0");

typedef struct R7uObj_003a656c_object3 {
    u64 f_0;
} R7uObj_003a656c_object3;

_Static_assert(offsetof(R7uObj_003a656c_object3, f_0) == 0x0, "R7uObj_003a656c_object3.f_0");

typedef struct R7uObj_003a656c_ptr {
    s32 f_0;
} R7uObj_003a656c_ptr;

_Static_assert(offsetof(R7uObj_003a656c_ptr, f_0) == 0x0, "R7uObj_003a656c_ptr.f_0");

typedef struct R7uObj_003a670c_ptr {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003a670c_ptr;

_Static_assert(offsetof(R7uObj_003a670c_ptr, f_0) == 0x0, "R7uObj_003a670c_ptr.f_0");
_Static_assert(offsetof(R7uObj_003a670c_ptr, f_4) == 0x4, "R7uObj_003a670c_ptr.f_4");
_Static_assert(offsetof(R7uObj_003a670c_ptr, f_8) == 0x8, "R7uObj_003a670c_ptr.f_8");
_Static_assert(offsetof(R7uObj_003a670c_ptr, f_c) == 0xc, "R7uObj_003a670c_ptr.f_c");

typedef struct R7uObj_003a670c_ptr2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R7uObj_003a670c_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a670c_ptr2, f_0) == 0x0, "R7uObj_003a670c_ptr2.f_0");
_Static_assert(offsetof(R7uObj_003a670c_ptr2, f_4) == 0x4, "R7uObj_003a670c_ptr2.f_4");
_Static_assert(offsetof(R7uObj_003a670c_ptr2, f_8) == 0x8, "R7uObj_003a670c_ptr2.f_8");
_Static_assert(offsetof(R7uObj_003a670c_ptr2, f_c) == 0xc, "R7uObj_003a670c_ptr2.f_c");
#endif

typedef struct R7uObj_003a670c_ptr3 {
    GT_PTR32(void) f_0;
} R7uObj_003a670c_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a670c_ptr3, f_0) == 0x0, "R7uObj_003a670c_ptr3.f_0");
#endif

typedef struct R7uObj_003a670c_object {
    u8 pad_0[168];
    GT_PTR32(void) f_a8;
} R7uObj_003a670c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a670c_object, f_a8) == 0xa8, "R7uObj_003a670c_object.f_a8");
#endif

typedef struct R7uObj_003a670c_object3 {
    u8 pad_0[168];
    u32 f_a8;
} R7uObj_003a670c_object3;

_Static_assert(offsetof(R7uObj_003a670c_object3, f_a8) == 0xa8, "R7uObj_003a670c_object3.f_a8");

typedef struct R7uObj_003a6ae0_ptr3 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003a6ae0_ptr3;

_Static_assert(offsetof(R7uObj_003a6ae0_ptr3, f_0) == 0x0, "R7uObj_003a6ae0_ptr3.f_0");
_Static_assert(offsetof(R7uObj_003a6ae0_ptr3, f_4) == 0x4, "R7uObj_003a6ae0_ptr3.f_4");
_Static_assert(offsetof(R7uObj_003a6ae0_ptr3, f_8) == 0x8, "R7uObj_003a6ae0_ptr3.f_8");
_Static_assert(offsetof(R7uObj_003a6ae0_ptr3, f_c) == 0xc, "R7uObj_003a6ae0_ptr3.f_c");

typedef struct R7uObj_003a6ae0_ptr2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R7uObj_003a6ae0_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a6ae0_ptr2, f_0) == 0x0, "R7uObj_003a6ae0_ptr2.f_0");
_Static_assert(offsetof(R7uObj_003a6ae0_ptr2, f_4) == 0x4, "R7uObj_003a6ae0_ptr2.f_4");
_Static_assert(offsetof(R7uObj_003a6ae0_ptr2, f_8) == 0x8, "R7uObj_003a6ae0_ptr2.f_8");
_Static_assert(offsetof(R7uObj_003a6ae0_ptr2, f_c) == 0xc, "R7uObj_003a6ae0_ptr2.f_c");
#endif

typedef struct R7uObj_003a6ae0_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003a6ae0_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a6ae0_ptr, f_0) == 0x0, "R7uObj_003a6ae0_ptr.f_0");
#endif

typedef struct R7uObj_003a6ae0_object {
    u8 pad_0[168];
    u32 f_a8;
} R7uObj_003a6ae0_object;

_Static_assert(offsetof(R7uObj_003a6ae0_object, f_a8) == 0xa8, "R7uObj_003a6ae0_object.f_a8");

typedef struct R7uObj_003a6ae0_object3 {
    u8 pad_0[164];
    GT_PTR32(void) f_a4;
    GT_PTR32(void) f_a8;
} R7uObj_003a6ae0_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a6ae0_object3, f_a4) == 0xa4, "R7uObj_003a6ae0_object3.f_a4");
_Static_assert(offsetof(R7uObj_003a6ae0_object3, f_a8) == 0xa8, "R7uObj_003a6ae0_object3.f_a8");
#endif

typedef struct R7uObj_003a6bc8_ptr3 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003a6bc8_ptr3;

_Static_assert(offsetof(R7uObj_003a6bc8_ptr3, f_0) == 0x0, "R7uObj_003a6bc8_ptr3.f_0");
_Static_assert(offsetof(R7uObj_003a6bc8_ptr3, f_4) == 0x4, "R7uObj_003a6bc8_ptr3.f_4");
_Static_assert(offsetof(R7uObj_003a6bc8_ptr3, f_8) == 0x8, "R7uObj_003a6bc8_ptr3.f_8");
_Static_assert(offsetof(R7uObj_003a6bc8_ptr3, f_c) == 0xc, "R7uObj_003a6bc8_ptr3.f_c");

typedef struct R7uObj_003a6bc8_ptr2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R7uObj_003a6bc8_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a6bc8_ptr2, f_0) == 0x0, "R7uObj_003a6bc8_ptr2.f_0");
_Static_assert(offsetof(R7uObj_003a6bc8_ptr2, f_4) == 0x4, "R7uObj_003a6bc8_ptr2.f_4");
_Static_assert(offsetof(R7uObj_003a6bc8_ptr2, f_8) == 0x8, "R7uObj_003a6bc8_ptr2.f_8");
_Static_assert(offsetof(R7uObj_003a6bc8_ptr2, f_c) == 0xc, "R7uObj_003a6bc8_ptr2.f_c");
#endif

typedef struct R7uObj_003a6bc8_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003a6bc8_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a6bc8_ptr, f_0) == 0x0, "R7uObj_003a6bc8_ptr.f_0");
#endif

typedef struct R7uObj_003a6bc8_object {
    u8 pad_0[168];
    u32 f_a8;
} R7uObj_003a6bc8_object;

_Static_assert(offsetof(R7uObj_003a6bc8_object, f_a8) == 0xa8, "R7uObj_003a6bc8_object.f_a8");

typedef struct R7uObj_003a6bc8_object3 {
    u8 pad_0[164];
    GT_PTR32(void) f_a4;
    GT_PTR32(void) f_a8;
} R7uObj_003a6bc8_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a6bc8_object3, f_a4) == 0xa4, "R7uObj_003a6bc8_object3.f_a4");
_Static_assert(offsetof(R7uObj_003a6bc8_object3, f_a8) == 0xa8, "R7uObj_003a6bc8_object3.f_a8");
#endif

typedef struct R7uObj_003a6ca0_ptr3 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003a6ca0_ptr3;

_Static_assert(offsetof(R7uObj_003a6ca0_ptr3, f_0) == 0x0, "R7uObj_003a6ca0_ptr3.f_0");
_Static_assert(offsetof(R7uObj_003a6ca0_ptr3, f_4) == 0x4, "R7uObj_003a6ca0_ptr3.f_4");
_Static_assert(offsetof(R7uObj_003a6ca0_ptr3, f_8) == 0x8, "R7uObj_003a6ca0_ptr3.f_8");
_Static_assert(offsetof(R7uObj_003a6ca0_ptr3, f_c) == 0xc, "R7uObj_003a6ca0_ptr3.f_c");

typedef struct R7uObj_003a6ca0_ptr2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R7uObj_003a6ca0_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a6ca0_ptr2, f_0) == 0x0, "R7uObj_003a6ca0_ptr2.f_0");
_Static_assert(offsetof(R7uObj_003a6ca0_ptr2, f_4) == 0x4, "R7uObj_003a6ca0_ptr2.f_4");
_Static_assert(offsetof(R7uObj_003a6ca0_ptr2, f_8) == 0x8, "R7uObj_003a6ca0_ptr2.f_8");
_Static_assert(offsetof(R7uObj_003a6ca0_ptr2, f_c) == 0xc, "R7uObj_003a6ca0_ptr2.f_c");
#endif

typedef struct R7uObj_003a6ca0_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003a6ca0_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a6ca0_ptr, f_0) == 0x0, "R7uObj_003a6ca0_ptr.f_0");
#endif

typedef struct R7uObj_003a6ca0_object3 {
    u8 pad_0[168];
    u32 f_a8;
} R7uObj_003a6ca0_object3;

_Static_assert(offsetof(R7uObj_003a6ca0_object3, f_a8) == 0xa8, "R7uObj_003a6ca0_object3.f_a8");

typedef struct R7uObj_003a6ca0_object {
    u8 pad_0[164];
    GT_PTR32(void) f_a4;
    GT_PTR32(void) f_a8;
} R7uObj_003a6ca0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a6ca0_object, f_a4) == 0xa4, "R7uObj_003a6ca0_object.f_a4");
_Static_assert(offsetof(R7uObj_003a6ca0_object, f_a8) == 0xa8, "R7uObj_003a6ca0_object.f_a8");
#endif

typedef struct R7uObj_003a6d78_value {
    u8 pad_0[164];
    GT_PTR32(void) f_a4;
    u8 pad_a8[168];
    GT_PTR32(void) f_150;
} R7uObj_003a6d78_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a6d78_value, f_a4) == 0xa4, "R7uObj_003a6d78_value.f_a4");
_Static_assert(offsetof(R7uObj_003a6d78_value, f_150) == 0x150, "R7uObj_003a6d78_value.f_150");
#endif

typedef struct R7uObj_003a6d9c_value {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003a6d9c_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a6d9c_value, f_4) == 0x4, "R7uObj_003a6d9c_value.f_4");
#endif

typedef struct R7uObj_003a6d9c_ptr3 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003a6d9c_ptr3;

_Static_assert(offsetof(R7uObj_003a6d9c_ptr3, f_0) == 0x0, "R7uObj_003a6d9c_ptr3.f_0");
_Static_assert(offsetof(R7uObj_003a6d9c_ptr3, f_4) == 0x4, "R7uObj_003a6d9c_ptr3.f_4");
_Static_assert(offsetof(R7uObj_003a6d9c_ptr3, f_8) == 0x8, "R7uObj_003a6d9c_ptr3.f_8");
_Static_assert(offsetof(R7uObj_003a6d9c_ptr3, f_c) == 0xc, "R7uObj_003a6d9c_ptr3.f_c");

typedef struct R7uObj_003a6d9c_ptr2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R7uObj_003a6d9c_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a6d9c_ptr2, f_0) == 0x0, "R7uObj_003a6d9c_ptr2.f_0");
_Static_assert(offsetof(R7uObj_003a6d9c_ptr2, f_4) == 0x4, "R7uObj_003a6d9c_ptr2.f_4");
_Static_assert(offsetof(R7uObj_003a6d9c_ptr2, f_8) == 0x8, "R7uObj_003a6d9c_ptr2.f_8");
_Static_assert(offsetof(R7uObj_003a6d9c_ptr2, f_c) == 0xc, "R7uObj_003a6d9c_ptr2.f_c");
#endif

typedef struct R7uObj_003a6d9c_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003a6d9c_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a6d9c_ptr, f_0) == 0x0, "R7uObj_003a6d9c_ptr.f_0");
#endif

typedef struct R7uObj_003a6d9c_ptr5 {
    u8 pad_0[168];
    GT_PTR32(void) f_a8;
} R7uObj_003a6d9c_ptr5;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a6d9c_ptr5, f_a8) == 0xa8, "R7uObj_003a6d9c_ptr5.f_a8");
#endif

typedef struct R7uObj_003a6ef0_ptr3 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003a6ef0_ptr3;

_Static_assert(offsetof(R7uObj_003a6ef0_ptr3, f_0) == 0x0, "R7uObj_003a6ef0_ptr3.f_0");
_Static_assert(offsetof(R7uObj_003a6ef0_ptr3, f_4) == 0x4, "R7uObj_003a6ef0_ptr3.f_4");
_Static_assert(offsetof(R7uObj_003a6ef0_ptr3, f_8) == 0x8, "R7uObj_003a6ef0_ptr3.f_8");
_Static_assert(offsetof(R7uObj_003a6ef0_ptr3, f_c) == 0xc, "R7uObj_003a6ef0_ptr3.f_c");

typedef struct R7uObj_003a6ef0_ptr2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R7uObj_003a6ef0_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a6ef0_ptr2, f_0) == 0x0, "R7uObj_003a6ef0_ptr2.f_0");
_Static_assert(offsetof(R7uObj_003a6ef0_ptr2, f_4) == 0x4, "R7uObj_003a6ef0_ptr2.f_4");
_Static_assert(offsetof(R7uObj_003a6ef0_ptr2, f_8) == 0x8, "R7uObj_003a6ef0_ptr2.f_8");
_Static_assert(offsetof(R7uObj_003a6ef0_ptr2, f_c) == 0xc, "R7uObj_003a6ef0_ptr2.f_c");
#endif

typedef struct R7uObj_003a6ef0_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003a6ef0_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a6ef0_ptr, f_0) == 0x0, "R7uObj_003a6ef0_ptr.f_0");
#endif

typedef struct R7uObj_003a6ef0_object3 {
    u8 pad_0[168];
    u32 f_a8;
} R7uObj_003a6ef0_object3;

_Static_assert(offsetof(R7uObj_003a6ef0_object3, f_a8) == 0xa8, "R7uObj_003a6ef0_object3.f_a8");

typedef struct R7uObj_003a6ef0_object {
    u8 pad_0[164];
    GT_PTR32(void) f_a4;
    GT_PTR32(void) f_a8;
} R7uObj_003a6ef0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a6ef0_object, f_a4) == 0xa4, "R7uObj_003a6ef0_object.f_a4");
_Static_assert(offsetof(R7uObj_003a6ef0_object, f_a8) == 0xa8, "R7uObj_003a6ef0_object.f_a8");
#endif

typedef struct R7uObj_003a6fc8_ptr3 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003a6fc8_ptr3;

_Static_assert(offsetof(R7uObj_003a6fc8_ptr3, f_0) == 0x0, "R7uObj_003a6fc8_ptr3.f_0");
_Static_assert(offsetof(R7uObj_003a6fc8_ptr3, f_4) == 0x4, "R7uObj_003a6fc8_ptr3.f_4");
_Static_assert(offsetof(R7uObj_003a6fc8_ptr3, f_8) == 0x8, "R7uObj_003a6fc8_ptr3.f_8");
_Static_assert(offsetof(R7uObj_003a6fc8_ptr3, f_c) == 0xc, "R7uObj_003a6fc8_ptr3.f_c");

typedef struct R7uObj_003a6fc8_ptr2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R7uObj_003a6fc8_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a6fc8_ptr2, f_0) == 0x0, "R7uObj_003a6fc8_ptr2.f_0");
_Static_assert(offsetof(R7uObj_003a6fc8_ptr2, f_4) == 0x4, "R7uObj_003a6fc8_ptr2.f_4");
_Static_assert(offsetof(R7uObj_003a6fc8_ptr2, f_8) == 0x8, "R7uObj_003a6fc8_ptr2.f_8");
_Static_assert(offsetof(R7uObj_003a6fc8_ptr2, f_c) == 0xc, "R7uObj_003a6fc8_ptr2.f_c");
#endif

typedef struct R7uObj_003a6fc8_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003a6fc8_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a6fc8_ptr, f_0) == 0x0, "R7uObj_003a6fc8_ptr.f_0");
#endif

typedef struct R7uObj_003a6fc8_object {
    u8 pad_0[168];
    u32 f_a8;
} R7uObj_003a6fc8_object;

_Static_assert(offsetof(R7uObj_003a6fc8_object, f_a8) == 0xa8, "R7uObj_003a6fc8_object.f_a8");

typedef struct R7uObj_003a6fc8_object3 {
    u8 pad_0[164];
    GT_PTR32(void) f_a4;
    GT_PTR32(void) f_a8;
} R7uObj_003a6fc8_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a6fc8_object3, f_a4) == 0xa4, "R7uObj_003a6fc8_object3.f_a4");
_Static_assert(offsetof(R7uObj_003a6fc8_object3, f_a8) == 0xa8, "R7uObj_003a6fc8_object3.f_a8");
#endif

typedef struct R7uObj_003a748c_object {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R7uObj_003a748c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a748c_object, f_0) == 0x0, "R7uObj_003a748c_object.f_0");
_Static_assert(offsetof(R7uObj_003a748c_object, f_8) == 0x8, "R7uObj_003a748c_object.f_8");
_Static_assert(offsetof(R7uObj_003a748c_object, f_c) == 0xc, "R7uObj_003a748c_object.f_c");
#endif

typedef struct R7uObj_003a748c_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003a748c_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a748c_ptr, f_0) == 0x0, "R7uObj_003a748c_ptr.f_0");
#endif

typedef struct R7uObj_003a7554_object {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R7uObj_003a7554_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a7554_object, f_0) == 0x0, "R7uObj_003a7554_object.f_0");
_Static_assert(offsetof(R7uObj_003a7554_object, f_8) == 0x8, "R7uObj_003a7554_object.f_8");
_Static_assert(offsetof(R7uObj_003a7554_object, f_c) == 0xc, "R7uObj_003a7554_object.f_c");
#endif

typedef struct R7uObj_003a7554_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003a7554_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a7554_ptr, f_0) == 0x0, "R7uObj_003a7554_ptr.f_0");
#endif

typedef struct R7uObj_003a78f8_object2 {
    s32 f_0;
} R7uObj_003a78f8_object2;

_Static_assert(offsetof(R7uObj_003a78f8_object2, f_0) == 0x0, "R7uObj_003a78f8_object2.f_0");

typedef struct R7uObj_003a7efc_object {
    GT_PTR32(void) f_0;
} R7uObj_003a7efc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a7efc_object, f_0) == 0x0, "R7uObj_003a7efc_object.f_0");
#endif

typedef struct R7uObj_003a7f40_object {
    GT_PTR32(void) f_0;
} R7uObj_003a7f40_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a7f40_object, f_0) == 0x0, "R7uObj_003a7f40_object.f_0");
#endif

typedef struct R7uObj_003a8354_object {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
    u8 f_1c;
} R7uObj_003a8354_object;

_Static_assert(offsetof(R7uObj_003a8354_object, f_0) == 0x0, "R7uObj_003a8354_object.f_0");
_Static_assert(offsetof(R7uObj_003a8354_object, f_4) == 0x4, "R7uObj_003a8354_object.f_4");
_Static_assert(offsetof(R7uObj_003a8354_object, f_8) == 0x8, "R7uObj_003a8354_object.f_8");
_Static_assert(offsetof(R7uObj_003a8354_object, f_c) == 0xc, "R7uObj_003a8354_object.f_c");
_Static_assert(offsetof(R7uObj_003a8354_object, f_10) == 0x10, "R7uObj_003a8354_object.f_10");
_Static_assert(offsetof(R7uObj_003a8354_object, f_14) == 0x14, "R7uObj_003a8354_object.f_14");
_Static_assert(offsetof(R7uObj_003a8354_object, f_18) == 0x18, "R7uObj_003a8354_object.f_18");
_Static_assert(offsetof(R7uObj_003a8354_object, f_1c) == 0x1c, "R7uObj_003a8354_object.f_1c");

typedef struct R7uObj_003a8354_object3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
    GT_PTR32(void) f_18;
    GT_PTR32(void) f_1c;
} R7uObj_003a8354_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a8354_object3, f_0) == 0x0, "R7uObj_003a8354_object3.f_0");
_Static_assert(offsetof(R7uObj_003a8354_object3, f_4) == 0x4, "R7uObj_003a8354_object3.f_4");
_Static_assert(offsetof(R7uObj_003a8354_object3, f_8) == 0x8, "R7uObj_003a8354_object3.f_8");
_Static_assert(offsetof(R7uObj_003a8354_object3, f_c) == 0xc, "R7uObj_003a8354_object3.f_c");
_Static_assert(offsetof(R7uObj_003a8354_object3, f_10) == 0x10, "R7uObj_003a8354_object3.f_10");
_Static_assert(offsetof(R7uObj_003a8354_object3, f_14) == 0x14, "R7uObj_003a8354_object3.f_14");
_Static_assert(offsetof(R7uObj_003a8354_object3, f_18) == 0x18, "R7uObj_003a8354_object3.f_18");
_Static_assert(offsetof(R7uObj_003a8354_object3, f_1c) == 0x1c, "R7uObj_003a8354_object3.f_1c");
#endif

typedef struct R7uObj_003a83c0_object3 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
    u8 f_1c;
} R7uObj_003a83c0_object3;

_Static_assert(offsetof(R7uObj_003a83c0_object3, f_0) == 0x0, "R7uObj_003a83c0_object3.f_0");
_Static_assert(offsetof(R7uObj_003a83c0_object3, f_4) == 0x4, "R7uObj_003a83c0_object3.f_4");
_Static_assert(offsetof(R7uObj_003a83c0_object3, f_8) == 0x8, "R7uObj_003a83c0_object3.f_8");
_Static_assert(offsetof(R7uObj_003a83c0_object3, f_c) == 0xc, "R7uObj_003a83c0_object3.f_c");
_Static_assert(offsetof(R7uObj_003a83c0_object3, f_10) == 0x10, "R7uObj_003a83c0_object3.f_10");
_Static_assert(offsetof(R7uObj_003a83c0_object3, f_14) == 0x14, "R7uObj_003a83c0_object3.f_14");
_Static_assert(offsetof(R7uObj_003a83c0_object3, f_18) == 0x18, "R7uObj_003a83c0_object3.f_18");
_Static_assert(offsetof(R7uObj_003a83c0_object3, f_1c) == 0x1c, "R7uObj_003a83c0_object3.f_1c");

typedef struct R7uObj_003a83c0_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
    GT_PTR32(void) f_18;
    GT_PTR32(void) f_1c;
} R7uObj_003a83c0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a83c0_object, f_0) == 0x0, "R7uObj_003a83c0_object.f_0");
_Static_assert(offsetof(R7uObj_003a83c0_object, f_4) == 0x4, "R7uObj_003a83c0_object.f_4");
_Static_assert(offsetof(R7uObj_003a83c0_object, f_8) == 0x8, "R7uObj_003a83c0_object.f_8");
_Static_assert(offsetof(R7uObj_003a83c0_object, f_c) == 0xc, "R7uObj_003a83c0_object.f_c");
_Static_assert(offsetof(R7uObj_003a83c0_object, f_10) == 0x10, "R7uObj_003a83c0_object.f_10");
_Static_assert(offsetof(R7uObj_003a83c0_object, f_14) == 0x14, "R7uObj_003a83c0_object.f_14");
_Static_assert(offsetof(R7uObj_003a83c0_object, f_18) == 0x18, "R7uObj_003a83c0_object.f_18");
_Static_assert(offsetof(R7uObj_003a83c0_object, f_1c) == 0x1c, "R7uObj_003a83c0_object.f_1c");
#endif

typedef struct R7uObj_003a846c_value {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003a846c_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a846c_value, f_4) == 0x4, "R7uObj_003a846c_value.f_4");
#endif

typedef struct R7uObj_003a846c_ptr2 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
} R7uObj_003a846c_ptr2;

_Static_assert(offsetof(R7uObj_003a846c_ptr2, f_0) == 0x0, "R7uObj_003a846c_ptr2.f_0");
_Static_assert(offsetof(R7uObj_003a846c_ptr2, f_4) == 0x4, "R7uObj_003a846c_ptr2.f_4");
_Static_assert(offsetof(R7uObj_003a846c_ptr2, f_8) == 0x8, "R7uObj_003a846c_ptr2.f_8");
_Static_assert(offsetof(R7uObj_003a846c_ptr2, f_c) == 0xc, "R7uObj_003a846c_ptr2.f_c");
_Static_assert(offsetof(R7uObj_003a846c_ptr2, f_10) == 0x10, "R7uObj_003a846c_ptr2.f_10");
_Static_assert(offsetof(R7uObj_003a846c_ptr2, f_14) == 0x14, "R7uObj_003a846c_ptr2.f_14");
_Static_assert(offsetof(R7uObj_003a846c_ptr2, f_18) == 0x18, "R7uObj_003a846c_ptr2.f_18");

typedef struct R7uObj_003a846c_ptr3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
    GT_PTR32(void) f_18;
    GT_PTR32(void) f_1c;
} R7uObj_003a846c_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a846c_ptr3, f_0) == 0x0, "R7uObj_003a846c_ptr3.f_0");
_Static_assert(offsetof(R7uObj_003a846c_ptr3, f_4) == 0x4, "R7uObj_003a846c_ptr3.f_4");
_Static_assert(offsetof(R7uObj_003a846c_ptr3, f_8) == 0x8, "R7uObj_003a846c_ptr3.f_8");
_Static_assert(offsetof(R7uObj_003a846c_ptr3, f_c) == 0xc, "R7uObj_003a846c_ptr3.f_c");
_Static_assert(offsetof(R7uObj_003a846c_ptr3, f_10) == 0x10, "R7uObj_003a846c_ptr3.f_10");
_Static_assert(offsetof(R7uObj_003a846c_ptr3, f_14) == 0x14, "R7uObj_003a846c_ptr3.f_14");
_Static_assert(offsetof(R7uObj_003a846c_ptr3, f_18) == 0x18, "R7uObj_003a846c_ptr3.f_18");
_Static_assert(offsetof(R7uObj_003a846c_ptr3, f_1c) == 0x1c, "R7uObj_003a846c_ptr3.f_1c");
#endif

typedef struct R7uObj_003a846c_ptr {
    u8 f_0;
} R7uObj_003a846c_ptr;

_Static_assert(offsetof(R7uObj_003a846c_ptr, f_0) == 0x0, "R7uObj_003a846c_ptr.f_0");

typedef struct R7uObj_003a853c_object {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
    u8 f_1c;
} R7uObj_003a853c_object;

_Static_assert(offsetof(R7uObj_003a853c_object, f_0) == 0x0, "R7uObj_003a853c_object.f_0");
_Static_assert(offsetof(R7uObj_003a853c_object, f_4) == 0x4, "R7uObj_003a853c_object.f_4");
_Static_assert(offsetof(R7uObj_003a853c_object, f_8) == 0x8, "R7uObj_003a853c_object.f_8");
_Static_assert(offsetof(R7uObj_003a853c_object, f_c) == 0xc, "R7uObj_003a853c_object.f_c");
_Static_assert(offsetof(R7uObj_003a853c_object, f_10) == 0x10, "R7uObj_003a853c_object.f_10");
_Static_assert(offsetof(R7uObj_003a853c_object, f_14) == 0x14, "R7uObj_003a853c_object.f_14");
_Static_assert(offsetof(R7uObj_003a853c_object, f_18) == 0x18, "R7uObj_003a853c_object.f_18");
_Static_assert(offsetof(R7uObj_003a853c_object, f_1c) == 0x1c, "R7uObj_003a853c_object.f_1c");

typedef struct R7uObj_003a853c_object3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
    GT_PTR32(void) f_18;
    GT_PTR32(void) f_1c;
} R7uObj_003a853c_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a853c_object3, f_0) == 0x0, "R7uObj_003a853c_object3.f_0");
_Static_assert(offsetof(R7uObj_003a853c_object3, f_4) == 0x4, "R7uObj_003a853c_object3.f_4");
_Static_assert(offsetof(R7uObj_003a853c_object3, f_8) == 0x8, "R7uObj_003a853c_object3.f_8");
_Static_assert(offsetof(R7uObj_003a853c_object3, f_c) == 0xc, "R7uObj_003a853c_object3.f_c");
_Static_assert(offsetof(R7uObj_003a853c_object3, f_10) == 0x10, "R7uObj_003a853c_object3.f_10");
_Static_assert(offsetof(R7uObj_003a853c_object3, f_14) == 0x14, "R7uObj_003a853c_object3.f_14");
_Static_assert(offsetof(R7uObj_003a853c_object3, f_18) == 0x18, "R7uObj_003a853c_object3.f_18");
_Static_assert(offsetof(R7uObj_003a853c_object3, f_1c) == 0x1c, "R7uObj_003a853c_object3.f_1c");
#endif

typedef struct R7uObj_003a85ac_object3 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
    u8 f_1c;
} R7uObj_003a85ac_object3;

_Static_assert(offsetof(R7uObj_003a85ac_object3, f_0) == 0x0, "R7uObj_003a85ac_object3.f_0");
_Static_assert(offsetof(R7uObj_003a85ac_object3, f_4) == 0x4, "R7uObj_003a85ac_object3.f_4");
_Static_assert(offsetof(R7uObj_003a85ac_object3, f_8) == 0x8, "R7uObj_003a85ac_object3.f_8");
_Static_assert(offsetof(R7uObj_003a85ac_object3, f_c) == 0xc, "R7uObj_003a85ac_object3.f_c");
_Static_assert(offsetof(R7uObj_003a85ac_object3, f_10) == 0x10, "R7uObj_003a85ac_object3.f_10");
_Static_assert(offsetof(R7uObj_003a85ac_object3, f_14) == 0x14, "R7uObj_003a85ac_object3.f_14");
_Static_assert(offsetof(R7uObj_003a85ac_object3, f_18) == 0x18, "R7uObj_003a85ac_object3.f_18");
_Static_assert(offsetof(R7uObj_003a85ac_object3, f_1c) == 0x1c, "R7uObj_003a85ac_object3.f_1c");

typedef struct R7uObj_003a85ac_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
    GT_PTR32(void) f_18;
    GT_PTR32(void) f_1c;
} R7uObj_003a85ac_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a85ac_object, f_0) == 0x0, "R7uObj_003a85ac_object.f_0");
_Static_assert(offsetof(R7uObj_003a85ac_object, f_4) == 0x4, "R7uObj_003a85ac_object.f_4");
_Static_assert(offsetof(R7uObj_003a85ac_object, f_8) == 0x8, "R7uObj_003a85ac_object.f_8");
_Static_assert(offsetof(R7uObj_003a85ac_object, f_c) == 0xc, "R7uObj_003a85ac_object.f_c");
_Static_assert(offsetof(R7uObj_003a85ac_object, f_10) == 0x10, "R7uObj_003a85ac_object.f_10");
_Static_assert(offsetof(R7uObj_003a85ac_object, f_14) == 0x14, "R7uObj_003a85ac_object.f_14");
_Static_assert(offsetof(R7uObj_003a85ac_object, f_18) == 0x18, "R7uObj_003a85ac_object.f_18");
_Static_assert(offsetof(R7uObj_003a85ac_object, f_1c) == 0x1c, "R7uObj_003a85ac_object.f_1c");
#endif

typedef struct R7uObj_003a8618_object {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
    u8 f_1c;
} R7uObj_003a8618_object;

_Static_assert(offsetof(R7uObj_003a8618_object, f_0) == 0x0, "R7uObj_003a8618_object.f_0");
_Static_assert(offsetof(R7uObj_003a8618_object, f_4) == 0x4, "R7uObj_003a8618_object.f_4");
_Static_assert(offsetof(R7uObj_003a8618_object, f_8) == 0x8, "R7uObj_003a8618_object.f_8");
_Static_assert(offsetof(R7uObj_003a8618_object, f_c) == 0xc, "R7uObj_003a8618_object.f_c");
_Static_assert(offsetof(R7uObj_003a8618_object, f_10) == 0x10, "R7uObj_003a8618_object.f_10");
_Static_assert(offsetof(R7uObj_003a8618_object, f_14) == 0x14, "R7uObj_003a8618_object.f_14");
_Static_assert(offsetof(R7uObj_003a8618_object, f_18) == 0x18, "R7uObj_003a8618_object.f_18");
_Static_assert(offsetof(R7uObj_003a8618_object, f_1c) == 0x1c, "R7uObj_003a8618_object.f_1c");

typedef struct R7uObj_003a8618_object3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
    GT_PTR32(void) f_18;
    GT_PTR32(void) f_1c;
} R7uObj_003a8618_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a8618_object3, f_0) == 0x0, "R7uObj_003a8618_object3.f_0");
_Static_assert(offsetof(R7uObj_003a8618_object3, f_4) == 0x4, "R7uObj_003a8618_object3.f_4");
_Static_assert(offsetof(R7uObj_003a8618_object3, f_8) == 0x8, "R7uObj_003a8618_object3.f_8");
_Static_assert(offsetof(R7uObj_003a8618_object3, f_c) == 0xc, "R7uObj_003a8618_object3.f_c");
_Static_assert(offsetof(R7uObj_003a8618_object3, f_10) == 0x10, "R7uObj_003a8618_object3.f_10");
_Static_assert(offsetof(R7uObj_003a8618_object3, f_14) == 0x14, "R7uObj_003a8618_object3.f_14");
_Static_assert(offsetof(R7uObj_003a8618_object3, f_18) == 0x18, "R7uObj_003a8618_object3.f_18");
_Static_assert(offsetof(R7uObj_003a8618_object3, f_1c) == 0x1c, "R7uObj_003a8618_object3.f_1c");
#endif

typedef struct R7uObj_003a8688_object3 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
    u8 f_1c;
} R7uObj_003a8688_object3;

_Static_assert(offsetof(R7uObj_003a8688_object3, f_0) == 0x0, "R7uObj_003a8688_object3.f_0");
_Static_assert(offsetof(R7uObj_003a8688_object3, f_4) == 0x4, "R7uObj_003a8688_object3.f_4");
_Static_assert(offsetof(R7uObj_003a8688_object3, f_8) == 0x8, "R7uObj_003a8688_object3.f_8");
_Static_assert(offsetof(R7uObj_003a8688_object3, f_c) == 0xc, "R7uObj_003a8688_object3.f_c");
_Static_assert(offsetof(R7uObj_003a8688_object3, f_10) == 0x10, "R7uObj_003a8688_object3.f_10");
_Static_assert(offsetof(R7uObj_003a8688_object3, f_14) == 0x14, "R7uObj_003a8688_object3.f_14");
_Static_assert(offsetof(R7uObj_003a8688_object3, f_18) == 0x18, "R7uObj_003a8688_object3.f_18");
_Static_assert(offsetof(R7uObj_003a8688_object3, f_1c) == 0x1c, "R7uObj_003a8688_object3.f_1c");

typedef struct R7uObj_003a8688_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
    GT_PTR32(void) f_18;
    GT_PTR32(void) f_1c;
} R7uObj_003a8688_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a8688_object, f_0) == 0x0, "R7uObj_003a8688_object.f_0");
_Static_assert(offsetof(R7uObj_003a8688_object, f_4) == 0x4, "R7uObj_003a8688_object.f_4");
_Static_assert(offsetof(R7uObj_003a8688_object, f_8) == 0x8, "R7uObj_003a8688_object.f_8");
_Static_assert(offsetof(R7uObj_003a8688_object, f_c) == 0xc, "R7uObj_003a8688_object.f_c");
_Static_assert(offsetof(R7uObj_003a8688_object, f_10) == 0x10, "R7uObj_003a8688_object.f_10");
_Static_assert(offsetof(R7uObj_003a8688_object, f_14) == 0x14, "R7uObj_003a8688_object.f_14");
_Static_assert(offsetof(R7uObj_003a8688_object, f_18) == 0x18, "R7uObj_003a8688_object.f_18");
_Static_assert(offsetof(R7uObj_003a8688_object, f_1c) == 0x1c, "R7uObj_003a8688_object.f_1c");
#endif

typedef struct R7uObj_003a89ec_object8 {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a89ec_object8;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a89ec_object8, f_0) == 0x0, "R7uObj_003a89ec_object8.f_0");
_Static_assert(offsetof(R7uObj_003a89ec_object8, f_4) == 0x4, "R7uObj_003a89ec_object8.f_4");
#endif

typedef struct R7uObj_003a89ec_ptr2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a89ec_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a89ec_ptr2, f_0) == 0x0, "R7uObj_003a89ec_ptr2.f_0");
_Static_assert(offsetof(R7uObj_003a89ec_ptr2, f_4) == 0x4, "R7uObj_003a89ec_ptr2.f_4");
#endif

typedef struct R7uObj_003a89ec_ptr {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
} R7uObj_003a89ec_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a89ec_ptr, f_0) == 0x0, "R7uObj_003a89ec_ptr.f_0");
_Static_assert(offsetof(R7uObj_003a89ec_ptr, f_8) == 0x8, "R7uObj_003a89ec_ptr.f_8");
#endif

typedef struct R7uObj_003a8f7c_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
    GT_PTR32(void) f_18;
    GT_PTR32(void) f_1c;
    GT_PTR32(void) f_20;
    GT_PTR32(void) f_24;
    u8 pad_28[48];
    GT_PTR32(void) f_58;
    GT_PTR32(void) f_5c;
    u8 pad_60[16];
    GT_PTR32(void) f_70;
    GT_PTR32(void) f_74;
    u8 pad_78[848];
    GT_PTR32(void) f_3c8;
    GT_PTR32(void) f_3cc;
    u8 pad_3d0[1296];
    GT_PTR32(void) f_8e0;
    GT_PTR32(void) f_8e4;
    GT_PTR32(void) f_8e8;
    GT_PTR32(void) f_8ec;
    u8 pad_8f0[524];
    u32 f_afc;
    GT_PTR32(void) f_b00;
    GT_PTR32(void) f_b04;
    GT_PTR32(void) f_b08;
    u8 pad_b0c[20];
    GT_PTR32(void) f_b20;
    GT_PTR32(void) f_b24;
    GT_PTR32(void) f_b28;
    u32 f_b2c;
    GT_PTR32(void) f_b30;
    u8 pad_b34[8];
    u32 f_b3c;
    GT_PTR32(void) f_b40;
    u8 pad_b44[8];
    GT_PTR32(void) f_b4c;
    GT_PTR32(void) f_b50;
    GT_PTR32(void) f_b54;
    GT_PTR32(void) f_b58;
    GT_PTR32(void) f_b5c;
    GT_PTR32(void) f_b60;
    GT_PTR32(void) f_b64;
    GT_PTR32(void) f_b68;
    GT_PTR32(void) f_b6c;
    GT_PTR32(void) f_b70;
    GT_PTR32(void) f_b74;
    GT_PTR32(void) f_b78;
    GT_PTR32(void) f_b7c;
    GT_PTR32(void) f_b80;
    GT_PTR32(void) f_b84;
    GT_PTR32(void) f_b88;
} R7uObj_003a8f7c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_0) == 0x0, "R7uObj_003a8f7c_object.f_0");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_4) == 0x4, "R7uObj_003a8f7c_object.f_4");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_8) == 0x8, "R7uObj_003a8f7c_object.f_8");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_c) == 0xc, "R7uObj_003a8f7c_object.f_c");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_10) == 0x10, "R7uObj_003a8f7c_object.f_10");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_14) == 0x14, "R7uObj_003a8f7c_object.f_14");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_18) == 0x18, "R7uObj_003a8f7c_object.f_18");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_1c) == 0x1c, "R7uObj_003a8f7c_object.f_1c");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_20) == 0x20, "R7uObj_003a8f7c_object.f_20");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_24) == 0x24, "R7uObj_003a8f7c_object.f_24");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_58) == 0x58, "R7uObj_003a8f7c_object.f_58");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_5c) == 0x5c, "R7uObj_003a8f7c_object.f_5c");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_70) == 0x70, "R7uObj_003a8f7c_object.f_70");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_74) == 0x74, "R7uObj_003a8f7c_object.f_74");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_3c8) == 0x3c8, "R7uObj_003a8f7c_object.f_3c8");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_3cc) == 0x3cc, "R7uObj_003a8f7c_object.f_3cc");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_8e0) == 0x8e0, "R7uObj_003a8f7c_object.f_8e0");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_8e4) == 0x8e4, "R7uObj_003a8f7c_object.f_8e4");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_8e8) == 0x8e8, "R7uObj_003a8f7c_object.f_8e8");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_8ec) == 0x8ec, "R7uObj_003a8f7c_object.f_8ec");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_afc) == 0xafc, "R7uObj_003a8f7c_object.f_afc");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_b00) == 0xb00, "R7uObj_003a8f7c_object.f_b00");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_b04) == 0xb04, "R7uObj_003a8f7c_object.f_b04");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_b08) == 0xb08, "R7uObj_003a8f7c_object.f_b08");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_b20) == 0xb20, "R7uObj_003a8f7c_object.f_b20");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_b24) == 0xb24, "R7uObj_003a8f7c_object.f_b24");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_b28) == 0xb28, "R7uObj_003a8f7c_object.f_b28");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_b2c) == 0xb2c, "R7uObj_003a8f7c_object.f_b2c");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_b30) == 0xb30, "R7uObj_003a8f7c_object.f_b30");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_b3c) == 0xb3c, "R7uObj_003a8f7c_object.f_b3c");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_b40) == 0xb40, "R7uObj_003a8f7c_object.f_b40");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_b4c) == 0xb4c, "R7uObj_003a8f7c_object.f_b4c");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_b50) == 0xb50, "R7uObj_003a8f7c_object.f_b50");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_b54) == 0xb54, "R7uObj_003a8f7c_object.f_b54");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_b58) == 0xb58, "R7uObj_003a8f7c_object.f_b58");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_b5c) == 0xb5c, "R7uObj_003a8f7c_object.f_b5c");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_b60) == 0xb60, "R7uObj_003a8f7c_object.f_b60");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_b64) == 0xb64, "R7uObj_003a8f7c_object.f_b64");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_b68) == 0xb68, "R7uObj_003a8f7c_object.f_b68");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_b6c) == 0xb6c, "R7uObj_003a8f7c_object.f_b6c");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_b70) == 0xb70, "R7uObj_003a8f7c_object.f_b70");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_b74) == 0xb74, "R7uObj_003a8f7c_object.f_b74");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_b78) == 0xb78, "R7uObj_003a8f7c_object.f_b78");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_b7c) == 0xb7c, "R7uObj_003a8f7c_object.f_b7c");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_b80) == 0xb80, "R7uObj_003a8f7c_object.f_b80");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_b84) == 0xb84, "R7uObj_003a8f7c_object.f_b84");
_Static_assert(offsetof(R7uObj_003a8f7c_object, f_b88) == 0xb88, "R7uObj_003a8f7c_object.f_b88");
#endif

typedef struct R7uObj_003a8f7c_object2 {
    u32 f_0;
    GT_PTR32(void) f_4;
    u32 f_8;
    GT_PTR32(void) f_c;
} R7uObj_003a8f7c_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a8f7c_object2, f_0) == 0x0, "R7uObj_003a8f7c_object2.f_0");
_Static_assert(offsetof(R7uObj_003a8f7c_object2, f_4) == 0x4, "R7uObj_003a8f7c_object2.f_4");
_Static_assert(offsetof(R7uObj_003a8f7c_object2, f_8) == 0x8, "R7uObj_003a8f7c_object2.f_8");
_Static_assert(offsetof(R7uObj_003a8f7c_object2, f_c) == 0xc, "R7uObj_003a8f7c_object2.f_c");
#endif

typedef struct R7uObj_003a8f7c_tmp {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003a8f7c_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a8f7c_tmp, f_4) == 0x4, "R7uObj_003a8f7c_tmp.f_4");
#endif

typedef struct R7uObj_003a8f7c_object3 {
    u32 f_0;
    GT_PTR32(void) f_4;
    u32 f_8;
    GT_PTR32(void) f_c;
} R7uObj_003a8f7c_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a8f7c_object3, f_0) == 0x0, "R7uObj_003a8f7c_object3.f_0");
_Static_assert(offsetof(R7uObj_003a8f7c_object3, f_4) == 0x4, "R7uObj_003a8f7c_object3.f_4");
_Static_assert(offsetof(R7uObj_003a8f7c_object3, f_8) == 0x8, "R7uObj_003a8f7c_object3.f_8");
_Static_assert(offsetof(R7uObj_003a8f7c_object3, f_c) == 0xc, "R7uObj_003a8f7c_object3.f_c");
#endif

typedef struct R7uObj_003a8f7c_ptr {
    u8 pad_0[204];
    u32 f_cc;
    GT_PTR32(void) f_d0;
} R7uObj_003a8f7c_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a8f7c_ptr, f_cc) == 0xcc, "R7uObj_003a8f7c_ptr.f_cc");
_Static_assert(offsetof(R7uObj_003a8f7c_ptr, f_d0) == 0xd0, "R7uObj_003a8f7c_ptr.f_d0");
#endif

extern u32 r7u_callee_000814dc(void *, void *, s32);
extern u32 r7u_callee_00352940(void);
extern u32 r7u_callee_0038a5d8(void *, u32, void *);
extern u32 r7u_data_00571324;
extern u8 r7u_data_004bb930;
extern u8 r7u_data_00571080;
extern u8 r7u_data_00571088;
extern void * r7u_callee_00080b1c(u32);
extern void * r7u_callee_00080d6c(void *, u32);
extern u64 r7u_callee_000814a8(u32, u32);
extern void * r7u_callee_002f3fec(void *);
extern void * r7u_callee_002f3ff8(void *, void *);
extern void * r7u_callee_002f402c(void *value);
extern void * r7u_callee_002f4738(void);
extern void * r7u_callee_003503b4(s32, void *);
extern void * r7u_callee_003510e0(s32);
extern void * r7u_callee_0039fad4(void *, void *, void *, s32);
extern void * r7u_callee_003a0830(void *, void *, void *, s32);
extern GT_PTR32(void) r7u_ptr_004bb518;
extern GT_PTR32(void) r7u_ptr_004bb578;
extern GT_PTR32(void) r7u_ptr_004bbbf8;
extern GT_PTR32(void) r7u_ptr_004bbf08;
extern GT_PTR32(void) r7u_ptr_004bbf58;
extern GT_PTR32(void) r7u_ptr_004bc010;
extern GT_PTR32(void) r7u_ptr_004bc058;
extern GT_PTR32(void) r7u_ptr_004bc140;
extern GT_PTR32(void) r7u_ptr_004bc200;
extern GT_PTR32(void) r7u_ptr_004bc2c0;
extern GT_PTR32(void) r7u_ptr_004bc308;
extern GT_PTR32(void) r7u_ptr_004bc5f8;
extern GT_PTR32(void) r7u_ptr_004bc7f8;
extern GT_PTR32(void) r7u_ptr_004bcc28;
extern GT_PTR32(void) r7u_ptr_004bcd38;
extern GT_PTR32(void) r7u_ptr_004bcdf8;
extern GT_PTR32(void) r7u_ptr_004bceb8;
extern GT_PTR32(void) r7u_ptr_004bcf70;
extern GT_PTR32(void) r7u_ptr_004bd130;
extern GT_PTR32(void) r7u_ptr_004bd16c;
extern GT_PTR32(void) r7u_ptr_004bd1c8;
extern GT_PTR32(void) r7u_ptr_004bd204;
extern GT_PTR32(void) r7u_ptr_004bd218;
extern GT_PTR32(void) r7u_ptr_004bd258;
extern GT_PTR32(void) r7u_ptr_004bd488;
extern GT_PTR32(void) r7u_ptr_004bd710;
extern GT_PTR32(void) r7u_ptr_004bd748;
extern GT_PTR32(void) r7u_ptr_004bd768;
extern GT_PTR32(void) r7u_ptr_004bd780;
extern GT_PTR32(void) r7u_ptr_004bd8e0;
extern GT_PTR32(void) r7u_ptr_004bd918;
extern GT_PTR32(void) r7u_ptr_004bd950;
extern GT_PTR32(void) r7u_ptr_004bd98c;
extern GT_PTR32(void) r7u_ptr_004bd9b0;
extern GT_PTR32(void) r7u_ptr_004bd9ec;
extern GT_PTR32(void) r7u_ptr_004bda10;
extern GT_PTR32(void) r7u_ptr_004be020;
extern GT_PTR32(void) r7u_ptr_004be2f8;
extern GT_PTR32(void) r7u_ptr_004be318;
extern GT_PTR32(void) r7u_ptr_004be338;
extern GT_PTR32(void) r7u_ptr_004be358;
extern GT_PTR32(void) r7u_ptr_004be378;
extern GT_PTR32(void) r7u_ptr_004be398;
extern GT_PTR32(void) r7u_ptr_004bef78;
extern GT_PTR32(void) r7u_ptr_004bf528;
extern GT_PTR32(void) r7u_ptr_004bfe60;
extern GT_PTR32(void) r7u_ptr_004d3118;
extern GT_PTR32(void) r7u_ptr_00571328;
extern GT_PTR32(void) r7u_ptr_0057132c;
extern GT_PTR32(void) r7u_ptr_00571330;
extern void r7u_callee2_00331254(void);
extern void r7u_callee2_0039915c(void *, void *, u32);
extern void r7u_callee2_00399388(void *, void *, u32);
extern void r7u_callee2_003997e0(void *, void *, u32);
extern void r7u_callee2_00399a24(void *, void *, u32);
extern void r7u_callee2_00399c50(void *, void *, u32);
extern void r7u_callee2_0039a2d4(void *, void *, u32);
extern void r7u_callee2_0039ed18(void *);
extern void r7u_callee2_0039ee08(void *);
extern void r7u_callee2_0039eef8(void *);
extern void r7u_callee2_0039efe8(void *);
extern void r7u_callee2_0039f0d8(void *);
extern void r7u_callee2_0039f1c8(void *);
extern void r7u_callee2_0039f2cc(void *);
extern void r7u_callee2_0039f3d0(void *);
extern void r7u_callee2_0039f4d4(void *);
extern void r7u_callee2_0039f5d8(void *);
extern void r7u_callee2_0039f678(void *);
extern void r7u_callee_00066858(void *);
extern void r7u_callee_00066a0c(void *, u32);
extern void r7u_callee_000788e8(void *);
extern void r7u_callee_00080bd8(s32, void *);
extern void r7u_callee_0008b3e0(void *);
extern void r7u_callee_0008d014(void *);
extern void r7u_callee_0008d650(void *);
extern void r7u_callee_000938b4(void *);
extern void r7u_callee_0009566c(void *, void *);
extern void r7u_callee_00097088(void *, void *);
extern void r7u_callee_000ac418(void *, void *, void *);
extern void r7u_callee_000acc18(void *);
extern void r7u_callee_000ad1d4(void *);
extern void r7u_callee_000ad214(void *);
extern void r7u_callee_0015def0(void *, u32, s32, void *, void *, s32, s32, s32, void *);
extern void r7u_callee_002f4ab0(u32, u32);
extern void r7u_callee_002f5010(void *, u32);
extern void r7u_callee_002f53dc(void *, void *, u32, u32);
extern void r7u_callee_002f58f0(void *, s32);
extern void r7u_callee_002f6170(u32, void *, u32, void *);
extern void r7u_callee_002f6208(s32, u32, s8, void *, u32);
extern void r7u_callee_00331254(s32);
extern void r7u_callee_00346774(void *, u32, void *);
extern void r7u_callee_0034a648(void *);
extern void r7u_callee_003526bc(void *);
extern void r7u_callee_003529a0(void);
extern void r7u_callee_00375bac(void *, void *, u32);
extern void r7u_callee_0038a380(void *, void *, void *);
extern void r7u_callee_0038a594(u32, u32, void *);
extern void r7u_callee_00393820(void *, void *, void *);
extern void r7u_callee_00396574(u32, u32, void *);
extern void r7u_callee_00396584(void *, void *, void *);
extern void r7u_callee_0039b960(void *);
extern void r7u_callee_0039bb40(void *);
extern void r7u_callee_0039bc30(void *);
extern void r7u_callee_0039d498(void *);
extern void r7u_callee_0039d588(void *);
extern void r7u_callee_0039d678(void *);
extern void r7u_callee_0039d704(void *);
extern void r7u_callee_0039d964(void *);
extern void r7u_callee_0039dab8(void *);
extern void r7u_callee_0039dba8(void *);
extern void r7u_callee_0039dc34(void *);
extern void r7u_callee_0039de24(void *);
extern void r7u_callee_0039df14(void *);
extern void r7u_callee_0039e004(void *);
extern void r7u_callee_0039e0f4(void *);
extern void r7u_callee_0039e1e4(void *);
extern void r7u_callee_0039e2d4(void *);
extern void r7u_callee_0039e360(void *);
extern void r7u_callee_0039f718(void *);
extern void r7u_callee_003a36b8(void *, void *, void *);
extern void r7u_callee_003a3ac8(void *, void *, void *);
extern void r7u_callee_003a3c74(void *, void *, void *);
extern void r7u_callee_003a4d90(u32, u32, void *);
extern void r7u_callee_003a4f6c(void *, void *, void *);
extern void r7u_callee_003a4fb0(void *, void *, void *);
extern void r7u_callee_003a64e0(u32, u32, void *);
extern void r7u_callee_003a6d78(void *, void *, void *);
extern void r7u_callee_003a845c(void *, void *, void *);
extern void r7u_callee_003a8ad4(void *);
extern void r7u_callee_003a8b08(void *, void *);
extern void r7u_fn_000976b0(void);

R7uObj_0039aaa8_ptr2 *r7u_light_0039aaa8(u8 *value);
R7uObj_0039ab88_ptr2 *r7u_light_0039ab88(u8 *value);
R7uObj_0039acb4_ptr *r7u_light_0039acb4(u8 *value);
R7uObj_0039bcd0_object *r7u_light_0039bcd0(R7uObj_0039bcd0_object *object);
R7uObj_0039bd44_object *r7u_light_0039bd44(R7uObj_0039bd44_object *object);
R7uObj_0039d7a4_object *r7u_light_0039d7a4(R7uObj_0039d7a4_object *object);
R7uObj_0039e3ec_object *r7u_light_0039e3ec(R7uObj_0039e3ec_object *object);
R7uObj_0039f88c_object *r7u_light_0039f88c(R7uObj_0039f88c_object *object);
R7uObj_0039f9fc_object *r7u_light_0039f9fc(R7uObj_0039f9fc_object *object);
R7uObj_003a0a48_object *r7u_light_003a0a48(R7uObj_003a0a48_object *object, R7uObj_003a0a48_value2 *value2, u32 value3);
R7uObj_003a3ee4_object3 *r7u_light_003a3ee4(R7uObj_003a3ee4_object *object, u32 *object2, R7uObj_003a3ee4_object3 *object3);
R7uObj_003a3f84_object3 *r7u_light_003a3f84(R7uObj_003a3f84_object *object, u32 *object2, R7uObj_003a3f84_object3 *object3);
R7uObj_003a3fd4_object3 *r7u_light_003a3fd4(R7uObj_003a3fd4_object *object, u32 *object2, R7uObj_003a3fd4_object3 *object3);
R7uObj_003a4074_object3 *r7u_light_003a4074(R7uObj_003a4074_object *object, u32 *object2, R7uObj_003a4074_object3 *object3);
R7uObj_003a4114_object3 *r7u_light_003a4114(R7uObj_003a4114_object *object, u32 *object2, R7uObj_003a4114_object3 *object3);
R7uObj_003a4164_object3 *r7u_light_003a4164(R7uObj_003a4164_object *object, u32 *object2, R7uObj_003a4164_object3 *object3);
R7uObj_003a50b8_object3 *r7u_light_003a50b8(R7uObj_003a50b8_object *object, u32 *object2, R7uObj_003a50b8_object3 *object3);
R7uObj_003a5158_object3 *r7u_light_003a5158(R7uObj_003a5158_object *object, u32 *object2, R7uObj_003a5158_object3 *object3);
R7uObj_003a51a8_object3 *r7u_light_003a51a8(R7uObj_003a51a8_object *object, u32 *object2, R7uObj_003a51a8_object3 *object3);
R7uObj_003a5248_object3 *r7u_light_003a5248(R7uObj_003a5248_object *object, u32 *object2, R7uObj_003a5248_object3 *object3);
R7uObj_003a52e8_object3 *r7u_light_003a52e8(R7uObj_003a52e8_object *object, u32 *object2, R7uObj_003a52e8_object3 *object3);
R7uObj_003a5338_object3 *r7u_light_003a5338(R7uObj_003a5338_object *object, u32 *object2, R7uObj_003a5338_object3 *object3);
R7uObj_003a6ae0_object3 *r7u_light_003a6ae0(R7uObj_003a6ae0_object *object, u32 *object2, R7uObj_003a6ae0_object3 *object3);
R7uObj_003a6bc8_object3 *r7u_light_003a6bc8(R7uObj_003a6bc8_object *object, u32 *object2, R7uObj_003a6bc8_object3 *object3);
R7uObj_003a6fc8_object3 *r7u_light_003a6fc8(R7uObj_003a6fc8_object *object, u32 *object2, R7uObj_003a6fc8_object3 *object3);
R7uObj_003a8354_object3 *r7u_light_003a8354(R7uObj_003a8354_object *object, u32 *object2, R7uObj_003a8354_object3 *object3);
R7uObj_003a853c_object3 *r7u_light_003a853c(R7uObj_003a853c_object *object, u32 *object2, R7uObj_003a853c_object3 *object3);
R7uObj_003a8618_object3 *r7u_light_003a8618(R7uObj_003a8618_object *object, u32 *object2, R7uObj_003a8618_object3 *object3);
s32 r7u_light_003a1e9c(R7uObj_003a1e9c_value *value);
u32 *r7u_light_003a3b0c(R7uObj_003a3b0c_value *value, u32 *object2, R7uObj_003a3b0c_object3 *object3);
u32 *r7u_light_003a3d2c(R7uObj_003a3d2c_value *value, u32 *object2, R7uObj_003a3d2c_object3 *object3);
u32 *r7u_light_003a5498(R7uObj_003a5498_value *value, u32 *object2, R7uObj_003a5498_object3 *object3);
u32 *r7u_light_003a5710(R7uObj_003a5710_value *value, u32 *object2, R7uObj_003a5710_object3 *object3);
u32 *r7u_light_003a6d9c(R7uObj_003a6d9c_value *value, u32 *object2, u32 *object3);
u32 *r7u_light_003a846c(R7uObj_003a846c_value *value, u32 *object2, u32 *object3);
u32 r7u_light_0039fbc8(u8 *value, s32 value2);
u32 r7u_light_003a015c(R7uObj_003a015c_object *object);
u32 r7u_light_003a0a78(R7uObj_003a0a78_object *object);
u32 r7u_light_003a2000(R7uObj_003a2000_value *value, R7uCode object2);
u32 r7u_light_003a215c(u8 *value, s32 value2);
u64 r7u_light_003a8248(u32 value, u32 value2);
u64 r7u_light_003a825c(u32 value, u32 value2);
u64 r7u_light_003a8270(u32 value, u32 value2);
u8 *r7u_light_0039fc00(R7uObj_0039fc00_value *value);
u8 *r7u_light_003a1f14(R7uObj_003a1f14_object *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8);
u8 *r7u_light_003a2130(R7uObj_003a2130_value *value);
u8 *r7u_light_003a656c(R7uObj_003a656c_object *object, R7uObj_003a656c_object2 *object2, R7uObj_003a656c_object3 *object3);
void *r7u_light_0039fad4(R7uObj_0039fad4_object *object, R7uObj_0039fad4_value2 *value2, void *value3, s32 value4);
void *r7u_light_003a0830(R7uObj_003a0830_object *object, R7uObj_003a0830_value2 *value2, void *value3, s32 value4);
void *r7u_light_003a11c0(R7uObj_003a11c0_value *value, void *value2, void *value3);
void r7u_light_00398038(R7uObj_00398038_object *object);
void r7u_light_00398078(u32 value, R7uObj_00398078_object2 *object2, u32 *object3);
void r7u_light_0039ab34(R7uObj_0039ab34_value *value);
void r7u_light_0039ac14(R7uObj_0039ac14_value *value);
void r7u_light_0039ac60(R7uObj_0039ac60_value *value);
void r7u_light_0039ad30(R7uObj_0039ad30_value *value);
void r7u_light_0039ad9c(R7uObj_0039ad9c_value *value);
void r7u_light_0039ae08(R7uObj_0039ae08_value *value);
void r7u_light_0039ae44(R7uObj_0039ae44_value *value);
void r7u_light_0039ae80(R7uObj_0039ae80_value *value);
void r7u_light_0039aebc(R7uObj_0039aebc_value *value);
void r7u_light_0039aef8(R7uObj_0039aef8_value *value);
void r7u_light_0039af54(u32 value, R7uObj_0039af54_object2 *object2, R7uObj_0039af54_object3 *object3);
void r7u_light_0039afe8(u32 value, R7uObj_0039afe8_object2 *object2, R7uObj_0039afe8_object3 *object3);
void r7u_light_0039b094(u32 value, R7uObj_0039b094_object2 *object2, R7uObj_0039b094_object3 *object3);
void r7u_light_0039b138(u32 value, R7uObj_0039b138_object2 *object2, R7uObj_0039b138_object3 *object3);
void r7u_light_0039b1e4(u32 value, R7uObj_0039b1e4_object2 *object2, R7uObj_0039b1e4_object3 *object3);
void r7u_light_0039b2ac(u32 value, R7uObj_0039b2ac_object2 *object2, R7uObj_0039b2ac_object3 *object3);
void r7u_light_0039b370(u32 value, R7uObj_0039b370_object2 *object2, R7uObj_0039b370_object3 *object3);
void r7u_light_0039b434(u32 value, R7uObj_0039b434_object2 *object2, R7uObj_0039b434_object3 *object3);
void r7u_light_0039b4c8(u32 value, R7uObj_0039b4c8_object2 *object2, u32 *object3);
void r7u_light_0039b5a0(u32 value, R7uObj_0039b5a0_object2 *object2, R7uObj_0039b5a0_object3 *object3);
void r7u_light_0039b634(u32 value, R7uObj_0039b634_object2 *object2, R7uObj_0039b634_object3 *object3);
void r7u_light_0039b6c8(u32 value, R7uObj_0039b6c8_object2 *object2, R7uObj_0039b6c8_object3 *object3);
void r7u_light_0039fbd8(R7uObj_0039fbd8_value *value, u32 value2);
void r7u_light_0039fc2c(R7uObj_0039fc2c_value *value, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10);
void r7u_light_0039fc50(R7uObj_0039fc50_value *value, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10);
void r7u_light_0039feec(R7uObj_0039feec_value *value, R7uObj_0039feec_object2 *object2);
void r7u_light_003a02d0(R7uObj_003a02d0_object *object);
void r7u_light_003a069c(R7uObj_003a069c_object *object);
void r7u_light_003a0828(R7uObj_003a0828_object *object);
void r7u_light_003a09e4(R7uObj_003a09e4_value *value, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10);
void r7u_light_003a0dc8(R7uObj_003a0dc8_value *value, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10);
void r7u_light_003a1264(R7uObj_003a1264_object *object, u32 *object2, R7uObj_003a1264_object3 *object3);
void r7u_light_003a1290(R7uObj_003a1290_object *object, u8 *value2, R7uObj_003a1290_object3 *object3);
void r7u_light_003a12b8(R7uObj_003a12b8_object *object, u32 *object2, R7uObj_003a12b8_object3 *object3);
void r7u_light_003a12e8(R7uObj_003a12e8_object *object, u8 *value2, R7uObj_003a12e8_object3 *object3);
void r7u_light_003a13e8(R7uObj_003a13e8_value *value, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10);
void r7u_light_003a16ec(R7uObj_003a16ec_object *object);
void r7u_light_003a1748(R7uObj_003a1748_object *object);
void r7u_light_003a17ac(R7uObj_003a17ac_object *object);
void r7u_light_003a17d0(R7uObj_003a17d0_object *object);
void r7u_light_003a18ec(R7uObj_003a18ec_object *object);
void r7u_light_003a1910(R7uObj_003a1910_object *object);
u32 r7u_light_003a1eec(R7uObj_003a1eec_object *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10);
void r7u_light_003a1fa0(R7uObj_003a1fa0_value *value, u32 value2, R7uCode object3);
void r7u_light_003a2108(R7uObj_003a2108_value *value, u32 value2);
void r7u_light_003a216c(R7uObj_003a216c_value *value);
void r7u_light_003a21dc(R7uObj_003a21dc_value *value, R7uObj_003a21dc_object2 *object2);
void r7u_light_003a22a8(R7uObj_003a22a8_value *value, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10);
void r7u_light_003a22cc(R7uObj_003a22cc_value *value, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10);
void r7u_light_003a22f0(R7uObj_003a22f0_value *value, R7uObj_003a22f0_object2 *object2);
void r7u_light_003a237c(R7uObj_003a237c_value *value, u32 value2);
void r7u_light_003a2470(R7uObj_003a2470_value *value, u32 value2, u32 value3);
void r7u_light_003a2544(R7uObj_003a2544_value *value, u32 value2);
void r7u_light_003a2614(R7uObj_003a2614_object *object);
void r7u_light_003a28f0(R7uObj_003a28f0_value *value, R7uObj_003a28f0_object2 *object2);
void r7u_light_003a2ba4(R7uObj_003a2ba4_object *object, R7uObj_003a2ba4_object2 *object2);
void r7u_light_003a2c60(R7uObj_003a2c60_object *object);
void r7u_light_003a2e6c(R7uObj_003a2e6c_object *object);
void r7u_light_003a3404(R7uObj_003a3404_object *object);
void r7u_light_003a36b8(R7uObj_003a36b8_value *value, void *value2);
void r7u_light_003a3770(R7uObj_003a3770_object *object, u32 *object2, R7uObj_003a3770_object3 *object3);
void r7u_light_003a3880(R7uObj_003a3880_object *object, u32 *object2, R7uObj_003a3880_object3 *object3);
void r7u_light_003a3990(R7uObj_003a3990_object *object);
void r7u_light_003a3c74(R7uObj_003a3c74_value *value, void *value2);
void r7u_light_003a3e94(R7uObj_003a3e94_object *object, u8 *value2, R7uObj_003a3e94_object3 *object3);
void r7u_light_003a3f34(R7uObj_003a3f34_object *object, u8 *value2, R7uObj_003a3f34_object3 *object3);
void r7u_light_003a4024(R7uObj_003a4024_object *object, u8 *value2, R7uObj_003a4024_object3 *object3);
void r7u_light_003a40c4(R7uObj_003a40c4_object *object, u8 *value2, R7uObj_003a40c4_object3 *object3);
void r7u_light_003a4aa8(R7uObj_003a4aa8_object *object);
void r7u_light_003a4b74(R7uObj_003a4b74_object *object);
void r7u_light_003a4c48(R7uObj_003a4c48_object *object);
void r7u_light_003a4d90(R7uObj_003a4d90_value *value, void *value2);
void r7u_light_003a4e68(R7uObj_003a4e68_object *object);
void r7u_light_003a4fb0(R7uObj_003a4fb0_value *value, void *value2);
void r7u_light_003a5068(R7uObj_003a5068_object *object, u8 *value2, R7uObj_003a5068_object3 *object3);
void r7u_light_003a5108(R7uObj_003a5108_object *object, u8 *value2, R7uObj_003a5108_object3 *object3);
void r7u_light_003a51f8(R7uObj_003a51f8_object *object, u8 *value2, R7uObj_003a51f8_object3 *object3);
void r7u_light_003a5298(R7uObj_003a5298_object *object, u8 *value2, R7uObj_003a5298_object3 *object3);
void r7u_light_003a5388(R7uObj_003a5388_object *object, u32 *object2, R7uObj_003a5388_object3 *object3);
void r7u_light_003a5600(R7uObj_003a5600_object *object, u32 *object2, R7uObj_003a5600_object3 *object3);
void r7u_light_003a617c(R7uObj_003a617c_object *object);
u32 r7u_light_003a61f8(R7uObj_003a61f8_object *object);
void r7u_light_003a627c(R7uObj_003a627c_object *object);
void r7u_light_003a64e0(R7uObj_003a64e0_value *value, void *value2);
void r7u_light_003a6544(u32 value, R7uObj_003a6544_object2 *object2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10);
void r7u_light_003a670c(R7uObj_003a670c_object *object, u32 *object2, R7uObj_003a670c_object3 *object3);
void r7u_light_003a6ca0(R7uObj_003a6ca0_object *object, u8 *value2, R7uObj_003a6ca0_object3 *object3);
void r7u_light_003a6d78(R7uObj_003a6d78_value *value, void *value2);
void r7u_light_003a6ef0(R7uObj_003a6ef0_object *object, u8 *value2, R7uObj_003a6ef0_object3 *object3);
void r7u_light_003a748c(R7uObj_003a748c_object *object);
void r7u_light_003a7554(R7uObj_003a7554_object *object);
void r7u_light_003a78f8(u32 value, R7uObj_003a78f8_object2 *object2);
void r7u_light_003a7efc(R7uObj_003a7efc_object *object);
void r7u_light_003a7f40(R7uObj_003a7f40_object *object);
void r7u_light_003a83c0(R7uObj_003a83c0_object *object, u32 *object2, R7uObj_003a83c0_object3 *object3);
void r7u_light_003a85ac(R7uObj_003a85ac_object *object, u8 *value2, R7uObj_003a85ac_object3 *object3);
void r7u_light_003a8688(R7uObj_003a8688_object *object, u8 *value2, R7uObj_003a8688_object3 *object3);
void r7u_light_003a89ec(u32 value, void *value2, u32 value3, u32 value4, void *value5, u32 value6, u32 value7, R7uObj_003a89ec_object8 *object8);
void r7u_light_003a8f7c(R7uObj_003a8f7c_object *object, R7uObj_003a8f7c_object2 *object2, R7uObj_003a8f7c_object3 *object3);
#endif
