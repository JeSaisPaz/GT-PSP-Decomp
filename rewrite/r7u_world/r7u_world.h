/* GT PSP EBOOT (EU UCES01245 v2.00) - Range 7u world helpers. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef GT_R7U_WORLD_H
#define GT_R7U_WORLD_H
#include "../include/gt_types.h"

typedef void (*R7uCode)(void);

typedef struct R7uObj_003a9228_object {
    GT_PTR32(void) f_0;
} R7uObj_003a9228_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9228_object, f_0) == 0x0, "R7uObj_003a9228_object.f_0");
#endif

typedef struct R7uObj_003a926c_object {
    GT_PTR32(void) f_0;
} R7uObj_003a926c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a926c_object, f_0) == 0x0, "R7uObj_003a926c_object.f_0");
#endif

typedef struct R7uObj_003a92b0_object {
    GT_PTR32(void) f_0;
} R7uObj_003a92b0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a92b0_object, f_0) == 0x0, "R7uObj_003a92b0_object.f_0");
#endif

typedef struct R7uObj_003a92f4_object {
    GT_PTR32(void) f_0;
} R7uObj_003a92f4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a92f4_object, f_0) == 0x0, "R7uObj_003a92f4_object.f_0");
#endif

typedef struct R7uObj_003a9338_object {
    GT_PTR32(void) f_0;
} R7uObj_003a9338_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9338_object, f_0) == 0x0, "R7uObj_003a9338_object.f_0");
#endif

typedef struct R7uObj_003a9348_object {
    GT_PTR32(void) f_0;
} R7uObj_003a9348_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9348_object, f_0) == 0x0, "R7uObj_003a9348_object.f_0");
#endif

typedef struct R7uObj_003a9428_object {
    GT_PTR32(void) f_0;
} R7uObj_003a9428_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9428_object, f_0) == 0x0, "R7uObj_003a9428_object.f_0");
#endif

typedef struct R7uObj_003a9438_object {
    GT_PTR32(void) f_0;
} R7uObj_003a9438_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9438_object, f_0) == 0x0, "R7uObj_003a9438_object.f_0");
#endif

typedef struct R7uObj_003a9448_object {
    GT_PTR32(void) f_0;
} R7uObj_003a9448_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9448_object, f_0) == 0x0, "R7uObj_003a9448_object.f_0");
#endif

typedef struct R7uObj_003a9458_object {
    GT_PTR32(void) f_0;
} R7uObj_003a9458_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9458_object, f_0) == 0x0, "R7uObj_003a9458_object.f_0");
#endif

typedef struct R7uObj_003a9468_object {
    GT_PTR32(void) f_0;
} R7uObj_003a9468_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9468_object, f_0) == 0x0, "R7uObj_003a9468_object.f_0");
#endif

typedef struct R7uObj_003a9478_object {
    GT_PTR32(void) f_0;
} R7uObj_003a9478_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9478_object, f_0) == 0x0, "R7uObj_003a9478_object.f_0");
#endif

typedef struct R7uObj_003a9488_object {
    GT_PTR32(void) f_0;
} R7uObj_003a9488_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9488_object, f_0) == 0x0, "R7uObj_003a9488_object.f_0");
#endif

typedef struct R7uObj_003a9498_object {
    GT_PTR32(void) f_0;
} R7uObj_003a9498_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9498_object, f_0) == 0x0, "R7uObj_003a9498_object.f_0");
#endif

typedef struct R7uObj_003a9540_value {
    u8 pad_0[4];
    s32 f_4;
} R7uObj_003a9540_value;

_Static_assert(offsetof(R7uObj_003a9540_value, f_4) == 0x4, "R7uObj_003a9540_value.f_4");

typedef struct R7uObj_003a9548_object {
    GT_PTR32(void) f_0;
} R7uObj_003a9548_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9548_object, f_0) == 0x0, "R7uObj_003a9548_object.f_0");
#endif

typedef struct R7uObj_003a9558_object {
    GT_PTR32(void) f_0;
} R7uObj_003a9558_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9558_object, f_0) == 0x0, "R7uObj_003a9558_object.f_0");
#endif

typedef struct R7uObj_003a96bc_object {
    GT_PTR32(void) f_0;
} R7uObj_003a96bc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a96bc_object, f_0) == 0x0, "R7uObj_003a96bc_object.f_0");
#endif

typedef struct R7uObj_003a96cc_object {
    GT_PTR32(void) f_0;
} R7uObj_003a96cc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a96cc_object, f_0) == 0x0, "R7uObj_003a96cc_object.f_0");
#endif

typedef struct R7uObj_003a9900_object {
    GT_PTR32(void) f_0;
} R7uObj_003a9900_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9900_object, f_0) == 0x0, "R7uObj_003a9900_object.f_0");
#endif

typedef struct R7uObj_003a9910_object {
    GT_PTR32(void) f_0;
} R7uObj_003a9910_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9910_object, f_0) == 0x0, "R7uObj_003a9910_object.f_0");
#endif

typedef struct R7uObj_003a9920_object {
    GT_PTR32(void) f_0;
} R7uObj_003a9920_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9920_object, f_0) == 0x0, "R7uObj_003a9920_object.f_0");
#endif

typedef struct R7uObj_003a9930_object {
    GT_PTR32(void) f_0;
} R7uObj_003a9930_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9930_object, f_0) == 0x0, "R7uObj_003a9930_object.f_0");
#endif

typedef struct R7uObj_003a9bfc_object {
    GT_PTR32(void) f_0;
} R7uObj_003a9bfc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9bfc_object, f_0) == 0x0, "R7uObj_003a9bfc_object.f_0");
#endif

typedef struct R7uObj_003a9c0c_object {
    GT_PTR32(void) f_0;
} R7uObj_003a9c0c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9c0c_object, f_0) == 0x0, "R7uObj_003a9c0c_object.f_0");
#endif

typedef struct R7uObj_003a9c1c_object {
    GT_PTR32(void) f_0;
} R7uObj_003a9c1c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9c1c_object, f_0) == 0x0, "R7uObj_003a9c1c_object.f_0");
#endif

typedef struct R7uObj_003a9c2c_object {
    GT_PTR32(void) f_0;
} R7uObj_003a9c2c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9c2c_object, f_0) == 0x0, "R7uObj_003a9c2c_object.f_0");
#endif

typedef struct R7uObj_003a9c3c_object {
    GT_PTR32(void) f_0;
} R7uObj_003a9c3c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9c3c_object, f_0) == 0x0, "R7uObj_003a9c3c_object.f_0");
#endif

typedef struct R7uObj_003a9c4c_object {
    GT_PTR32(void) f_0;
} R7uObj_003a9c4c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9c4c_object, f_0) == 0x0, "R7uObj_003a9c4c_object.f_0");
#endif

typedef struct R7uObj_003a9d2c_object {
    GT_PTR32(void) f_0;
} R7uObj_003a9d2c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9d2c_object, f_0) == 0x0, "R7uObj_003a9d2c_object.f_0");
#endif

typedef struct R7uObj_003a9d3c_object {
    GT_PTR32(void) f_0;
} R7uObj_003a9d3c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9d3c_object, f_0) == 0x0, "R7uObj_003a9d3c_object.f_0");
#endif

typedef struct R7uObj_003a9d4c_value {
    u8 pad_0[24];
    u8 f_18;
} R7uObj_003a9d4c_value;

_Static_assert(offsetof(R7uObj_003a9d4c_value, f_18) == 0x18, "R7uObj_003a9d4c_value.f_18");

typedef struct R7uObj_003a9d54_value {
    u8 pad_0[28];
    u32 f_1c;
} R7uObj_003a9d54_value;

_Static_assert(offsetof(R7uObj_003a9d54_value, f_1c) == 0x1c, "R7uObj_003a9d54_value.f_1c");

typedef struct R7uObj_003a9d5c_object {
    GT_PTR32(void) f_0;
} R7uObj_003a9d5c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9d5c_object, f_0) == 0x0, "R7uObj_003a9d5c_object.f_0");
#endif

typedef struct R7uObj_003a9d6c_object {
    GT_PTR32(void) f_0;
} R7uObj_003a9d6c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9d6c_object, f_0) == 0x0, "R7uObj_003a9d6c_object.f_0");
#endif

typedef struct R7uObj_003a9d94_object {
    GT_PTR32(void) f_0;
} R7uObj_003a9d94_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9d94_object, f_0) == 0x0, "R7uObj_003a9d94_object.f_0");
#endif

typedef struct R7uObj_003a9da4_object {
    GT_PTR32(void) f_0;
} R7uObj_003a9da4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9da4_object, f_0) == 0x0, "R7uObj_003a9da4_object.f_0");
#endif

typedef struct R7uObj_003a9e4c_object {
    GT_PTR32(void) f_0;
} R7uObj_003a9e4c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9e4c_object, f_0) == 0x0, "R7uObj_003a9e4c_object.f_0");
#endif

typedef struct R7uObj_003a9e5c_object {
    GT_PTR32(void) f_0;
} R7uObj_003a9e5c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9e5c_object, f_0) == 0x0, "R7uObj_003a9e5c_object.f_0");
#endif

typedef struct R7uObj_003a9e7c_object {
    GT_PTR32(void) f_0;
} R7uObj_003a9e7c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9e7c_object, f_0) == 0x0, "R7uObj_003a9e7c_object.f_0");
#endif

typedef struct R7uObj_003a9e8c_object {
    GT_PTR32(void) f_0;
} R7uObj_003a9e8c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9e8c_object, f_0) == 0x0, "R7uObj_003a9e8c_object.f_0");
#endif

typedef struct R7uObj_003a9e9c_object {
    GT_PTR32(void) f_0;
} R7uObj_003a9e9c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9e9c_object, f_0) == 0x0, "R7uObj_003a9e9c_object.f_0");
#endif

typedef struct R7uObj_003a9eac_object {
    GT_PTR32(void) f_0;
} R7uObj_003a9eac_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9eac_object, f_0) == 0x0, "R7uObj_003a9eac_object.f_0");
#endif

typedef struct R7uObj_003a9f84_object2 {
    u32 f_0;
} R7uObj_003a9f84_object2;

_Static_assert(offsetof(R7uObj_003a9f84_object2, f_0) == 0x0, "R7uObj_003a9f84_object2.f_0");

typedef struct R7uObj_003a9f84_object3 {
    u32 f_0;
} R7uObj_003a9f84_object3;

_Static_assert(offsetof(R7uObj_003a9f84_object3, f_0) == 0x0, "R7uObj_003a9f84_object3.f_0");

typedef struct R7uObj_003a9fd8_object {
    GT_PTR32(void) f_0;
} R7uObj_003a9fd8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9fd8_object, f_0) == 0x0, "R7uObj_003a9fd8_object.f_0");
#endif

typedef struct R7uObj_003a9fe8_object {
    GT_PTR32(void) f_0;
} R7uObj_003a9fe8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9fe8_object, f_0) == 0x0, "R7uObj_003a9fe8_object.f_0");
#endif

typedef struct R7uObj_003a9ff8_object {
    GT_PTR32(void) f_0;
} R7uObj_003a9ff8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9ff8_object, f_0) == 0x0, "R7uObj_003a9ff8_object.f_0");
#endif

typedef struct R7uObj_003aa008_object {
    GT_PTR32(void) f_0;
} R7uObj_003aa008_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aa008_object, f_0) == 0x0, "R7uObj_003aa008_object.f_0");
#endif

typedef struct R7uObj_003aa018_object {
    GT_PTR32(void) f_0;
} R7uObj_003aa018_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aa018_object, f_0) == 0x0, "R7uObj_003aa018_object.f_0");
#endif

typedef struct R7uObj_003aa038_value {
    u8 pad_0[24];
    u32 f_18;
} R7uObj_003aa038_value;

_Static_assert(offsetof(R7uObj_003aa038_value, f_18) == 0x18, "R7uObj_003aa038_value.f_18");

typedef struct R7uObj_003aa040_value {
    u8 pad_0[616];
    u8 f_268;
} R7uObj_003aa040_value;

_Static_assert(offsetof(R7uObj_003aa040_value, f_268) == 0x268, "R7uObj_003aa040_value.f_268");

typedef struct R7uObj_003aa048_value {
    u8 pad_0[24];
    s32 f_18;
} R7uObj_003aa048_value;

_Static_assert(offsetof(R7uObj_003aa048_value, f_18) == 0x18, "R7uObj_003aa048_value.f_18");

typedef struct R7uObj_003aa088_object {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
    u32 f_1c;
} R7uObj_003aa088_object;

_Static_assert(offsetof(R7uObj_003aa088_object, f_0) == 0x0, "R7uObj_003aa088_object.f_0");
_Static_assert(offsetof(R7uObj_003aa088_object, f_4) == 0x4, "R7uObj_003aa088_object.f_4");
_Static_assert(offsetof(R7uObj_003aa088_object, f_8) == 0x8, "R7uObj_003aa088_object.f_8");
_Static_assert(offsetof(R7uObj_003aa088_object, f_c) == 0xc, "R7uObj_003aa088_object.f_c");
_Static_assert(offsetof(R7uObj_003aa088_object, f_10) == 0x10, "R7uObj_003aa088_object.f_10");
_Static_assert(offsetof(R7uObj_003aa088_object, f_14) == 0x14, "R7uObj_003aa088_object.f_14");
_Static_assert(offsetof(R7uObj_003aa088_object, f_18) == 0x18, "R7uObj_003aa088_object.f_18");
_Static_assert(offsetof(R7uObj_003aa088_object, f_1c) == 0x1c, "R7uObj_003aa088_object.f_1c");

typedef struct R7uObj_003aa0bc_object {
    GT_PTR32(void) f_0;
} R7uObj_003aa0bc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aa0bc_object, f_0) == 0x0, "R7uObj_003aa0bc_object.f_0");
#endif

typedef struct R7uObj_003aa100_object {
    GT_PTR32(void) f_0;
} R7uObj_003aa100_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aa100_object, f_0) == 0x0, "R7uObj_003aa100_object.f_0");
#endif

typedef struct R7uObj_003aa110_object {
    GT_PTR32(void) f_0;
} R7uObj_003aa110_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aa110_object, f_0) == 0x0, "R7uObj_003aa110_object.f_0");
#endif

typedef struct R7uObj_003aa1b8_object {
    GT_PTR32(void) f_0;
} R7uObj_003aa1b8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aa1b8_object, f_0) == 0x0, "R7uObj_003aa1b8_object.f_0");
#endif

typedef struct R7uObj_003aa1c8_object {
    GT_PTR32(void) f_0;
} R7uObj_003aa1c8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aa1c8_object, f_0) == 0x0, "R7uObj_003aa1c8_object.f_0");
#endif

typedef struct R7uObj_003aa1d8_object {
    GT_PTR32(void) f_0;
} R7uObj_003aa1d8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aa1d8_object, f_0) == 0x0, "R7uObj_003aa1d8_object.f_0");
#endif

typedef struct R7uObj_003aa4ec_object {
    GT_PTR32(void) f_0;
    u8 pad_4[16];
    GT_PTR32(void) f_14;
} R7uObj_003aa4ec_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aa4ec_object, f_0) == 0x0, "R7uObj_003aa4ec_object.f_0");
_Static_assert(offsetof(R7uObj_003aa4ec_object, f_14) == 0x14, "R7uObj_003aa4ec_object.f_14");
#endif

typedef struct R7uObj_003aa508_object {
    GT_PTR32(void) f_0;
    u8 pad_4[16];
    GT_PTR32(void) f_14;
} R7uObj_003aa508_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aa508_object, f_0) == 0x0, "R7uObj_003aa508_object.f_0");
_Static_assert(offsetof(R7uObj_003aa508_object, f_14) == 0x14, "R7uObj_003aa508_object.f_14");
#endif

typedef struct R7uObj_003aa524_object {
    GT_PTR32(void) f_0;
} R7uObj_003aa524_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aa524_object, f_0) == 0x0, "R7uObj_003aa524_object.f_0");
#endif

typedef struct R7uObj_003aa534_object {
    GT_PTR32(void) f_0;
} R7uObj_003aa534_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aa534_object, f_0) == 0x0, "R7uObj_003aa534_object.f_0");
#endif

typedef struct R7uObj_003aa554_object {
    GT_PTR32(void) f_0;
} R7uObj_003aa554_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aa554_object, f_0) == 0x0, "R7uObj_003aa554_object.f_0");
#endif

typedef struct R7uObj_003aa564_object {
    GT_PTR32(void) f_0;
} R7uObj_003aa564_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aa564_object, f_0) == 0x0, "R7uObj_003aa564_object.f_0");
#endif

typedef struct R7uObj_003aa574_object {
    GT_PTR32(void) f_0;
    u8 pad_4[8];
    GT_PTR32(void) f_c;
} R7uObj_003aa574_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aa574_object, f_0) == 0x0, "R7uObj_003aa574_object.f_0");
_Static_assert(offsetof(R7uObj_003aa574_object, f_c) == 0xc, "R7uObj_003aa574_object.f_c");
#endif

typedef struct R7uObj_003aa688_object {
    GT_PTR32(void) f_0;
    u8 pad_4[8];
    GT_PTR32(void) f_c;
} R7uObj_003aa688_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aa688_object, f_0) == 0x0, "R7uObj_003aa688_object.f_0");
_Static_assert(offsetof(R7uObj_003aa688_object, f_c) == 0xc, "R7uObj_003aa688_object.f_c");
#endif

typedef struct R7uObj_003aa7c8_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003aa7c8_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aa7c8_object2, f_0) == 0x0, "R7uObj_003aa7c8_object2.f_0");
#endif

typedef struct R7uObj_003aa7c8_object {
    float f_0;
    float f_4;
    float f_8;
} R7uObj_003aa7c8_object;

_Static_assert(offsetof(R7uObj_003aa7c8_object, f_0) == 0x0, "R7uObj_003aa7c8_object.f_0");
_Static_assert(offsetof(R7uObj_003aa7c8_object, f_4) == 0x4, "R7uObj_003aa7c8_object.f_4");
_Static_assert(offsetof(R7uObj_003aa7c8_object, f_8) == 0x8, "R7uObj_003aa7c8_object.f_8");

typedef struct R7uObj_003aa7c8_fval {
    float f_0;
    float f_4;
    float f_8;
} R7uObj_003aa7c8_fval;

_Static_assert(offsetof(R7uObj_003aa7c8_fval, f_0) == 0x0, "R7uObj_003aa7c8_fval.f_0");
_Static_assert(offsetof(R7uObj_003aa7c8_fval, f_4) == 0x4, "R7uObj_003aa7c8_fval.f_4");
_Static_assert(offsetof(R7uObj_003aa7c8_fval, f_8) == 0x8, "R7uObj_003aa7c8_fval.f_8");

typedef struct R7uObj_003aa804_object {
    GT_PTR32(void) f_0;
} R7uObj_003aa804_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aa804_object, f_0) == 0x0, "R7uObj_003aa804_object.f_0");
#endif

typedef struct R7uObj_003aa814_object {
    GT_PTR32(void) f_0;
} R7uObj_003aa814_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aa814_object, f_0) == 0x0, "R7uObj_003aa814_object.f_0");
#endif

typedef struct R7uObj_003aa8c0_object {
    GT_PTR32(void) f_0;
} R7uObj_003aa8c0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aa8c0_object, f_0) == 0x0, "R7uObj_003aa8c0_object.f_0");
#endif

typedef struct R7uObj_003aa8d0_object {
    GT_PTR32(void) f_0;
} R7uObj_003aa8d0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aa8d0_object, f_0) == 0x0, "R7uObj_003aa8d0_object.f_0");
#endif

typedef struct R7uObj_003aabac_object {
    GT_PTR32(void) f_0;
} R7uObj_003aabac_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aabac_object, f_0) == 0x0, "R7uObj_003aabac_object.f_0");
#endif

typedef struct R7uObj_003aabbc_object {
    GT_PTR32(void) f_0;
} R7uObj_003aabbc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aabbc_object, f_0) == 0x0, "R7uObj_003aabbc_object.f_0");
#endif

typedef struct R7uObj_003aac04_object {
    GT_PTR32(void) f_0;
} R7uObj_003aac04_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aac04_object, f_0) == 0x0, "R7uObj_003aac04_object.f_0");
#endif

typedef struct R7uObj_003aac14_object {
    GT_PTR32(void) f_0;
} R7uObj_003aac14_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aac14_object, f_0) == 0x0, "R7uObj_003aac14_object.f_0");
#endif

typedef struct R7uObj_003aac24_object {
    GT_PTR32(void) f_0;
} R7uObj_003aac24_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aac24_object, f_0) == 0x0, "R7uObj_003aac24_object.f_0");
#endif

typedef struct R7uObj_003aac34_object {
    GT_PTR32(void) f_0;
} R7uObj_003aac34_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aac34_object, f_0) == 0x0, "R7uObj_003aac34_object.f_0");
#endif

typedef struct R7uObj_003aad0c_value {
    u8 pad_0[12];
    u32 f_c;
    u32 f_10;
} R7uObj_003aad0c_value;

_Static_assert(offsetof(R7uObj_003aad0c_value, f_c) == 0xc, "R7uObj_003aad0c_value.f_c");
_Static_assert(offsetof(R7uObj_003aad0c_value, f_10) == 0x10, "R7uObj_003aad0c_value.f_10");

typedef struct R7uObj_003ab680_value2 {
    u8 pad_0[32];
    u32 f_20;
    GT_PTR32(void) f_24;
} R7uObj_003ab680_value2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ab680_value2, f_20) == 0x20, "R7uObj_003ab680_value2.f_20");
_Static_assert(offsetof(R7uObj_003ab680_value2, f_24) == 0x24, "R7uObj_003ab680_value2.f_24");
#endif

typedef struct R7uObj_003ab680_object {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003ab680_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ab680_object, f_0) == 0x0, "R7uObj_003ab680_object.f_0");
_Static_assert(offsetof(R7uObj_003ab680_object, f_4) == 0x4, "R7uObj_003ab680_object.f_4");
#endif

typedef struct R7uObj_003ab680_tmp4 {
    u8 pad_0[4];
    s32 f_4;
} R7uObj_003ab680_tmp4;

_Static_assert(offsetof(R7uObj_003ab680_tmp4, f_4) == 0x4, "R7uObj_003ab680_tmp4.f_4");

typedef struct R7uObj_003acac0_object {
    GT_PTR32(void) f_0;
} R7uObj_003acac0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003acac0_object, f_0) == 0x0, "R7uObj_003acac0_object.f_0");
#endif

typedef struct R7uObj_003acad0_object {
    GT_PTR32(void) f_0;
} R7uObj_003acad0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003acad0_object, f_0) == 0x0, "R7uObj_003acad0_object.f_0");
#endif

typedef struct R7uObj_003acae0_object {
    GT_PTR32(void) f_0;
} R7uObj_003acae0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003acae0_object, f_0) == 0x0, "R7uObj_003acae0_object.f_0");
#endif

typedef struct R7uObj_003acaf0_object {
    GT_PTR32(void) f_0;
} R7uObj_003acaf0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003acaf0_object, f_0) == 0x0, "R7uObj_003acaf0_object.f_0");
#endif

typedef struct R7uObj_003acb00_object {
    GT_PTR32(void) f_0;
} R7uObj_003acb00_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003acb00_object, f_0) == 0x0, "R7uObj_003acb00_object.f_0");
#endif

typedef struct R7uObj_003acb10_object {
    GT_PTR32(void) f_0;
} R7uObj_003acb10_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003acb10_object, f_0) == 0x0, "R7uObj_003acb10_object.f_0");
#endif

typedef struct R7uObj_003acb20_object {
    GT_PTR32(void) f_0;
} R7uObj_003acb20_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003acb20_object, f_0) == 0x0, "R7uObj_003acb20_object.f_0");
#endif

typedef struct R7uObj_003acb30_object {
    GT_PTR32(void) f_0;
} R7uObj_003acb30_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003acb30_object, f_0) == 0x0, "R7uObj_003acb30_object.f_0");
#endif

typedef struct R7uObj_003acb40_object {
    GT_PTR32(void) f_0;
} R7uObj_003acb40_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003acb40_object, f_0) == 0x0, "R7uObj_003acb40_object.f_0");
#endif

typedef struct R7uObj_003acb50_object {
    GT_PTR32(void) f_0;
} R7uObj_003acb50_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003acb50_object, f_0) == 0x0, "R7uObj_003acb50_object.f_0");
#endif

typedef struct R7uObj_003acb60_object {
    GT_PTR32(void) f_0;
} R7uObj_003acb60_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003acb60_object, f_0) == 0x0, "R7uObj_003acb60_object.f_0");
#endif

typedef struct R7uObj_003acb70_object {
    GT_PTR32(void) f_0;
} R7uObj_003acb70_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003acb70_object, f_0) == 0x0, "R7uObj_003acb70_object.f_0");
#endif

typedef struct R7uObj_003acb80_object {
    GT_PTR32(void) f_0;
} R7uObj_003acb80_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003acb80_object, f_0) == 0x0, "R7uObj_003acb80_object.f_0");
#endif

typedef struct R7uObj_003acb90_object {
    GT_PTR32(void) f_0;
} R7uObj_003acb90_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003acb90_object, f_0) == 0x0, "R7uObj_003acb90_object.f_0");
#endif

typedef struct R7uObj_003acba0_object {
    GT_PTR32(void) f_0;
} R7uObj_003acba0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003acba0_object, f_0) == 0x0, "R7uObj_003acba0_object.f_0");
#endif

typedef struct R7uObj_003acbb0_object {
    GT_PTR32(void) f_0;
} R7uObj_003acbb0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003acbb0_object, f_0) == 0x0, "R7uObj_003acbb0_object.f_0");
#endif

typedef struct R7uObj_003acbc0_object {
    GT_PTR32(void) f_0;
} R7uObj_003acbc0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003acbc0_object, f_0) == 0x0, "R7uObj_003acbc0_object.f_0");
#endif

typedef struct R7uObj_003acbd0_object {
    GT_PTR32(void) f_0;
} R7uObj_003acbd0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003acbd0_object, f_0) == 0x0, "R7uObj_003acbd0_object.f_0");
#endif

typedef struct R7uObj_003acc08_object {
    GT_PTR32(void) f_0;
} R7uObj_003acc08_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003acc08_object, f_0) == 0x0, "R7uObj_003acc08_object.f_0");
#endif

typedef struct R7uObj_003acc18_object {
    GT_PTR32(void) f_0;
} R7uObj_003acc18_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003acc18_object, f_0) == 0x0, "R7uObj_003acc18_object.f_0");
#endif

typedef struct R7uObj_003ad710_object {
    GT_PTR32(void) f_0;
} R7uObj_003ad710_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ad710_object, f_0) == 0x0, "R7uObj_003ad710_object.f_0");
#endif

typedef struct R7uObj_003ad720_object {
    GT_PTR32(void) f_0;
} R7uObj_003ad720_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ad720_object, f_0) == 0x0, "R7uObj_003ad720_object.f_0");
#endif

typedef struct R7uObj_003ad7ac_object {
    GT_PTR32(void) f_0;
} R7uObj_003ad7ac_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ad7ac_object, f_0) == 0x0, "R7uObj_003ad7ac_object.f_0");
#endif

typedef struct R7uObj_003ad7bc_object {
    GT_PTR32(void) f_0;
} R7uObj_003ad7bc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ad7bc_object, f_0) == 0x0, "R7uObj_003ad7bc_object.f_0");
#endif

typedef struct R7uObj_003b4068_object {
    GT_PTR32(void) f_0;
} R7uObj_003b4068_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b4068_object, f_0) == 0x0, "R7uObj_003b4068_object.f_0");
#endif

typedef struct R7uObj_003b4080_object {
    GT_PTR32(void) f_0;
} R7uObj_003b4080_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b4080_object, f_0) == 0x0, "R7uObj_003b4080_object.f_0");
#endif

typedef struct R7uObj_003b40a8_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R7uObj_003b40a8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b40a8_object, f_0) == 0x0, "R7uObj_003b40a8_object.f_0");
_Static_assert(offsetof(R7uObj_003b40a8_object, f_4) == 0x4, "R7uObj_003b40a8_object.f_4");
_Static_assert(offsetof(R7uObj_003b40a8_object, f_8) == 0x8, "R7uObj_003b40a8_object.f_8");
_Static_assert(offsetof(R7uObj_003b40a8_object, f_c) == 0xc, "R7uObj_003b40a8_object.f_c");
#endif


typedef struct R7uObj_003b4124_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R7uObj_003b4124_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b4124_object, f_0) == 0x0, "R7uObj_003b4124_object.f_0");
_Static_assert(offsetof(R7uObj_003b4124_object, f_4) == 0x4, "R7uObj_003b4124_object.f_4");
_Static_assert(offsetof(R7uObj_003b4124_object, f_8) == 0x8, "R7uObj_003b4124_object.f_8");
_Static_assert(offsetof(R7uObj_003b4124_object, f_c) == 0xc, "R7uObj_003b4124_object.f_c");
#endif

typedef struct R7uObj_003b4158_object {
    GT_PTR32(void) f_0;
} R7uObj_003b4158_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b4158_object, f_0) == 0x0, "R7uObj_003b4158_object.f_0");
#endif

typedef struct R7uObj_003b4168_object {
    GT_PTR32(void) f_0;
} R7uObj_003b4168_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b4168_object, f_0) == 0x0, "R7uObj_003b4168_object.f_0");
#endif

typedef struct R7uObj_003b41f8_object {
    GT_PTR32(void) f_0;
} R7uObj_003b41f8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b41f8_object, f_0) == 0x0, "R7uObj_003b41f8_object.f_0");
#endif

typedef struct R7uObj_003b4208_object {
    GT_PTR32(void) f_0;
} R7uObj_003b4208_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b4208_object, f_0) == 0x0, "R7uObj_003b4208_object.f_0");
#endif

typedef struct R7uObj_003b4218_object {
    GT_PTR32(void) f_0;
} R7uObj_003b4218_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b4218_object, f_0) == 0x0, "R7uObj_003b4218_object.f_0");
#endif

typedef struct R7uObj_003b4228_object {
    GT_PTR32(void) f_0;
} R7uObj_003b4228_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b4228_object, f_0) == 0x0, "R7uObj_003b4228_object.f_0");
#endif

typedef struct R7uObj_003b4238_object {
    GT_PTR32(void) f_0;
} R7uObj_003b4238_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b4238_object, f_0) == 0x0, "R7uObj_003b4238_object.f_0");
#endif

typedef struct R7uObj_003b4270_object {
    GT_PTR32(void) f_0;
} R7uObj_003b4270_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b4270_object, f_0) == 0x0, "R7uObj_003b4270_object.f_0");
#endif

typedef struct R7uObj_003b42ac_object {
    GT_PTR32(void) f_0;
} R7uObj_003b42ac_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b42ac_object, f_0) == 0x0, "R7uObj_003b42ac_object.f_0");
#endif

typedef struct R7uObj_003b42f0_object {
    GT_PTR32(void) f_0;
} R7uObj_003b42f0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b42f0_object, f_0) == 0x0, "R7uObj_003b42f0_object.f_0");
#endif

typedef struct R7uObj_003b4354_object {
    GT_PTR32(void) f_0;
} R7uObj_003b4354_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b4354_object, f_0) == 0x0, "R7uObj_003b4354_object.f_0");
#endif

typedef struct R7uObj_003b4364_object {
    GT_PTR32(void) f_0;
} R7uObj_003b4364_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b4364_object, f_0) == 0x0, "R7uObj_003b4364_object.f_0");
#endif

typedef struct R7uObj_003b43a8_object {
    GT_PTR32(void) f_0;
} R7uObj_003b43a8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b43a8_object, f_0) == 0x0, "R7uObj_003b43a8_object.f_0");
#endif

typedef struct R7uObj_003b43d8_object {
    GT_PTR32(void) f_0;
} R7uObj_003b43d8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b43d8_object, f_0) == 0x0, "R7uObj_003b43d8_object.f_0");
#endif

typedef struct R7uObj_003b4414_object {
    GT_PTR32(void) f_0;
} R7uObj_003b4414_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b4414_object, f_0) == 0x0, "R7uObj_003b4414_object.f_0");
#endif

typedef struct R7uObj_003b4458_object {
    GT_PTR32(void) f_0;
} R7uObj_003b4458_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b4458_object, f_0) == 0x0, "R7uObj_003b4458_object.f_0");
#endif

typedef struct R7uObj_003b4468_object {
    GT_PTR32(void) f_0;
} R7uObj_003b4468_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b4468_object, f_0) == 0x0, "R7uObj_003b4468_object.f_0");
#endif

typedef struct R7uObj_003b4480_object {
    GT_PTR32(void) f_0;
} R7uObj_003b4480_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b4480_object, f_0) == 0x0, "R7uObj_003b4480_object.f_0");
#endif

typedef struct R7uObj_003b4490_object {
    GT_PTR32(void) f_0;
} R7uObj_003b4490_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b4490_object, f_0) == 0x0, "R7uObj_003b4490_object.f_0");
#endif

typedef struct R7uObj_003b44a0_object {
    GT_PTR32(void) f_0;
} R7uObj_003b44a0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b44a0_object, f_0) == 0x0, "R7uObj_003b44a0_object.f_0");
#endif

typedef struct R7uObj_003b44b0_object {
    GT_PTR32(void) f_0;
} R7uObj_003b44b0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b44b0_object, f_0) == 0x0, "R7uObj_003b44b0_object.f_0");
#endif

typedef struct R7uObj_003b44c0_object {
    GT_PTR32(void) f_0;
} R7uObj_003b44c0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b44c0_object, f_0) == 0x0, "R7uObj_003b44c0_object.f_0");
#endif

typedef struct R7uObj_003b44d0_object {
    GT_PTR32(void) f_0;
} R7uObj_003b44d0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b44d0_object, f_0) == 0x0, "R7uObj_003b44d0_object.f_0");
#endif

typedef struct R7uObj_003b44e0_object {
    GT_PTR32(void) f_0;
} R7uObj_003b44e0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b44e0_object, f_0) == 0x0, "R7uObj_003b44e0_object.f_0");
#endif

typedef struct R7uObj_003b44f0_object {
    GT_PTR32(void) f_0;
} R7uObj_003b44f0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b44f0_object, f_0) == 0x0, "R7uObj_003b44f0_object.f_0");
#endif

typedef struct R7uObj_003b4580_object {
    GT_PTR32(void) f_0;
} R7uObj_003b4580_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b4580_object, f_0) == 0x0, "R7uObj_003b4580_object.f_0");
#endif

typedef struct R7uObj_003b4590_object {
    GT_PTR32(void) f_0;
} R7uObj_003b4590_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b4590_object, f_0) == 0x0, "R7uObj_003b4590_object.f_0");
#endif

typedef struct R7uObj_003b45a0_object {
    GT_PTR32(void) f_0;
} R7uObj_003b45a0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b45a0_object, f_0) == 0x0, "R7uObj_003b45a0_object.f_0");
#endif

typedef struct R7uObj_003b45b0_object {
    GT_PTR32(void) f_0;
} R7uObj_003b45b0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b45b0_object, f_0) == 0x0, "R7uObj_003b45b0_object.f_0");
#endif

typedef struct R7uObj_003b45c0_object {
    GT_PTR32(void) f_0;
} R7uObj_003b45c0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b45c0_object, f_0) == 0x0, "R7uObj_003b45c0_object.f_0");
#endif

typedef struct R7uObj_003b45d0_object {
    GT_PTR32(void) f_0;
} R7uObj_003b45d0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b45d0_object, f_0) == 0x0, "R7uObj_003b45d0_object.f_0");
#endif

typedef struct R7uObj_003b469c_object {
    GT_PTR32(void) f_0;
} R7uObj_003b469c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b469c_object, f_0) == 0x0, "R7uObj_003b469c_object.f_0");
#endif

typedef struct R7uObj_003b46ac_object {
    GT_PTR32(void) f_0;
} R7uObj_003b46ac_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b46ac_object, f_0) == 0x0, "R7uObj_003b46ac_object.f_0");
#endif

typedef struct R7uObj_003b46c4_object {
    GT_PTR32(void) f_0;
} R7uObj_003b46c4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b46c4_object, f_0) == 0x0, "R7uObj_003b46c4_object.f_0");
#endif

typedef struct R7uObj_003b46d4_object {
    GT_PTR32(void) f_0;
} R7uObj_003b46d4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b46d4_object, f_0) == 0x0, "R7uObj_003b46d4_object.f_0");
#endif

typedef struct R7uObj_003b46e4_object {
    GT_PTR32(void) f_0;
} R7uObj_003b46e4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b46e4_object, f_0) == 0x0, "R7uObj_003b46e4_object.f_0");
#endif

typedef struct R7uObj_003b4730_object {
    GT_PTR32(void) f_0;
} R7uObj_003b4730_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b4730_object, f_0) == 0x0, "R7uObj_003b4730_object.f_0");
#endif

typedef struct R7uObj_003b4740_object {
    GT_PTR32(void) f_0;
} R7uObj_003b4740_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b4740_object, f_0) == 0x0, "R7uObj_003b4740_object.f_0");
#endif

typedef struct R7uObj_003b4bc4_object {
    GT_PTR32(void) f_0;
} R7uObj_003b4bc4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b4bc4_object, f_0) == 0x0, "R7uObj_003b4bc4_object.f_0");
#endif

typedef struct R7uObj_003b4bd4_object {
    GT_PTR32(void) f_0;
} R7uObj_003b4bd4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b4bd4_object, f_0) == 0x0, "R7uObj_003b4bd4_object.f_0");
#endif

typedef struct R7uObj_003b4c5c_object2 {
    s32 f_0;
    s32 f_4;
    s32 f_8;
    s32 f_c;
} R7uObj_003b4c5c_object2;

_Static_assert(offsetof(R7uObj_003b4c5c_object2, f_0) == 0x0, "R7uObj_003b4c5c_object2.f_0");
_Static_assert(offsetof(R7uObj_003b4c5c_object2, f_4) == 0x4, "R7uObj_003b4c5c_object2.f_4");
_Static_assert(offsetof(R7uObj_003b4c5c_object2, f_8) == 0x8, "R7uObj_003b4c5c_object2.f_8");
_Static_assert(offsetof(R7uObj_003b4c5c_object2, f_c) == 0xc, "R7uObj_003b4c5c_object2.f_c");

typedef struct R7uObj_003b4cdc_object {
    GT_PTR32(void) f_0;
} R7uObj_003b4cdc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b4cdc_object, f_0) == 0x0, "R7uObj_003b4cdc_object.f_0");
#endif

typedef struct R7uObj_003b4cec_object {
    GT_PTR32(void) f_0;
} R7uObj_003b4cec_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b4cec_object, f_0) == 0x0, "R7uObj_003b4cec_object.f_0");
#endif

typedef struct R7uObj_003b4d54_object {
    u32 f_0;
    u32 f_4;
} R7uObj_003b4d54_object;

_Static_assert(offsetof(R7uObj_003b4d54_object, f_0) == 0x0, "R7uObj_003b4d54_object.f_0");
_Static_assert(offsetof(R7uObj_003b4d54_object, f_4) == 0x4, "R7uObj_003b4d54_object.f_4");

typedef struct R7uObj_003b4e8c_object {
    GT_PTR32(void) f_0;
} R7uObj_003b4e8c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b4e8c_object, f_0) == 0x0, "R7uObj_003b4e8c_object.f_0");
#endif

typedef struct R7uObj_003b4e9c_object {
    GT_PTR32(void) f_0;
} R7uObj_003b4e9c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b4e9c_object, f_0) == 0x0, "R7uObj_003b4e9c_object.f_0");
#endif

typedef struct R7uObj_003b4ef4_object {
    GT_PTR32(void) f_0;
} R7uObj_003b4ef4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b4ef4_object, f_0) == 0x0, "R7uObj_003b4ef4_object.f_0");
#endif

typedef struct R7uObj_003b4f04_object {
    GT_PTR32(void) f_0;
} R7uObj_003b4f04_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b4f04_object, f_0) == 0x0, "R7uObj_003b4f04_object.f_0");
#endif

typedef struct R7uObj_003b5064_value {
    u8 pad_0[1028];
    s32 f_404;
} R7uObj_003b5064_value;

_Static_assert(offsetof(R7uObj_003b5064_value, f_404) == 0x404, "R7uObj_003b5064_value.f_404");

typedef struct R7uObj_003b50f0_object {
    GT_PTR32(void) f_0;
} R7uObj_003b50f0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b50f0_object, f_0) == 0x0, "R7uObj_003b50f0_object.f_0");
#endif

typedef struct R7uObj_003b5100_object {
    GT_PTR32(void) f_0;
} R7uObj_003b5100_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b5100_object, f_0) == 0x0, "R7uObj_003b5100_object.f_0");
#endif

typedef struct R7uObj_003b5110_object {
    GT_PTR32(void) f_0;
} R7uObj_003b5110_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b5110_object, f_0) == 0x0, "R7uObj_003b5110_object.f_0");
#endif

typedef struct R7uObj_003b5120_object {
    GT_PTR32(void) f_0;
} R7uObj_003b5120_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b5120_object, f_0) == 0x0, "R7uObj_003b5120_object.f_0");
#endif

typedef struct R7uObj_003b520c_object {
    GT_PTR32(void) f_0;
} R7uObj_003b520c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b520c_object, f_0) == 0x0, "R7uObj_003b520c_object.f_0");
#endif

typedef struct R7uObj_003b521c_object {
    GT_PTR32(void) f_0;
} R7uObj_003b521c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b521c_object, f_0) == 0x0, "R7uObj_003b521c_object.f_0");
#endif

typedef struct R7uObj_003b5354_object {
    GT_PTR32(void) f_0;
} R7uObj_003b5354_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b5354_object, f_0) == 0x0, "R7uObj_003b5354_object.f_0");
#endif

typedef struct R7uObj_003b5364_object {
    GT_PTR32(void) f_0;
} R7uObj_003b5364_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b5364_object, f_0) == 0x0, "R7uObj_003b5364_object.f_0");
#endif

typedef struct R7uObj_003b53f4_value {
    u8 pad_0[16];
    u32 f_10;
} R7uObj_003b53f4_value;

_Static_assert(offsetof(R7uObj_003b53f4_value, f_10) == 0x10, "R7uObj_003b53f4_value.f_10");

typedef struct R7uObj_003b53fc_value {
    u8 pad_0[16];
    u32 f_10;
} R7uObj_003b53fc_value;

_Static_assert(offsetof(R7uObj_003b53fc_value, f_10) == 0x10, "R7uObj_003b53fc_value.f_10");

typedef struct R7uObj_003b540c_value2 {
    u8 pad_0[4];
    s32 f_4;
} R7uObj_003b540c_value2;

_Static_assert(offsetof(R7uObj_003b540c_value2, f_4) == 0x4, "R7uObj_003b540c_value2.f_4");

typedef struct R7uObj_003b541c_value2 {
    u8 pad_0[4];
    s32 f_4;
} R7uObj_003b541c_value2;

_Static_assert(offsetof(R7uObj_003b541c_value2, f_4) == 0x4, "R7uObj_003b541c_value2.f_4");

typedef struct R7uObj_003b5444_object2 {
    u32 f_0;
} R7uObj_003b5444_object2;

_Static_assert(offsetof(R7uObj_003b5444_object2, f_0) == 0x0, "R7uObj_003b5444_object2.f_0");

typedef struct R7uObj_003b5444_object3 {
    u32 f_0;
} R7uObj_003b5444_object3;

_Static_assert(offsetof(R7uObj_003b5444_object3, f_0) == 0x0, "R7uObj_003b5444_object3.f_0");

typedef struct R7uObj_003b5450_value2 {
    u8 pad_0[16];
    s32 f_10;
} R7uObj_003b5450_value2;

_Static_assert(offsetof(R7uObj_003b5450_value2, f_10) == 0x10, "R7uObj_003b5450_value2.f_10");

typedef struct R7uObj_003b5460_value2 {
    u8 pad_0[16];
    s32 f_10;
} R7uObj_003b5460_value2;

_Static_assert(offsetof(R7uObj_003b5460_value2, f_10) == 0x10, "R7uObj_003b5460_value2.f_10");

typedef struct R7uObj_003b5488_object3 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003b5488_object3;

_Static_assert(offsetof(R7uObj_003b5488_object3, f_0) == 0x0, "R7uObj_003b5488_object3.f_0");
_Static_assert(offsetof(R7uObj_003b5488_object3, f_4) == 0x4, "R7uObj_003b5488_object3.f_4");
_Static_assert(offsetof(R7uObj_003b5488_object3, f_8) == 0x8, "R7uObj_003b5488_object3.f_8");
_Static_assert(offsetof(R7uObj_003b5488_object3, f_c) == 0xc, "R7uObj_003b5488_object3.f_c");

typedef struct R7uObj_003b5488_object2 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003b5488_object2;

_Static_assert(offsetof(R7uObj_003b5488_object2, f_0) == 0x0, "R7uObj_003b5488_object2.f_0");
_Static_assert(offsetof(R7uObj_003b5488_object2, f_4) == 0x4, "R7uObj_003b5488_object2.f_4");
_Static_assert(offsetof(R7uObj_003b5488_object2, f_8) == 0x8, "R7uObj_003b5488_object2.f_8");
_Static_assert(offsetof(R7uObj_003b5488_object2, f_c) == 0xc, "R7uObj_003b5488_object2.f_c");

typedef struct R7uObj_003b55ac_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_003b55ac_value2;

_Static_assert(offsetof(R7uObj_003b55ac_value2, f_c) == 0xc, "R7uObj_003b55ac_value2.f_c");

typedef struct R7uObj_003b55ac_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003b55ac_object;

_Static_assert(offsetof(R7uObj_003b55ac_object, f_0) == 0x0, "R7uObj_003b55ac_object.f_0");
_Static_assert(offsetof(R7uObj_003b55ac_object, f_4) == 0x4, "R7uObj_003b55ac_object.f_4");
_Static_assert(offsetof(R7uObj_003b55ac_object, f_8) == 0x8, "R7uObj_003b55ac_object.f_8");

typedef struct R7uObj_003b55ec_object {
    GT_PTR32(void) f_0;
} R7uObj_003b55ec_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b55ec_object, f_0) == 0x0, "R7uObj_003b55ec_object.f_0");
#endif

typedef struct R7uObj_003b55fc_object {
    GT_PTR32(void) f_0;
} R7uObj_003b55fc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b55fc_object, f_0) == 0x0, "R7uObj_003b55fc_object.f_0");
#endif

typedef struct R7uObj_003b560c_object {
    GT_PTR32(void) f_0;
} R7uObj_003b560c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b560c_object, f_0) == 0x0, "R7uObj_003b560c_object.f_0");
#endif

typedef struct R7uObj_003b561c_object {
    GT_PTR32(void) f_0;
} R7uObj_003b561c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b561c_object, f_0) == 0x0, "R7uObj_003b561c_object.f_0");
#endif

typedef struct R7uObj_003b562c_object {
    GT_PTR32(void) f_0;
} R7uObj_003b562c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b562c_object, f_0) == 0x0, "R7uObj_003b562c_object.f_0");
#endif

typedef struct R7uObj_003b563c_object {
    GT_PTR32(void) f_0;
} R7uObj_003b563c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b563c_object, f_0) == 0x0, "R7uObj_003b563c_object.f_0");
#endif

typedef struct R7uObj_003b5718_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003b5718_object;

_Static_assert(offsetof(R7uObj_003b5718_object, f_0) == 0x0, "R7uObj_003b5718_object.f_0");
_Static_assert(offsetof(R7uObj_003b5718_object, f_4) == 0x4, "R7uObj_003b5718_object.f_4");
_Static_assert(offsetof(R7uObj_003b5718_object, f_8) == 0x8, "R7uObj_003b5718_object.f_8");

typedef struct R7uObj_003b576c_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003b576c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b576c_object, f_0) == 0x0, "R7uObj_003b576c_object.f_0");
_Static_assert(offsetof(R7uObj_003b576c_object, f_4) == 0x4, "R7uObj_003b576c_object.f_4");
_Static_assert(offsetof(R7uObj_003b576c_object, f_8) == 0x8, "R7uObj_003b576c_object.f_8");
_Static_assert(offsetof(R7uObj_003b576c_object, f_c) == 0xc, "R7uObj_003b576c_object.f_c");
#endif

typedef struct R7uObj_003b57b0_tmp {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    u8 pad_c[32];
    u32 f_2c;
    u32 f_30;
} R7uObj_003b57b0_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b57b0_tmp, f_8) == 0x8, "R7uObj_003b57b0_tmp.f_8");
_Static_assert(offsetof(R7uObj_003b57b0_tmp, f_2c) == 0x2c, "R7uObj_003b57b0_tmp.f_2c");
_Static_assert(offsetof(R7uObj_003b57b0_tmp, f_30) == 0x30, "R7uObj_003b57b0_tmp.f_30");
#endif

typedef struct R7uObj_003b5840_object {
    GT_PTR32(void) f_0;
} R7uObj_003b5840_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b5840_object, f_0) == 0x0, "R7uObj_003b5840_object.f_0");
#endif

typedef struct R7uObj_003b5850_object {
    GT_PTR32(void) f_0;
} R7uObj_003b5850_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b5850_object, f_0) == 0x0, "R7uObj_003b5850_object.f_0");
#endif

typedef struct R7uObj_003b592c_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003b592c_object;

_Static_assert(offsetof(R7uObj_003b592c_object, f_0) == 0x0, "R7uObj_003b592c_object.f_0");
_Static_assert(offsetof(R7uObj_003b592c_object, f_4) == 0x4, "R7uObj_003b592c_object.f_4");
_Static_assert(offsetof(R7uObj_003b592c_object, f_8) == 0x8, "R7uObj_003b592c_object.f_8");

typedef struct R7uObj_003b5980_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003b5980_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b5980_object, f_0) == 0x0, "R7uObj_003b5980_object.f_0");
_Static_assert(offsetof(R7uObj_003b5980_object, f_4) == 0x4, "R7uObj_003b5980_object.f_4");
_Static_assert(offsetof(R7uObj_003b5980_object, f_8) == 0x8, "R7uObj_003b5980_object.f_8");
_Static_assert(offsetof(R7uObj_003b5980_object, f_c) == 0xc, "R7uObj_003b5980_object.f_c");
#endif

typedef struct R7uObj_003b59c4_tmp {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    u8 pad_c[32];
    u32 f_2c;
    u32 f_30;
} R7uObj_003b59c4_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b59c4_tmp, f_8) == 0x8, "R7uObj_003b59c4_tmp.f_8");
_Static_assert(offsetof(R7uObj_003b59c4_tmp, f_2c) == 0x2c, "R7uObj_003b59c4_tmp.f_2c");
_Static_assert(offsetof(R7uObj_003b59c4_tmp, f_30) == 0x30, "R7uObj_003b59c4_tmp.f_30");
#endif

typedef struct R7uObj_003b5ae4_object {
    GT_PTR32(void) f_0;
} R7uObj_003b5ae4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b5ae4_object, f_0) == 0x0, "R7uObj_003b5ae4_object.f_0");
#endif

typedef struct R7uObj_003b5af4_object {
    GT_PTR32(void) f_0;
} R7uObj_003b5af4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b5af4_object, f_0) == 0x0, "R7uObj_003b5af4_object.f_0");
#endif

typedef struct R7uObj_003b5b90_object {
    GT_PTR32(void) f_0;
} R7uObj_003b5b90_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b5b90_object, f_0) == 0x0, "R7uObj_003b5b90_object.f_0");
#endif

typedef struct R7uObj_003b5ba0_object {
    GT_PTR32(void) f_0;
} R7uObj_003b5ba0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b5ba0_object, f_0) == 0x0, "R7uObj_003b5ba0_object.f_0");
#endif

typedef struct R7uObj_003b5d24_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003b5d24_object;

_Static_assert(offsetof(R7uObj_003b5d24_object, f_0) == 0x0, "R7uObj_003b5d24_object.f_0");
_Static_assert(offsetof(R7uObj_003b5d24_object, f_4) == 0x4, "R7uObj_003b5d24_object.f_4");
_Static_assert(offsetof(R7uObj_003b5d24_object, f_8) == 0x8, "R7uObj_003b5d24_object.f_8");

typedef struct R7uObj_003b5f4c_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003b5f4c_object;

_Static_assert(offsetof(R7uObj_003b5f4c_object, f_0) == 0x0, "R7uObj_003b5f4c_object.f_0");
_Static_assert(offsetof(R7uObj_003b5f4c_object, f_4) == 0x4, "R7uObj_003b5f4c_object.f_4");
_Static_assert(offsetof(R7uObj_003b5f4c_object, f_8) == 0x8, "R7uObj_003b5f4c_object.f_8");

typedef struct R7uObj_003b6074_object {
    GT_PTR32(void) f_0;
} R7uObj_003b6074_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b6074_object, f_0) == 0x0, "R7uObj_003b6074_object.f_0");
#endif

typedef struct R7uObj_003b6084_object {
    GT_PTR32(void) f_0;
} R7uObj_003b6084_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b6084_object, f_0) == 0x0, "R7uObj_003b6084_object.f_0");
#endif

typedef struct R7uObj_003b6134_tmp {
    u8 pad_0[16];
    u32 f_10;
} R7uObj_003b6134_tmp;

_Static_assert(offsetof(R7uObj_003b6134_tmp, f_10) == 0x10, "R7uObj_003b6134_tmp.f_10");

typedef struct R7uObj_003b6134_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003b6134_object;

_Static_assert(offsetof(R7uObj_003b6134_object, f_0) == 0x0, "R7uObj_003b6134_object.f_0");
_Static_assert(offsetof(R7uObj_003b6134_object, f_4) == 0x4, "R7uObj_003b6134_object.f_4");
_Static_assert(offsetof(R7uObj_003b6134_object, f_8) == 0x8, "R7uObj_003b6134_object.f_8");

typedef struct R7uObj_003b619c_object {
    GT_PTR32(void) f_0;
} R7uObj_003b619c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b619c_object, f_0) == 0x0, "R7uObj_003b619c_object.f_0");
#endif

typedef struct R7uObj_003b61ac_object {
    GT_PTR32(void) f_0;
} R7uObj_003b61ac_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b61ac_object, f_0) == 0x0, "R7uObj_003b61ac_object.f_0");
#endif

typedef struct R7uObj_003b61bc_object {
    GT_PTR32(void) f_0;
} R7uObj_003b61bc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b61bc_object, f_0) == 0x0, "R7uObj_003b61bc_object.f_0");
#endif

typedef struct R7uObj_003b61cc_object {
    GT_PTR32(void) f_0;
} R7uObj_003b61cc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b61cc_object, f_0) == 0x0, "R7uObj_003b61cc_object.f_0");
#endif

typedef struct R7uObj_003b6268_tmp {
    u8 pad_0[4];
    u32 f_4;
} R7uObj_003b6268_tmp;

_Static_assert(offsetof(R7uObj_003b6268_tmp, f_4) == 0x4, "R7uObj_003b6268_tmp.f_4");

typedef struct R7uObj_003b6268_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003b6268_object;

_Static_assert(offsetof(R7uObj_003b6268_object, f_0) == 0x0, "R7uObj_003b6268_object.f_0");
_Static_assert(offsetof(R7uObj_003b6268_object, f_4) == 0x4, "R7uObj_003b6268_object.f_4");
_Static_assert(offsetof(R7uObj_003b6268_object, f_8) == 0x8, "R7uObj_003b6268_object.f_8");

typedef struct R7uObj_003b62d0_object {
    GT_PTR32(void) f_0;
} R7uObj_003b62d0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b62d0_object, f_0) == 0x0, "R7uObj_003b62d0_object.f_0");
#endif

typedef struct R7uObj_003b62e0_object {
    GT_PTR32(void) f_0;
} R7uObj_003b62e0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b62e0_object, f_0) == 0x0, "R7uObj_003b62e0_object.f_0");
#endif

typedef struct R7uObj_003b62f0_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_003b62f0_value2;

_Static_assert(offsetof(R7uObj_003b62f0_value2, f_c) == 0xc, "R7uObj_003b62f0_value2.f_c");

typedef struct R7uObj_003b62f0_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003b62f0_object;

_Static_assert(offsetof(R7uObj_003b62f0_object, f_0) == 0x0, "R7uObj_003b62f0_object.f_0");
_Static_assert(offsetof(R7uObj_003b62f0_object, f_4) == 0x4, "R7uObj_003b62f0_object.f_4");
_Static_assert(offsetof(R7uObj_003b62f0_object, f_8) == 0x8, "R7uObj_003b62f0_object.f_8");

typedef struct R7uObj_003b6338_object {
    GT_PTR32(void) f_0;
} R7uObj_003b6338_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b6338_object, f_0) == 0x0, "R7uObj_003b6338_object.f_0");
#endif

typedef struct R7uObj_003b6348_object {
    GT_PTR32(void) f_0;
} R7uObj_003b6348_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b6348_object, f_0) == 0x0, "R7uObj_003b6348_object.f_0");
#endif

typedef struct R7uObj_003b6358_object {
    GT_PTR32(void) f_0;
} R7uObj_003b6358_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b6358_object, f_0) == 0x0, "R7uObj_003b6358_object.f_0");
#endif

typedef struct R7uObj_003b6368_object {
    GT_PTR32(void) f_0;
} R7uObj_003b6368_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b6368_object, f_0) == 0x0, "R7uObj_003b6368_object.f_0");
#endif

typedef struct R7uObj_003b6378_object {
    GT_PTR32(void) f_0;
} R7uObj_003b6378_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b6378_object, f_0) == 0x0, "R7uObj_003b6378_object.f_0");
#endif

typedef struct R7uObj_003b6400_object {
    GT_PTR32(void) f_0;
} R7uObj_003b6400_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b6400_object, f_0) == 0x0, "R7uObj_003b6400_object.f_0");
#endif

typedef struct R7uObj_003b6410_object {
    GT_PTR32(void) f_0;
} R7uObj_003b6410_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b6410_object, f_0) == 0x0, "R7uObj_003b6410_object.f_0");
#endif

typedef struct R7uObj_003b6420_object {
    GT_PTR32(void) f_0;
} R7uObj_003b6420_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b6420_object, f_0) == 0x0, "R7uObj_003b6420_object.f_0");
#endif

typedef struct R7uObj_003b6430_object2 {
    GT_PTR32(void) f_0;
    u8 pad_4[1028];
    GT_PTR32(void) f_408;
    u8 pad_40c[1028];
    GT_PTR32(void) f_810;
} R7uObj_003b6430_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b6430_object2, f_0) == 0x0, "R7uObj_003b6430_object2.f_0");
_Static_assert(offsetof(R7uObj_003b6430_object2, f_408) == 0x408, "R7uObj_003b6430_object2.f_408");
_Static_assert(offsetof(R7uObj_003b6430_object2, f_810) == 0x810, "R7uObj_003b6430_object2.f_810");
#endif

typedef struct R7uObj_003b6460_object {
    GT_PTR32(void) f_0;
} R7uObj_003b6460_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b6460_object, f_0) == 0x0, "R7uObj_003b6460_object.f_0");
#endif

typedef struct R7uObj_003b6470_object {
    GT_PTR32(void) f_0;
} R7uObj_003b6470_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b6470_object, f_0) == 0x0, "R7uObj_003b6470_object.f_0");
#endif

typedef struct R7uObj_003b6498_object {
    GT_PTR32(void) f_0;
} R7uObj_003b6498_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b6498_object, f_0) == 0x0, "R7uObj_003b6498_object.f_0");
#endif

typedef struct R7uObj_003b64a8_object {
    GT_PTR32(void) f_0;
} R7uObj_003b64a8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b64a8_object, f_0) == 0x0, "R7uObj_003b64a8_object.f_0");
#endif

typedef struct R7uObj_003b6518_object {
    GT_PTR32(void) f_0;
} R7uObj_003b6518_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b6518_object, f_0) == 0x0, "R7uObj_003b6518_object.f_0");
#endif

typedef struct R7uObj_003b6528_object {
    GT_PTR32(void) f_0;
} R7uObj_003b6528_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b6528_object, f_0) == 0x0, "R7uObj_003b6528_object.f_0");
#endif

typedef struct R7uObj_003b654c_value {
    u8 pad_0[4];
    u32 f_4;
} R7uObj_003b654c_value;

_Static_assert(offsetof(R7uObj_003b654c_value, f_4) == 0x4, "R7uObj_003b654c_value.f_4");

typedef struct R7uObj_003b655c_value {
    u8 pad_0[4];
    u32 f_4;
    u8 pad_8[8];
    u8 f_10;
} R7uObj_003b655c_value;

_Static_assert(offsetof(R7uObj_003b655c_value, f_4) == 0x4, "R7uObj_003b655c_value.f_4");
_Static_assert(offsetof(R7uObj_003b655c_value, f_10) == 0x10, "R7uObj_003b655c_value.f_10");

typedef struct R7uObj_003b65b0_object {
    GT_PTR32(void) f_0;
} R7uObj_003b65b0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b65b0_object, f_0) == 0x0, "R7uObj_003b65b0_object.f_0");
#endif

typedef struct R7uObj_003b65c0_object {
    GT_PTR32(void) f_0;
} R7uObj_003b65c0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b65c0_object, f_0) == 0x0, "R7uObj_003b65c0_object.f_0");
#endif

typedef struct R7uObj_003b65d0_object {
    GT_PTR32(void) f_0;
} R7uObj_003b65d0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b65d0_object, f_0) == 0x0, "R7uObj_003b65d0_object.f_0");
#endif

typedef struct R7uObj_003b65e0_object {
    GT_PTR32(void) f_0;
} R7uObj_003b65e0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b65e0_object, f_0) == 0x0, "R7uObj_003b65e0_object.f_0");
#endif

typedef struct R7uObj_003b6fc8_object {
    GT_PTR32(void) f_0;
} R7uObj_003b6fc8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b6fc8_object, f_0) == 0x0, "R7uObj_003b6fc8_object.f_0");
#endif

typedef struct R7uObj_003b6fd8_object {
    GT_PTR32(void) f_0;
} R7uObj_003b6fd8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b6fd8_object, f_0) == 0x0, "R7uObj_003b6fd8_object.f_0");
#endif

typedef struct R7uObj_003b6fe8_object {
    GT_PTR32(void) f_0;
} R7uObj_003b6fe8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b6fe8_object, f_0) == 0x0, "R7uObj_003b6fe8_object.f_0");
#endif

typedef struct R7uObj_003b6ff8_object {
    GT_PTR32(void) f_0;
} R7uObj_003b6ff8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b6ff8_object, f_0) == 0x0, "R7uObj_003b6ff8_object.f_0");
#endif

typedef struct R7uObj_003b7694_value {
    u8 pad_0[2];
    u16 f_2;
} R7uObj_003b7694_value;

_Static_assert(offsetof(R7uObj_003b7694_value, f_2) == 0x2, "R7uObj_003b7694_value.f_2");

typedef struct R7uObj_003b76a8_object {
    GT_PTR32(void) f_0;
} R7uObj_003b76a8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b76a8_object, f_0) == 0x0, "R7uObj_003b76a8_object.f_0");
#endif

typedef struct R7uObj_003b76b8_object {
    GT_PTR32(void) f_0;
} R7uObj_003b76b8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b76b8_object, f_0) == 0x0, "R7uObj_003b76b8_object.f_0");
#endif

typedef struct R7uObj_003b7ce8_object {
    GT_PTR32(void) f_0;
} R7uObj_003b7ce8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b7ce8_object, f_0) == 0x0, "R7uObj_003b7ce8_object.f_0");
#endif

typedef struct R7uObj_003b7cf8_object {
    GT_PTR32(void) f_0;
} R7uObj_003b7cf8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b7cf8_object, f_0) == 0x0, "R7uObj_003b7cf8_object.f_0");
#endif

typedef struct R7uObj_003b7d08_value {
    u8 pad_0[4];
    s32 f_4;
    s32 f_8;
} R7uObj_003b7d08_value;

_Static_assert(offsetof(R7uObj_003b7d08_value, f_4) == 0x4, "R7uObj_003b7d08_value.f_4");
_Static_assert(offsetof(R7uObj_003b7d08_value, f_8) == 0x8, "R7uObj_003b7d08_value.f_8");

typedef struct R7uObj_003b7e24_object {
    GT_PTR32(void) f_0;
} R7uObj_003b7e24_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b7e24_object, f_0) == 0x0, "R7uObj_003b7e24_object.f_0");
#endif

typedef struct R7uObj_003b7e34_object {
    GT_PTR32(void) f_0;
} R7uObj_003b7e34_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b7e34_object, f_0) == 0x0, "R7uObj_003b7e34_object.f_0");
#endif

typedef struct R7uObj_003b7e44_object {
    GT_PTR32(void) f_0;
} R7uObj_003b7e44_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b7e44_object, f_0) == 0x0, "R7uObj_003b7e44_object.f_0");
#endif

typedef struct R7uObj_003b7f94_object {
    GT_PTR32(void) f_0;
} R7uObj_003b7f94_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b7f94_object, f_0) == 0x0, "R7uObj_003b7f94_object.f_0");
#endif

typedef struct R7uObj_003b7fa4_object {
    GT_PTR32(void) f_0;
} R7uObj_003b7fa4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b7fa4_object, f_0) == 0x0, "R7uObj_003b7fa4_object.f_0");
#endif

typedef struct R7uObj_003b7fb4_object {
    GT_PTR32(void) f_0;
} R7uObj_003b7fb4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b7fb4_object, f_0) == 0x0, "R7uObj_003b7fb4_object.f_0");
#endif

typedef struct R7uObj_003b7fc4_object {
    GT_PTR32(void) f_0;
} R7uObj_003b7fc4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b7fc4_object, f_0) == 0x0, "R7uObj_003b7fc4_object.f_0");
#endif

typedef struct R7uObj_003b7fd4_object {
    GT_PTR32(void) f_0;
} R7uObj_003b7fd4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b7fd4_object, f_0) == 0x0, "R7uObj_003b7fd4_object.f_0");
#endif

typedef struct R7uObj_003b7fe4_object {
    GT_PTR32(void) f_0;
} R7uObj_003b7fe4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b7fe4_object, f_0) == 0x0, "R7uObj_003b7fe4_object.f_0");
#endif

typedef struct R7uObj_003b7ff4_object {
    GT_PTR32(void) f_0;
} R7uObj_003b7ff4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b7ff4_object, f_0) == 0x0, "R7uObj_003b7ff4_object.f_0");
#endif

typedef struct R7uObj_003b8004_object {
    GT_PTR32(void) f_0;
} R7uObj_003b8004_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b8004_object, f_0) == 0x0, "R7uObj_003b8004_object.f_0");
#endif

typedef struct R7uObj_003b8014_object {
    GT_PTR32(void) f_0;
} R7uObj_003b8014_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b8014_object, f_0) == 0x0, "R7uObj_003b8014_object.f_0");
#endif

typedef struct R7uObj_003b8024_object {
    GT_PTR32(void) f_0;
} R7uObj_003b8024_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b8024_object, f_0) == 0x0, "R7uObj_003b8024_object.f_0");
#endif

typedef struct R7uObj_003b8034_object {
    GT_PTR32(void) f_0;
} R7uObj_003b8034_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b8034_object, f_0) == 0x0, "R7uObj_003b8034_object.f_0");
#endif

typedef struct R7uObj_003b806c_object {
    GT_PTR32(void) f_0;
} R7uObj_003b806c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b806c_object, f_0) == 0x0, "R7uObj_003b806c_object.f_0");
#endif

typedef struct R7uObj_003b807c_object {
    GT_PTR32(void) f_0;
} R7uObj_003b807c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b807c_object, f_0) == 0x0, "R7uObj_003b807c_object.f_0");
#endif

typedef struct R7uObj_003b808c_object {
    u64 f_0;
} R7uObj_003b808c_object;

_Static_assert(offsetof(R7uObj_003b808c_object, f_0) == 0x0, "R7uObj_003b808c_object.f_0");

typedef struct R7uObj_003b80a0_object {
    GT_PTR32(void) f_0;
} R7uObj_003b80a0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b80a0_object, f_0) == 0x0, "R7uObj_003b80a0_object.f_0");
#endif

typedef struct R7uObj_003b80a0_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003b80a0_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b80a0_ptr, f_0) == 0x0, "R7uObj_003b80a0_ptr.f_0");
#endif

typedef struct R7uObj_003b80e4_value2 {
    u8 pad_0[8];
    s32 f_8;
} R7uObj_003b80e4_value2;

_Static_assert(offsetof(R7uObj_003b80e4_value2, f_8) == 0x8, "R7uObj_003b80e4_value2.f_8");

typedef struct R7uObj_003b80f4_value2 {
    u8 pad_0[8];
    s32 f_8;
} R7uObj_003b80f4_value2;

_Static_assert(offsetof(R7uObj_003b80f4_value2, f_8) == 0x8, "R7uObj_003b80f4_value2.f_8");

typedef struct R7uObj_003b811c_object3 {
    u32 f_0;
    u32 f_4;
} R7uObj_003b811c_object3;

_Static_assert(offsetof(R7uObj_003b811c_object3, f_0) == 0x0, "R7uObj_003b811c_object3.f_0");
_Static_assert(offsetof(R7uObj_003b811c_object3, f_4) == 0x4, "R7uObj_003b811c_object3.f_4");

typedef struct R7uObj_003b811c_object2 {
    u32 f_0;
    u32 f_4;
} R7uObj_003b811c_object2;

_Static_assert(offsetof(R7uObj_003b811c_object2, f_0) == 0x0, "R7uObj_003b811c_object2.f_0");
_Static_assert(offsetof(R7uObj_003b811c_object2, f_4) == 0x4, "R7uObj_003b811c_object2.f_4");

typedef struct R7uObj_003b8130_value2 {
    u8 pad_0[8];
    s32 f_8;
} R7uObj_003b8130_value2;

_Static_assert(offsetof(R7uObj_003b8130_value2, f_8) == 0x8, "R7uObj_003b8130_value2.f_8");

typedef struct R7uObj_003b8140_value2 {
    u8 pad_0[8];
    s32 f_8;
} R7uObj_003b8140_value2;

_Static_assert(offsetof(R7uObj_003b8140_value2, f_8) == 0x8, "R7uObj_003b8140_value2.f_8");

typedef struct R7uObj_003b8168_object3 {
    u32 f_0;
    u32 f_4;
} R7uObj_003b8168_object3;

_Static_assert(offsetof(R7uObj_003b8168_object3, f_0) == 0x0, "R7uObj_003b8168_object3.f_0");
_Static_assert(offsetof(R7uObj_003b8168_object3, f_4) == 0x4, "R7uObj_003b8168_object3.f_4");

typedef struct R7uObj_003b8168_object2 {
    u32 f_0;
    u32 f_4;
} R7uObj_003b8168_object2;

_Static_assert(offsetof(R7uObj_003b8168_object2, f_0) == 0x0, "R7uObj_003b8168_object2.f_0");
_Static_assert(offsetof(R7uObj_003b8168_object2, f_4) == 0x4, "R7uObj_003b8168_object2.f_4");

typedef struct R7uObj_003b817c_value2 {
    u8 pad_0[4];
    s32 f_4;
} R7uObj_003b817c_value2;

_Static_assert(offsetof(R7uObj_003b817c_value2, f_4) == 0x4, "R7uObj_003b817c_value2.f_4");

typedef struct R7uObj_003b818c_value2 {
    u8 pad_0[4];
    s32 f_4;
} R7uObj_003b818c_value2;

_Static_assert(offsetof(R7uObj_003b818c_value2, f_4) == 0x4, "R7uObj_003b818c_value2.f_4");

typedef struct R7uObj_003b81b4_object2 {
    u32 f_0;
} R7uObj_003b81b4_object2;

_Static_assert(offsetof(R7uObj_003b81b4_object2, f_0) == 0x0, "R7uObj_003b81b4_object2.f_0");

typedef struct R7uObj_003b81b4_object3 {
    u32 f_0;
} R7uObj_003b81b4_object3;

_Static_assert(offsetof(R7uObj_003b81b4_object3, f_0) == 0x0, "R7uObj_003b81b4_object3.f_0");

typedef struct R7uObj_003b81c0_value2 {
    u8 pad_0[4];
    s32 f_4;
} R7uObj_003b81c0_value2;

_Static_assert(offsetof(R7uObj_003b81c0_value2, f_4) == 0x4, "R7uObj_003b81c0_value2.f_4");

typedef struct R7uObj_003b81d0_value2 {
    u8 pad_0[4];
    s32 f_4;
} R7uObj_003b81d0_value2;

_Static_assert(offsetof(R7uObj_003b81d0_value2, f_4) == 0x4, "R7uObj_003b81d0_value2.f_4");

typedef struct R7uObj_003b81f8_object2 {
    u16 f_0;
} R7uObj_003b81f8_object2;

_Static_assert(offsetof(R7uObj_003b81f8_object2, f_0) == 0x0, "R7uObj_003b81f8_object2.f_0");

typedef struct R7uObj_003b81f8_object3 {
    u16 f_0;
} R7uObj_003b81f8_object3;

_Static_assert(offsetof(R7uObj_003b81f8_object3, f_0) == 0x0, "R7uObj_003b81f8_object3.f_0");

typedef struct R7uObj_003b8204_value2 {
    u8 pad_0[4];
    s32 f_4;
} R7uObj_003b8204_value2;

_Static_assert(offsetof(R7uObj_003b8204_value2, f_4) == 0x4, "R7uObj_003b8204_value2.f_4");

typedef struct R7uObj_003b8214_value2 {
    u8 pad_0[4];
    s32 f_4;
} R7uObj_003b8214_value2;

_Static_assert(offsetof(R7uObj_003b8214_value2, f_4) == 0x4, "R7uObj_003b8214_value2.f_4");

typedef struct R7uObj_003b823c_object2 {
    u16 f_0;
} R7uObj_003b823c_object2;

_Static_assert(offsetof(R7uObj_003b823c_object2, f_0) == 0x0, "R7uObj_003b823c_object2.f_0");

typedef struct R7uObj_003b823c_object3 {
    u16 f_0;
} R7uObj_003b823c_object3;

_Static_assert(offsetof(R7uObj_003b823c_object3, f_0) == 0x0, "R7uObj_003b823c_object3.f_0");

typedef struct R7uObj_003b8248_value2 {
    u8 pad_0[4];
    s32 f_4;
} R7uObj_003b8248_value2;

_Static_assert(offsetof(R7uObj_003b8248_value2, f_4) == 0x4, "R7uObj_003b8248_value2.f_4");

typedef struct R7uObj_003b8258_value2 {
    u8 pad_0[4];
    s32 f_4;
} R7uObj_003b8258_value2;

_Static_assert(offsetof(R7uObj_003b8258_value2, f_4) == 0x4, "R7uObj_003b8258_value2.f_4");

typedef struct R7uObj_003b8280_object2 {
    u8 f_0;
} R7uObj_003b8280_object2;

_Static_assert(offsetof(R7uObj_003b8280_object2, f_0) == 0x0, "R7uObj_003b8280_object2.f_0");

typedef struct R7uObj_003b8280_object3 {
    u8 f_0;
} R7uObj_003b8280_object3;

_Static_assert(offsetof(R7uObj_003b8280_object3, f_0) == 0x0, "R7uObj_003b8280_object3.f_0");

typedef struct R7uObj_003b828c_value2 {
    u8 pad_0[4];
    s32 f_4;
} R7uObj_003b828c_value2;

_Static_assert(offsetof(R7uObj_003b828c_value2, f_4) == 0x4, "R7uObj_003b828c_value2.f_4");

typedef struct R7uObj_003b829c_value2 {
    u8 pad_0[4];
    s32 f_4;
} R7uObj_003b829c_value2;

_Static_assert(offsetof(R7uObj_003b829c_value2, f_4) == 0x4, "R7uObj_003b829c_value2.f_4");

typedef struct R7uObj_003b82c4_object2 {
    u8 f_0;
} R7uObj_003b82c4_object2;

_Static_assert(offsetof(R7uObj_003b82c4_object2, f_0) == 0x0, "R7uObj_003b82c4_object2.f_0");

typedef struct R7uObj_003b82c4_object3 {
    u8 f_0;
} R7uObj_003b82c4_object3;

_Static_assert(offsetof(R7uObj_003b82c4_object3, f_0) == 0x0, "R7uObj_003b82c4_object3.f_0");

typedef struct R7uObj_003b82d0_value2 {
    u8 pad_0[4];
    s32 f_4;
} R7uObj_003b82d0_value2;

_Static_assert(offsetof(R7uObj_003b82d0_value2, f_4) == 0x4, "R7uObj_003b82d0_value2.f_4");

typedef struct R7uObj_003b82e0_value2 {
    u8 pad_0[4];
    s32 f_4;
} R7uObj_003b82e0_value2;

_Static_assert(offsetof(R7uObj_003b82e0_value2, f_4) == 0x4, "R7uObj_003b82e0_value2.f_4");

typedef struct R7uObj_003b8308_object2 {
    u8 f_0;
} R7uObj_003b8308_object2;

_Static_assert(offsetof(R7uObj_003b8308_object2, f_0) == 0x0, "R7uObj_003b8308_object2.f_0");

typedef struct R7uObj_003b8308_object3 {
    u8 f_0;
} R7uObj_003b8308_object3;

_Static_assert(offsetof(R7uObj_003b8308_object3, f_0) == 0x0, "R7uObj_003b8308_object3.f_0");

typedef struct R7uObj_003b8314_value2 {
    u8 pad_0[4];
    s32 f_4;
} R7uObj_003b8314_value2;

_Static_assert(offsetof(R7uObj_003b8314_value2, f_4) == 0x4, "R7uObj_003b8314_value2.f_4");

typedef struct R7uObj_003b8324_value2 {
    u8 pad_0[4];
    s32 f_4;
} R7uObj_003b8324_value2;

_Static_assert(offsetof(R7uObj_003b8324_value2, f_4) == 0x4, "R7uObj_003b8324_value2.f_4");

typedef struct R7uObj_003b8374_value2 {
    u8 pad_0[1196];
    s32 f_4ac;
} R7uObj_003b8374_value2;

_Static_assert(offsetof(R7uObj_003b8374_value2, f_4ac) == 0x4ac, "R7uObj_003b8374_value2.f_4ac");

typedef struct R7uObj_003b8384_value2 {
    u8 pad_0[1196];
    s32 f_4ac;
} R7uObj_003b8384_value2;

_Static_assert(offsetof(R7uObj_003b8384_value2, f_4ac) == 0x4ac, "R7uObj_003b8384_value2.f_4ac");

typedef struct R7uObj_003b8564_value2 {
    u8 pad_0[4];
    s32 f_4;
} R7uObj_003b8564_value2;

_Static_assert(offsetof(R7uObj_003b8564_value2, f_4) == 0x4, "R7uObj_003b8564_value2.f_4");

typedef struct R7uObj_003b8574_value2 {
    u8 pad_0[16];
    s32 f_10;
} R7uObj_003b8574_value2;

_Static_assert(offsetof(R7uObj_003b8574_value2, f_10) == 0x10, "R7uObj_003b8574_value2.f_10");

typedef struct R7uObj_003b8584_value2 {
    u8 pad_0[16];
    s32 f_10;
} R7uObj_003b8584_value2;

_Static_assert(offsetof(R7uObj_003b8584_value2, f_10) == 0x10, "R7uObj_003b8584_value2.f_10");

typedef struct R7uObj_003b85ac_object3 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u8 f_c;
} R7uObj_003b85ac_object3;

_Static_assert(offsetof(R7uObj_003b85ac_object3, f_0) == 0x0, "R7uObj_003b85ac_object3.f_0");
_Static_assert(offsetof(R7uObj_003b85ac_object3, f_4) == 0x4, "R7uObj_003b85ac_object3.f_4");
_Static_assert(offsetof(R7uObj_003b85ac_object3, f_8) == 0x8, "R7uObj_003b85ac_object3.f_8");
_Static_assert(offsetof(R7uObj_003b85ac_object3, f_c) == 0xc, "R7uObj_003b85ac_object3.f_c");

typedef struct R7uObj_003b85ac_object2 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u8 f_c;
} R7uObj_003b85ac_object2;

_Static_assert(offsetof(R7uObj_003b85ac_object2, f_0) == 0x0, "R7uObj_003b85ac_object2.f_0");
_Static_assert(offsetof(R7uObj_003b85ac_object2, f_4) == 0x4, "R7uObj_003b85ac_object2.f_4");
_Static_assert(offsetof(R7uObj_003b85ac_object2, f_8) == 0x8, "R7uObj_003b85ac_object2.f_8");
_Static_assert(offsetof(R7uObj_003b85ac_object2, f_c) == 0xc, "R7uObj_003b85ac_object2.f_c");

typedef struct R7uObj_003b85e8_value {
    u8 pad_0[16];
    u32 f_10;
} R7uObj_003b85e8_value;

_Static_assert(offsetof(R7uObj_003b85e8_value, f_10) == 0x10, "R7uObj_003b85e8_value.f_10");

typedef struct R7uObj_003b85f0_value {
    u8 pad_0[16];
    u32 f_10;
} R7uObj_003b85f0_value;

_Static_assert(offsetof(R7uObj_003b85f0_value, f_10) == 0x10, "R7uObj_003b85f0_value.f_10");

typedef struct R7uObj_003b8600_value2 {
    u8 pad_0[16];
    s32 f_10;
} R7uObj_003b8600_value2;

_Static_assert(offsetof(R7uObj_003b8600_value2, f_10) == 0x10, "R7uObj_003b8600_value2.f_10");

typedef struct R7uObj_003b8610_value2 {
    u8 pad_0[16];
    s32 f_10;
} R7uObj_003b8610_value2;

_Static_assert(offsetof(R7uObj_003b8610_value2, f_10) == 0x10, "R7uObj_003b8610_value2.f_10");

typedef struct R7uObj_003b8638_object3 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003b8638_object3;

_Static_assert(offsetof(R7uObj_003b8638_object3, f_0) == 0x0, "R7uObj_003b8638_object3.f_0");
_Static_assert(offsetof(R7uObj_003b8638_object3, f_4) == 0x4, "R7uObj_003b8638_object3.f_4");
_Static_assert(offsetof(R7uObj_003b8638_object3, f_8) == 0x8, "R7uObj_003b8638_object3.f_8");
_Static_assert(offsetof(R7uObj_003b8638_object3, f_c) == 0xc, "R7uObj_003b8638_object3.f_c");

typedef struct R7uObj_003b8638_object2 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003b8638_object2;

_Static_assert(offsetof(R7uObj_003b8638_object2, f_0) == 0x0, "R7uObj_003b8638_object2.f_0");
_Static_assert(offsetof(R7uObj_003b8638_object2, f_4) == 0x4, "R7uObj_003b8638_object2.f_4");
_Static_assert(offsetof(R7uObj_003b8638_object2, f_8) == 0x8, "R7uObj_003b8638_object2.f_8");
_Static_assert(offsetof(R7uObj_003b8638_object2, f_c) == 0xc, "R7uObj_003b8638_object2.f_c");

typedef struct R7uObj_003b865c_value {
    u8 pad_0[16];
    u32 f_10;
} R7uObj_003b865c_value;

_Static_assert(offsetof(R7uObj_003b865c_value, f_10) == 0x10, "R7uObj_003b865c_value.f_10");

typedef struct R7uObj_003b8664_value {
    u8 pad_0[16];
    u32 f_10;
} R7uObj_003b8664_value;

_Static_assert(offsetof(R7uObj_003b8664_value, f_10) == 0x10, "R7uObj_003b8664_value.f_10");

typedef struct R7uObj_003b8674_value2 {
    u8 pad_0[20];
    s32 f_14;
} R7uObj_003b8674_value2;

_Static_assert(offsetof(R7uObj_003b8674_value2, f_14) == 0x14, "R7uObj_003b8674_value2.f_14");

typedef struct R7uObj_003b8684_value2 {
    u8 pad_0[20];
    s32 f_14;
} R7uObj_003b8684_value2;

_Static_assert(offsetof(R7uObj_003b8684_value2, f_14) == 0x14, "R7uObj_003b8684_value2.f_14");

typedef struct R7uObj_003b86ac_object3 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
} R7uObj_003b86ac_object3;

_Static_assert(offsetof(R7uObj_003b86ac_object3, f_0) == 0x0, "R7uObj_003b86ac_object3.f_0");
_Static_assert(offsetof(R7uObj_003b86ac_object3, f_4) == 0x4, "R7uObj_003b86ac_object3.f_4");
_Static_assert(offsetof(R7uObj_003b86ac_object3, f_8) == 0x8, "R7uObj_003b86ac_object3.f_8");
_Static_assert(offsetof(R7uObj_003b86ac_object3, f_c) == 0xc, "R7uObj_003b86ac_object3.f_c");
_Static_assert(offsetof(R7uObj_003b86ac_object3, f_10) == 0x10, "R7uObj_003b86ac_object3.f_10");

typedef struct R7uObj_003b86ac_object2 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
} R7uObj_003b86ac_object2;

_Static_assert(offsetof(R7uObj_003b86ac_object2, f_0) == 0x0, "R7uObj_003b86ac_object2.f_0");
_Static_assert(offsetof(R7uObj_003b86ac_object2, f_4) == 0x4, "R7uObj_003b86ac_object2.f_4");
_Static_assert(offsetof(R7uObj_003b86ac_object2, f_8) == 0x8, "R7uObj_003b86ac_object2.f_8");
_Static_assert(offsetof(R7uObj_003b86ac_object2, f_c) == 0xc, "R7uObj_003b86ac_object2.f_c");
_Static_assert(offsetof(R7uObj_003b86ac_object2, f_10) == 0x10, "R7uObj_003b86ac_object2.f_10");

typedef struct R7uObj_003b86d8_value2 {
    u8 pad_0[40];
    s32 f_28;
} R7uObj_003b86d8_value2;

_Static_assert(offsetof(R7uObj_003b86d8_value2, f_28) == 0x28, "R7uObj_003b86d8_value2.f_28");

typedef struct R7uObj_003b86e8_value2 {
    u8 pad_0[40];
    s32 f_28;
} R7uObj_003b86e8_value2;

_Static_assert(offsetof(R7uObj_003b86e8_value2, f_28) == 0x28, "R7uObj_003b86e8_value2.f_28");

typedef struct R7uObj_003b8fa0_object {
    GT_PTR32(void) f_0;
} R7uObj_003b8fa0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b8fa0_object, f_0) == 0x0, "R7uObj_003b8fa0_object.f_0");
#endif

typedef struct R7uObj_003b90e4_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003b90e4_object;

_Static_assert(offsetof(R7uObj_003b90e4_object, f_0) == 0x0, "R7uObj_003b90e4_object.f_0");
_Static_assert(offsetof(R7uObj_003b90e4_object, f_4) == 0x4, "R7uObj_003b90e4_object.f_4");
_Static_assert(offsetof(R7uObj_003b90e4_object, f_8) == 0x8, "R7uObj_003b90e4_object.f_8");

typedef struct R7uObj_003b9250_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003b9250_object;

_Static_assert(offsetof(R7uObj_003b9250_object, f_0) == 0x0, "R7uObj_003b9250_object.f_0");
_Static_assert(offsetof(R7uObj_003b9250_object, f_4) == 0x4, "R7uObj_003b9250_object.f_4");
_Static_assert(offsetof(R7uObj_003b9250_object, f_8) == 0x8, "R7uObj_003b9250_object.f_8");

typedef struct R7uObj_003b9380_object {
    u32 f_0;
} R7uObj_003b9380_object;

_Static_assert(offsetof(R7uObj_003b9380_object, f_0) == 0x0, "R7uObj_003b9380_object.f_0");

typedef struct R7uObj_003b9598_object {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R7uObj_003b9598_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b9598_object, f_0) == 0x0, "R7uObj_003b9598_object.f_0");
_Static_assert(offsetof(R7uObj_003b9598_object, f_8) == 0x8, "R7uObj_003b9598_object.f_8");
_Static_assert(offsetof(R7uObj_003b9598_object, f_c) == 0xc, "R7uObj_003b9598_object.f_c");
#endif

typedef struct R7uObj_003b95d0_object {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R7uObj_003b95d0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b95d0_object, f_0) == 0x0, "R7uObj_003b95d0_object.f_0");
_Static_assert(offsetof(R7uObj_003b95d0_object, f_8) == 0x8, "R7uObj_003b95d0_object.f_8");
_Static_assert(offsetof(R7uObj_003b95d0_object, f_c) == 0xc, "R7uObj_003b95d0_object.f_c");
#endif

typedef struct R7uObj_003b96e4_object {
    GT_PTR32(void) f_0;
} R7uObj_003b96e4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b96e4_object, f_0) == 0x0, "R7uObj_003b96e4_object.f_0");
#endif

typedef struct R7uObj_003b96f4_object {
    GT_PTR32(void) f_0;
} R7uObj_003b96f4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b96f4_object, f_0) == 0x0, "R7uObj_003b96f4_object.f_0");
#endif

typedef struct R7uObj_003b977c_object {
    GT_PTR32(void) f_0;
} R7uObj_003b977c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b977c_object, f_0) == 0x0, "R7uObj_003b977c_object.f_0");
#endif

typedef struct R7uObj_003b978c_object {
    GT_PTR32(void) f_0;
} R7uObj_003b978c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b978c_object, f_0) == 0x0, "R7uObj_003b978c_object.f_0");
#endif

typedef struct R7uObj_003bcda8_value2 {
    u8 pad_0[32];
    u32 f_20;
    GT_PTR32(void) f_24;
} R7uObj_003bcda8_value2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bcda8_value2, f_20) == 0x20, "R7uObj_003bcda8_value2.f_20");
_Static_assert(offsetof(R7uObj_003bcda8_value2, f_24) == 0x24, "R7uObj_003bcda8_value2.f_24");
#endif

typedef struct R7uObj_003bcda8_object {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003bcda8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bcda8_object, f_0) == 0x0, "R7uObj_003bcda8_object.f_0");
_Static_assert(offsetof(R7uObj_003bcda8_object, f_4) == 0x4, "R7uObj_003bcda8_object.f_4");
#endif

typedef struct R7uObj_003bcda8_tmp4 {
    u8 pad_0[4];
    s32 f_4;
} R7uObj_003bcda8_tmp4;

_Static_assert(offsetof(R7uObj_003bcda8_tmp4, f_4) == 0x4, "R7uObj_003bcda8_tmp4.f_4");

typedef struct R7uObj_003be1b4_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003be1b4_object;

_Static_assert(offsetof(R7uObj_003be1b4_object, f_0) == 0x0, "R7uObj_003be1b4_object.f_0");
_Static_assert(offsetof(R7uObj_003be1b4_object, f_4) == 0x4, "R7uObj_003be1b4_object.f_4");
_Static_assert(offsetof(R7uObj_003be1b4_object, f_8) == 0x8, "R7uObj_003be1b4_object.f_8");

typedef struct R7uObj_003be50c_object {
    GT_PTR32(void) f_0;
} R7uObj_003be50c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003be50c_object, f_0) == 0x0, "R7uObj_003be50c_object.f_0");
#endif

typedef struct R7uObj_003be51c_object {
    GT_PTR32(void) f_0;
} R7uObj_003be51c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003be51c_object, f_0) == 0x0, "R7uObj_003be51c_object.f_0");
#endif

typedef struct R7uObj_003be52c_object {
    GT_PTR32(void) f_0;
} R7uObj_003be52c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003be52c_object, f_0) == 0x0, "R7uObj_003be52c_object.f_0");
#endif

typedef struct R7uObj_003be53c_object {
    GT_PTR32(void) f_0;
} R7uObj_003be53c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003be53c_object, f_0) == 0x0, "R7uObj_003be53c_object.f_0");
#endif

typedef struct R7uObj_003be54c_object {
    GT_PTR32(void) f_0;
} R7uObj_003be54c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003be54c_object, f_0) == 0x0, "R7uObj_003be54c_object.f_0");
#endif

typedef struct R7uObj_003be55c_object {
    GT_PTR32(void) f_0;
} R7uObj_003be55c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003be55c_object, f_0) == 0x0, "R7uObj_003be55c_object.f_0");
#endif

typedef struct R7uObj_003be56c_object {
    GT_PTR32(void) f_0;
} R7uObj_003be56c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003be56c_object, f_0) == 0x0, "R7uObj_003be56c_object.f_0");
#endif

typedef struct R7uObj_003be57c_object {
    GT_PTR32(void) f_0;
} R7uObj_003be57c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003be57c_object, f_0) == 0x0, "R7uObj_003be57c_object.f_0");
#endif

typedef struct R7uObj_003be58c_object {
    GT_PTR32(void) f_0;
} R7uObj_003be58c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003be58c_object, f_0) == 0x0, "R7uObj_003be58c_object.f_0");
#endif

typedef struct R7uObj_003be59c_object {
    GT_PTR32(void) f_0;
} R7uObj_003be59c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003be59c_object, f_0) == 0x0, "R7uObj_003be59c_object.f_0");
#endif

typedef struct R7uObj_003be5ac_object {
    GT_PTR32(void) f_0;
} R7uObj_003be5ac_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003be5ac_object, f_0) == 0x0, "R7uObj_003be5ac_object.f_0");
#endif

typedef struct R7uObj_003be5bc_object {
    GT_PTR32(void) f_0;
} R7uObj_003be5bc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003be5bc_object, f_0) == 0x0, "R7uObj_003be5bc_object.f_0");
#endif

typedef struct R7uObj_003be5cc_object {
    GT_PTR32(void) f_0;
} R7uObj_003be5cc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003be5cc_object, f_0) == 0x0, "R7uObj_003be5cc_object.f_0");
#endif

typedef struct R7uObj_003be5dc_object {
    GT_PTR32(void) f_0;
} R7uObj_003be5dc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003be5dc_object, f_0) == 0x0, "R7uObj_003be5dc_object.f_0");
#endif

typedef struct R7uObj_003be5ec_object {
    GT_PTR32(void) f_0;
} R7uObj_003be5ec_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003be5ec_object, f_0) == 0x0, "R7uObj_003be5ec_object.f_0");
#endif

typedef struct R7uObj_003be5fc_object {
    GT_PTR32(void) f_0;
} R7uObj_003be5fc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003be5fc_object, f_0) == 0x0, "R7uObj_003be5fc_object.f_0");
#endif

typedef struct R7uObj_003be60c_object {
    GT_PTR32(void) f_0;
} R7uObj_003be60c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003be60c_object, f_0) == 0x0, "R7uObj_003be60c_object.f_0");
#endif

typedef struct R7uObj_003be61c_object {
    GT_PTR32(void) f_0;
} R7uObj_003be61c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003be61c_object, f_0) == 0x0, "R7uObj_003be61c_object.f_0");
#endif

typedef struct R7uObj_003be62c_object {
    GT_PTR32(void) f_0;
} R7uObj_003be62c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003be62c_object, f_0) == 0x0, "R7uObj_003be62c_object.f_0");
#endif

typedef struct R7uObj_003be63c_object {
    GT_PTR32(void) f_0;
} R7uObj_003be63c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003be63c_object, f_0) == 0x0, "R7uObj_003be63c_object.f_0");
#endif

typedef struct R7uObj_003be64c_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003be64c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003be64c_object, f_0) == 0x0, "R7uObj_003be64c_object.f_0");
_Static_assert(offsetof(R7uObj_003be64c_object, f_4) == 0x4, "R7uObj_003be64c_object.f_4");
_Static_assert(offsetof(R7uObj_003be64c_object, f_8) == 0x8, "R7uObj_003be64c_object.f_8");
_Static_assert(offsetof(R7uObj_003be64c_object, f_c) == 0xc, "R7uObj_003be64c_object.f_c");
#endif

typedef struct R7uObj_003be690_object {
    GT_PTR32(void) f_0;
} R7uObj_003be690_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003be690_object, f_0) == 0x0, "R7uObj_003be690_object.f_0");
#endif

typedef struct R7uObj_003be6a0_object {
    GT_PTR32(void) f_0;
} R7uObj_003be6a0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003be6a0_object, f_0) == 0x0, "R7uObj_003be6a0_object.f_0");
#endif

typedef struct R7uObj_003bef74_object {
    GT_PTR32(void) f_0;
} R7uObj_003bef74_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bef74_object, f_0) == 0x0, "R7uObj_003bef74_object.f_0");
#endif

typedef struct R7uObj_003bef84_object {
    GT_PTR32(void) f_0;
} R7uObj_003bef84_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bef84_object, f_0) == 0x0, "R7uObj_003bef84_object.f_0");
#endif

typedef struct R7uObj_003bef94_object {
    GT_PTR32(void) f_0;
} R7uObj_003bef94_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bef94_object, f_0) == 0x0, "R7uObj_003bef94_object.f_0");
#endif

typedef struct R7uObj_003befa4_object {
    GT_PTR32(void) f_0;
} R7uObj_003befa4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003befa4_object, f_0) == 0x0, "R7uObj_003befa4_object.f_0");
#endif

typedef struct R7uObj_003befb4_object {
    GT_PTR32(void) f_0;
} R7uObj_003befb4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003befb4_object, f_0) == 0x0, "R7uObj_003befb4_object.f_0");
#endif

typedef struct R7uObj_003befc4_object {
    GT_PTR32(void) f_0;
} R7uObj_003befc4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003befc4_object, f_0) == 0x0, "R7uObj_003befc4_object.f_0");
#endif

typedef struct R7uObj_003befd4_object {
    GT_PTR32(void) f_0;
} R7uObj_003befd4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003befd4_object, f_0) == 0x0, "R7uObj_003befd4_object.f_0");
#endif

typedef struct R7uObj_003befe4_object {
    GT_PTR32(void) f_0;
} R7uObj_003befe4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003befe4_object, f_0) == 0x0, "R7uObj_003befe4_object.f_0");
#endif

typedef struct R7uObj_003beff4_object {
    GT_PTR32(void) f_0;
} R7uObj_003beff4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003beff4_object, f_0) == 0x0, "R7uObj_003beff4_object.f_0");
#endif

typedef struct R7uObj_003bf004_object {
    GT_PTR32(void) f_0;
} R7uObj_003bf004_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf004_object, f_0) == 0x0, "R7uObj_003bf004_object.f_0");
#endif

typedef struct R7uObj_003bf014_object {
    GT_PTR32(void) f_0;
} R7uObj_003bf014_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf014_object, f_0) == 0x0, "R7uObj_003bf014_object.f_0");
#endif

typedef struct R7uObj_003bf024_object {
    GT_PTR32(void) f_0;
} R7uObj_003bf024_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf024_object, f_0) == 0x0, "R7uObj_003bf024_object.f_0");
#endif

typedef struct R7uObj_003bf034_object {
    GT_PTR32(void) f_0;
} R7uObj_003bf034_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf034_object, f_0) == 0x0, "R7uObj_003bf034_object.f_0");
#endif

typedef struct R7uObj_003bf044_object {
    GT_PTR32(void) f_0;
} R7uObj_003bf044_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf044_object, f_0) == 0x0, "R7uObj_003bf044_object.f_0");
#endif

typedef struct R7uObj_003bf054_object {
    GT_PTR32(void) f_0;
} R7uObj_003bf054_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf054_object, f_0) == 0x0, "R7uObj_003bf054_object.f_0");
#endif

typedef struct R7uObj_003bf064_object {
    GT_PTR32(void) f_0;
} R7uObj_003bf064_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf064_object, f_0) == 0x0, "R7uObj_003bf064_object.f_0");
#endif

typedef struct R7uObj_003bf518_object {
    GT_PTR32(void) f_0;
} R7uObj_003bf518_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf518_object, f_0) == 0x0, "R7uObj_003bf518_object.f_0");
#endif

typedef struct R7uObj_003bf528_object {
    GT_PTR32(void) f_0;
} R7uObj_003bf528_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf528_object, f_0) == 0x0, "R7uObj_003bf528_object.f_0");
#endif

typedef struct R7uObj_003bf5b4_object {
    GT_PTR32(void) f_0;
} R7uObj_003bf5b4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf5b4_object, f_0) == 0x0, "R7uObj_003bf5b4_object.f_0");
#endif

typedef struct R7uObj_003bf5c4_object {
    GT_PTR32(void) f_0;
} R7uObj_003bf5c4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf5c4_object, f_0) == 0x0, "R7uObj_003bf5c4_object.f_0");
#endif

typedef struct R7uObj_003bf650_object {
    GT_PTR32(void) f_0;
} R7uObj_003bf650_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf650_object, f_0) == 0x0, "R7uObj_003bf650_object.f_0");
#endif

typedef struct R7uObj_003bf660_object {
    GT_PTR32(void) f_0;
} R7uObj_003bf660_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf660_object, f_0) == 0x0, "R7uObj_003bf660_object.f_0");
#endif

typedef struct R7uObj_003bf6e4_object {
    GT_PTR32(void) f_0;
} R7uObj_003bf6e4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf6e4_object, f_0) == 0x0, "R7uObj_003bf6e4_object.f_0");
#endif

typedef struct R7uObj_003bf6f4_object {
    GT_PTR32(void) f_0;
} R7uObj_003bf6f4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf6f4_object, f_0) == 0x0, "R7uObj_003bf6f4_object.f_0");
#endif

typedef struct R7uObj_003bf778_object {
    GT_PTR32(void) f_0;
} R7uObj_003bf778_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf778_object, f_0) == 0x0, "R7uObj_003bf778_object.f_0");
#endif

typedef struct R7uObj_003bf788_object {
    GT_PTR32(void) f_0;
} R7uObj_003bf788_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf788_object, f_0) == 0x0, "R7uObj_003bf788_object.f_0");
#endif

typedef struct R7uObj_003bf80c_object {
    GT_PTR32(void) f_0;
} R7uObj_003bf80c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf80c_object, f_0) == 0x0, "R7uObj_003bf80c_object.f_0");
#endif

typedef struct R7uObj_003bf81c_object {
    GT_PTR32(void) f_0;
} R7uObj_003bf81c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf81c_object, f_0) == 0x0, "R7uObj_003bf81c_object.f_0");
#endif

typedef struct R7uObj_003bf8a0_object {
    GT_PTR32(void) f_0;
} R7uObj_003bf8a0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf8a0_object, f_0) == 0x0, "R7uObj_003bf8a0_object.f_0");
#endif

typedef struct R7uObj_003bf8b0_object {
    GT_PTR32(void) f_0;
} R7uObj_003bf8b0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf8b0_object, f_0) == 0x0, "R7uObj_003bf8b0_object.f_0");
#endif

typedef struct R7uObj_003bf934_object {
    GT_PTR32(void) f_0;
} R7uObj_003bf934_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf934_object, f_0) == 0x0, "R7uObj_003bf934_object.f_0");
#endif

typedef struct R7uObj_003bf944_object {
    GT_PTR32(void) f_0;
} R7uObj_003bf944_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf944_object, f_0) == 0x0, "R7uObj_003bf944_object.f_0");
#endif

typedef struct R7uObj_003bfcc8_object {
    GT_PTR32(void) f_0;
} R7uObj_003bfcc8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bfcc8_object, f_0) == 0x0, "R7uObj_003bfcc8_object.f_0");
#endif

typedef struct R7uObj_003bfcd8_object {
    GT_PTR32(void) f_0;
} R7uObj_003bfcd8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bfcd8_object, f_0) == 0x0, "R7uObj_003bfcd8_object.f_0");
#endif

typedef struct R7uObj_003bfd74_object {
    GT_PTR32(void) f_0;
} R7uObj_003bfd74_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bfd74_object, f_0) == 0x0, "R7uObj_003bfd74_object.f_0");
#endif

typedef struct R7uObj_003bfd84_object {
    GT_PTR32(void) f_0;
} R7uObj_003bfd84_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bfd84_object, f_0) == 0x0, "R7uObj_003bfd84_object.f_0");
#endif

typedef struct R7uObj_003bfe28_object {
    GT_PTR32(void) f_0;
} R7uObj_003bfe28_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bfe28_object, f_0) == 0x0, "R7uObj_003bfe28_object.f_0");
#endif

typedef struct R7uObj_003bfe38_object {
    GT_PTR32(void) f_0;
} R7uObj_003bfe38_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bfe38_object, f_0) == 0x0, "R7uObj_003bfe38_object.f_0");
#endif

typedef struct R7uObj_003bfef8_object {
    GT_PTR32(void) f_0;
} R7uObj_003bfef8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bfef8_object, f_0) == 0x0, "R7uObj_003bfef8_object.f_0");
#endif

typedef struct R7uObj_003bff08_object {
    GT_PTR32(void) f_0;
} R7uObj_003bff08_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bff08_object, f_0) == 0x0, "R7uObj_003bff08_object.f_0");
#endif

typedef struct R7uObj_003bffa4_object {
    GT_PTR32(void) f_0;
} R7uObj_003bffa4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bffa4_object, f_0) == 0x0, "R7uObj_003bffa4_object.f_0");
#endif

typedef struct R7uObj_003bffb4_object {
    GT_PTR32(void) f_0;
} R7uObj_003bffb4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bffb4_object, f_0) == 0x0, "R7uObj_003bffb4_object.f_0");
#endif

typedef struct R7uObj_003bffc4_object {
    GT_PTR32(void) f_0;
} R7uObj_003bffc4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bffc4_object, f_0) == 0x0, "R7uObj_003bffc4_object.f_0");
#endif

typedef struct R7uObj_003bffd4_object {
    GT_PTR32(void) f_0;
} R7uObj_003bffd4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bffd4_object, f_0) == 0x0, "R7uObj_003bffd4_object.f_0");
#endif

extern float r7u_callee_0031aff8(s32);
extern s32 r7u_callee_000ad888(u32);
extern s32 r7u_callee_003b5c24(void *);
extern s32 r7u_callee_003b5e4c(void *);
extern s32 r7u_callee_003ba2d0(void *);
extern u32 r7u_callee_000a2c54(u32);
extern u32 r7u_callee_000ad6d4(void *);
extern u32 r7u_callee_000c0ffc(u32, s32, void *);
extern u32 r7u_callee_000c3f64(void);
extern u32 r7u_callee_000c6548(void);
extern u32 r7u_callee_000c7fd4(void);
extern u32 r7u_callee_000f6ed4(void *);
extern u32 r7u_callee_000f6f74(void *);
extern u32 r7u_callee_000f8214(u32, void *, u32, u32, u32, u32, float, float);
extern u32 r7u_callee_0031ad60(void *);
extern u32 r7u_callee_00330b24(void *);
extern u32 r7u_callee_0036041c(void *);
extern u32 r7u_callee_003b5194(void);
extern u32 r7u_callee_003b564c(void);
extern u32 r7u_callee_003b5860(void);
extern u32 r7u_callee_003b9034(void);
extern u32 r7u_callee_003b92dc(u32, u32, u32);
extern u32 r7u_data_00572068;
extern u32 r7u_data_00572070;
extern u32 r7u_data_00572078;
extern u32 r7u_data_0057207c;
extern u32 r7u_data_00572080;
extern u32 r7u_data_00572084;
extern u32 r7u_data_00572088;
extern u32 r7u_data_0057208c;
extern u32 r7u_data_00572110;
extern u32 r7u_data_00572388;
extern u32 r7u_data_0057238c;
extern u32 r7u_data_00572390;
extern u32 r7u_data_00572394;
extern u32 r7u_data_00572398;
extern u32 r7u_data_0057239c;
extern u32 r7u_data_005723a0;
extern u32 r7u_data_005723a4;
extern u32 r7u_data_005723a8;
extern u32 r7u_data_005723ac;
extern u32 r7u_data_005723b0;
extern u32 r7u_data_005723b4;
extern u32 r7u_data_005723b8;
extern u32 r7u_data_005723bc;
extern u32 r7u_data_005723c0;
extern u32 r7u_data_005723c4;
extern u32 r7u_data_005723c8;
extern u32 r7u_data_005723cc;
extern u32 r7u_data_005723d0;
extern u32 r7u_data_005723d4;
extern u32 r7u_data_005723d8;
extern u32 r7u_data_005723dc;
extern u32 r7u_data_005723e0;
extern u32 r7u_data_005723e4;
extern u32 r7u_data_005723e8;
extern u32 r7u_data_005723ec;
extern u32 r7u_data_005723f0;
extern u32 r7u_data_005723f4;
extern u32 r7u_data_005723f8;
extern u32 r7u_data_005723fc;
extern u32 r7u_data_00572400;
extern u32 r7u_data_00572404;
extern u32 r7u_data_00572408;
extern u32 r7u_data_0057240c;
extern u32 r7u_data_00572410;
extern u32 r7u_data_00572414;
extern u32 r7u_data_00572418;
extern u32 r7u_data_0057241c;
extern u32 r7u_data_00572420;
extern u32 r7u_data_00572424;
extern u32 r7u_data_00572428;
extern u32 r7u_data_0057242c;
extern u32 r7u_data_00572430;
extern u32 r7u_data_00572434;
extern u32 r7u_data_00572438;
extern u32 r7u_data_0057243c;
extern u32 r7u_data_00572440;
extern u32 r7u_data_00572444;
extern u32 r7u_data_00572480;
extern u32 r7u_data_00572488;
extern u32 r7u_data_0057248c;
extern u32 r7u_data_00572494;
extern u32 r7u_data_005724a0;
extern u32 r7u_data_005724a8;
extern u32 r7u_data_005724ac;
extern u32 r7u_data_005724b0;
extern u32 r7u_data_005724b8;
extern u32 r7u_data_005724bc;
extern u32 r7u_data_005724c0;
extern u32 r7u_data_005724c8;
extern u32 r7u_data_005724cc;
extern u8 r7u_data_0048621c;
extern u8 r7u_data_0048647c;
extern u8 r7u_data_0049cbb8;
extern u8 r7u_data_00571ef8;
extern u8 r7u_data_00571f08;
extern u8 r7u_data_00571f18;
extern u8 r7u_data_00571f28;
extern u8 r7u_data_00571f38;
extern u8 r7u_data_00571fe8;
extern u8 r7u_data_00572008;
extern u8 r7u_data_00572018;
extern u8 r7u_data_00572030;
extern u8 r7u_data_00572038;
extern u8 r7u_data_00572040;
extern u8 r7u_data_00572048;
extern u8 r7u_data_00572050;
extern u8 r7u_data_00572058;
extern u8 r7u_data_00572060;
extern u8 r7u_data_00572138;
extern u8 r7u_data_00572140;
extern u8 r7u_data_00572150;
extern u8 r7u_data_00572160;
extern u8 r7u_data_005721b0;
extern u8 r7u_data_00572268;
extern u8 r7u_data_00572270;
extern u8 r7u_data_005722b0;
extern u8 r7u_data_005722b8;
extern u8 r7u_data_005722c0;
extern u8 r7u_data_005722c8;
extern u8 r7u_data_005722d0;
extern u8 r7u_data_005722d8;
extern u8 r7u_data_00572338;
extern u8 r7u_data_00572340;
extern u8 r7u_data_00572348;
extern u8 r7u_data_00572350;
extern u8 r7u_data_00572358;
extern u8 r7u_data_00572360;
extern u8 r7u_data_00572368;
extern u8 r7u_data_00572370;
extern u8 r7u_data_00572378;
extern u8 r7u_data_00572380;
extern u8 r7u_str_0049cb94[];
extern u8 r7u_str_0049cba4[];
extern u8 r7u_str_0049cbc0[];
extern u8 r7u_str_0049cc50[];
extern void * r7u_callee2_0036041c(void *);
extern void * r7u_callee2_003b564c(void);
extern void * r7u_callee2_003b5860(void);
extern void * r7u_callee_0035e344(s32);
extern GT_PTR32(void) r7u_ptr_004bb368;
extern GT_PTR32(void) r7u_ptr_004bb428;
extern GT_PTR32(void) r7u_ptr_004bb518;
extern GT_PTR32(void) r7u_ptr_004bb548;
extern GT_PTR32(void) r7u_ptr_004bb560;
extern GT_PTR32(void) r7u_ptr_004bbf70;
extern GT_PTR32(void) r7u_ptr_004bbf88;
extern GT_PTR32(void) r7u_ptr_004bc0c0;
extern GT_PTR32(void) r7u_ptr_004bd730;
extern GT_PTR32(void) r7u_ptr_004bdaa8;
extern GT_PTR32(void) r7u_ptr_004be128;
extern GT_PTR32(void) r7u_ptr_004be140;
extern GT_PTR32(void) r7u_ptr_004be158;
extern GT_PTR32(void) r7u_ptr_004be170;
extern GT_PTR32(void) r7u_ptr_004be3f0;
extern GT_PTR32(void) r7u_ptr_004be408;
extern GT_PTR32(void) r7u_ptr_004be4f0;
extern GT_PTR32(void) r7u_ptr_004be548;
extern GT_PTR32(void) r7u_ptr_004be560;
extern GT_PTR32(void) r7u_ptr_004be578;
extern GT_PTR32(void) r7u_ptr_004be760;
extern GT_PTR32(void) r7u_ptr_004be790;
extern GT_PTR32(void) r7u_ptr_004be8b0;
extern GT_PTR32(void) r7u_ptr_004be8c8;
extern GT_PTR32(void) r7u_ptr_004be8e0;
extern GT_PTR32(void) r7u_ptr_004be8f8;
extern GT_PTR32(void) r7u_ptr_004be990;
extern GT_PTR32(void) r7u_ptr_004bea98;
extern GT_PTR32(void) r7u_ptr_004beab0;
extern GT_PTR32(void) r7u_ptr_004bead8;
extern GT_PTR32(void) r7u_ptr_004beae8;
extern GT_PTR32(void) r7u_ptr_004bebe8;
extern GT_PTR32(void) r7u_ptr_004bec00;
extern GT_PTR32(void) r7u_ptr_004bec18;
extern GT_PTR32(void) r7u_ptr_004beea8;
extern GT_PTR32(void) r7u_ptr_004beec0;
extern GT_PTR32(void) r7u_ptr_004bef48;
extern GT_PTR32(void) r7u_ptr_004bf000;
extern GT_PTR32(void) r7u_ptr_004bf030;
extern GT_PTR32(void) r7u_ptr_004bf138;
extern GT_PTR32(void) r7u_ptr_004bf1a0;
extern GT_PTR32(void) r7u_ptr_004bf200;
extern GT_PTR32(void) r7u_ptr_004bf240;
extern GT_PTR32(void) r7u_ptr_004bf3a8;
extern GT_PTR32(void) r7u_ptr_004bf3c0;
extern GT_PTR32(void) r7u_ptr_004bf710;
extern GT_PTR32(void) r7u_ptr_004bf728;
extern GT_PTR32(void) r7u_ptr_004bf748;
extern GT_PTR32(void) r7u_ptr_004bf760;
extern GT_PTR32(void) r7u_ptr_004bfa20;
extern GT_PTR32(void) r7u_ptr_004bfaa8;
extern GT_PTR32(void) r7u_ptr_004bfb18;
extern GT_PTR32(void) r7u_ptr_004bfb78;
extern GT_PTR32(void) r7u_ptr_004bfb90;
extern GT_PTR32(void) r7u_ptr_004bfbd0;
extern GT_PTR32(void) r7u_ptr_004bfc28;
extern GT_PTR32(void) r7u_ptr_004bfc40;
extern GT_PTR32(void) r7u_ptr_004bfc70;
extern GT_PTR32(void) r7u_ptr_004bfce0;
extern GT_PTR32(void) r7u_ptr_004bfd30;
extern GT_PTR32(void) r7u_ptr_004bfda0;
extern GT_PTR32(void) r7u_ptr_004bfe08;
extern GT_PTR32(void) r7u_ptr_004bfe38;
extern GT_PTR32(void) r7u_ptr_004bfe60;
extern GT_PTR32(void) r7u_ptr_004c0020;
extern GT_PTR32(void) r7u_ptr_004c0040;
extern GT_PTR32(void) r7u_ptr_004c0060;
extern GT_PTR32(void) r7u_ptr_004c0078;
extern GT_PTR32(void) r7u_ptr_004c0090;
extern GT_PTR32(void) r7u_ptr_004c00a8;
extern GT_PTR32(void) r7u_ptr_004c00e0;
extern GT_PTR32(void) r7u_ptr_004c00f8;
extern GT_PTR32(void) r7u_ptr_004c0320;
extern GT_PTR32(void) r7u_ptr_004c0338;
extern GT_PTR32(void) r7u_ptr_004c0358;
extern GT_PTR32(void) r7u_ptr_004c03a0;
extern GT_PTR32(void) r7u_ptr_004c04e8;
extern GT_PTR32(void) r7u_ptr_004c1160;
extern GT_PTR32(void) r7u_ptr_004c1288;
extern GT_PTR32(void) r7u_ptr_004c12e0;
extern GT_PTR32(void) r7u_ptr_004dd248;
extern GT_PTR32(void) r7u_ptr_00571f00;
extern GT_PTR32(void) r7u_ptr_00571f10;
extern GT_PTR32(void) r7u_ptr_00571f20;
extern GT_PTR32(void) r7u_ptr_00571f30;
extern GT_PTR32(void) r7u_ptr_00571f40;
extern GT_PTR32(void) r7u_ptr_00571ff0;
extern GT_PTR32(void) r7u_ptr_00572010;
extern GT_PTR32(void) r7u_ptr_0057206c;
extern GT_PTR32(void) r7u_ptr_00572074;
extern GT_PTR32(void) r7u_ptr_00572100;
extern GT_PTR32(void) r7u_ptr_00572114;
extern GT_PTR32(void) r7u_ptr_00572148;
extern GT_PTR32(void) r7u_ptr_0057214c;
extern GT_PTR32(void) r7u_ptr_00572158;
extern GT_PTR32(void) r7u_ptr_00572448;
extern GT_PTR32(void) r7u_ptr_00572484;
extern GT_PTR32(void) r7u_ptr_00572490;
extern GT_PTR32(void) r7u_ptr_0057249c;
extern GT_PTR32(void) r7u_ptr_005724a4;
extern void r7u_callee2_00360654(s32);
extern void r7u_callee2_003b5718(void *, void *, u32);
extern void r7u_callee2_003b592c(void *, void *, u32);
extern void r7u_callee3_00360654(void *);
extern void r7u_callee_000975e8(u32);
extern void r7u_callee_0009f544(u32);
extern void r7u_callee_000a132c(void *);
extern void r7u_callee_000a3ce8(u32, s32, u32, u32, float, float, float);
extern void r7u_callee_000a3f1c(u32, s32, s32, u32, u32, u32, float, float, float);
extern void r7u_callee_000b6424(void *, void *, u32);
extern void r7u_callee_000b6534(void *, void *, u32);
extern void r7u_callee_000c45c0(u32, u32);
extern void r7u_callee_000c628c(u32, u32);
extern void r7u_callee_000c87b0(s32, u32);
extern void r7u_callee_000cde0c(u32);
extern void r7u_callee_000ed8cc(void *, void *, u32);
extern void r7u_callee_000ed9dc(void *, void *, u32);
extern void r7u_callee_000f00cc(void *);
extern void r7u_callee_000f7bb0(u32, u32, u32, u32, u32, float, float, float);
extern void r7u_callee_0010d780(u32);
extern u32 r7u_callee_0015e64c(s32, u32);
extern void *r7u_callee_002ee0e8(void *);
extern u32 r7u_callee_00304340(void *);
extern void r7u_callee_00314dc4(s32, void *);
extern void r7u_callee_00314dfc(s32);
extern void r7u_callee_00314e40(void *);
extern void r7u_callee_00331254(void);
extern void r7u_callee_00360494(void *);
extern void r7u_callee_00360654(s32);
extern void *r7u_callee_003917d8(void *, void *);
extern void r7u_callee_00399e60(void *, u32, u32);
extern void r7u_callee_003b5718(void *, u32, u32);
extern void r7u_callee_003b576c(void *, void *, u32);
extern void r7u_callee_003b57b0(void);
extern void r7u_callee_003b592c(void *, u32, u32);
extern void r7u_callee_003b5980(void *, void *, u32);
extern void r7u_callee_003b59c4(void);
extern void r7u_callee_003b6094(void *);
extern void r7u_callee_003b61dc(void *);
extern void r7u_callee_003b90e4(void *, u32, u32);
extern void *r7u_callee_00471efc(void *, void *);

R7uObj_003aa088_object *r7u_world_003aa088(R7uObj_003aa088_object *object);
R7uObj_003ab680_object *r7u_world_003ab680(R7uObj_003ab680_object *object, R7uObj_003ab680_value2 *value2);
R7uObj_003b55ac_object *r7u_world_003b55ac(R7uObj_003b55ac_object *object, R7uObj_003b55ac_value2 *value2, s32 value3);
R7uObj_003b5d24_object *r7u_world_003b5d24(R7uObj_003b5d24_object *object, u32 value2, void *value3);
R7uObj_003b5f4c_object *r7u_world_003b5f4c(R7uObj_003b5f4c_object *object, u32 value2, void *value3);
R7uObj_003b6134_object *r7u_world_003b6134(R7uObj_003b6134_object *object);
R7uObj_003b6268_object *r7u_world_003b6268(R7uObj_003b6268_object *object);
R7uObj_003b62f0_object *r7u_world_003b62f0(R7uObj_003b62f0_object *object, R7uObj_003b62f0_value2 *value2, s32 value3, s32 value4);
R7uObj_003b9250_object *r7u_world_003b9250(R7uObj_003b9250_object *object, u32 value2);
R7uObj_003bcda8_object *r7u_world_003bcda8(R7uObj_003bcda8_object *object, R7uObj_003bcda8_value2 *value2);
R7uObj_003be1b4_object *r7u_world_003be1b4(R7uObj_003be1b4_object *object, u32 value2, void *value3);
float r7u_world_003aa7c8(R7uObj_003aa7c8_object *object, R7uObj_003aa7c8_object2 *object2);
float r7u_world_003b5130(float fvalue, float fvalue2, void *object3);
s32 r7u_world_003aa028(s32 value);
s32 r7u_world_003aa030(s32 value);
s32 r7u_world_003aa054(s32 value);
s32 r7u_world_003b4758(s32 value);
s32 r7u_world_003b4ed0(s32 value, s32 value2);
s32 r7u_world_003b5064(R7uObj_003b5064_value *value);
s32 r7u_world_003b5070(s32 value);
s32 r7u_world_003b7d08(R7uObj_003b7d08_value *value);
u32 *r7u_world_003b5194(void);
u32 *r7u_world_003b54ac(void);
u32 *r7u_world_003b5510(void);
u32 *r7u_world_003b5d84(void);
u32 *r7u_world_003b5de8(void);
u32 *r7u_world_003b5fac(void);
u32 *r7u_world_003b6010(void);
u32 *r7u_world_003b89c4(void);
u32 *r7u_world_003b8a28(void);
u32 *r7u_world_003b8a8c(void);
u32 *r7u_world_003b8af0(void);
u32 *r7u_world_003b8b54(void);
u32 *r7u_world_003b8bb8(void);
u32 *r7u_world_003b8c1c(void);
u32 *r7u_world_003b8c80(void);
u32 *r7u_world_003b8ce4(void);
u32 *r7u_world_003b8d48(void);
u32 *r7u_world_003b8dac(void);
u32 *r7u_world_003b8e10(void);
u32 *r7u_world_003b8e74(void);
u32 *r7u_world_003b8ed8(void);
u32 *r7u_world_003b8f3c(void);
u32 *r7u_world_003b942c(void);
u32 *r7u_world_003b94a4(void);
u32 *r7u_world_003b99d4(void);
u32 *r7u_world_003b9a38(void);
u32 *r7u_world_003b9a9c(void);
u32 *r7u_world_003b9b00(void);
u32 *r7u_world_003b9b64(void);
u32 *r7u_world_003b9bc8(void);
u32 *r7u_world_003b9c2c(void);
u32 *r7u_world_003b9c90(void);
u32 *r7u_world_003b9cf4(void);
u32 *r7u_world_003b9d58(void);
u32 *r7u_world_003b9dbc(void);
u32 *r7u_world_003b9e20(void);
u32 *r7u_world_003b9e84(void);
u32 *r7u_world_003b9ee8(void);
u32 *r7u_world_003b9f4c(void);
u32 *r7u_world_003b9fb0(void);
u32 *r7u_world_003ba014(void);
u32 *r7u_world_003ba078(void);
u32 *r7u_world_003ba0dc(void);
u32 *r7u_world_003ba140(void);
u32 *r7u_world_003ba1a4(void);
u32 *r7u_world_003ba208(void);
u32 *r7u_world_003ba26c(void);
u32 *r7u_world_003ba3d0(void);
u32 *r7u_world_003ba434(void);
u32 *r7u_world_003ba498(void);
u32 *r7u_world_003ba4fc(void);
u32 *r7u_world_003ba560(void);
u32 *r7u_world_003ba5c4(void);
u32 *r7u_world_003ba628(void);
u32 *r7u_world_003ba68c(void);
u32 r7u_world_003a9c6c(void);
u32 r7u_world_003a9cac(void);
u32 r7u_world_003a9cb4(void);
u32 r7u_world_003a9cc4(void);
u32 r7u_world_003a9cf4(void);
u32 r7u_world_003a9d04(void);
u32 r7u_world_003a9d0c(void);
u32 r7u_world_003a9d54(R7uObj_003a9d54_value *value);
u32 r7u_world_003a9d84(void);
float r7u_world_003a9ebc(void);
float r7u_world_003a9ec4(void);
u32 r7u_world_003a9ecc(void);
u32 r7u_world_003a9ed4(void);
u32 r7u_world_003a9edc(void);
u32 r7u_world_003a9ee4(void);
u32 r7u_world_003a9efc(void);
u32 r7u_world_003a9f24(void);
u32 r7u_world_003a9f34(void);
u32 r7u_world_003a9f3c(void);
u32 r7u_world_003a9f44(void);
u32 r7u_world_003a9f4c(void);
u32 r7u_world_003a9f54(void);
u32 r7u_world_003a9f5c(void);
u32 r7u_world_003a9f64(void);
u32 r7u_world_003a9f6c(void);
float r7u_world_003a9f74(void);
float r7u_world_003a9f7c(void);
float r7u_world_003a9f98(void);
float r7u_world_003a9fa0(void);
u32 r7u_world_003a9fa8(void);
u32 r7u_world_003a9fb0(void);
u32 r7u_world_003a9fb8(void);
u32 r7u_world_003a9fc0(void);
u32 r7u_world_003a9fc8(void);
u32 r7u_world_003aabec(void);
u32 r7u_world_003acbe0(void);
u32 r7u_world_003acbe8(void);
u32 r7u_world_003acc00(void);
u32 r7u_world_003ad730(void);
float r7u_world_003ad740(void);
float r7u_world_003ad748(void);
float r7u_world_003ad750(void);
float r7u_world_003ad76c(void);
u32 r7u_world_003ad774(void);
u32 r7u_world_003ad77c(void);
u32 r7u_world_003ad784(void);
u32 r7u_world_003ad78c(void);
float r7u_world_003ad79c(void);
float r7u_world_003ad7a4(void);
u32 r7u_world_003ad7cc(void);
u32 r7u_world_003ad7dc(void);
float r7u_world_003ad7e4(void);
float r7u_world_003ad7ec(void);
float r7u_world_003ad7f4(void);
float r7u_world_003ad7fc(void);
float r7u_world_003ad804(void);
float r7u_world_003ad80c(void);
u32 r7u_world_003b4078(void);
u32 r7u_world_003b4178(void);
u32 r7u_world_003b4190(void);
u32 r7u_world_003b4198(void);
u32 r7u_world_003b41a0(void);
u32 r7u_world_003b41a8(void);
u32 r7u_world_003b41b0(void);
u32 r7u_world_003b41b8(void);
u32 r7u_world_003b41c0(void);
u32 r7u_world_003b41c8(void);
u32 r7u_world_003b41d0(void);
u32 r7u_world_003b41d8(void);
u32 r7u_world_003b41e0(void);
float r7u_world_003b41e8(void);
u32 r7u_world_003b4478(void);
u32 r7u_world_003b53dc(void);
u32 r7u_world_003b53e4(void);
u32 r7u_world_003b53f4(R7uObj_003b53f4_value *value);
u32 r7u_world_003b53fc(R7uObj_003b53fc_value *value);
u32 r7u_world_003b6480(void);
u32 r7u_world_003b6490(void);
u32 r7u_world_003b83fc(void);
u32 r7u_world_003b8404(void);
u32 r7u_world_003b8414(void);
u32 r7u_world_003b841c(void);
u32 r7u_world_003b842c(void);
u32 r7u_world_003b8434(void);
u32 r7u_world_003b8444(void);
u32 r7u_world_003b844c(void);
u32 r7u_world_003b845c(void);
u32 r7u_world_003b8464(void);
u32 r7u_world_003b8474(void);
u32 r7u_world_003b847c(void);
u32 r7u_world_003b848c(void);
u32 r7u_world_003b8494(void);
u32 r7u_world_003b84a4(void);
u32 r7u_world_003b84ac(void);
u32 r7u_world_003b84bc(void);
u32 r7u_world_003b84c4(void);
u32 r7u_world_003b84d4(void);
u32 r7u_world_003b84dc(void);
u32 r7u_world_003b84ec(void);
u32 r7u_world_003b84f4(void);
u32 r7u_world_003b8504(void);
u32 r7u_world_003b850c(void);
u32 r7u_world_003b851c(void);
u32 r7u_world_003b8524(void);
u32 r7u_world_003b8534(void);
u32 r7u_world_003b853c(void);
u32 r7u_world_003b854c(void);
u32 r7u_world_003b8554(void);
u32 r7u_world_003b85e8(R7uObj_003b85e8_value *value);
u32 r7u_world_003b85f0(R7uObj_003b85f0_value *value);
u32 r7u_world_003b865c(R7uObj_003b865c_value *value);
u32 r7u_world_003b8664(R7uObj_003b8664_value *value);
u32 r7u_world_003b88bc(void);
u32 r7u_world_003b88c4(void);
u32 r7u_world_003b88d4(void);
u32 r7u_world_003b88dc(void);
u32 r7u_world_003b88ec(void);
u32 r7u_world_003b88f4(void);
u32 r7u_world_003b8904(void);
u32 r7u_world_003b890c(void);
u32 r7u_world_003b891c(void);
u32 r7u_world_003b8924(void);
u32 r7u_world_003b8934(void);
u32 r7u_world_003b893c(void);
u32 r7u_world_003b894c(void);
u32 r7u_world_003b8954(void);
u32 r7u_world_003b8964(void);
u32 r7u_world_003b896c(void);
u32 r7u_world_003b897c(void);
u32 r7u_world_003b8984(void);
u32 r7u_world_003b8994(void);
u32 r7u_world_003b899c(void);
u32 r7u_world_003b89ac(void);
u32 r7u_world_003b89b4(void);
u64 r7u_world_003b808c(R7uObj_003b808c_object *object);
u8 *r7u_world_003b6538(void *object1);
u8 *r7u_world_003b8044(s32 value);
u32 r7u_world_003aa048(R7uObj_003aa048_value *value);
GT_PTR32(void) *r7u_world_003a93b0(void);
GT_PTR32(void) *r7u_world_003a94c8(void);
GT_PTR32(void) *r7u_world_003a9dd4(void);
GT_PTR32(void) *r7u_world_003aa140(void);
GT_PTR32(void) *r7u_world_003aa848(void);
GT_PTR32(void) *r7u_world_003b4624(void);
GT_PTR32(void) *r7u_world_003b5078(void);
GT_PTR32(void) *r7u_world_003b52dc(void);
GT_PTR32(void) *r7u_world_003b6984(void);
GT_PTR32(void) *r7u_world_003b69fc(void);
GT_PTR32(void) *r7u_world_003b7880(void);
GT_PTR32(void) *r7u_world_003b8fbc(void);
GT_PTR32(void) *r7u_world_003bffe4(void);
void *r7u_world_003ace20(void *value, void *value2);
void *r7u_world_003ace4c(void *value, void *value2);
void *r7u_world_003ace78(void *value, void *value2);
void *r7u_world_003acea4(void *value, void *value2);
void *r7u_world_003aced0(void *value, void *value2);
void *r7u_world_003acefc(void *value, void *value2);
void *r7u_world_003ad5e4(void *value, void *value2);
void *r7u_world_003ad610(void *value, void *value2);
void *r7u_world_003ad63c(void *value, void *value2);
void *r7u_world_003ad668(void *value, void *value2);
void *r7u_world_003ad694(void *value, void *value2);
void *r7u_world_003ad6c0(void *value, void *value2);
void *r7u_world_003ad814(void *value, void *value2);
void *r7u_world_003ad840(void *value, void *value2);
void *r7u_world_003ad86c(void *value, void *value2);
void *r7u_world_003ad898(void *value, void *value2);
void *r7u_world_003ad8c4(void *value, void *value2);
void *r7u_world_003ad8f0(void *value, void *value2);
void *r7u_world_003b4abc(void *value, void *value2);
void *r7u_world_003b4ae8(void *value, void *value2);
void *r7u_world_003b4b14(void *value, void *value2);
void *r7u_world_003b4b40(void *value, void *value2);
void *r7u_world_003b4b6c(void *value, void *value2);
void *r7u_world_003b4b98(void *value, void *value2);
void *r7u_world_003b4cfc(void *value, void *value2);
void *r7u_world_003b4d28(void *value, void *value2);
void *r7u_world_003b4e14(void *value, void *value2);
void *r7u_world_003b4e40(void *value, void *value2);
void fn_str_smokelightsetting_003b59c4(void);
void fn_str_smokesetting_003b57b0(void);
void *r7u_world_003a9228(R7uObj_003a9228_object *object);
void *r7u_world_003a926c(R7uObj_003a926c_object *object);
void *r7u_world_003a92b0(R7uObj_003a92b0_object *object);
void *r7u_world_003a92f4(R7uObj_003a92f4_object *object);
void r7u_world_003a9338(R7uObj_003a9338_object *object);
void r7u_world_003a9348(R7uObj_003a9348_object *object);
void r7u_world_003a9428(R7uObj_003a9428_object *object);
void r7u_world_003a9438(R7uObj_003a9438_object *object);
void r7u_world_003a9448(R7uObj_003a9448_object *object);
void r7u_world_003a9458(R7uObj_003a9458_object *object);
void r7u_world_003a9468(R7uObj_003a9468_object *object);
void r7u_world_003a9478(R7uObj_003a9478_object *object);
void r7u_world_003a9488(R7uObj_003a9488_object *object);
void r7u_world_003a9498(R7uObj_003a9498_object *object);
void r7u_world_003a9540(R7uObj_003a9540_value *value);
void r7u_world_003a9548(R7uObj_003a9548_object *object);
void r7u_world_003a9558(R7uObj_003a9558_object *object);
void r7u_world_003a96bc(R7uObj_003a96bc_object *object);
void r7u_world_003a96cc(R7uObj_003a96cc_object *object);
void r7u_world_003a9900(R7uObj_003a9900_object *object);
void r7u_world_003a9910(R7uObj_003a9910_object *object);
void r7u_world_003a9920(R7uObj_003a9920_object *object);
void r7u_world_003a9930(R7uObj_003a9930_object *object);
void r7u_world_003a9bfc(R7uObj_003a9bfc_object *object);
void r7u_world_003a9c0c(R7uObj_003a9c0c_object *object);
void r7u_world_003a9c1c(R7uObj_003a9c1c_object *object);
void r7u_world_003a9c2c(R7uObj_003a9c2c_object *object);
void r7u_world_003a9c3c(R7uObj_003a9c3c_object *object);
void r7u_world_003a9c4c(R7uObj_003a9c4c_object *object);
void r7u_world_003a9c5c(void);
void r7u_world_003a9c64(void);
void r7u_world_003a9c74(void);
void r7u_world_003a9c7c(void);
void r7u_world_003a9c84(void);
void r7u_world_003a9c8c(void);
void r7u_world_003a9c94(void);
void r7u_world_003a9c9c(void);
void r7u_world_003a9ca4(void);
void r7u_world_003a9cbc(void);
void r7u_world_003a9ccc(void);
void r7u_world_003a9cd4(void);
void r7u_world_003a9cdc(void);
void r7u_world_003a9ce4(void);
void r7u_world_003a9cec(void);
void r7u_world_003a9cfc(void);
void r7u_world_003a9d14(void);
void r7u_world_003a9d1c(void);
void r7u_world_003a9d24(void);
void r7u_world_003a9d2c(R7uObj_003a9d2c_object *object);
void r7u_world_003a9d3c(R7uObj_003a9d3c_object *object);
void r7u_world_003a9d4c(R7uObj_003a9d4c_value *value, u8 value2);
void r7u_world_003a9d5c(R7uObj_003a9d5c_object *object);
void r7u_world_003a9d6c(R7uObj_003a9d6c_object *object);
void r7u_world_003a9d7c(void);
void r7u_world_003a9d94(R7uObj_003a9d94_object *object);
void r7u_world_003a9da4(R7uObj_003a9da4_object *object);
void r7u_world_003a9e4c(R7uObj_003a9e4c_object *object);
void r7u_world_003a9e5c(R7uObj_003a9e5c_object *object);
void r7u_world_003a9e74(s32 value);
void r7u_world_003a9e7c(R7uObj_003a9e7c_object *object);
void r7u_world_003a9e8c(R7uObj_003a9e8c_object *object);
void r7u_world_003a9e9c(R7uObj_003a9e9c_object *object);
void r7u_world_003a9eac(R7uObj_003a9eac_object *object);
void r7u_world_003a9eec(void);
void r7u_world_003a9ef4(void);
void r7u_world_003a9f2c(void);
void r7u_world_003a9f84(u32 value, R7uObj_003a9f84_object2 *object2, R7uObj_003a9f84_object3 *object3);
void r7u_world_003a9f90(void);
void r7u_world_003a9fd0(void);
void r7u_world_003a9fd8(R7uObj_003a9fd8_object *object);
void r7u_world_003a9fe8(R7uObj_003a9fe8_object *object);
void r7u_world_003a9ff8(R7uObj_003a9ff8_object *object);
void r7u_world_003aa008(R7uObj_003aa008_object *object);
void r7u_world_003aa018(R7uObj_003aa018_object *object);
void r7u_world_003aa038(R7uObj_003aa038_value *value, u32 value2);
void r7u_world_003aa040(R7uObj_003aa040_value *value, u8 value2);
u32 r7u_world_003aa05c(s32 value);
void r7u_world_003aa0bc(R7uObj_003aa0bc_object *object);
void r7u_world_003aa100(R7uObj_003aa100_object *object);
void r7u_world_003aa110(R7uObj_003aa110_object *object);
void r7u_world_003aa1b8(R7uObj_003aa1b8_object *object);
void r7u_world_003aa1c8(R7uObj_003aa1c8_object *object);
void r7u_world_003aa1d8(R7uObj_003aa1d8_object *object);
void r7u_world_003aa38c(s32 value, u32 value2, u32 value3, u32 value4, float fvalue5, float fvalue6, float fvalue7);
void r7u_world_003aa394(s32 value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9);
void r7u_world_003aa4ec(R7uObj_003aa4ec_object *object);
void r7u_world_003aa508(R7uObj_003aa508_object *object);
void r7u_world_003aa524(R7uObj_003aa524_object *object);
void r7u_world_003aa534(R7uObj_003aa534_object *object);
void r7u_world_003aa554(R7uObj_003aa554_object *object);
void r7u_world_003aa564(R7uObj_003aa564_object *object);
void r7u_world_003aa574(R7uObj_003aa574_object *object);
void r7u_world_003aa688(R7uObj_003aa688_object *object);
void r7u_world_003aa804(R7uObj_003aa804_object *object);
void r7u_world_003aa814(R7uObj_003aa814_object *object);
void r7u_world_003aa8c0(R7uObj_003aa8c0_object *object);
void r7u_world_003aa8d0(R7uObj_003aa8d0_object *object);
void r7u_world_003aabac(R7uObj_003aabac_object *object);
void r7u_world_003aabbc(R7uObj_003aabbc_object *object);
void r7u_world_003aabcc(void);
void r7u_world_003aabd4(void);
void r7u_world_003aabdc(void);
void r7u_world_003aabe4(void);
void r7u_world_003aabf4(void);
void r7u_world_003aabfc(void);
void r7u_world_003aac04(R7uObj_003aac04_object *object);
void r7u_world_003aac14(R7uObj_003aac14_object *object);
void r7u_world_003aac24(R7uObj_003aac24_object *object);
void r7u_world_003aac34(R7uObj_003aac34_object *object);
u32 r7u_world_003aad0c(R7uObj_003aad0c_value *value);
void r7u_world_003acac0(R7uObj_003acac0_object *object);
void r7u_world_003acad0(R7uObj_003acad0_object *object);
void r7u_world_003acae0(R7uObj_003acae0_object *object);
void r7u_world_003acaf0(R7uObj_003acaf0_object *object);
void r7u_world_003acb00(R7uObj_003acb00_object *object);
void r7u_world_003acb10(R7uObj_003acb10_object *object);
void r7u_world_003acb20(R7uObj_003acb20_object *object);
void r7u_world_003acb30(R7uObj_003acb30_object *object);
void r7u_world_003acb40(R7uObj_003acb40_object *object);
void r7u_world_003acb50(R7uObj_003acb50_object *object);
void r7u_world_003acb60(R7uObj_003acb60_object *object);
void r7u_world_003acb70(R7uObj_003acb70_object *object);
void r7u_world_003acb80(R7uObj_003acb80_object *object);
void r7u_world_003acb90(R7uObj_003acb90_object *object);
void r7u_world_003acba0(R7uObj_003acba0_object *object);
void r7u_world_003acbb0(R7uObj_003acbb0_object *object);
void r7u_world_003acbc0(R7uObj_003acbc0_object *object);
void r7u_world_003acbd0(R7uObj_003acbd0_object *object);
void r7u_world_003acbf0(void);
void r7u_world_003acbf8(void);
void r7u_world_003acc08(R7uObj_003acc08_object *object);
void r7u_world_003acc18(R7uObj_003acc18_object *object);
u32 r7u_world_003acc28(void *object1);
void r7u_world_003ad534(void);
void r7u_world_003ad710(R7uObj_003ad710_object *object);
void r7u_world_003ad720(R7uObj_003ad720_object *object);
void r7u_world_003ad738(void);
void r7u_world_003ad794(void);
void r7u_world_003ad7ac(R7uObj_003ad7ac_object *object);
void r7u_world_003ad7bc(R7uObj_003ad7bc_object *object);
void r7u_world_003ad7d4(void);
void r7u_world_003b4068(R7uObj_003b4068_object *object);
void r7u_world_003b4080(R7uObj_003b4080_object *object);
void r7u_world_003b40a8(R7uObj_003b40a8_object *object);
extern u32 r7u_callee_000c0eb0(void *);
extern u32 r7u_callee_000c0f94(void *);
u32 r7u_world_003b40dc(u8 *value);
u32 r7u_world_003b40f4(u8 *value);
u32 r7u_world_003b4104(s32 value, u32 value2, void *object3);
void r7u_world_003b4124(R7uObj_003b4124_object *object);
void r7u_world_003b4158(R7uObj_003b4158_object *object);
void r7u_world_003b4168(R7uObj_003b4168_object *object);
void r7u_world_003b4180(void);
void r7u_world_003b4188(void);
void r7u_world_003b41f0(void);
void r7u_world_003b41f8(R7uObj_003b41f8_object *object);
void r7u_world_003b4208(R7uObj_003b4208_object *object);
void r7u_world_003b4218(R7uObj_003b4218_object *object);
void r7u_world_003b4228(R7uObj_003b4228_object *object);
void r7u_world_003b4238(R7uObj_003b4238_object *object);
void r7u_world_003b4248(void);
void r7u_world_003b4250(void);
void r7u_world_003b4258(void);
void r7u_world_003b4260(void);
void r7u_world_003b4268(void);
void r7u_world_003b4270(R7uObj_003b4270_object *object);
void r7u_world_003b4280(u32 value, u32 value2);
void *r7u_world_003b42ac(R7uObj_003b42ac_object *object);
void r7u_world_003b42f0(R7uObj_003b42f0_object *object);
void r7u_world_003b4300(void);
void r7u_world_003b4308(void);
void r7u_world_003b4310(void);
void r7u_world_003b4318(void);
void r7u_world_003b4320(void);
void r7u_world_003b4328(u32 value, u32 value2);
void r7u_world_003b4354(R7uObj_003b4354_object *object);
void *r7u_world_003b4364(R7uObj_003b4364_object *object);
void r7u_world_003b43a8(R7uObj_003b43a8_object *object);
void r7u_world_003b43b8(void);
void r7u_world_003b43c0(void);
void r7u_world_003b43c8(void);
void r7u_world_003b43d0(void);
void r7u_world_003b43d8(R7uObj_003b43d8_object *object);
void r7u_world_003b43e8(u32 value, u32 value2);
void *r7u_world_003b4414(R7uObj_003b4414_object *object);
void r7u_world_003b4458(R7uObj_003b4458_object *object);
void r7u_world_003b4468(R7uObj_003b4468_object *object);
void r7u_world_003b4480(R7uObj_003b4480_object *object);
void r7u_world_003b4490(R7uObj_003b4490_object *object);
void r7u_world_003b44a0(R7uObj_003b44a0_object *object);
void r7u_world_003b44b0(R7uObj_003b44b0_object *object);
void r7u_world_003b44c0(R7uObj_003b44c0_object *object);
void r7u_world_003b44d0(R7uObj_003b44d0_object *object);
void r7u_world_003b44e0(R7uObj_003b44e0_object *object);
void r7u_world_003b44f0(R7uObj_003b44f0_object *object);
void r7u_world_003b4500(u32 value, u32 value2);
void r7u_world_003b4580(R7uObj_003b4580_object *object);
void r7u_world_003b4590(R7uObj_003b4590_object *object);
void r7u_world_003b45a0(R7uObj_003b45a0_object *object);
void r7u_world_003b45b0(R7uObj_003b45b0_object *object);
void r7u_world_003b45c0(R7uObj_003b45c0_object *object);
void r7u_world_003b45d0(R7uObj_003b45d0_object *object);
void r7u_world_003b45e0(u32 value, s32 value2);
void r7u_world_003b469c(R7uObj_003b469c_object *object);
void r7u_world_003b46ac(R7uObj_003b46ac_object *object);
void r7u_world_003b46c4(R7uObj_003b46c4_object *object);
void r7u_world_003b46d4(R7uObj_003b46d4_object *object);
u32 r7u_world_003b46e4(R7uObj_003b46e4_object *object);
void r7u_world_003b4730(R7uObj_003b4730_object *object);
void r7u_world_003b4740(R7uObj_003b4740_object *object);
void r7u_world_003b4750(void);
void r7u_world_003b4bc4(R7uObj_003b4bc4_object *object);
void r7u_world_003b4bd4(R7uObj_003b4bd4_object *object);
void r7u_world_003b4c5c(u32 value, R7uObj_003b4c5c_object2 *object2);
void r7u_world_003b4cdc(R7uObj_003b4cdc_object *object);
void r7u_world_003b4cec(R7uObj_003b4cec_object *object);
void r7u_world_003b4d54(R7uObj_003b4d54_object *object);
void r7u_world_003b4e6c(void);
void r7u_world_003b4e74(void);
void r7u_world_003b4e7c(void);
void r7u_world_003b4e84(void);
void r7u_world_003b4e8c(R7uObj_003b4e8c_object *object);
void r7u_world_003b4e9c(R7uObj_003b4e9c_object *object);
void r7u_world_003b4ef4(R7uObj_003b4ef4_object *object);
void r7u_world_003b4f04(R7uObj_003b4f04_object *object);
void r7u_world_003b50f0(R7uObj_003b50f0_object *object);
void r7u_world_003b5100(R7uObj_003b5100_object *object);
void r7u_world_003b5110(R7uObj_003b5110_object *object);
void r7u_world_003b5120(R7uObj_003b5120_object *object);
void r7u_world_003b5174(void);
void r7u_world_003b517c(void);
void r7u_world_003b5184(void);
void r7u_world_003b518c(void);
void r7u_world_003b520c(R7uObj_003b520c_object *object);
void r7u_world_003b521c(R7uObj_003b521c_object *object);
void r7u_world_003b5298(u32 value, void *value2);
void r7u_world_003b5354(R7uObj_003b5354_object *object);
void r7u_world_003b5364(R7uObj_003b5364_object *object);
void r7u_world_003b53ec(void);
void r7u_world_003b5404(void);
void r7u_world_003b540c(u32 value, R7uObj_003b540c_value2 *value2);
void r7u_world_003b541c(u32 value, R7uObj_003b541c_value2 *value2);
void r7u_world_003b5444(u32 value, R7uObj_003b5444_object2 *object2, R7uObj_003b5444_object3 *object3);
void r7u_world_003b5450(u32 value, R7uObj_003b5450_value2 *value2);
void r7u_world_003b5460(u32 value, R7uObj_003b5460_value2 *value2);
void r7u_world_003b5488(u32 value, R7uObj_003b5488_object2 *object2, R7uObj_003b5488_object3 *object3);
void r7u_world_003b55ec(R7uObj_003b55ec_object *object);
void r7u_world_003b55fc(R7uObj_003b55fc_object *object);
void r7u_world_003b560c(R7uObj_003b560c_object *object);
void r7u_world_003b561c(R7uObj_003b561c_object *object);
void r7u_world_003b562c(R7uObj_003b562c_object *object);
void r7u_world_003b563c(R7uObj_003b563c_object *object);
void *r7u_world_003b5718(R7uObj_003b5718_object *object, u32 value2);
void r7u_world_003b576c(R7uObj_003b576c_object *object, u32 value2, u32 value3);
void r7u_world_003b5840(R7uObj_003b5840_object *object);
void r7u_world_003b5850(R7uObj_003b5850_object *object);
void *r7u_world_003b592c(R7uObj_003b592c_object *object, u32 value2);
void r7u_world_003b5980(R7uObj_003b5980_object *object, u32 value2, u32 value3);
void r7u_world_003b5ae4(R7uObj_003b5ae4_object *object);
void r7u_world_003b5af4(R7uObj_003b5af4_object *object);
void r7u_world_003b5b90(R7uObj_003b5b90_object *object);
void r7u_world_003b5ba0(R7uObj_003b5ba0_object *object);
void r7u_world_003b6074(R7uObj_003b6074_object *object);
void r7u_world_003b6084(R7uObj_003b6084_object *object);
void r7u_world_003b6094(void);
void r7u_world_003b619c(R7uObj_003b619c_object *object);
void r7u_world_003b61ac(R7uObj_003b61ac_object *object);
void r7u_world_003b61bc(R7uObj_003b61bc_object *object);
void r7u_world_003b61cc(R7uObj_003b61cc_object *object);
void r7u_world_003b61dc(void);
void r7u_world_003b62d0(R7uObj_003b62d0_object *object);
void r7u_world_003b62e0(R7uObj_003b62e0_object *object);
void r7u_world_003b6338(R7uObj_003b6338_object *object);
void r7u_world_003b6348(R7uObj_003b6348_object *object);
void r7u_world_003b6358(R7uObj_003b6358_object *object);
void r7u_world_003b6368(R7uObj_003b6368_object *object);
void r7u_world_003b6378(R7uObj_003b6378_object *object);
void r7u_world_003b6400(R7uObj_003b6400_object *object);
void r7u_world_003b6410(R7uObj_003b6410_object *object);
void r7u_world_003b6420(R7uObj_003b6420_object *object);
void r7u_world_003b6430(u32 value, R7uObj_003b6430_object2 *object2);
void r7u_world_003b6460(R7uObj_003b6460_object *object);
void r7u_world_003b6470(R7uObj_003b6470_object *object);
void r7u_world_003b6488(void);
void r7u_world_003b6498(R7uObj_003b6498_object *object);
void r7u_world_003b64a8(R7uObj_003b64a8_object *object);
void r7u_world_003b64b8(void);
void r7u_world_003b64c0(void);
void r7u_world_003b64c8(void);
void r7u_world_003b64d0(void);
void r7u_world_003b64d8(void);
void r7u_world_003b64e0(void);
void r7u_world_003b64e8(void);
void r7u_world_003b64f0(void);
void r7u_world_003b64f8(void);
void r7u_world_003b6500(void);
void r7u_world_003b6508(void);
void r7u_world_003b6510(void);
void r7u_world_003b6518(R7uObj_003b6518_object *object);
void r7u_world_003b6528(R7uObj_003b6528_object *object);
void r7u_world_003b654c(R7uObj_003b654c_value *value, u32 value2);
void r7u_world_003b655c(R7uObj_003b655c_value *value);
void r7u_world_003b65b0(R7uObj_003b65b0_object *object);
void r7u_world_003b65c0(R7uObj_003b65c0_object *object);
void r7u_world_003b65d0(R7uObj_003b65d0_object *object);
void r7u_world_003b65e0(R7uObj_003b65e0_object *object);
void r7u_world_003b6fc8(R7uObj_003b6fc8_object *object);
void r7u_world_003b6fd8(R7uObj_003b6fd8_object *object);
void r7u_world_003b6fe8(R7uObj_003b6fe8_object *object);
void r7u_world_003b6ff8(R7uObj_003b6ff8_object *object);
void r7u_world_003b7694(R7uObj_003b7694_value *value);
void r7u_world_003b76a8(R7uObj_003b76a8_object *object);
void r7u_world_003b76b8(R7uObj_003b76b8_object *object);
void r7u_world_003b7ce8(R7uObj_003b7ce8_object *object);
void r7u_world_003b7cf8(R7uObj_003b7cf8_object *object);
void r7u_world_003b7e24(R7uObj_003b7e24_object *object);
void r7u_world_003b7e34(R7uObj_003b7e34_object *object);
void r7u_world_003b7e44(R7uObj_003b7e44_object *object);
void r7u_world_003b7f94(R7uObj_003b7f94_object *object);
void r7u_world_003b7fa4(R7uObj_003b7fa4_object *object);
void r7u_world_003b7fb4(R7uObj_003b7fb4_object *object);
void r7u_world_003b7fc4(R7uObj_003b7fc4_object *object);
void r7u_world_003b7fd4(R7uObj_003b7fd4_object *object);
void r7u_world_003b7fe4(R7uObj_003b7fe4_object *object);
void r7u_world_003b7ff4(R7uObj_003b7ff4_object *object);
void r7u_world_003b8004(R7uObj_003b8004_object *object);
void r7u_world_003b8014(R7uObj_003b8014_object *object);
void r7u_world_003b8024(R7uObj_003b8024_object *object);
void r7u_world_003b8034(R7uObj_003b8034_object *object);
void r7u_world_003b8064(s32 value, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, float fvalue8);
void r7u_world_003b806c(R7uObj_003b806c_object *object);
void r7u_world_003b807c(R7uObj_003b807c_object *object);
void r7u_world_003b80a0(R7uObj_003b80a0_object *object);
void r7u_world_003b80e4(u32 value, R7uObj_003b80e4_value2 *value2);
void r7u_world_003b80f4(u32 value, R7uObj_003b80f4_value2 *value2);
void r7u_world_003b811c(u32 value, R7uObj_003b811c_object2 *object2, R7uObj_003b811c_object3 *object3);
void r7u_world_003b8130(u32 value, R7uObj_003b8130_value2 *value2);
void r7u_world_003b8140(u32 value, R7uObj_003b8140_value2 *value2);
void r7u_world_003b8168(u32 value, R7uObj_003b8168_object2 *object2, R7uObj_003b8168_object3 *object3);
void r7u_world_003b817c(u32 value, R7uObj_003b817c_value2 *value2);
void r7u_world_003b818c(u32 value, R7uObj_003b818c_value2 *value2);
void r7u_world_003b81b4(u32 value, R7uObj_003b81b4_object2 *object2, R7uObj_003b81b4_object3 *object3);
void r7u_world_003b81c0(u32 value, R7uObj_003b81c0_value2 *value2);
void r7u_world_003b81d0(u32 value, R7uObj_003b81d0_value2 *value2);
void r7u_world_003b81f8(u32 value, R7uObj_003b81f8_object2 *object2, R7uObj_003b81f8_object3 *object3);
void r7u_world_003b8204(u32 value, R7uObj_003b8204_value2 *value2);
void r7u_world_003b8214(u32 value, R7uObj_003b8214_value2 *value2);
void r7u_world_003b823c(u32 value, R7uObj_003b823c_object2 *object2, R7uObj_003b823c_object3 *object3);
void r7u_world_003b8248(u32 value, R7uObj_003b8248_value2 *value2);
void r7u_world_003b8258(u32 value, R7uObj_003b8258_value2 *value2);
void r7u_world_003b8280(u32 value, R7uObj_003b8280_object2 *object2, R7uObj_003b8280_object3 *object3);
void r7u_world_003b828c(u32 value, R7uObj_003b828c_value2 *value2);
void r7u_world_003b829c(u32 value, R7uObj_003b829c_value2 *value2);
void r7u_world_003b82c4(u32 value, R7uObj_003b82c4_object2 *object2, R7uObj_003b82c4_object3 *object3);
void r7u_world_003b82d0(u32 value, R7uObj_003b82d0_value2 *value2);
void r7u_world_003b82e0(u32 value, R7uObj_003b82e0_value2 *value2);
void r7u_world_003b8308(u32 value, R7uObj_003b8308_object2 *object2, R7uObj_003b8308_object3 *object3);
void r7u_world_003b8314(u32 value, R7uObj_003b8314_value2 *value2);
void r7u_world_003b8324(u32 value, R7uObj_003b8324_value2 *value2);
void r7u_world_003b8374(u32 value, R7uObj_003b8374_value2 *value2);
void r7u_world_003b8384(u32 value, R7uObj_003b8384_value2 *value2);
void r7u_world_003b840c(void);
void r7u_world_003b8424(void);
void r7u_world_003b843c(void);
void r7u_world_003b8454(void);
void r7u_world_003b846c(void);
void r7u_world_003b8484(void);
void r7u_world_003b849c(void);
void r7u_world_003b84b4(void);
void r7u_world_003b84cc(void);
void r7u_world_003b84e4(void);
void r7u_world_003b84fc(void);
void r7u_world_003b8514(void);
void r7u_world_003b852c(void);
void r7u_world_003b8544(void);
void r7u_world_003b855c(void);
void r7u_world_003b8564(u32 value, R7uObj_003b8564_value2 *value2);
void r7u_world_003b8574(u32 value, R7uObj_003b8574_value2 *value2);
void r7u_world_003b8584(u32 value, R7uObj_003b8584_value2 *value2);
void r7u_world_003b85ac(u32 value, R7uObj_003b85ac_object2 *object2, R7uObj_003b85ac_object3 *object3);
void r7u_world_003b85f8(void);
void r7u_world_003b8600(u32 value, R7uObj_003b8600_value2 *value2);
void r7u_world_003b8610(u32 value, R7uObj_003b8610_value2 *value2);
void r7u_world_003b8638(u32 value, R7uObj_003b8638_object2 *object2, R7uObj_003b8638_object3 *object3);
void r7u_world_003b866c(void);
void r7u_world_003b8674(u32 value, R7uObj_003b8674_value2 *value2);
void r7u_world_003b8684(u32 value, R7uObj_003b8684_value2 *value2);
void r7u_world_003b86ac(u32 value, R7uObj_003b86ac_object2 *object2, R7uObj_003b86ac_object3 *object3);
void r7u_world_003b86d8(u32 value, R7uObj_003b86d8_value2 *value2);
void r7u_world_003b86e8(u32 value, R7uObj_003b86e8_value2 *value2);
void *r7u_world_003b8794(u32 value, void *value2, void *value3);
void r7u_world_003b88cc(void);
void r7u_world_003b88e4(void);
void r7u_world_003b88fc(void);
void r7u_world_003b8914(void);
void r7u_world_003b892c(void);
void r7u_world_003b8944(void);
void r7u_world_003b895c(void);
void r7u_world_003b8974(void);
void r7u_world_003b898c(void);
void r7u_world_003b89a4(void);
void r7u_world_003b89bc(void);
void r7u_world_003b8fa0(R7uObj_003b8fa0_object *object);
void *r7u_world_003b90e4(R7uObj_003b90e4_object *object, u32 value2);
void r7u_world_003b9380(R7uObj_003b9380_object *object, u32 value2, u32 value3, u32 value4);
void r7u_world_003b9598(R7uObj_003b9598_object *object);
void r7u_world_003b95d0(R7uObj_003b95d0_object *object);
void r7u_world_003b96e4(R7uObj_003b96e4_object *object);
void r7u_world_003b96f4(R7uObj_003b96f4_object *object);
void r7u_world_003b977c(R7uObj_003b977c_object *object);
void r7u_world_003b978c(R7uObj_003b978c_object *object);
void *r7u_world_003b9948(u32 value, void *value2, void *value3);
void *r7u_world_003b99cc(s32 value, void *object2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8);
void r7u_world_003be50c(R7uObj_003be50c_object *object);
void r7u_world_003be51c(R7uObj_003be51c_object *object);
void r7u_world_003be52c(R7uObj_003be52c_object *object);
void r7u_world_003be53c(R7uObj_003be53c_object *object);
void r7u_world_003be54c(R7uObj_003be54c_object *object);
void r7u_world_003be55c(R7uObj_003be55c_object *object);
void r7u_world_003be56c(R7uObj_003be56c_object *object);
void r7u_world_003be57c(R7uObj_003be57c_object *object);
void r7u_world_003be58c(R7uObj_003be58c_object *object);
void r7u_world_003be59c(R7uObj_003be59c_object *object);
void r7u_world_003be5ac(R7uObj_003be5ac_object *object);
void r7u_world_003be5bc(R7uObj_003be5bc_object *object);
void r7u_world_003be5cc(R7uObj_003be5cc_object *object);
void r7u_world_003be5dc(R7uObj_003be5dc_object *object);
void r7u_world_003be5ec(R7uObj_003be5ec_object *object);
void r7u_world_003be5fc(R7uObj_003be5fc_object *object);
void r7u_world_003be60c(R7uObj_003be60c_object *object);
void r7u_world_003be61c(R7uObj_003be61c_object *object);
void r7u_world_003be62c(R7uObj_003be62c_object *object);
void r7u_world_003be63c(R7uObj_003be63c_object *object);
void r7u_world_003be64c(R7uObj_003be64c_object *object, u32 value2, u32 value3);
void r7u_world_003be690(R7uObj_003be690_object *object);
void r7u_world_003be6a0(R7uObj_003be6a0_object *object);
void r7u_world_003bef74(R7uObj_003bef74_object *object);
void r7u_world_003bef84(R7uObj_003bef84_object *object);
void r7u_world_003bef94(R7uObj_003bef94_object *object);
void r7u_world_003befa4(R7uObj_003befa4_object *object);
void r7u_world_003befb4(R7uObj_003befb4_object *object);
void r7u_world_003befc4(R7uObj_003befc4_object *object);
void r7u_world_003befd4(R7uObj_003befd4_object *object);
void r7u_world_003befe4(R7uObj_003befe4_object *object);
void r7u_world_003beff4(R7uObj_003beff4_object *object);
void r7u_world_003bf004(R7uObj_003bf004_object *object);
void r7u_world_003bf014(R7uObj_003bf014_object *object);
void r7u_world_003bf024(R7uObj_003bf024_object *object);
void r7u_world_003bf034(R7uObj_003bf034_object *object);
void r7u_world_003bf044(R7uObj_003bf044_object *object);
void r7u_world_003bf054(R7uObj_003bf054_object *object);
void r7u_world_003bf064(R7uObj_003bf064_object *object);
void r7u_world_003bf518(R7uObj_003bf518_object *object);
void r7u_world_003bf528(R7uObj_003bf528_object *object);
void r7u_world_003bf5b4(R7uObj_003bf5b4_object *object);
void r7u_world_003bf5c4(R7uObj_003bf5c4_object *object);
void r7u_world_003bf650(R7uObj_003bf650_object *object);
void r7u_world_003bf660(R7uObj_003bf660_object *object);
void r7u_world_003bf6e4(R7uObj_003bf6e4_object *object);
void r7u_world_003bf6f4(R7uObj_003bf6f4_object *object);
void r7u_world_003bf778(R7uObj_003bf778_object *object);
void r7u_world_003bf788(R7uObj_003bf788_object *object);
void r7u_world_003bf80c(R7uObj_003bf80c_object *object);
void r7u_world_003bf81c(R7uObj_003bf81c_object *object);
void r7u_world_003bf8a0(R7uObj_003bf8a0_object *object);
void r7u_world_003bf8b0(R7uObj_003bf8b0_object *object);
void r7u_world_003bf934(R7uObj_003bf934_object *object);
void r7u_world_003bf944(R7uObj_003bf944_object *object);
void r7u_world_003bfcc8(R7uObj_003bfcc8_object *object);
void r7u_world_003bfcd8(R7uObj_003bfcd8_object *object);
void r7u_world_003bfd74(R7uObj_003bfd74_object *object);
void r7u_world_003bfd84(R7uObj_003bfd84_object *object);
void r7u_world_003bfe28(R7uObj_003bfe28_object *object);
void r7u_world_003bfe38(R7uObj_003bfe38_object *object);
void r7u_world_003bfef8(R7uObj_003bfef8_object *object);
void r7u_world_003bff08(R7uObj_003bff08_object *object);
void r7u_world_003bffa4(R7uObj_003bffa4_object *object);
void r7u_world_003bffb4(R7uObj_003bffb4_object *object);
void r7u_world_003bffc4(R7uObj_003bffc4_object *object);
void r7u_world_003bffd4(R7uObj_003bffd4_object *object);

typedef void (*R7uFn_void_vp)(void *, void *, void *, void *, void *, void *, float, float, float, float);
typedef void (*R7uFn_void_vp_vp)(void *, void *, void *, float);
typedef void (*R7uFn_void_void)(void);
typedef void * (*R7uFn_vp_u32_u32)(u32, u32);
typedef void * (*R7uFn_vp_vp)(void *);

typedef struct R7uObj_003a9358_value2 {
    u8 pad_0[40];
    GT_PTR32(void) f_28;
} R7uObj_003a9358_value2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9358_value2, f_28) == 0x28, "R7uObj_003a9358_value2.f_28");
#endif

typedef struct R7uObj_003a94a8_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003a94a8_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a94a8_object2, f_0) == 0x0, "R7uObj_003a94a8_object2.f_0");
#endif

typedef struct R7uObj_003a9568_object {
    GT_PTR32(void) f_0;
    u8 pad_4[8];
    GT_PTR32(void) f_c;
} R7uObj_003a9568_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9568_object, f_0) == 0x0, "R7uObj_003a9568_object.f_0");
_Static_assert(offsetof(R7uObj_003a9568_object, f_c) == 0xc, "R7uObj_003a9568_object.f_c");
#endif

typedef struct R7uObj_003a9568_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003a9568_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9568_ptr, f_0) == 0x0, "R7uObj_003a9568_ptr.f_0");
_Static_assert(offsetof(R7uObj_003a9568_ptr, f_4) == 0x4, "R7uObj_003a9568_ptr.f_4");
_Static_assert(offsetof(R7uObj_003a9568_ptr, f_8) == 0x8, "R7uObj_003a9568_ptr.f_8");
#endif

typedef struct R7uObj_003a9614_object {
    GT_PTR32(void) f_0;
    u8 pad_4[8];
    GT_PTR32(void) f_c;
} R7uObj_003a9614_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9614_object, f_0) == 0x0, "R7uObj_003a9614_object.f_0");
_Static_assert(offsetof(R7uObj_003a9614_object, f_c) == 0xc, "R7uObj_003a9614_object.f_c");
#endif

typedef struct R7uObj_003a9614_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003a9614_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9614_ptr, f_0) == 0x0, "R7uObj_003a9614_ptr.f_0");
_Static_assert(offsetof(R7uObj_003a9614_ptr, f_4) == 0x4, "R7uObj_003a9614_ptr.f_4");
_Static_assert(offsetof(R7uObj_003a9614_ptr, f_8) == 0x8, "R7uObj_003a9614_ptr.f_8");
#endif

typedef struct R7uObj_003a96dc_object {
    GT_PTR32(void) f_0;
    u8 pad_4[13972];
    GT_PTR32(void) f_3698;
    GT_PTR32(void) f_369c;
} R7uObj_003a96dc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a96dc_object, f_0) == 0x0, "R7uObj_003a96dc_object.f_0");
_Static_assert(offsetof(R7uObj_003a96dc_object, f_3698) == 0x3698, "R7uObj_003a96dc_object.f_3698");
_Static_assert(offsetof(R7uObj_003a96dc_object, f_369c) == 0x369c, "R7uObj_003a96dc_object.f_369c");
#endif

typedef struct R7uObj_003a96dc_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003a96dc_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a96dc_ptr2, f_0) == 0x0, "R7uObj_003a96dc_ptr2.f_0");
#endif

typedef struct R7uObj_003a96dc_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003a96dc_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a96dc_ptr, f_0) == 0x0, "R7uObj_003a96dc_ptr.f_0");
#endif

typedef struct R7uObj_003a97f0_object {
    GT_PTR32(void) f_0;
    u8 pad_4[13972];
    GT_PTR32(void) f_3698;
    GT_PTR32(void) f_369c;
} R7uObj_003a97f0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a97f0_object, f_0) == 0x0, "R7uObj_003a97f0_object.f_0");
_Static_assert(offsetof(R7uObj_003a97f0_object, f_3698) == 0x3698, "R7uObj_003a97f0_object.f_3698");
_Static_assert(offsetof(R7uObj_003a97f0_object, f_369c) == 0x369c, "R7uObj_003a97f0_object.f_369c");
#endif

typedef struct R7uObj_003a97f0_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003a97f0_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a97f0_ptr2, f_0) == 0x0, "R7uObj_003a97f0_ptr2.f_0");
#endif

typedef struct R7uObj_003a97f0_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003a97f0_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a97f0_ptr, f_0) == 0x0, "R7uObj_003a97f0_ptr.f_0");
#endif

typedef struct R7uObj_003a9950_object {
    GT_PTR32(void) f_0;
} R7uObj_003a9950_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9950_object, f_0) == 0x0, "R7uObj_003a9950_object.f_0");
#endif

typedef struct R7uObj_003a9950_object2 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
} R7uObj_003a9950_object2;

_Static_assert(offsetof(R7uObj_003a9950_object2, f_0) == 0x0, "R7uObj_003a9950_object2.f_0");
_Static_assert(offsetof(R7uObj_003a9950_object2, f_4) == 0x4, "R7uObj_003a9950_object2.f_4");
_Static_assert(offsetof(R7uObj_003a9950_object2, f_8) == 0x8, "R7uObj_003a9950_object2.f_8");

typedef struct R7uObj_003a9978_object {
    GT_PTR32(void) f_0;
} R7uObj_003a9978_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9978_object, f_0) == 0x0, "R7uObj_003a9978_object.f_0");
#endif

typedef struct R7uObj_003a9978_object2 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003a9978_object2;

_Static_assert(offsetof(R7uObj_003a9978_object2, f_0) == 0x0, "R7uObj_003a9978_object2.f_0");
_Static_assert(offsetof(R7uObj_003a9978_object2, f_4) == 0x4, "R7uObj_003a9978_object2.f_4");
_Static_assert(offsetof(R7uObj_003a9978_object2, f_8) == 0x8, "R7uObj_003a9978_object2.f_8");
_Static_assert(offsetof(R7uObj_003a9978_object2, f_c) == 0xc, "R7uObj_003a9978_object2.f_c");

typedef struct R7uObj_003a99b4_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a99b4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a99b4_object, f_0) == 0x0, "R7uObj_003a99b4_object.f_0");
_Static_assert(offsetof(R7uObj_003a99b4_object, f_4) == 0x4, "R7uObj_003a99b4_object.f_4");
#endif

typedef struct R7uObj_003a99b4_ptr3 {
    GT_PTR32(void) f_0;
} R7uObj_003a99b4_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a99b4_ptr3, f_0) == 0x0, "R7uObj_003a99b4_ptr3.f_0");
#endif

typedef struct R7uObj_003a99b4_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003a99b4_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a99b4_ptr, f_0) == 0x0, "R7uObj_003a99b4_ptr.f_0");
#endif

typedef struct R7uObj_003a99b4_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003a99b4_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a99b4_ptr2, f_0) == 0x0, "R7uObj_003a99b4_ptr2.f_0");
#endif

typedef struct R7uObj_003a9aa8_object {
    GT_PTR32(void) f_0;
} R7uObj_003a9aa8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9aa8_object, f_0) == 0x0, "R7uObj_003a9aa8_object.f_0");
#endif

typedef struct R7uObj_003a9aa8_object2 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003a9aa8_object2;

_Static_assert(offsetof(R7uObj_003a9aa8_object2, f_0) == 0x0, "R7uObj_003a9aa8_object2.f_0");
_Static_assert(offsetof(R7uObj_003a9aa8_object2, f_4) == 0x4, "R7uObj_003a9aa8_object2.f_4");
_Static_assert(offsetof(R7uObj_003a9aa8_object2, f_8) == 0x8, "R7uObj_003a9aa8_object2.f_8");
_Static_assert(offsetof(R7uObj_003a9aa8_object2, f_c) == 0xc, "R7uObj_003a9aa8_object2.f_c");

typedef struct R7uObj_003a9adc_object {
    GT_PTR32(void) f_0;
} R7uObj_003a9adc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9adc_object, f_0) == 0x0, "R7uObj_003a9adc_object.f_0");
#endif

typedef struct R7uObj_003a9adc_object2 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
} R7uObj_003a9adc_object2;

_Static_assert(offsetof(R7uObj_003a9adc_object2, f_0) == 0x0, "R7uObj_003a9adc_object2.f_0");
_Static_assert(offsetof(R7uObj_003a9adc_object2, f_4) == 0x4, "R7uObj_003a9adc_object2.f_4");
_Static_assert(offsetof(R7uObj_003a9adc_object2, f_8) == 0x8, "R7uObj_003a9adc_object2.f_8");

typedef struct R7uObj_003a9b0c_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003a9b0c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9b0c_object, f_0) == 0x0, "R7uObj_003a9b0c_object.f_0");
_Static_assert(offsetof(R7uObj_003a9b0c_object, f_4) == 0x4, "R7uObj_003a9b0c_object.f_4");
#endif

typedef struct R7uObj_003a9b0c_ptr3 {
    GT_PTR32(void) f_0;
} R7uObj_003a9b0c_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9b0c_ptr3, f_0) == 0x0, "R7uObj_003a9b0c_ptr3.f_0");
#endif

typedef struct R7uObj_003a9b0c_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003a9b0c_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9b0c_ptr, f_0) == 0x0, "R7uObj_003a9b0c_ptr.f_0");
#endif

typedef struct R7uObj_003a9b0c_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003a9b0c_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9b0c_ptr2, f_0) == 0x0, "R7uObj_003a9b0c_ptr2.f_0");
#endif

typedef struct R7uObj_003a9db4_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003a9db4_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9db4_object2, f_0) == 0x0, "R7uObj_003a9db4_object2.f_0");
#endif

typedef struct R7uObj_003a9e6c_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003a9e6c_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9e6c_ptr2, f_0) == 0x0, "R7uObj_003a9e6c_ptr2.f_0");
#endif

typedef struct R7uObj_003a9e6c_object {
    GT_PTR32(void) f_0;
    u8 pad_4[80];
    GT_PTR32(void) f_54;
    GT_PTR32(void) f_58;
} R7uObj_003a9e6c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9e6c_object, f_0) == 0x0, "R7uObj_003a9e6c_object.f_0");
_Static_assert(offsetof(R7uObj_003a9e6c_object, f_54) == 0x54, "R7uObj_003a9e6c_object.f_54");
_Static_assert(offsetof(R7uObj_003a9e6c_object, f_58) == 0x58, "R7uObj_003a9e6c_object.f_58");
#endif

typedef struct R7uObj_003a9e6c_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003a9e6c_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003a9e6c_ptr, f_0) == 0x0, "R7uObj_003a9e6c_ptr.f_0");
#endif

typedef struct R7uObj_003aa120_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003aa120_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aa120_object2, f_0) == 0x0, "R7uObj_003aa120_object2.f_0");
#endif

typedef struct R7uObj_003aa1e8_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003aa1e8_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aa1e8_ptr, f_0) == 0x0, "R7uObj_003aa1e8_ptr.f_0");
#endif

typedef struct R7uObj_003aa598_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003aa598_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aa598_object, f_0) == 0x0, "R7uObj_003aa598_object.f_0");
_Static_assert(offsetof(R7uObj_003aa598_object, f_4) == 0x4, "R7uObj_003aa598_object.f_4");
#endif

typedef struct R7uObj_003aa598_ptr3 {
    GT_PTR32(void) f_0;
} R7uObj_003aa598_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aa598_ptr3, f_0) == 0x0, "R7uObj_003aa598_ptr3.f_0");
#endif

typedef struct R7uObj_003aa598_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003aa598_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aa598_ptr, f_0) == 0x0, "R7uObj_003aa598_ptr.f_0");
#endif

typedef struct R7uObj_003aa598_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003aa598_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aa598_ptr2, f_0) == 0x0, "R7uObj_003aa598_ptr2.f_0");
#endif

typedef struct R7uObj_003aa6ac_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003aa6ac_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aa6ac_object, f_0) == 0x0, "R7uObj_003aa6ac_object.f_0");
_Static_assert(offsetof(R7uObj_003aa6ac_object, f_4) == 0x4, "R7uObj_003aa6ac_object.f_4");
#endif

typedef struct R7uObj_003aa6ac_ptr3 {
    GT_PTR32(void) f_0;
} R7uObj_003aa6ac_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aa6ac_ptr3, f_0) == 0x0, "R7uObj_003aa6ac_ptr3.f_0");
#endif

typedef struct R7uObj_003aa6ac_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003aa6ac_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aa6ac_ptr, f_0) == 0x0, "R7uObj_003aa6ac_ptr.f_0");
#endif

typedef struct R7uObj_003aa6ac_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003aa6ac_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aa6ac_ptr2, f_0) == 0x0, "R7uObj_003aa6ac_ptr2.f_0");
#endif

typedef struct R7uObj_003aa8e0_value2 {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
    u8 pad_8[4];
    GT_PTR32(void) f_c;
    u8 pad_10[4];
    GT_PTR32(void) f_14;
    u8 pad_18[4];
    GT_PTR32(void) f_1c;
    u8 pad_20[48];
    GT_PTR32(void) f_50;
    u8 pad_54[4];
    GT_PTR32(void) f_58;
} R7uObj_003aa8e0_value2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aa8e0_value2, f_4) == 0x4, "R7uObj_003aa8e0_value2.f_4");
_Static_assert(offsetof(R7uObj_003aa8e0_value2, f_c) == 0xc, "R7uObj_003aa8e0_value2.f_c");
_Static_assert(offsetof(R7uObj_003aa8e0_value2, f_14) == 0x14, "R7uObj_003aa8e0_value2.f_14");
_Static_assert(offsetof(R7uObj_003aa8e0_value2, f_1c) == 0x1c, "R7uObj_003aa8e0_value2.f_1c");
_Static_assert(offsetof(R7uObj_003aa8e0_value2, f_50) == 0x50, "R7uObj_003aa8e0_value2.f_50");
_Static_assert(offsetof(R7uObj_003aa8e0_value2, f_58) == 0x58, "R7uObj_003aa8e0_value2.f_58");
#endif

typedef struct R7uObj_003aa8e0_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003aa8e0_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aa8e0_ptr, f_0) == 0x0, "R7uObj_003aa8e0_ptr.f_0");
_Static_assert(offsetof(R7uObj_003aa8e0_ptr, f_4) == 0x4, "R7uObj_003aa8e0_ptr.f_4");
_Static_assert(offsetof(R7uObj_003aa8e0_ptr, f_8) == 0x8, "R7uObj_003aa8e0_ptr.f_8");
#endif

typedef struct R7uObj_003aac44_value {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    u8 pad_c[8];
    GT_PTR32(void) f_14;
} R7uObj_003aac44_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aac44_value, f_8) == 0x8, "R7uObj_003aac44_value.f_8");
_Static_assert(offsetof(R7uObj_003aac44_value, f_14) == 0x14, "R7uObj_003aac44_value.f_14");
#endif

typedef struct R7uObj_003aac44_tmp {
    u8 pad_0[108];
    GT_PTR32(void) f_6c;
    GT_PTR32(void) f_70;
    u8 pad_74[4];
    GT_PTR32(void) f_78;
} R7uObj_003aac44_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aac44_tmp, f_6c) == 0x6c, "R7uObj_003aac44_tmp.f_6c");
_Static_assert(offsetof(R7uObj_003aac44_tmp, f_70) == 0x70, "R7uObj_003aac44_tmp.f_70");
_Static_assert(offsetof(R7uObj_003aac44_tmp, f_78) == 0x78, "R7uObj_003aac44_tmp.f_78");
#endif

typedef struct R7uObj_003aac80_object {
    GT_PTR32(void) f_0;
} R7uObj_003aac80_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aac80_object, f_0) == 0x0, "R7uObj_003aac80_object.f_0");
#endif

typedef struct R7uObj_003aac80_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003aac80_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aac80_ptr, f_0) == 0x0, "R7uObj_003aac80_ptr.f_0");
_Static_assert(offsetof(R7uObj_003aac80_ptr, f_4) == 0x4, "R7uObj_003aac80_ptr.f_4");
_Static_assert(offsetof(R7uObj_003aac80_ptr, f_8) == 0x8, "R7uObj_003aac80_ptr.f_8");
#endif

typedef struct R7uObj_003aad18_value {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
} R7uObj_003aad18_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aad18_value, f_8) == 0x8, "R7uObj_003aad18_value.f_8");
#endif

typedef struct R7uObj_003aad18_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003aad18_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aad18_object2, f_0) == 0x0, "R7uObj_003aad18_object2.f_0");
#endif

typedef struct R7uObj_003aad18_tmp4 {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
} R7uObj_003aad18_tmp4;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aad18_tmp4, f_8) == 0x8, "R7uObj_003aad18_tmp4.f_8");
_Static_assert(offsetof(R7uObj_003aad18_tmp4, f_c) == 0xc, "R7uObj_003aad18_tmp4.f_c");
_Static_assert(offsetof(R7uObj_003aad18_tmp4, f_10) == 0x10, "R7uObj_003aad18_tmp4.f_10");
#endif

typedef struct R7uObj_003aad18_ptr {
    u32 f_0;
} R7uObj_003aad18_ptr;

_Static_assert(offsetof(R7uObj_003aad18_ptr, f_0) == 0x0, "R7uObj_003aad18_ptr.f_0");

typedef struct R7uObj_003aad18_tmp7 {
    u8 pad_0[16];
    GT_PTR32(void) f_10;
} R7uObj_003aad18_tmp7;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aad18_tmp7, f_10) == 0x10, "R7uObj_003aad18_tmp7.f_10");
#endif

typedef struct R7uObj_003aae1c_value {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
} R7uObj_003aae1c_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aae1c_value, f_8) == 0x8, "R7uObj_003aae1c_value.f_8");
#endif

typedef struct R7uObj_003aae1c_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003aae1c_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aae1c_object2, f_0) == 0x0, "R7uObj_003aae1c_object2.f_0");
#endif

typedef struct R7uObj_003aae1c_tmp5 {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
} R7uObj_003aae1c_tmp5;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aae1c_tmp5, f_8) == 0x8, "R7uObj_003aae1c_tmp5.f_8");
_Static_assert(offsetof(R7uObj_003aae1c_tmp5, f_c) == 0xc, "R7uObj_003aae1c_tmp5.f_c");
_Static_assert(offsetof(R7uObj_003aae1c_tmp5, f_10) == 0x10, "R7uObj_003aae1c_tmp5.f_10");
#endif

typedef struct R7uObj_003aae1c_ptr {
    u32 f_0;
} R7uObj_003aae1c_ptr;

_Static_assert(offsetof(R7uObj_003aae1c_ptr, f_0) == 0x0, "R7uObj_003aae1c_ptr.f_0");

typedef struct R7uObj_003aaebc_value {
    u8 pad_0[12];
    u32 f_c;
    GT_PTR32(void) f_10;
} R7uObj_003aaebc_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aaebc_value, f_c) == 0xc, "R7uObj_003aaebc_value.f_c");
_Static_assert(offsetof(R7uObj_003aaebc_value, f_10) == 0x10, "R7uObj_003aaebc_value.f_10");
#endif

typedef struct R7uObj_003aaebc_tmp2 {
    u8 pad_0[104];
    s32 f_68;
} R7uObj_003aaebc_tmp2;

_Static_assert(offsetof(R7uObj_003aaebc_tmp2, f_68) == 0x68, "R7uObj_003aaebc_tmp2.f_68");

typedef struct R7uObj_003aaf34_value {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
} R7uObj_003aaf34_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aaf34_value, f_8) == 0x8, "R7uObj_003aaf34_value.f_8");
#endif

typedef struct R7uObj_003aaf34_tmp {
    u8 pad_0[108];
    GT_PTR32(void) f_6c;
    GT_PTR32(void) f_70;
    u8 pad_74[4];
    GT_PTR32(void) f_78;
} R7uObj_003aaf34_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aaf34_tmp, f_6c) == 0x6c, "R7uObj_003aaf34_tmp.f_6c");
_Static_assert(offsetof(R7uObj_003aaf34_tmp, f_70) == 0x70, "R7uObj_003aaf34_tmp.f_70");
_Static_assert(offsetof(R7uObj_003aaf34_tmp, f_78) == 0x78, "R7uObj_003aaf34_tmp.f_78");
#endif

typedef struct R7uObj_003aaf98_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003aaf98_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aaf98_object2, f_0) == 0x0, "R7uObj_003aaf98_object2.f_0");
#endif

typedef struct R7uObj_003aaf98_object {
    GT_PTR32(void) f_0;
} R7uObj_003aaf98_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aaf98_object, f_0) == 0x0, "R7uObj_003aaf98_object.f_0");
#endif

typedef struct R7uObj_003aaf98_ptr2 {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003aaf98_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aaf98_ptr2, f_4) == 0x4, "R7uObj_003aaf98_ptr2.f_4");
#endif

typedef struct R7uObj_003aaf98_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003aaf98_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aaf98_ptr, f_0) == 0x0, "R7uObj_003aaf98_ptr.f_0");
_Static_assert(offsetof(R7uObj_003aaf98_ptr, f_4) == 0x4, "R7uObj_003aaf98_ptr.f_4");
_Static_assert(offsetof(R7uObj_003aaf98_ptr, f_8) == 0x8, "R7uObj_003aaf98_ptr.f_8");
#endif

typedef struct R7uObj_003ab3c4_object {
    GT_PTR32(void) f_0;
    u8 pad_4[32];
    GT_PTR32(void) f_24;
    u8 pad_28[4];
    GT_PTR32(void) f_2c;
} R7uObj_003ab3c4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ab3c4_object, f_0) == 0x0, "R7uObj_003ab3c4_object.f_0");
_Static_assert(offsetof(R7uObj_003ab3c4_object, f_24) == 0x24, "R7uObj_003ab3c4_object.f_24");
_Static_assert(offsetof(R7uObj_003ab3c4_object, f_2c) == 0x2c, "R7uObj_003ab3c4_object.f_2c");
#endif

typedef struct R7uObj_003ab3c4_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003ab3c4_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ab3c4_ptr, f_0) == 0x0, "R7uObj_003ab3c4_ptr.f_0");
_Static_assert(offsetof(R7uObj_003ab3c4_ptr, f_4) == 0x4, "R7uObj_003ab3c4_ptr.f_4");
_Static_assert(offsetof(R7uObj_003ab3c4_ptr, f_8) == 0x8, "R7uObj_003ab3c4_ptr.f_8");
#endif

typedef struct R7uObj_003ab4a8_object {
    GT_PTR32(void) f_0;
    u8 pad_4[32];
    GT_PTR32(void) f_24;
    u8 pad_28[4];
    GT_PTR32(void) f_2c;
} R7uObj_003ab4a8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ab4a8_object, f_0) == 0x0, "R7uObj_003ab4a8_object.f_0");
_Static_assert(offsetof(R7uObj_003ab4a8_object, f_24) == 0x24, "R7uObj_003ab4a8_object.f_24");
_Static_assert(offsetof(R7uObj_003ab4a8_object, f_2c) == 0x2c, "R7uObj_003ab4a8_object.f_2c");
#endif

typedef struct R7uObj_003ab4a8_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003ab4a8_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ab4a8_ptr, f_0) == 0x0, "R7uObj_003ab4a8_ptr.f_0");
_Static_assert(offsetof(R7uObj_003ab4a8_ptr, f_4) == 0x4, "R7uObj_003ab4a8_ptr.f_4");
_Static_assert(offsetof(R7uObj_003ab4a8_ptr, f_8) == 0x8, "R7uObj_003ab4a8_ptr.f_8");
#endif

typedef struct R7uObj_003ab6d4_value {
    u8 pad_0[40];
    GT_PTR32(void) f_28;
    GT_PTR32(void) f_2c;
} R7uObj_003ab6d4_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ab6d4_value, f_28) == 0x28, "R7uObj_003ab6d4_value.f_28");
_Static_assert(offsetof(R7uObj_003ab6d4_value, f_2c) == 0x2c, "R7uObj_003ab6d4_value.f_2c");
#endif

typedef struct R7uObj_003ab6d4_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003ab6d4_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ab6d4_ptr, f_0) == 0x0, "R7uObj_003ab6d4_ptr.f_0");
_Static_assert(offsetof(R7uObj_003ab6d4_ptr, f_4) == 0x4, "R7uObj_003ab6d4_ptr.f_4");
_Static_assert(offsetof(R7uObj_003ab6d4_ptr, f_8) == 0x8, "R7uObj_003ab6d4_ptr.f_8");
#endif

typedef struct R7uObj_003ab6d4_object2 {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003ab6d4_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ab6d4_object2, f_0) == 0x0, "R7uObj_003ab6d4_object2.f_0");
_Static_assert(offsetof(R7uObj_003ab6d4_object2, f_4) == 0x4, "R7uObj_003ab6d4_object2.f_4");
#endif

typedef struct R7uObj_003ab6d4_tmp {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003ab6d4_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ab6d4_tmp, f_4) == 0x4, "R7uObj_003ab6d4_tmp.f_4");
#endif

typedef struct R7uObj_003ab6d4_ptr2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003ab6d4_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ab6d4_ptr2, f_0) == 0x0, "R7uObj_003ab6d4_ptr2.f_0");
_Static_assert(offsetof(R7uObj_003ab6d4_ptr2, f_4) == 0x4, "R7uObj_003ab6d4_ptr2.f_4");
_Static_assert(offsetof(R7uObj_003ab6d4_ptr2, f_8) == 0x8, "R7uObj_003ab6d4_ptr2.f_8");
#endif

typedef struct R7uObj_003ab828_object4 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003ab828_object4;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ab828_object4, f_0) == 0x0, "R7uObj_003ab828_object4.f_0");
_Static_assert(offsetof(R7uObj_003ab828_object4, f_4) == 0x4, "R7uObj_003ab828_object4.f_4");
_Static_assert(offsetof(R7uObj_003ab828_object4, f_8) == 0x8, "R7uObj_003ab828_object4.f_8");
#endif

typedef struct R7uObj_003ab828_value3 {
    u8 pad_0[16];
    GT_PTR32(void) f_10;
} R7uObj_003ab828_value3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ab828_value3, f_10) == 0x10, "R7uObj_003ab828_value3.f_10");
#endif

typedef struct R7uObj_003ab828_ptr {
    u32 f_0;
} R7uObj_003ab828_ptr;

_Static_assert(offsetof(R7uObj_003ab828_ptr, f_0) == 0x0, "R7uObj_003ab828_ptr.f_0");

typedef struct R7uObj_003ab828_tmp2 {
    u8 pad_0[20];
    GT_PTR32(void) f_14;
    GT_PTR32(void) f_18;
} R7uObj_003ab828_tmp2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ab828_tmp2, f_14) == 0x14, "R7uObj_003ab828_tmp2.f_14");
_Static_assert(offsetof(R7uObj_003ab828_tmp2, f_18) == 0x18, "R7uObj_003ab828_tmp2.f_18");
#endif

typedef struct R7uObj_003ab828_tmp3 {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
} R7uObj_003ab828_tmp3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ab828_tmp3, f_8) == 0x8, "R7uObj_003ab828_tmp3.f_8");
#endif

typedef struct R7uObj_003ab828_value {
    u8 pad_0[20];
    GT_PTR32(void) f_14;
} R7uObj_003ab828_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ab828_value, f_14) == 0x14, "R7uObj_003ab828_value.f_14");
#endif

typedef struct R7uObj_003ab940_value {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R7uObj_003ab940_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ab940_value, f_8) == 0x8, "R7uObj_003ab940_value.f_8");
_Static_assert(offsetof(R7uObj_003ab940_value, f_c) == 0xc, "R7uObj_003ab940_value.f_c");
#endif

typedef struct R7uObj_003ab940_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003ab940_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ab940_object2, f_0) == 0x0, "R7uObj_003ab940_object2.f_0");
#endif

typedef struct R7uObj_003ab940_tmp2 {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
} R7uObj_003ab940_tmp2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ab940_tmp2, f_8) == 0x8, "R7uObj_003ab940_tmp2.f_8");
_Static_assert(offsetof(R7uObj_003ab940_tmp2, f_c) == 0xc, "R7uObj_003ab940_tmp2.f_c");
_Static_assert(offsetof(R7uObj_003ab940_tmp2, f_10) == 0x10, "R7uObj_003ab940_tmp2.f_10");
#endif

typedef struct R7uObj_003ab940_ptr {
    u32 f_0;
} R7uObj_003ab940_ptr;

_Static_assert(offsetof(R7uObj_003ab940_ptr, f_0) == 0x0, "R7uObj_003ab940_ptr.f_0");

typedef struct R7uObj_003aba9c_value {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    s32 f_14;
} R7uObj_003aba9c_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aba9c_value, f_c) == 0xc, "R7uObj_003aba9c_value.f_c");
_Static_assert(offsetof(R7uObj_003aba9c_value, f_10) == 0x10, "R7uObj_003aba9c_value.f_10");
_Static_assert(offsetof(R7uObj_003aba9c_value, f_14) == 0x14, "R7uObj_003aba9c_value.f_14");
#endif

typedef struct R7uObj_003aba9c_tmp2 {
    u8 pad_0[12];
    s32 f_c;
    GT_PTR32(void) f_10;
} R7uObj_003aba9c_tmp2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aba9c_tmp2, f_c) == 0xc, "R7uObj_003aba9c_tmp2.f_c");
_Static_assert(offsetof(R7uObj_003aba9c_tmp2, f_10) == 0x10, "R7uObj_003aba9c_tmp2.f_10");
#endif

typedef struct R7uObj_003aba9c_object3 {
    GT_PTR32(void) f_0;
} R7uObj_003aba9c_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aba9c_object3, f_0) == 0x0, "R7uObj_003aba9c_object3.f_0");
#endif

typedef struct R7uObj_003aba9c_ptr {
    u32 f_0;
} R7uObj_003aba9c_ptr;

_Static_assert(offsetof(R7uObj_003aba9c_ptr, f_0) == 0x0, "R7uObj_003aba9c_ptr.f_0");

typedef struct R7uObj_003aba9c_value2 {
    u8 pad_0[12];
    s32 f_c;
    GT_PTR32(void) f_10;
} R7uObj_003aba9c_value2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aba9c_value2, f_c) == 0xc, "R7uObj_003aba9c_value2.f_c");
_Static_assert(offsetof(R7uObj_003aba9c_value2, f_10) == 0x10, "R7uObj_003aba9c_value2.f_10");
#endif

typedef struct R7uObj_003aba9c_tmp3 {
    u8 pad_0[16];
    GT_PTR32(void) f_10;
} R7uObj_003aba9c_tmp3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aba9c_tmp3, f_10) == 0x10, "R7uObj_003aba9c_tmp3.f_10");
#endif

typedef struct R7uObj_003abf30_object {
    GT_PTR32(void) f_0;
} R7uObj_003abf30_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003abf30_object, f_0) == 0x0, "R7uObj_003abf30_object.f_0");
#endif

typedef struct R7uObj_003abf8c_object {
    GT_PTR32(void) f_0;
    u8 pad_4[8];
    GT_PTR32(void) f_c;
    u8 pad_10[4];
    GT_PTR32(void) f_14;
    u8 pad_18[8];
    GT_PTR32(void) f_20;
    u8 pad_24[4];
    GT_PTR32(void) f_28;
} R7uObj_003abf8c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003abf8c_object, f_0) == 0x0, "R7uObj_003abf8c_object.f_0");
_Static_assert(offsetof(R7uObj_003abf8c_object, f_c) == 0xc, "R7uObj_003abf8c_object.f_c");
_Static_assert(offsetof(R7uObj_003abf8c_object, f_14) == 0x14, "R7uObj_003abf8c_object.f_14");
_Static_assert(offsetof(R7uObj_003abf8c_object, f_20) == 0x20, "R7uObj_003abf8c_object.f_20");
_Static_assert(offsetof(R7uObj_003abf8c_object, f_28) == 0x28, "R7uObj_003abf8c_object.f_28");
#endif

typedef struct R7uObj_003abf8c_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003abf8c_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003abf8c_ptr, f_0) == 0x0, "R7uObj_003abf8c_ptr.f_0");
_Static_assert(offsetof(R7uObj_003abf8c_ptr, f_4) == 0x4, "R7uObj_003abf8c_ptr.f_4");
_Static_assert(offsetof(R7uObj_003abf8c_ptr, f_8) == 0x8, "R7uObj_003abf8c_ptr.f_8");
#endif

typedef struct R7uObj_003ac17c_object {
    GT_PTR32(void) f_0;
    u8 pad_4[8];
    GT_PTR32(void) f_c;
    u8 pad_10[4];
    GT_PTR32(void) f_14;
    u8 pad_18[8];
    GT_PTR32(void) f_20;
    u8 pad_24[4];
    GT_PTR32(void) f_28;
} R7uObj_003ac17c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ac17c_object, f_0) == 0x0, "R7uObj_003ac17c_object.f_0");
_Static_assert(offsetof(R7uObj_003ac17c_object, f_c) == 0xc, "R7uObj_003ac17c_object.f_c");
_Static_assert(offsetof(R7uObj_003ac17c_object, f_14) == 0x14, "R7uObj_003ac17c_object.f_14");
_Static_assert(offsetof(R7uObj_003ac17c_object, f_20) == 0x20, "R7uObj_003ac17c_object.f_20");
_Static_assert(offsetof(R7uObj_003ac17c_object, f_28) == 0x28, "R7uObj_003ac17c_object.f_28");
#endif

typedef struct R7uObj_003ac17c_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003ac17c_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ac17c_ptr, f_0) == 0x0, "R7uObj_003ac17c_ptr.f_0");
_Static_assert(offsetof(R7uObj_003ac17c_ptr, f_4) == 0x4, "R7uObj_003ac17c_ptr.f_4");
_Static_assert(offsetof(R7uObj_003ac17c_ptr, f_8) == 0x8, "R7uObj_003ac17c_ptr.f_8");
#endif

typedef struct R7uObj_003ac360_object {
    GT_PTR32(void) f_0;
    u8 pad_4[16];
    GT_PTR32(void) f_14;
} R7uObj_003ac360_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ac360_object, f_0) == 0x0, "R7uObj_003ac360_object.f_0");
_Static_assert(offsetof(R7uObj_003ac360_object, f_14) == 0x14, "R7uObj_003ac360_object.f_14");
#endif

typedef struct R7uObj_003ac360_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003ac360_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ac360_ptr, f_0) == 0x0, "R7uObj_003ac360_ptr.f_0");
_Static_assert(offsetof(R7uObj_003ac360_ptr, f_4) == 0x4, "R7uObj_003ac360_ptr.f_4");
_Static_assert(offsetof(R7uObj_003ac360_ptr, f_8) == 0x8, "R7uObj_003ac360_ptr.f_8");
#endif

typedef struct R7uObj_003ac408_object {
    GT_PTR32(void) f_0;
    u8 pad_4[16];
    GT_PTR32(void) f_14;
} R7uObj_003ac408_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ac408_object, f_0) == 0x0, "R7uObj_003ac408_object.f_0");
_Static_assert(offsetof(R7uObj_003ac408_object, f_14) == 0x14, "R7uObj_003ac408_object.f_14");
#endif

typedef struct R7uObj_003ac408_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003ac408_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ac408_ptr, f_0) == 0x0, "R7uObj_003ac408_ptr.f_0");
_Static_assert(offsetof(R7uObj_003ac408_ptr, f_4) == 0x4, "R7uObj_003ac408_ptr.f_4");
_Static_assert(offsetof(R7uObj_003ac408_ptr, f_8) == 0x8, "R7uObj_003ac408_ptr.f_8");
#endif

typedef struct R7uObj_003ac4b4_object {
    GT_PTR32(void) f_0;
    u8 pad_4[16];
    GT_PTR32(void) f_14;
} R7uObj_003ac4b4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ac4b4_object, f_0) == 0x0, "R7uObj_003ac4b4_object.f_0");
_Static_assert(offsetof(R7uObj_003ac4b4_object, f_14) == 0x14, "R7uObj_003ac4b4_object.f_14");
#endif

typedef struct R7uObj_003ac4b4_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003ac4b4_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ac4b4_ptr, f_0) == 0x0, "R7uObj_003ac4b4_ptr.f_0");
_Static_assert(offsetof(R7uObj_003ac4b4_ptr, f_4) == 0x4, "R7uObj_003ac4b4_ptr.f_4");
_Static_assert(offsetof(R7uObj_003ac4b4_ptr, f_8) == 0x8, "R7uObj_003ac4b4_ptr.f_8");
#endif

typedef struct R7uObj_003ac55c_object {
    GT_PTR32(void) f_0;
    u8 pad_4[16];
    GT_PTR32(void) f_14;
} R7uObj_003ac55c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ac55c_object, f_0) == 0x0, "R7uObj_003ac55c_object.f_0");
_Static_assert(offsetof(R7uObj_003ac55c_object, f_14) == 0x14, "R7uObj_003ac55c_object.f_14");
#endif

typedef struct R7uObj_003ac55c_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003ac55c_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ac55c_ptr, f_0) == 0x0, "R7uObj_003ac55c_ptr.f_0");
_Static_assert(offsetof(R7uObj_003ac55c_ptr, f_4) == 0x4, "R7uObj_003ac55c_ptr.f_4");
_Static_assert(offsetof(R7uObj_003ac55c_ptr, f_8) == 0x8, "R7uObj_003ac55c_ptr.f_8");
#endif

typedef struct R7uObj_003ac608_object {
    GT_PTR32(void) f_0;
    u8 pad_4[32];
    GT_PTR32(void) f_24;
    u8 pad_28[4];
    GT_PTR32(void) f_2c;
    u8 pad_30[12];
    GT_PTR32(void) f_3c;
    u8 pad_40[12];
    GT_PTR32(void) f_4c;
    u8 pad_50[4];
    GT_PTR32(void) f_54;
    GT_PTR32(void) f_58;
} R7uObj_003ac608_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ac608_object, f_0) == 0x0, "R7uObj_003ac608_object.f_0");
_Static_assert(offsetof(R7uObj_003ac608_object, f_24) == 0x24, "R7uObj_003ac608_object.f_24");
_Static_assert(offsetof(R7uObj_003ac608_object, f_2c) == 0x2c, "R7uObj_003ac608_object.f_2c");
_Static_assert(offsetof(R7uObj_003ac608_object, f_3c) == 0x3c, "R7uObj_003ac608_object.f_3c");
_Static_assert(offsetof(R7uObj_003ac608_object, f_4c) == 0x4c, "R7uObj_003ac608_object.f_4c");
_Static_assert(offsetof(R7uObj_003ac608_object, f_54) == 0x54, "R7uObj_003ac608_object.f_54");
_Static_assert(offsetof(R7uObj_003ac608_object, f_58) == 0x58, "R7uObj_003ac608_object.f_58");
#endif

typedef struct R7uObj_003ac608_ptr2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003ac608_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ac608_ptr2, f_0) == 0x0, "R7uObj_003ac608_ptr2.f_0");
_Static_assert(offsetof(R7uObj_003ac608_ptr2, f_4) == 0x4, "R7uObj_003ac608_ptr2.f_4");
_Static_assert(offsetof(R7uObj_003ac608_ptr2, f_8) == 0x8, "R7uObj_003ac608_ptr2.f_8");
#endif

typedef struct R7uObj_003ac860_object {
    GT_PTR32(void) f_0;
    u8 pad_4[32];
    GT_PTR32(void) f_24;
    u8 pad_28[4];
    GT_PTR32(void) f_2c;
    u8 pad_30[12];
    GT_PTR32(void) f_3c;
    u8 pad_40[12];
    GT_PTR32(void) f_4c;
    u8 pad_50[4];
    GT_PTR32(void) f_54;
    GT_PTR32(void) f_58;
} R7uObj_003ac860_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ac860_object, f_0) == 0x0, "R7uObj_003ac860_object.f_0");
_Static_assert(offsetof(R7uObj_003ac860_object, f_24) == 0x24, "R7uObj_003ac860_object.f_24");
_Static_assert(offsetof(R7uObj_003ac860_object, f_2c) == 0x2c, "R7uObj_003ac860_object.f_2c");
_Static_assert(offsetof(R7uObj_003ac860_object, f_3c) == 0x3c, "R7uObj_003ac860_object.f_3c");
_Static_assert(offsetof(R7uObj_003ac860_object, f_4c) == 0x4c, "R7uObj_003ac860_object.f_4c");
_Static_assert(offsetof(R7uObj_003ac860_object, f_54) == 0x54, "R7uObj_003ac860_object.f_54");
_Static_assert(offsetof(R7uObj_003ac860_object, f_58) == 0x58, "R7uObj_003ac860_object.f_58");
#endif

typedef struct R7uObj_003ac860_ptr2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003ac860_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ac860_ptr2, f_0) == 0x0, "R7uObj_003ac860_ptr2.f_0");
_Static_assert(offsetof(R7uObj_003ac860_ptr2, f_4) == 0x4, "R7uObj_003ac860_ptr2.f_4");
_Static_assert(offsetof(R7uObj_003ac860_ptr2, f_8) == 0x8, "R7uObj_003ac860_ptr2.f_8");
#endif

typedef struct R7uObj_003acc98_object3 {
    u64 f_0;
} R7uObj_003acc98_object3;

_Static_assert(offsetof(R7uObj_003acc98_object3, f_0) == 0x0, "R7uObj_003acc98_object3.f_0");

typedef struct R7uObj_003acc98_object {
    s32 f_0;
} R7uObj_003acc98_object;

_Static_assert(offsetof(R7uObj_003acc98_object, f_0) == 0x0, "R7uObj_003acc98_object.f_0");

typedef struct R7uObj_003ad180_object3 {
    s32 f_0;
} R7uObj_003ad180_object3;

_Static_assert(offsetof(R7uObj_003ad180_object3, f_0) == 0x0, "R7uObj_003ad180_object3.f_0");

typedef struct R7uObj_003ad180_object {
    s32 f_0;
    s32 f_4;
    s32 f_8;
    s32 f_c;
} R7uObj_003ad180_object;

_Static_assert(offsetof(R7uObj_003ad180_object, f_0) == 0x0, "R7uObj_003ad180_object.f_0");
_Static_assert(offsetof(R7uObj_003ad180_object, f_4) == 0x4, "R7uObj_003ad180_object.f_4");
_Static_assert(offsetof(R7uObj_003ad180_object, f_8) == 0x8, "R7uObj_003ad180_object.f_8");
_Static_assert(offsetof(R7uObj_003ad180_object, f_c) == 0xc, "R7uObj_003ad180_object.f_c");

typedef struct R7uObj_003ad180_ptr {
    u8 pad_0[16];
    s32 f_10;
    s32 f_14;
    s32 f_18;
    s32 f_1c;
} R7uObj_003ad180_ptr;

_Static_assert(offsetof(R7uObj_003ad180_ptr, f_10) == 0x10, "R7uObj_003ad180_ptr.f_10");
_Static_assert(offsetof(R7uObj_003ad180_ptr, f_14) == 0x14, "R7uObj_003ad180_ptr.f_14");
_Static_assert(offsetof(R7uObj_003ad180_ptr, f_18) == 0x18, "R7uObj_003ad180_ptr.f_18");
_Static_assert(offsetof(R7uObj_003ad180_ptr, f_1c) == 0x1c, "R7uObj_003ad180_ptr.f_1c");

typedef struct R7uObj_003ad2ac_ptr2 {
    s32 f_0;
} R7uObj_003ad2ac_ptr2;

_Static_assert(offsetof(R7uObj_003ad2ac_ptr2, f_0) == 0x0, "R7uObj_003ad2ac_ptr2.f_0");

typedef struct R7uObj_003ad2ac_object3 {
    s32 f_0;
} R7uObj_003ad2ac_object3;

_Static_assert(offsetof(R7uObj_003ad2ac_object3, f_0) == 0x0, "R7uObj_003ad2ac_object3.f_0");

typedef struct R7uObj_003ad2ac_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003ad2ac_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ad2ac_ptr, f_0) == 0x0, "R7uObj_003ad2ac_ptr.f_0");
#endif

typedef struct R7uObj_003ad324_value {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003ad324_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ad324_value, f_4) == 0x4, "R7uObj_003ad324_value.f_4");
#endif

typedef struct R7uObj_003ad3a4_object3 {
    GT_PTR32(void) f_0;
} R7uObj_003ad3a4_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ad3a4_object3, f_0) == 0x0, "R7uObj_003ad3a4_object3.f_0");
#endif

typedef struct R7uObj_003ad3a4_object {
    u32 f_0;
} R7uObj_003ad3a4_object;

_Static_assert(offsetof(R7uObj_003ad3a4_object, f_0) == 0x0, "R7uObj_003ad3a4_object.f_0");

typedef struct R7uObj_003ad5dc_object {
    GT_PTR32(void) f_0;
    u8 pad_4[724];
    GT_PTR32(void) f_2d8;
    GT_PTR32(void) f_2dc;
    GT_PTR32(void) f_2e0;
    GT_PTR32(void) f_2e4;
    u8 pad_2e8[4];
    GT_PTR32(void) f_2ec;
    GT_PTR32(void) f_2f0;
    u8 pad_2f4[24];
    GT_PTR32(void) f_30c;
    GT_PTR32(void) f_310;
    GT_PTR32(void) f_314;
    GT_PTR32(void) f_318;
} R7uObj_003ad5dc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ad5dc_object, f_0) == 0x0, "R7uObj_003ad5dc_object.f_0");
_Static_assert(offsetof(R7uObj_003ad5dc_object, f_2d8) == 0x2d8, "R7uObj_003ad5dc_object.f_2d8");
_Static_assert(offsetof(R7uObj_003ad5dc_object, f_2dc) == 0x2dc, "R7uObj_003ad5dc_object.f_2dc");
_Static_assert(offsetof(R7uObj_003ad5dc_object, f_2e0) == 0x2e0, "R7uObj_003ad5dc_object.f_2e0");
_Static_assert(offsetof(R7uObj_003ad5dc_object, f_2e4) == 0x2e4, "R7uObj_003ad5dc_object.f_2e4");
_Static_assert(offsetof(R7uObj_003ad5dc_object, f_2ec) == 0x2ec, "R7uObj_003ad5dc_object.f_2ec");
_Static_assert(offsetof(R7uObj_003ad5dc_object, f_2f0) == 0x2f0, "R7uObj_003ad5dc_object.f_2f0");
_Static_assert(offsetof(R7uObj_003ad5dc_object, f_30c) == 0x30c, "R7uObj_003ad5dc_object.f_30c");
_Static_assert(offsetof(R7uObj_003ad5dc_object, f_310) == 0x310, "R7uObj_003ad5dc_object.f_310");
_Static_assert(offsetof(R7uObj_003ad5dc_object, f_314) == 0x314, "R7uObj_003ad5dc_object.f_314");
_Static_assert(offsetof(R7uObj_003ad5dc_object, f_318) == 0x318, "R7uObj_003ad5dc_object.f_318");
#endif

typedef struct R7uObj_003ad5dc_ptr4 {
    GT_PTR32(void) f_0;
} R7uObj_003ad5dc_ptr4;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ad5dc_ptr4, f_0) == 0x0, "R7uObj_003ad5dc_ptr4.f_0");
#endif

typedef struct R7uObj_003ad5dc_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003ad5dc_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ad5dc_ptr2, f_0) == 0x0, "R7uObj_003ad5dc_ptr2.f_0");
#endif

typedef struct R7uObj_003ad91c_ptr {
    u32 f_0;
} R7uObj_003ad91c_ptr;

_Static_assert(offsetof(R7uObj_003ad91c_ptr, f_0) == 0x0, "R7uObj_003ad91c_ptr.f_0");

typedef struct R7uObj_003ada00_ptr {
    u32 f_0;
} R7uObj_003ada00_ptr;

_Static_assert(offsetof(R7uObj_003ada00_ptr, f_0) == 0x0, "R7uObj_003ada00_ptr.f_0");

typedef struct R7uObj_003adb5c_object3 {
    GT_PTR32(void) f_0;
} R7uObj_003adb5c_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003adb5c_object3, f_0) == 0x0, "R7uObj_003adb5c_object3.f_0");
#endif

typedef struct R7uObj_003adb5c_object {
    u32 f_0;
} R7uObj_003adb5c_object;

_Static_assert(offsetof(R7uObj_003adb5c_object, f_0) == 0x0, "R7uObj_003adb5c_object.f_0");

typedef struct R7uObj_003adb9c_value {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003adb9c_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003adb9c_value, f_4) == 0x4, "R7uObj_003adb9c_value.f_4");
#endif

typedef struct R7uObj_003adc2c_value {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003adc2c_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003adc2c_value, f_4) == 0x4, "R7uObj_003adc2c_value.f_4");
#endif

typedef struct R7uObj_003adcac_object3 {
    GT_PTR32(void) f_0;
} R7uObj_003adcac_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003adcac_object3, f_0) == 0x0, "R7uObj_003adcac_object3.f_0");
#endif

typedef struct R7uObj_003adcac_object {
    u32 f_0;
} R7uObj_003adcac_object;

_Static_assert(offsetof(R7uObj_003adcac_object, f_0) == 0x0, "R7uObj_003adcac_object.f_0");

typedef struct R7uObj_003adcdc_object3 {
    GT_PTR32(void) f_0;
} R7uObj_003adcdc_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003adcdc_object3, f_0) == 0x0, "R7uObj_003adcdc_object3.f_0");
#endif

typedef struct R7uObj_003adcdc_object {
    u32 f_0;
} R7uObj_003adcdc_object;

_Static_assert(offsetof(R7uObj_003adcdc_object, f_0) == 0x0, "R7uObj_003adcdc_object.f_0");

typedef struct R7uObj_003add0c_object3 {
    u32 f_0;
} R7uObj_003add0c_object3;

_Static_assert(offsetof(R7uObj_003add0c_object3, f_0) == 0x0, "R7uObj_003add0c_object3.f_0");

typedef struct R7uObj_003add9c_object {
    GT_PTR32(void) f_0;
} R7uObj_003add9c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003add9c_object, f_0) == 0x0, "R7uObj_003add9c_object.f_0");
#endif

typedef struct R7uObj_003add9c_tmp2 {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
} R7uObj_003add9c_tmp2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003add9c_tmp2, f_c) == 0xc, "R7uObj_003add9c_tmp2.f_c");
#endif

typedef struct R7uObj_003add9c_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003add9c_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003add9c_ptr, f_0) == 0x0, "R7uObj_003add9c_ptr.f_0");
#endif

typedef struct R7uObj_003add9c_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003add9c_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003add9c_ptr2, f_0) == 0x0, "R7uObj_003add9c_ptr2.f_0");
#endif

typedef struct R7uObj_003add9c_ptr3 {
    GT_PTR32(void) f_0;
} R7uObj_003add9c_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003add9c_ptr3, f_0) == 0x0, "R7uObj_003add9c_ptr3.f_0");
#endif

typedef struct R7uObj_003add9c_tmp {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
} R7uObj_003add9c_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003add9c_tmp, f_c) == 0xc, "R7uObj_003add9c_tmp.f_c");
#endif

typedef struct R7uObj_003adff0_object {
    GT_PTR32(void) f_0;
    u8 pad_4[8];
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
} R7uObj_003adff0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003adff0_object, f_0) == 0x0, "R7uObj_003adff0_object.f_0");
_Static_assert(offsetof(R7uObj_003adff0_object, f_c) == 0xc, "R7uObj_003adff0_object.f_c");
_Static_assert(offsetof(R7uObj_003adff0_object, f_10) == 0x10, "R7uObj_003adff0_object.f_10");
#endif

typedef struct R7uObj_003adff0_tmp {
    u8 pad_0[36];
    GT_PTR32(void) f_24;
    u32 f_28;
    u8 pad_2c[8];
    GT_PTR32(void) f_34;
} R7uObj_003adff0_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003adff0_tmp, f_24) == 0x24, "R7uObj_003adff0_tmp.f_24");
_Static_assert(offsetof(R7uObj_003adff0_tmp, f_28) == 0x28, "R7uObj_003adff0_tmp.f_28");
_Static_assert(offsetof(R7uObj_003adff0_tmp, f_34) == 0x34, "R7uObj_003adff0_tmp.f_34");
#endif

typedef struct R7uObj_003adff0_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003adff0_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003adff0_ptr, f_0) == 0x0, "R7uObj_003adff0_ptr.f_0");
#endif

typedef struct R7uObj_003adff0_tmp2 {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
    s32 f_10;
    u8 pad_14[8];
    GT_PTR32(void) f_1c;
} R7uObj_003adff0_tmp2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003adff0_tmp2, f_c) == 0xc, "R7uObj_003adff0_tmp2.f_c");
_Static_assert(offsetof(R7uObj_003adff0_tmp2, f_10) == 0x10, "R7uObj_003adff0_tmp2.f_10");
_Static_assert(offsetof(R7uObj_003adff0_tmp2, f_1c) == 0x1c, "R7uObj_003adff0_tmp2.f_1c");
#endif

typedef struct R7uObj_003adff0_ptr2 {
    GT_PTR32(void) f_0;
    u8 pad_4[8];
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
} R7uObj_003adff0_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003adff0_ptr2, f_0) == 0x0, "R7uObj_003adff0_ptr2.f_0");
_Static_assert(offsetof(R7uObj_003adff0_ptr2, f_c) == 0xc, "R7uObj_003adff0_ptr2.f_c");
_Static_assert(offsetof(R7uObj_003adff0_ptr2, f_10) == 0x10, "R7uObj_003adff0_ptr2.f_10");
#endif

typedef struct R7uObj_003adff0_ptr3 {
    GT_PTR32(void) f_0;
    u8 pad_4[8];
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
} R7uObj_003adff0_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003adff0_ptr3, f_0) == 0x0, "R7uObj_003adff0_ptr3.f_0");
_Static_assert(offsetof(R7uObj_003adff0_ptr3, f_c) == 0xc, "R7uObj_003adff0_ptr3.f_c");
_Static_assert(offsetof(R7uObj_003adff0_ptr3, f_10) == 0x10, "R7uObj_003adff0_ptr3.f_10");
#endif

typedef struct R7uObj_003adff0_ptr4 {
    GT_PTR32(void) f_0;
} R7uObj_003adff0_ptr4;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003adff0_ptr4, f_0) == 0x0, "R7uObj_003adff0_ptr4.f_0");
#endif

typedef struct R7uObj_003ae340_object {
    GT_PTR32(void) f_0;
} R7uObj_003ae340_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ae340_object, f_0) == 0x0, "R7uObj_003ae340_object.f_0");
#endif

typedef struct R7uObj_003ae340_ptr2 {
    GT_PTR32(void) f_0;
    u8 pad_4[8];
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
} R7uObj_003ae340_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ae340_ptr2, f_0) == 0x0, "R7uObj_003ae340_ptr2.f_0");
_Static_assert(offsetof(R7uObj_003ae340_ptr2, f_c) == 0xc, "R7uObj_003ae340_ptr2.f_c");
_Static_assert(offsetof(R7uObj_003ae340_ptr2, f_10) == 0x10, "R7uObj_003ae340_ptr2.f_10");
#endif

typedef struct R7uObj_003ae340_tmp {
    u8 pad_0[36];
    GT_PTR32(void) f_24;
    u32 f_28;
    u8 pad_2c[8];
    GT_PTR32(void) f_34;
} R7uObj_003ae340_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ae340_tmp, f_24) == 0x24, "R7uObj_003ae340_tmp.f_24");
_Static_assert(offsetof(R7uObj_003ae340_tmp, f_28) == 0x28, "R7uObj_003ae340_tmp.f_28");
_Static_assert(offsetof(R7uObj_003ae340_tmp, f_34) == 0x34, "R7uObj_003ae340_tmp.f_34");
#endif

typedef struct R7uObj_003ae340_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003ae340_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ae340_ptr, f_0) == 0x0, "R7uObj_003ae340_ptr.f_0");
#endif

typedef struct R7uObj_003ae340_tmp2 {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
    s32 f_10;
    u8 pad_14[8];
    GT_PTR32(void) f_1c;
} R7uObj_003ae340_tmp2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ae340_tmp2, f_c) == 0xc, "R7uObj_003ae340_tmp2.f_c");
_Static_assert(offsetof(R7uObj_003ae340_tmp2, f_10) == 0x10, "R7uObj_003ae340_tmp2.f_10");
_Static_assert(offsetof(R7uObj_003ae340_tmp2, f_1c) == 0x1c, "R7uObj_003ae340_tmp2.f_1c");
#endif

typedef struct R7uObj_003ae340_ptr3 {
    GT_PTR32(void) f_0;
} R7uObj_003ae340_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ae340_ptr3, f_0) == 0x0, "R7uObj_003ae340_ptr3.f_0");
#endif

typedef struct R7uObj_003ae4b0_object {
    GT_PTR32(void) f_0;
} R7uObj_003ae4b0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ae4b0_object, f_0) == 0x0, "R7uObj_003ae4b0_object.f_0");
#endif

typedef struct R7uObj_003ae4b0_ptr2 {
    GT_PTR32(void) f_0;
    u8 pad_4[8];
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
} R7uObj_003ae4b0_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ae4b0_ptr2, f_0) == 0x0, "R7uObj_003ae4b0_ptr2.f_0");
_Static_assert(offsetof(R7uObj_003ae4b0_ptr2, f_c) == 0xc, "R7uObj_003ae4b0_ptr2.f_c");
_Static_assert(offsetof(R7uObj_003ae4b0_ptr2, f_10) == 0x10, "R7uObj_003ae4b0_ptr2.f_10");
#endif

typedef struct R7uObj_003ae4b0_tmp {
    u8 pad_0[36];
    GT_PTR32(void) f_24;
    u32 f_28;
    u8 pad_2c[8];
    GT_PTR32(void) f_34;
} R7uObj_003ae4b0_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ae4b0_tmp, f_24) == 0x24, "R7uObj_003ae4b0_tmp.f_24");
_Static_assert(offsetof(R7uObj_003ae4b0_tmp, f_28) == 0x28, "R7uObj_003ae4b0_tmp.f_28");
_Static_assert(offsetof(R7uObj_003ae4b0_tmp, f_34) == 0x34, "R7uObj_003ae4b0_tmp.f_34");
#endif

typedef struct R7uObj_003ae4b0_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003ae4b0_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ae4b0_ptr, f_0) == 0x0, "R7uObj_003ae4b0_ptr.f_0");
#endif

typedef struct R7uObj_003ae4b0_tmp2 {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
    s32 f_10;
    u8 pad_14[8];
    GT_PTR32(void) f_1c;
} R7uObj_003ae4b0_tmp2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ae4b0_tmp2, f_c) == 0xc, "R7uObj_003ae4b0_tmp2.f_c");
_Static_assert(offsetof(R7uObj_003ae4b0_tmp2, f_10) == 0x10, "R7uObj_003ae4b0_tmp2.f_10");
_Static_assert(offsetof(R7uObj_003ae4b0_tmp2, f_1c) == 0x1c, "R7uObj_003ae4b0_tmp2.f_1c");
#endif

typedef struct R7uObj_003ae4b0_ptr3 {
    GT_PTR32(void) f_0;
} R7uObj_003ae4b0_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ae4b0_ptr3, f_0) == 0x0, "R7uObj_003ae4b0_ptr3.f_0");
#endif

typedef struct R7uObj_003ae620_object {
    GT_PTR32(void) f_0;
} R7uObj_003ae620_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ae620_object, f_0) == 0x0, "R7uObj_003ae620_object.f_0");
#endif

typedef struct R7uObj_003ae620_object3 {
    GT_PTR32(void) f_0;
} R7uObj_003ae620_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ae620_object3, f_0) == 0x0, "R7uObj_003ae620_object3.f_0");
#endif

typedef struct R7uObj_003ae620_tmp {
    u8 pad_0[16];
    GT_PTR32(void) f_10;
} R7uObj_003ae620_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ae620_tmp, f_10) == 0x10, "R7uObj_003ae620_tmp.f_10");
#endif

typedef struct R7uObj_003ae660_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003ae660_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ae660_object2, f_0) == 0x0, "R7uObj_003ae660_object2.f_0");
#endif

typedef struct R7uObj_003ae660_tmp3 {
    u8 pad_0[16];
    GT_PTR32(void) f_10;
    u8 pad_14[16];
    GT_PTR32(void) f_24;
    u32 f_28;
    u8 pad_2c[8];
    GT_PTR32(void) f_34;
} R7uObj_003ae660_tmp3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ae660_tmp3, f_10) == 0x10, "R7uObj_003ae660_tmp3.f_10");
_Static_assert(offsetof(R7uObj_003ae660_tmp3, f_24) == 0x24, "R7uObj_003ae660_tmp3.f_24");
_Static_assert(offsetof(R7uObj_003ae660_tmp3, f_28) == 0x28, "R7uObj_003ae660_tmp3.f_28");
_Static_assert(offsetof(R7uObj_003ae660_tmp3, f_34) == 0x34, "R7uObj_003ae660_tmp3.f_34");
#endif

typedef struct R7uObj_003ae660_object {
    GT_PTR32(void) f_0;
} R7uObj_003ae660_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ae660_object, f_0) == 0x0, "R7uObj_003ae660_object.f_0");
#endif

typedef struct R7uObj_003ae660_ptr2 {
    GT_PTR32(void) f_0;
    u8 pad_4[8];
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
} R7uObj_003ae660_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ae660_ptr2, f_0) == 0x0, "R7uObj_003ae660_ptr2.f_0");
_Static_assert(offsetof(R7uObj_003ae660_ptr2, f_c) == 0xc, "R7uObj_003ae660_ptr2.f_c");
_Static_assert(offsetof(R7uObj_003ae660_ptr2, f_10) == 0x10, "R7uObj_003ae660_ptr2.f_10");
#endif

typedef struct R7uObj_003ae660_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003ae660_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ae660_ptr, f_0) == 0x0, "R7uObj_003ae660_ptr.f_0");
#endif

typedef struct R7uObj_003ae660_tmp {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
    s32 f_10;
    u8 pad_14[8];
    GT_PTR32(void) f_1c;
} R7uObj_003ae660_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ae660_tmp, f_c) == 0xc, "R7uObj_003ae660_tmp.f_c");
_Static_assert(offsetof(R7uObj_003ae660_tmp, f_10) == 0x10, "R7uObj_003ae660_tmp.f_10");
_Static_assert(offsetof(R7uObj_003ae660_tmp, f_1c) == 0x1c, "R7uObj_003ae660_tmp.f_1c");
#endif

typedef struct R7uObj_003ae660_ptr3 {
    GT_PTR32(void) f_0;
} R7uObj_003ae660_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ae660_ptr3, f_0) == 0x0, "R7uObj_003ae660_ptr3.f_0");
#endif

typedef struct R7uObj_003ae7bc_object {
    GT_PTR32(void) f_0;
} R7uObj_003ae7bc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ae7bc_object, f_0) == 0x0, "R7uObj_003ae7bc_object.f_0");
#endif

typedef struct R7uObj_003ae7bc_ptr4 {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
} R7uObj_003ae7bc_ptr4;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ae7bc_ptr4, f_c) == 0xc, "R7uObj_003ae7bc_ptr4.f_c");
_Static_assert(offsetof(R7uObj_003ae7bc_ptr4, f_10) == 0x10, "R7uObj_003ae7bc_ptr4.f_10");
#endif

typedef struct R7uObj_003ae7bc_tmp {
    u8 pad_0[36];
    GT_PTR32(void) f_24;
    u32 f_28;
    u8 pad_2c[8];
    GT_PTR32(void) f_34;
} R7uObj_003ae7bc_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ae7bc_tmp, f_24) == 0x24, "R7uObj_003ae7bc_tmp.f_24");
_Static_assert(offsetof(R7uObj_003ae7bc_tmp, f_28) == 0x28, "R7uObj_003ae7bc_tmp.f_28");
_Static_assert(offsetof(R7uObj_003ae7bc_tmp, f_34) == 0x34, "R7uObj_003ae7bc_tmp.f_34");
#endif

typedef struct R7uObj_003ae7bc_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003ae7bc_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ae7bc_ptr2, f_0) == 0x0, "R7uObj_003ae7bc_ptr2.f_0");
#endif

typedef struct R7uObj_003ae7bc_tmp2 {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
    s32 f_10;
    u8 pad_14[8];
    GT_PTR32(void) f_1c;
} R7uObj_003ae7bc_tmp2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ae7bc_tmp2, f_c) == 0xc, "R7uObj_003ae7bc_tmp2.f_c");
_Static_assert(offsetof(R7uObj_003ae7bc_tmp2, f_10) == 0x10, "R7uObj_003ae7bc_tmp2.f_10");
_Static_assert(offsetof(R7uObj_003ae7bc_tmp2, f_1c) == 0x1c, "R7uObj_003ae7bc_tmp2.f_1c");
#endif

typedef struct R7uObj_003ae7bc_ptr3 {
    GT_PTR32(void) f_0;
} R7uObj_003ae7bc_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ae7bc_ptr3, f_0) == 0x0, "R7uObj_003ae7bc_ptr3.f_0");
#endif

typedef struct R7uObj_003ae7bc_ptr {
    GT_PTR32(void) f_0;
    u8 pad_4[8];
    GT_PTR32(void) f_c;
} R7uObj_003ae7bc_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ae7bc_ptr, f_0) == 0x0, "R7uObj_003ae7bc_ptr.f_0");
_Static_assert(offsetof(R7uObj_003ae7bc_ptr, f_c) == 0xc, "R7uObj_003ae7bc_ptr.f_c");
#endif

typedef struct R7uObj_003ae95c_value {
    u8 pad_0[16];
    GT_PTR32(void) f_10;
} R7uObj_003ae95c_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ae95c_value, f_10) == 0x10, "R7uObj_003ae95c_value.f_10");
#endif

typedef struct R7uObj_003ae95c_ptr4 {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
} R7uObj_003ae95c_ptr4;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ae95c_ptr4, f_c) == 0xc, "R7uObj_003ae95c_ptr4.f_c");
_Static_assert(offsetof(R7uObj_003ae95c_ptr4, f_10) == 0x10, "R7uObj_003ae95c_ptr4.f_10");
#endif

typedef struct R7uObj_003ae95c_tmp {
    u8 pad_0[36];
    GT_PTR32(void) f_24;
    u32 f_28;
    u8 pad_2c[8];
    GT_PTR32(void) f_34;
} R7uObj_003ae95c_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ae95c_tmp, f_24) == 0x24, "R7uObj_003ae95c_tmp.f_24");
_Static_assert(offsetof(R7uObj_003ae95c_tmp, f_28) == 0x28, "R7uObj_003ae95c_tmp.f_28");
_Static_assert(offsetof(R7uObj_003ae95c_tmp, f_34) == 0x34, "R7uObj_003ae95c_tmp.f_34");
#endif

typedef struct R7uObj_003ae95c_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003ae95c_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ae95c_ptr2, f_0) == 0x0, "R7uObj_003ae95c_ptr2.f_0");
#endif

typedef struct R7uObj_003ae95c_tmp2 {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
    s32 f_10;
    u8 pad_14[8];
    GT_PTR32(void) f_1c;
} R7uObj_003ae95c_tmp2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ae95c_tmp2, f_c) == 0xc, "R7uObj_003ae95c_tmp2.f_c");
_Static_assert(offsetof(R7uObj_003ae95c_tmp2, f_10) == 0x10, "R7uObj_003ae95c_tmp2.f_10");
_Static_assert(offsetof(R7uObj_003ae95c_tmp2, f_1c) == 0x1c, "R7uObj_003ae95c_tmp2.f_1c");
#endif

typedef struct R7uObj_003ae95c_ptr3 {
    GT_PTR32(void) f_0;
} R7uObj_003ae95c_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ae95c_ptr3, f_0) == 0x0, "R7uObj_003ae95c_ptr3.f_0");
#endif

typedef struct R7uObj_003ae95c_ptr {
    GT_PTR32(void) f_0;
    u8 pad_4[8];
    GT_PTR32(void) f_c;
} R7uObj_003ae95c_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ae95c_ptr, f_0) == 0x0, "R7uObj_003ae95c_ptr.f_0");
_Static_assert(offsetof(R7uObj_003ae95c_ptr, f_c) == 0xc, "R7uObj_003ae95c_ptr.f_c");
#endif

typedef struct R7uObj_003aeb00_value {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003aeb00_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aeb00_value, f_4) == 0x4, "R7uObj_003aeb00_value.f_4");
#endif

typedef struct R7uObj_003aeb00_object3 {
    GT_PTR32(void) f_0;
} R7uObj_003aeb00_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aeb00_object3, f_0) == 0x0, "R7uObj_003aeb00_object3.f_0");
#endif

typedef struct R7uObj_003aeb00_ptr3 {
    GT_PTR32(void) f_0;
} R7uObj_003aeb00_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aeb00_ptr3, f_0) == 0x0, "R7uObj_003aeb00_ptr3.f_0");
#endif

typedef struct R7uObj_003aeb00_tmp {
    u8 pad_0[16];
    GT_PTR32(void) f_10;
    u8 pad_14[16];
    GT_PTR32(void) f_24;
    u32 f_28;
    u8 pad_2c[8];
    GT_PTR32(void) f_34;
} R7uObj_003aeb00_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aeb00_tmp, f_10) == 0x10, "R7uObj_003aeb00_tmp.f_10");
_Static_assert(offsetof(R7uObj_003aeb00_tmp, f_24) == 0x24, "R7uObj_003aeb00_tmp.f_24");
_Static_assert(offsetof(R7uObj_003aeb00_tmp, f_28) == 0x28, "R7uObj_003aeb00_tmp.f_28");
_Static_assert(offsetof(R7uObj_003aeb00_tmp, f_34) == 0x34, "R7uObj_003aeb00_tmp.f_34");
#endif

typedef struct R7uObj_003aeb00_ptr2 {
    GT_PTR32(void) f_0;
    u8 pad_4[8];
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
} R7uObj_003aeb00_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aeb00_ptr2, f_0) == 0x0, "R7uObj_003aeb00_ptr2.f_0");
_Static_assert(offsetof(R7uObj_003aeb00_ptr2, f_c) == 0xc, "R7uObj_003aeb00_ptr2.f_c");
_Static_assert(offsetof(R7uObj_003aeb00_ptr2, f_10) == 0x10, "R7uObj_003aeb00_ptr2.f_10");
#endif

typedef struct R7uObj_003aeb00_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003aeb00_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aeb00_ptr, f_0) == 0x0, "R7uObj_003aeb00_ptr.f_0");
#endif

typedef struct R7uObj_003aeb00_tmp2 {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
    s32 f_10;
    u8 pad_14[8];
    GT_PTR32(void) f_1c;
} R7uObj_003aeb00_tmp2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aeb00_tmp2, f_c) == 0xc, "R7uObj_003aeb00_tmp2.f_c");
_Static_assert(offsetof(R7uObj_003aeb00_tmp2, f_10) == 0x10, "R7uObj_003aeb00_tmp2.f_10");
_Static_assert(offsetof(R7uObj_003aeb00_tmp2, f_1c) == 0x1c, "R7uObj_003aeb00_tmp2.f_1c");
#endif

typedef struct R7uObj_003aeb00_ptr4 {
    GT_PTR32(void) f_0;
} R7uObj_003aeb00_ptr4;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aeb00_ptr4, f_0) == 0x0, "R7uObj_003aeb00_ptr4.f_0");
#endif

typedef struct R7uObj_003aeb00_ptr6 {
    GT_PTR32(void) f_0;
} R7uObj_003aeb00_ptr6;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aeb00_ptr6, f_0) == 0x0, "R7uObj_003aeb00_ptr6.f_0");
#endif

typedef struct R7uObj_003aefb4_value {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
    GT_PTR32(void) f_18;
    GT_PTR32(void) f_1c;
    u8 pad_20[4];
    GT_PTR32(void) f_24;
    GT_PTR32(void) f_28;
    GT_PTR32(void) f_2c;
    GT_PTR32(void) f_30;
} R7uObj_003aefb4_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aefb4_value, f_8) == 0x8, "R7uObj_003aefb4_value.f_8");
_Static_assert(offsetof(R7uObj_003aefb4_value, f_c) == 0xc, "R7uObj_003aefb4_value.f_c");
_Static_assert(offsetof(R7uObj_003aefb4_value, f_10) == 0x10, "R7uObj_003aefb4_value.f_10");
_Static_assert(offsetof(R7uObj_003aefb4_value, f_14) == 0x14, "R7uObj_003aefb4_value.f_14");
_Static_assert(offsetof(R7uObj_003aefb4_value, f_18) == 0x18, "R7uObj_003aefb4_value.f_18");
_Static_assert(offsetof(R7uObj_003aefb4_value, f_1c) == 0x1c, "R7uObj_003aefb4_value.f_1c");
_Static_assert(offsetof(R7uObj_003aefb4_value, f_24) == 0x24, "R7uObj_003aefb4_value.f_24");
_Static_assert(offsetof(R7uObj_003aefb4_value, f_28) == 0x28, "R7uObj_003aefb4_value.f_28");
_Static_assert(offsetof(R7uObj_003aefb4_value, f_2c) == 0x2c, "R7uObj_003aefb4_value.f_2c");
_Static_assert(offsetof(R7uObj_003aefb4_value, f_30) == 0x30, "R7uObj_003aefb4_value.f_30");
#endif

typedef struct R7uObj_003aefb4_ptr4 {
    GT_PTR32(void) f_0;
} R7uObj_003aefb4_ptr4;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aefb4_ptr4, f_0) == 0x0, "R7uObj_003aefb4_ptr4.f_0");
#endif

typedef struct R7uObj_003aefb4_ptr2 {
    GT_PTR32(void) f_0;
    u8 pad_4[8];
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
} R7uObj_003aefb4_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aefb4_ptr2, f_0) == 0x0, "R7uObj_003aefb4_ptr2.f_0");
_Static_assert(offsetof(R7uObj_003aefb4_ptr2, f_c) == 0xc, "R7uObj_003aefb4_ptr2.f_c");
_Static_assert(offsetof(R7uObj_003aefb4_ptr2, f_10) == 0x10, "R7uObj_003aefb4_ptr2.f_10");
#endif

typedef struct R7uObj_003aefb4_tmp3 {
    u8 pad_0[36];
    GT_PTR32(void) f_24;
    u32 f_28;
    u8 pad_2c[8];
    GT_PTR32(void) f_34;
} R7uObj_003aefb4_tmp3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aefb4_tmp3, f_24) == 0x24, "R7uObj_003aefb4_tmp3.f_24");
_Static_assert(offsetof(R7uObj_003aefb4_tmp3, f_28) == 0x28, "R7uObj_003aefb4_tmp3.f_28");
_Static_assert(offsetof(R7uObj_003aefb4_tmp3, f_34) == 0x34, "R7uObj_003aefb4_tmp3.f_34");
#endif

typedef struct R7uObj_003aefb4_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003aefb4_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aefb4_ptr, f_0) == 0x0, "R7uObj_003aefb4_ptr.f_0");
#endif

typedef struct R7uObj_003aefb4_tmp {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
    s32 f_10;
    u8 pad_14[8];
    GT_PTR32(void) f_1c;
} R7uObj_003aefb4_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aefb4_tmp, f_c) == 0xc, "R7uObj_003aefb4_tmp.f_c");
_Static_assert(offsetof(R7uObj_003aefb4_tmp, f_10) == 0x10, "R7uObj_003aefb4_tmp.f_10");
_Static_assert(offsetof(R7uObj_003aefb4_tmp, f_1c) == 0x1c, "R7uObj_003aefb4_tmp.f_1c");
#endif

typedef struct R7uObj_003aefb4_ptr3 {
    GT_PTR32(void) f_0;
} R7uObj_003aefb4_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003aefb4_ptr3, f_0) == 0x0, "R7uObj_003aefb4_ptr3.f_0");
#endif

typedef struct R7uObj_003afae4_object {
    s32 f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003afae4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003afae4_object, f_0) == 0x0, "R7uObj_003afae4_object.f_0");
_Static_assert(offsetof(R7uObj_003afae4_object, f_4) == 0x4, "R7uObj_003afae4_object.f_4");
_Static_assert(offsetof(R7uObj_003afae4_object, f_8) == 0x8, "R7uObj_003afae4_object.f_8");
#endif

typedef struct R7uObj_003afae4_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003afae4_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003afae4_ptr, f_0) == 0x0, "R7uObj_003afae4_ptr.f_0");
#endif

typedef struct R7uObj_003afae4_object3 {
    u32 f_0;
} R7uObj_003afae4_object3;

_Static_assert(offsetof(R7uObj_003afae4_object3, f_0) == 0x0, "R7uObj_003afae4_object3.f_0");

typedef struct R7uObj_003b0368_value {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
} R7uObj_003b0368_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b0368_value, f_8) == 0x8, "R7uObj_003b0368_value.f_8");
#endif

typedef struct R7uObj_003b0368_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003b0368_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b0368_object2, f_0) == 0x0, "R7uObj_003b0368_object2.f_0");
#endif

typedef struct R7uObj_003b0368_tmp2 {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
} R7uObj_003b0368_tmp2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b0368_tmp2, f_8) == 0x8, "R7uObj_003b0368_tmp2.f_8");
_Static_assert(offsetof(R7uObj_003b0368_tmp2, f_c) == 0xc, "R7uObj_003b0368_tmp2.f_c");
_Static_assert(offsetof(R7uObj_003b0368_tmp2, f_10) == 0x10, "R7uObj_003b0368_tmp2.f_10");
#endif

typedef struct R7uObj_003b4090_object {
    GT_PTR32(void) f_0;
} R7uObj_003b4090_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b4090_object, f_0) == 0x0, "R7uObj_003b4090_object.f_0");
#endif

typedef struct R7uObj_003b4098_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003b4098_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b4098_object, f_0) == 0x0, "R7uObj_003b4098_object.f_0");
_Static_assert(offsetof(R7uObj_003b4098_object, f_4) == 0x4, "R7uObj_003b4098_object.f_4");
#endif

typedef struct R7uObj_003b40a0_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003b40a0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b40a0_object, f_0) == 0x0, "R7uObj_003b40a0_object.f_0");
_Static_assert(offsetof(R7uObj_003b40a0_object, f_4) == 0x4, "R7uObj_003b40a0_object.f_4");
_Static_assert(offsetof(R7uObj_003b40a0_object, f_8) == 0x8, "R7uObj_003b40a0_object.f_8");
#endif

typedef struct R7uObj_003b40ec_value {
    u8 pad_0[8];
    u32 f_8;
} R7uObj_003b40ec_value;

_Static_assert(offsetof(R7uObj_003b40ec_value, f_8) == 0x8, "R7uObj_003b40ec_value.f_8");

typedef struct R7uObj_003b411c_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003b411c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b411c_object, f_0) == 0x0, "R7uObj_003b411c_object.f_0");
_Static_assert(offsetof(R7uObj_003b411c_object, f_4) == 0x4, "R7uObj_003b411c_object.f_4");
_Static_assert(offsetof(R7uObj_003b411c_object, f_8) == 0x8, "R7uObj_003b411c_object.f_8");
#endif

typedef struct R7uObj_003b490c_object3 {
    s32 f_0;
} R7uObj_003b490c_object3;

_Static_assert(offsetof(R7uObj_003b490c_object3, f_0) == 0x0, "R7uObj_003b490c_object3.f_0");

typedef struct R7uObj_003b490c_object {
    s16 f_0;
    s16 f_2;
    s16 f_4;
    s16 f_6;
} R7uObj_003b490c_object;

_Static_assert(offsetof(R7uObj_003b490c_object, f_0) == 0x0, "R7uObj_003b490c_object.f_0");
_Static_assert(offsetof(R7uObj_003b490c_object, f_2) == 0x2, "R7uObj_003b490c_object.f_2");
_Static_assert(offsetof(R7uObj_003b490c_object, f_4) == 0x4, "R7uObj_003b490c_object.f_4");
_Static_assert(offsetof(R7uObj_003b490c_object, f_6) == 0x6, "R7uObj_003b490c_object.f_6");

typedef struct R7uObj_003b490c_ptr {
    u8 pad_0[8];
    s16 f_8;
    s16 f_a;
    s16 f_c;
    s16 f_e;
} R7uObj_003b490c_ptr;

_Static_assert(offsetof(R7uObj_003b490c_ptr, f_8) == 0x8, "R7uObj_003b490c_ptr.f_8");
_Static_assert(offsetof(R7uObj_003b490c_ptr, f_a) == 0xa, "R7uObj_003b490c_ptr.f_a");
_Static_assert(offsetof(R7uObj_003b490c_ptr, f_c) == 0xc, "R7uObj_003b490c_ptr.f_c");
_Static_assert(offsetof(R7uObj_003b490c_ptr, f_e) == 0xe, "R7uObj_003b490c_ptr.f_e");

typedef struct R7uObj_003b4a64_ptr2 {
    s16 f_0;
} R7uObj_003b4a64_ptr2;

_Static_assert(offsetof(R7uObj_003b4a64_ptr2, f_0) == 0x0, "R7uObj_003b4a64_ptr2.f_0");

typedef struct R7uObj_003b4a64_object3 {
    s32 f_0;
} R7uObj_003b4a64_object3;

_Static_assert(offsetof(R7uObj_003b4a64_object3, f_0) == 0x0, "R7uObj_003b4a64_object3.f_0");

typedef struct R7uObj_003b4a64_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003b4a64_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b4a64_ptr, f_0) == 0x0, "R7uObj_003b4a64_ptr.f_0");
#endif

typedef struct R7uObj_003b4eac_value {
    u8 pad_0[1028];
    u32 f_404;
} R7uObj_003b4eac_value;

_Static_assert(offsetof(R7uObj_003b4eac_value, f_404) == 0x404, "R7uObj_003b4eac_value.f_404");

typedef struct R7uObj_003b4fa8_object {
    GT_PTR32(void) f_0;
} R7uObj_003b4fa8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b4fa8_object, f_0) == 0x0, "R7uObj_003b4fa8_object.f_0");
#endif

typedef struct R7uObj_003b4fa8_ptr3 {
    GT_PTR32(void) f_0;
} R7uObj_003b4fa8_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b4fa8_ptr3, f_0) == 0x0, "R7uObj_003b4fa8_ptr3.f_0");
#endif

typedef struct R7uObj_003b4fa8_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003b4fa8_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b4fa8_ptr, f_0) == 0x0, "R7uObj_003b4fa8_ptr.f_0");
#endif

typedef struct R7uObj_003b5044_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003b5044_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b5044_object2, f_0) == 0x0, "R7uObj_003b5044_object2.f_0");
#endif

typedef struct R7uObj_003b5a54_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
} R7uObj_003b5a54_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b5a54_ptr, f_0) == 0x0, "R7uObj_003b5a54_ptr.f_0");
_Static_assert(offsetof(R7uObj_003b5a54_ptr, f_4) == 0x4, "R7uObj_003b5a54_ptr.f_4");
_Static_assert(offsetof(R7uObj_003b5a54_ptr, f_8) == 0x8, "R7uObj_003b5a54_ptr.f_8");
_Static_assert(offsetof(R7uObj_003b5a54_ptr, f_c) == 0xc, "R7uObj_003b5a54_ptr.f_c");
_Static_assert(offsetof(R7uObj_003b5a54_ptr, f_10) == 0x10, "R7uObj_003b5a54_ptr.f_10");
#endif

typedef struct R7uObj_003b5a54_value {
    u8 pad_0[4];
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
} R7uObj_003b5a54_value;

_Static_assert(offsetof(R7uObj_003b5a54_value, f_4) == 0x4, "R7uObj_003b5a54_value.f_4");
_Static_assert(offsetof(R7uObj_003b5a54_value, f_8) == 0x8, "R7uObj_003b5a54_value.f_8");
_Static_assert(offsetof(R7uObj_003b5a54_value, f_c) == 0xc, "R7uObj_003b5a54_value.f_c");
_Static_assert(offsetof(R7uObj_003b5a54_value, f_10) == 0x10, "R7uObj_003b5a54_value.f_10");

typedef struct R7uObj_003b5aa8_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003b5aa8_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b5aa8_ptr, f_0) == 0x0, "R7uObj_003b5aa8_ptr.f_0");
_Static_assert(offsetof(R7uObj_003b5aa8_ptr, f_4) == 0x4, "R7uObj_003b5aa8_ptr.f_4");
#endif

typedef struct R7uObj_003b5aa8_value {
    u8 pad_0[4];
    u32 f_4;
} R7uObj_003b5aa8_value;

_Static_assert(offsetof(R7uObj_003b5aa8_value, f_4) == 0x4, "R7uObj_003b5aa8_value.f_4");

typedef struct R7uObj_003b5b04_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
} R7uObj_003b5b04_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b5b04_ptr, f_0) == 0x0, "R7uObj_003b5b04_ptr.f_0");
_Static_assert(offsetof(R7uObj_003b5b04_ptr, f_4) == 0x4, "R7uObj_003b5b04_ptr.f_4");
_Static_assert(offsetof(R7uObj_003b5b04_ptr, f_8) == 0x8, "R7uObj_003b5b04_ptr.f_8");
_Static_assert(offsetof(R7uObj_003b5b04_ptr, f_c) == 0xc, "R7uObj_003b5b04_ptr.f_c");
_Static_assert(offsetof(R7uObj_003b5b04_ptr, f_10) == 0x10, "R7uObj_003b5b04_ptr.f_10");
#endif

typedef struct R7uObj_003b5b04_object3 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003b5b04_object3;

_Static_assert(offsetof(R7uObj_003b5b04_object3, f_0) == 0x0, "R7uObj_003b5b04_object3.f_0");
_Static_assert(offsetof(R7uObj_003b5b04_object3, f_4) == 0x4, "R7uObj_003b5b04_object3.f_4");
_Static_assert(offsetof(R7uObj_003b5b04_object3, f_8) == 0x8, "R7uObj_003b5b04_object3.f_8");
_Static_assert(offsetof(R7uObj_003b5b04_object3, f_c) == 0xc, "R7uObj_003b5b04_object3.f_c");

typedef struct R7uObj_003b5b04_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003b5b04_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b5b04_object2, f_0) == 0x0, "R7uObj_003b5b04_object2.f_0");
#endif

typedef struct R7uObj_003b5b04_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003b5b04_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b5b04_ptr2, f_0) == 0x0, "R7uObj_003b5b04_ptr2.f_0");
#endif

typedef struct R7uObj_003b5bb0_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003b5bb0_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b5bb0_ptr, f_0) == 0x0, "R7uObj_003b5bb0_ptr.f_0");
_Static_assert(offsetof(R7uObj_003b5bb0_ptr, f_4) == 0x4, "R7uObj_003b5bb0_ptr.f_4");
#endif

typedef struct R7uObj_003b5bb0_object3 {
    u32 f_0;
} R7uObj_003b5bb0_object3;

_Static_assert(offsetof(R7uObj_003b5bb0_object3, f_0) == 0x0, "R7uObj_003b5bb0_object3.f_0");

typedef struct R7uObj_003b5bb0_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003b5bb0_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b5bb0_object2, f_0) == 0x0, "R7uObj_003b5bb0_object2.f_0");
#endif

typedef struct R7uObj_003b5bb0_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003b5bb0_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b5bb0_ptr2, f_0) == 0x0, "R7uObj_003b5bb0_ptr2.f_0");
#endif

typedef struct R7uObj_003b665c_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003b665c_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b665c_object2, f_0) == 0x0, "R7uObj_003b665c_object2.f_0");
#endif

typedef struct R7uObj_003b667c_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003b667c_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b667c_object2, f_0) == 0x0, "R7uObj_003b667c_object2.f_0");
#endif

typedef struct R7uObj_003b66ac_value {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003b66ac_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b66ac_value, f_4) == 0x4, "R7uObj_003b66ac_value.f_4");
#endif

typedef struct R7uObj_003b66ac_ptr {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
    u32 f_1c;
} R7uObj_003b66ac_ptr;

_Static_assert(offsetof(R7uObj_003b66ac_ptr, f_0) == 0x0, "R7uObj_003b66ac_ptr.f_0");
_Static_assert(offsetof(R7uObj_003b66ac_ptr, f_4) == 0x4, "R7uObj_003b66ac_ptr.f_4");
_Static_assert(offsetof(R7uObj_003b66ac_ptr, f_8) == 0x8, "R7uObj_003b66ac_ptr.f_8");
_Static_assert(offsetof(R7uObj_003b66ac_ptr, f_c) == 0xc, "R7uObj_003b66ac_ptr.f_c");
_Static_assert(offsetof(R7uObj_003b66ac_ptr, f_10) == 0x10, "R7uObj_003b66ac_ptr.f_10");
_Static_assert(offsetof(R7uObj_003b66ac_ptr, f_14) == 0x14, "R7uObj_003b66ac_ptr.f_14");
_Static_assert(offsetof(R7uObj_003b66ac_ptr, f_18) == 0x18, "R7uObj_003b66ac_ptr.f_18");
_Static_assert(offsetof(R7uObj_003b66ac_ptr, f_1c) == 0x1c, "R7uObj_003b66ac_ptr.f_1c");

typedef struct R7uObj_003b66ac_ptr2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
    GT_PTR32(void) f_18;
    GT_PTR32(void) f_1c;
} R7uObj_003b66ac_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b66ac_ptr2, f_0) == 0x0, "R7uObj_003b66ac_ptr2.f_0");
_Static_assert(offsetof(R7uObj_003b66ac_ptr2, f_4) == 0x4, "R7uObj_003b66ac_ptr2.f_4");
_Static_assert(offsetof(R7uObj_003b66ac_ptr2, f_8) == 0x8, "R7uObj_003b66ac_ptr2.f_8");
_Static_assert(offsetof(R7uObj_003b66ac_ptr2, f_c) == 0xc, "R7uObj_003b66ac_ptr2.f_c");
_Static_assert(offsetof(R7uObj_003b66ac_ptr2, f_10) == 0x10, "R7uObj_003b66ac_ptr2.f_10");
_Static_assert(offsetof(R7uObj_003b66ac_ptr2, f_14) == 0x14, "R7uObj_003b66ac_ptr2.f_14");
_Static_assert(offsetof(R7uObj_003b66ac_ptr2, f_18) == 0x18, "R7uObj_003b66ac_ptr2.f_18");
_Static_assert(offsetof(R7uObj_003b66ac_ptr2, f_1c) == 0x1c, "R7uObj_003b66ac_ptr2.f_1c");
#endif

typedef struct R7uObj_003b677c_object3 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
    u32 f_1c;
} R7uObj_003b677c_object3;

_Static_assert(offsetof(R7uObj_003b677c_object3, f_0) == 0x0, "R7uObj_003b677c_object3.f_0");
_Static_assert(offsetof(R7uObj_003b677c_object3, f_4) == 0x4, "R7uObj_003b677c_object3.f_4");
_Static_assert(offsetof(R7uObj_003b677c_object3, f_8) == 0x8, "R7uObj_003b677c_object3.f_8");
_Static_assert(offsetof(R7uObj_003b677c_object3, f_c) == 0xc, "R7uObj_003b677c_object3.f_c");
_Static_assert(offsetof(R7uObj_003b677c_object3, f_10) == 0x10, "R7uObj_003b677c_object3.f_10");
_Static_assert(offsetof(R7uObj_003b677c_object3, f_14) == 0x14, "R7uObj_003b677c_object3.f_14");
_Static_assert(offsetof(R7uObj_003b677c_object3, f_18) == 0x18, "R7uObj_003b677c_object3.f_18");
_Static_assert(offsetof(R7uObj_003b677c_object3, f_1c) == 0x1c, "R7uObj_003b677c_object3.f_1c");

typedef struct R7uObj_003b677c_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
    GT_PTR32(void) f_18;
    GT_PTR32(void) f_1c;
} R7uObj_003b677c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b677c_object, f_0) == 0x0, "R7uObj_003b677c_object.f_0");
_Static_assert(offsetof(R7uObj_003b677c_object, f_4) == 0x4, "R7uObj_003b677c_object.f_4");
_Static_assert(offsetof(R7uObj_003b677c_object, f_8) == 0x8, "R7uObj_003b677c_object.f_8");
_Static_assert(offsetof(R7uObj_003b677c_object, f_c) == 0xc, "R7uObj_003b677c_object.f_c");
_Static_assert(offsetof(R7uObj_003b677c_object, f_10) == 0x10, "R7uObj_003b677c_object.f_10");
_Static_assert(offsetof(R7uObj_003b677c_object, f_14) == 0x14, "R7uObj_003b677c_object.f_14");
_Static_assert(offsetof(R7uObj_003b677c_object, f_18) == 0x18, "R7uObj_003b677c_object.f_18");
_Static_assert(offsetof(R7uObj_003b677c_object, f_1c) == 0x1c, "R7uObj_003b677c_object.f_1c");
#endif

typedef struct R7uObj_003b67e4_object {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
    u32 f_1c;
} R7uObj_003b67e4_object;

_Static_assert(offsetof(R7uObj_003b67e4_object, f_0) == 0x0, "R7uObj_003b67e4_object.f_0");
_Static_assert(offsetof(R7uObj_003b67e4_object, f_4) == 0x4, "R7uObj_003b67e4_object.f_4");
_Static_assert(offsetof(R7uObj_003b67e4_object, f_8) == 0x8, "R7uObj_003b67e4_object.f_8");
_Static_assert(offsetof(R7uObj_003b67e4_object, f_c) == 0xc, "R7uObj_003b67e4_object.f_c");
_Static_assert(offsetof(R7uObj_003b67e4_object, f_10) == 0x10, "R7uObj_003b67e4_object.f_10");
_Static_assert(offsetof(R7uObj_003b67e4_object, f_14) == 0x14, "R7uObj_003b67e4_object.f_14");
_Static_assert(offsetof(R7uObj_003b67e4_object, f_18) == 0x18, "R7uObj_003b67e4_object.f_18");
_Static_assert(offsetof(R7uObj_003b67e4_object, f_1c) == 0x1c, "R7uObj_003b67e4_object.f_1c");

typedef struct R7uObj_003b67e4_object3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
    GT_PTR32(void) f_18;
    GT_PTR32(void) f_1c;
} R7uObj_003b67e4_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b67e4_object3, f_0) == 0x0, "R7uObj_003b67e4_object3.f_0");
_Static_assert(offsetof(R7uObj_003b67e4_object3, f_4) == 0x4, "R7uObj_003b67e4_object3.f_4");
_Static_assert(offsetof(R7uObj_003b67e4_object3, f_8) == 0x8, "R7uObj_003b67e4_object3.f_8");
_Static_assert(offsetof(R7uObj_003b67e4_object3, f_c) == 0xc, "R7uObj_003b67e4_object3.f_c");
_Static_assert(offsetof(R7uObj_003b67e4_object3, f_10) == 0x10, "R7uObj_003b67e4_object3.f_10");
_Static_assert(offsetof(R7uObj_003b67e4_object3, f_14) == 0x14, "R7uObj_003b67e4_object3.f_14");
_Static_assert(offsetof(R7uObj_003b67e4_object3, f_18) == 0x18, "R7uObj_003b67e4_object3.f_18");
_Static_assert(offsetof(R7uObj_003b67e4_object3, f_1c) == 0x1c, "R7uObj_003b67e4_object3.f_1c");
#endif

typedef struct R7uObj_003b6854_object3 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
    u32 f_1c;
} R7uObj_003b6854_object3;

_Static_assert(offsetof(R7uObj_003b6854_object3, f_0) == 0x0, "R7uObj_003b6854_object3.f_0");
_Static_assert(offsetof(R7uObj_003b6854_object3, f_4) == 0x4, "R7uObj_003b6854_object3.f_4");
_Static_assert(offsetof(R7uObj_003b6854_object3, f_8) == 0x8, "R7uObj_003b6854_object3.f_8");
_Static_assert(offsetof(R7uObj_003b6854_object3, f_c) == 0xc, "R7uObj_003b6854_object3.f_c");
_Static_assert(offsetof(R7uObj_003b6854_object3, f_10) == 0x10, "R7uObj_003b6854_object3.f_10");
_Static_assert(offsetof(R7uObj_003b6854_object3, f_14) == 0x14, "R7uObj_003b6854_object3.f_14");
_Static_assert(offsetof(R7uObj_003b6854_object3, f_18) == 0x18, "R7uObj_003b6854_object3.f_18");
_Static_assert(offsetof(R7uObj_003b6854_object3, f_1c) == 0x1c, "R7uObj_003b6854_object3.f_1c");

typedef struct R7uObj_003b6854_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
    GT_PTR32(void) f_18;
    GT_PTR32(void) f_1c;
} R7uObj_003b6854_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b6854_object, f_0) == 0x0, "R7uObj_003b6854_object.f_0");
_Static_assert(offsetof(R7uObj_003b6854_object, f_4) == 0x4, "R7uObj_003b6854_object.f_4");
_Static_assert(offsetof(R7uObj_003b6854_object, f_8) == 0x8, "R7uObj_003b6854_object.f_8");
_Static_assert(offsetof(R7uObj_003b6854_object, f_c) == 0xc, "R7uObj_003b6854_object.f_c");
_Static_assert(offsetof(R7uObj_003b6854_object, f_10) == 0x10, "R7uObj_003b6854_object.f_10");
_Static_assert(offsetof(R7uObj_003b6854_object, f_14) == 0x14, "R7uObj_003b6854_object.f_14");
_Static_assert(offsetof(R7uObj_003b6854_object, f_18) == 0x18, "R7uObj_003b6854_object.f_18");
_Static_assert(offsetof(R7uObj_003b6854_object, f_1c) == 0x1c, "R7uObj_003b6854_object.f_1c");
#endif

typedef struct R7uObj_003b6e34_object {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
    u32 f_1c;
} R7uObj_003b6e34_object;

_Static_assert(offsetof(R7uObj_003b6e34_object, f_0) == 0x0, "R7uObj_003b6e34_object.f_0");
_Static_assert(offsetof(R7uObj_003b6e34_object, f_4) == 0x4, "R7uObj_003b6e34_object.f_4");
_Static_assert(offsetof(R7uObj_003b6e34_object, f_8) == 0x8, "R7uObj_003b6e34_object.f_8");
_Static_assert(offsetof(R7uObj_003b6e34_object, f_c) == 0xc, "R7uObj_003b6e34_object.f_c");
_Static_assert(offsetof(R7uObj_003b6e34_object, f_10) == 0x10, "R7uObj_003b6e34_object.f_10");
_Static_assert(offsetof(R7uObj_003b6e34_object, f_14) == 0x14, "R7uObj_003b6e34_object.f_14");
_Static_assert(offsetof(R7uObj_003b6e34_object, f_18) == 0x18, "R7uObj_003b6e34_object.f_18");
_Static_assert(offsetof(R7uObj_003b6e34_object, f_1c) == 0x1c, "R7uObj_003b6e34_object.f_1c");

typedef struct R7uObj_003b6e34_object3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
    GT_PTR32(void) f_18;
    GT_PTR32(void) f_1c;
} R7uObj_003b6e34_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b6e34_object3, f_0) == 0x0, "R7uObj_003b6e34_object3.f_0");
_Static_assert(offsetof(R7uObj_003b6e34_object3, f_4) == 0x4, "R7uObj_003b6e34_object3.f_4");
_Static_assert(offsetof(R7uObj_003b6e34_object3, f_8) == 0x8, "R7uObj_003b6e34_object3.f_8");
_Static_assert(offsetof(R7uObj_003b6e34_object3, f_c) == 0xc, "R7uObj_003b6e34_object3.f_c");
_Static_assert(offsetof(R7uObj_003b6e34_object3, f_10) == 0x10, "R7uObj_003b6e34_object3.f_10");
_Static_assert(offsetof(R7uObj_003b6e34_object3, f_14) == 0x14, "R7uObj_003b6e34_object3.f_14");
_Static_assert(offsetof(R7uObj_003b6e34_object3, f_18) == 0x18, "R7uObj_003b6e34_object3.f_18");
_Static_assert(offsetof(R7uObj_003b6e34_object3, f_1c) == 0x1c, "R7uObj_003b6e34_object3.f_1c");
#endif

typedef struct R7uObj_003b6ea0_object3 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
    u32 f_1c;
} R7uObj_003b6ea0_object3;

_Static_assert(offsetof(R7uObj_003b6ea0_object3, f_0) == 0x0, "R7uObj_003b6ea0_object3.f_0");
_Static_assert(offsetof(R7uObj_003b6ea0_object3, f_4) == 0x4, "R7uObj_003b6ea0_object3.f_4");
_Static_assert(offsetof(R7uObj_003b6ea0_object3, f_8) == 0x8, "R7uObj_003b6ea0_object3.f_8");
_Static_assert(offsetof(R7uObj_003b6ea0_object3, f_c) == 0xc, "R7uObj_003b6ea0_object3.f_c");
_Static_assert(offsetof(R7uObj_003b6ea0_object3, f_10) == 0x10, "R7uObj_003b6ea0_object3.f_10");
_Static_assert(offsetof(R7uObj_003b6ea0_object3, f_14) == 0x14, "R7uObj_003b6ea0_object3.f_14");
_Static_assert(offsetof(R7uObj_003b6ea0_object3, f_18) == 0x18, "R7uObj_003b6ea0_object3.f_18");
_Static_assert(offsetof(R7uObj_003b6ea0_object3, f_1c) == 0x1c, "R7uObj_003b6ea0_object3.f_1c");

typedef struct R7uObj_003b6ea0_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
    GT_PTR32(void) f_18;
    GT_PTR32(void) f_1c;
} R7uObj_003b6ea0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b6ea0_object, f_0) == 0x0, "R7uObj_003b6ea0_object.f_0");
_Static_assert(offsetof(R7uObj_003b6ea0_object, f_4) == 0x4, "R7uObj_003b6ea0_object.f_4");
_Static_assert(offsetof(R7uObj_003b6ea0_object, f_8) == 0x8, "R7uObj_003b6ea0_object.f_8");
_Static_assert(offsetof(R7uObj_003b6ea0_object, f_c) == 0xc, "R7uObj_003b6ea0_object.f_c");
_Static_assert(offsetof(R7uObj_003b6ea0_object, f_10) == 0x10, "R7uObj_003b6ea0_object.f_10");
_Static_assert(offsetof(R7uObj_003b6ea0_object, f_14) == 0x14, "R7uObj_003b6ea0_object.f_14");
_Static_assert(offsetof(R7uObj_003b6ea0_object, f_18) == 0x18, "R7uObj_003b6ea0_object.f_18");
_Static_assert(offsetof(R7uObj_003b6ea0_object, f_1c) == 0x1c, "R7uObj_003b6ea0_object.f_1c");
#endif

typedef struct R7uObj_003b6f0c_object {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
    u32 f_1c;
} R7uObj_003b6f0c_object;

_Static_assert(offsetof(R7uObj_003b6f0c_object, f_0) == 0x0, "R7uObj_003b6f0c_object.f_0");
_Static_assert(offsetof(R7uObj_003b6f0c_object, f_4) == 0x4, "R7uObj_003b6f0c_object.f_4");
_Static_assert(offsetof(R7uObj_003b6f0c_object, f_8) == 0x8, "R7uObj_003b6f0c_object.f_8");
_Static_assert(offsetof(R7uObj_003b6f0c_object, f_c) == 0xc, "R7uObj_003b6f0c_object.f_c");
_Static_assert(offsetof(R7uObj_003b6f0c_object, f_10) == 0x10, "R7uObj_003b6f0c_object.f_10");
_Static_assert(offsetof(R7uObj_003b6f0c_object, f_14) == 0x14, "R7uObj_003b6f0c_object.f_14");
_Static_assert(offsetof(R7uObj_003b6f0c_object, f_18) == 0x18, "R7uObj_003b6f0c_object.f_18");
_Static_assert(offsetof(R7uObj_003b6f0c_object, f_1c) == 0x1c, "R7uObj_003b6f0c_object.f_1c");

typedef struct R7uObj_003b6f0c_object3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
    GT_PTR32(void) f_18;
    GT_PTR32(void) f_1c;
} R7uObj_003b6f0c_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b6f0c_object3, f_0) == 0x0, "R7uObj_003b6f0c_object3.f_0");
_Static_assert(offsetof(R7uObj_003b6f0c_object3, f_4) == 0x4, "R7uObj_003b6f0c_object3.f_4");
_Static_assert(offsetof(R7uObj_003b6f0c_object3, f_8) == 0x8, "R7uObj_003b6f0c_object3.f_8");
_Static_assert(offsetof(R7uObj_003b6f0c_object3, f_c) == 0xc, "R7uObj_003b6f0c_object3.f_c");
_Static_assert(offsetof(R7uObj_003b6f0c_object3, f_10) == 0x10, "R7uObj_003b6f0c_object3.f_10");
_Static_assert(offsetof(R7uObj_003b6f0c_object3, f_14) == 0x14, "R7uObj_003b6f0c_object3.f_14");
_Static_assert(offsetof(R7uObj_003b6f0c_object3, f_18) == 0x18, "R7uObj_003b6f0c_object3.f_18");
_Static_assert(offsetof(R7uObj_003b6f0c_object3, f_1c) == 0x1c, "R7uObj_003b6f0c_object3.f_1c");
#endif

typedef struct R7uObj_003b6f7c_value {
    u8 pad_0[48];
    s32 f_30;
} R7uObj_003b6f7c_value;

_Static_assert(offsetof(R7uObj_003b6f7c_value, f_30) == 0x30, "R7uObj_003b6f7c_value.f_30");

typedef struct R7uObj_003b6f7c_tmp {
    u8 pad_0[28];
    u16 f_1c;
} R7uObj_003b6f7c_tmp;

_Static_assert(offsetof(R7uObj_003b6f7c_tmp, f_1c) == 0x1c, "R7uObj_003b6f7c_tmp.f_1c");

typedef struct R7uObj_003b7070_object {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R7uObj_003b7070_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b7070_object, f_0) == 0x0, "R7uObj_003b7070_object.f_0");
_Static_assert(offsetof(R7uObj_003b7070_object, f_8) == 0x8, "R7uObj_003b7070_object.f_8");
_Static_assert(offsetof(R7uObj_003b7070_object, f_c) == 0xc, "R7uObj_003b7070_object.f_c");
#endif

typedef struct R7uObj_003b7070_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003b7070_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b7070_ptr, f_0) == 0x0, "R7uObj_003b7070_ptr.f_0");
#endif

typedef struct R7uObj_003b70dc_object {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R7uObj_003b70dc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b70dc_object, f_0) == 0x0, "R7uObj_003b70dc_object.f_0");
_Static_assert(offsetof(R7uObj_003b70dc_object, f_8) == 0x8, "R7uObj_003b70dc_object.f_8");
_Static_assert(offsetof(R7uObj_003b70dc_object, f_c) == 0xc, "R7uObj_003b70dc_object.f_c");
#endif

typedef struct R7uObj_003b70dc_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003b70dc_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b70dc_ptr, f_0) == 0x0, "R7uObj_003b70dc_ptr.f_0");
#endif

typedef struct R7uObj_003b7144_value {
    u8 pad_0[12];
    s32 f_c;
    s32 f_10;
    u8 pad_14[28];
    s32 f_30;
} R7uObj_003b7144_value;

_Static_assert(offsetof(R7uObj_003b7144_value, f_c) == 0xc, "R7uObj_003b7144_value.f_c");
_Static_assert(offsetof(R7uObj_003b7144_value, f_10) == 0x10, "R7uObj_003b7144_value.f_10");
_Static_assert(offsetof(R7uObj_003b7144_value, f_30) == 0x30, "R7uObj_003b7144_value.f_30");

typedef struct R7uObj_003b7460_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    u8 pad_8[16];
    GT_PTR32(void) f_18;
} R7uObj_003b7460_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b7460_object, f_0) == 0x0, "R7uObj_003b7460_object.f_0");
_Static_assert(offsetof(R7uObj_003b7460_object, f_4) == 0x4, "R7uObj_003b7460_object.f_4");
_Static_assert(offsetof(R7uObj_003b7460_object, f_18) == 0x18, "R7uObj_003b7460_object.f_18");
#endif

typedef struct R7uObj_003b7460_ptr {
    s32 f_0;
    s32 f_4;
} R7uObj_003b7460_ptr;

_Static_assert(offsetof(R7uObj_003b7460_ptr, f_0) == 0x0, "R7uObj_003b7460_ptr.f_0");
_Static_assert(offsetof(R7uObj_003b7460_ptr, f_4) == 0x4, "R7uObj_003b7460_ptr.f_4");

typedef struct R7uObj_003b7550_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    u8 pad_8[16];
    GT_PTR32(void) f_18;
} R7uObj_003b7550_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b7550_object, f_0) == 0x0, "R7uObj_003b7550_object.f_0");
_Static_assert(offsetof(R7uObj_003b7550_object, f_4) == 0x4, "R7uObj_003b7550_object.f_4");
_Static_assert(offsetof(R7uObj_003b7550_object, f_18) == 0x18, "R7uObj_003b7550_object.f_18");
#endif

typedef struct R7uObj_003b7550_ptr {
    s32 f_0;
    s32 f_4;
} R7uObj_003b7550_ptr;

_Static_assert(offsetof(R7uObj_003b7550_ptr, f_0) == 0x0, "R7uObj_003b7550_ptr.f_0");
_Static_assert(offsetof(R7uObj_003b7550_ptr, f_4) == 0x4, "R7uObj_003b7550_ptr.f_4");

typedef struct R7uObj_003b7628_object {
    GT_PTR32(void) f_0;
} R7uObj_003b7628_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b7628_object, f_0) == 0x0, "R7uObj_003b7628_object.f_0");
#endif

typedef struct R7uObj_003b76c8_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003b76c8_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b76c8_object2, f_0) == 0x0, "R7uObj_003b76c8_object2.f_0");
#endif

typedef struct R7uObj_003b76f8_value {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003b76f8_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b76f8_value, f_4) == 0x4, "R7uObj_003b76f8_value.f_4");
#endif

typedef struct R7uObj_003b76f8_ptr2 {
    u16 f_0;
    u16 f_2;
} R7uObj_003b76f8_ptr2;

_Static_assert(offsetof(R7uObj_003b76f8_ptr2, f_0) == 0x0, "R7uObj_003b76f8_ptr2.f_0");
_Static_assert(offsetof(R7uObj_003b76f8_ptr2, f_2) == 0x2, "R7uObj_003b76f8_ptr2.f_2");

typedef struct R7uObj_003b7790_object3 {
    u64 f_0;
} R7uObj_003b7790_object3;

_Static_assert(offsetof(R7uObj_003b7790_object3, f_0) == 0x0, "R7uObj_003b7790_object3.f_0");

typedef struct R7uObj_003b7848_object {
    u16 f_0;
    u16 f_2;
} R7uObj_003b7848_object;

_Static_assert(offsetof(R7uObj_003b7848_object, f_0) == 0x0, "R7uObj_003b7848_object.f_0");
_Static_assert(offsetof(R7uObj_003b7848_object, f_2) == 0x2, "R7uObj_003b7848_object.f_2");

typedef struct R7uObj_003b7908_value {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003b7908_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b7908_value, f_4) == 0x4, "R7uObj_003b7908_value.f_4");
#endif

typedef struct R7uObj_003b7988_value {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
    u8 pad_8[20];
    GT_PTR32(void) f_1c;
} R7uObj_003b7988_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b7988_value, f_4) == 0x4, "R7uObj_003b7988_value.f_4");
_Static_assert(offsetof(R7uObj_003b7988_value, f_1c) == 0x1c, "R7uObj_003b7988_value.f_1c");
#endif

typedef struct R7uObj_003b7988_ptr {
    s16 f_0;
    s16 f_2;
} R7uObj_003b7988_ptr;

_Static_assert(offsetof(R7uObj_003b7988_ptr, f_0) == 0x0, "R7uObj_003b7988_ptr.f_0");
_Static_assert(offsetof(R7uObj_003b7988_ptr, f_2) == 0x2, "R7uObj_003b7988_ptr.f_2");

typedef struct R7uObj_003b7988_tmp {
    u8 pad_0[226];
    u16 f_e2;
} R7uObj_003b7988_tmp;

_Static_assert(offsetof(R7uObj_003b7988_tmp, f_e2) == 0xe2, "R7uObj_003b7988_tmp.f_e2");

typedef struct R7uObj_003b7bf0_value {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
    u8 pad_8[20];
    GT_PTR32(void) f_1c;
} R7uObj_003b7bf0_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b7bf0_value, f_4) == 0x4, "R7uObj_003b7bf0_value.f_4");
_Static_assert(offsetof(R7uObj_003b7bf0_value, f_1c) == 0x1c, "R7uObj_003b7bf0_value.f_1c");
#endif

typedef struct R7uObj_003b7bf0_ptr {
    s16 f_0;
    s16 f_2;
} R7uObj_003b7bf0_ptr;

_Static_assert(offsetof(R7uObj_003b7bf0_ptr, f_0) == 0x0, "R7uObj_003b7bf0_ptr.f_0");
_Static_assert(offsetof(R7uObj_003b7bf0_ptr, f_2) == 0x2, "R7uObj_003b7bf0_ptr.f_2");

typedef struct R7uObj_003b7bf0_tmp {
    u8 pad_0[226];
    u16 f_e2;
} R7uObj_003b7bf0_tmp;

_Static_assert(offsetof(R7uObj_003b7bf0_tmp, f_e2) == 0xe2, "R7uObj_003b7bf0_tmp.f_e2");

typedef struct R7uObj_003b7c8c_value {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003b7c8c_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b7c8c_value, f_4) == 0x4, "R7uObj_003b7c8c_value.f_4");
#endif

typedef struct R7uObj_003b7c8c_ptr3 {
    u16 f_0;
    u16 f_2;
} R7uObj_003b7c8c_ptr3;

_Static_assert(offsetof(R7uObj_003b7c8c_ptr3, f_0) == 0x0, "R7uObj_003b7c8c_ptr3.f_0");
_Static_assert(offsetof(R7uObj_003b7c8c_ptr3, f_2) == 0x2, "R7uObj_003b7c8c_ptr3.f_2");

typedef struct R7uObj_003b7d1c_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u8 pad_c[4];
    u32 f_10;
    u32 f_14;
} R7uObj_003b7d1c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b7d1c_object, f_0) == 0x0, "R7uObj_003b7d1c_object.f_0");
_Static_assert(offsetof(R7uObj_003b7d1c_object, f_4) == 0x4, "R7uObj_003b7d1c_object.f_4");
_Static_assert(offsetof(R7uObj_003b7d1c_object, f_8) == 0x8, "R7uObj_003b7d1c_object.f_8");
_Static_assert(offsetof(R7uObj_003b7d1c_object, f_10) == 0x10, "R7uObj_003b7d1c_object.f_10");
_Static_assert(offsetof(R7uObj_003b7d1c_object, f_14) == 0x14, "R7uObj_003b7d1c_object.f_14");
#endif

typedef struct R7uObj_003b7d9c_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u8 pad_c[4];
    u32 f_10;
    u32 f_14;
} R7uObj_003b7d9c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b7d9c_object, f_0) == 0x0, "R7uObj_003b7d9c_object.f_0");
_Static_assert(offsetof(R7uObj_003b7d9c_object, f_4) == 0x4, "R7uObj_003b7d9c_object.f_4");
_Static_assert(offsetof(R7uObj_003b7d9c_object, f_8) == 0x8, "R7uObj_003b7d9c_object.f_8");
_Static_assert(offsetof(R7uObj_003b7d9c_object, f_10) == 0x10, "R7uObj_003b7d9c_object.f_10");
_Static_assert(offsetof(R7uObj_003b7d9c_object, f_14) == 0x14, "R7uObj_003b7d9c_object.f_14");
#endif

typedef struct R7uObj_003b8334_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003b8334_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b8334_object2, f_0) == 0x0, "R7uObj_003b8334_object2.f_0");
#endif

typedef struct R7uObj_003b8354_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003b8354_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b8354_object2, f_0) == 0x0, "R7uObj_003b8354_object2.f_0");
#endif

typedef struct R7uObj_003b83ac_ptr {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u8 pad_10[4];
    u32 f_14;
    u32 f_18;
} R7uObj_003b83ac_ptr;

_Static_assert(offsetof(R7uObj_003b83ac_ptr, f_0) == 0x0, "R7uObj_003b83ac_ptr.f_0");
_Static_assert(offsetof(R7uObj_003b83ac_ptr, f_4) == 0x4, "R7uObj_003b83ac_ptr.f_4");
_Static_assert(offsetof(R7uObj_003b83ac_ptr, f_8) == 0x8, "R7uObj_003b83ac_ptr.f_8");
_Static_assert(offsetof(R7uObj_003b83ac_ptr, f_c) == 0xc, "R7uObj_003b83ac_ptr.f_c");
_Static_assert(offsetof(R7uObj_003b83ac_ptr, f_14) == 0x14, "R7uObj_003b83ac_ptr.f_14");
_Static_assert(offsetof(R7uObj_003b83ac_ptr, f_18) == 0x18, "R7uObj_003b83ac_ptr.f_18");

typedef struct R7uObj_003b83ac_ptr3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
    GT_PTR32(void) f_18;
} R7uObj_003b83ac_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b83ac_ptr3, f_0) == 0x0, "R7uObj_003b83ac_ptr3.f_0");
_Static_assert(offsetof(R7uObj_003b83ac_ptr3, f_4) == 0x4, "R7uObj_003b83ac_ptr3.f_4");
_Static_assert(offsetof(R7uObj_003b83ac_ptr3, f_8) == 0x8, "R7uObj_003b83ac_ptr3.f_8");
_Static_assert(offsetof(R7uObj_003b83ac_ptr3, f_c) == 0xc, "R7uObj_003b83ac_ptr3.f_c");
_Static_assert(offsetof(R7uObj_003b83ac_ptr3, f_10) == 0x10, "R7uObj_003b83ac_ptr3.f_10");
_Static_assert(offsetof(R7uObj_003b83ac_ptr3, f_14) == 0x14, "R7uObj_003b83ac_ptr3.f_14");
_Static_assert(offsetof(R7uObj_003b83ac_ptr3, f_18) == 0x18, "R7uObj_003b83ac_ptr3.f_18");
#endif

typedef struct R7uObj_003b83ac_ptr2 {
    u32 f_0;
} R7uObj_003b83ac_ptr2;

_Static_assert(offsetof(R7uObj_003b83ac_ptr2, f_0) == 0x0, "R7uObj_003b83ac_ptr2.f_0");

typedef struct R7uObj_003b8710_ptr {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u8 pad_10[4];
    u32 f_14;
} R7uObj_003b8710_ptr;

_Static_assert(offsetof(R7uObj_003b8710_ptr, f_0) == 0x0, "R7uObj_003b8710_ptr.f_0");
_Static_assert(offsetof(R7uObj_003b8710_ptr, f_4) == 0x4, "R7uObj_003b8710_ptr.f_4");
_Static_assert(offsetof(R7uObj_003b8710_ptr, f_8) == 0x8, "R7uObj_003b8710_ptr.f_8");
_Static_assert(offsetof(R7uObj_003b8710_ptr, f_c) == 0xc, "R7uObj_003b8710_ptr.f_c");
_Static_assert(offsetof(R7uObj_003b8710_ptr, f_14) == 0x14, "R7uObj_003b8710_ptr.f_14");

typedef struct R7uObj_003b8710_ptr3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
} R7uObj_003b8710_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b8710_ptr3, f_0) == 0x0, "R7uObj_003b8710_ptr3.f_0");
_Static_assert(offsetof(R7uObj_003b8710_ptr3, f_4) == 0x4, "R7uObj_003b8710_ptr3.f_4");
_Static_assert(offsetof(R7uObj_003b8710_ptr3, f_8) == 0x8, "R7uObj_003b8710_ptr3.f_8");
_Static_assert(offsetof(R7uObj_003b8710_ptr3, f_c) == 0xc, "R7uObj_003b8710_ptr3.f_c");
_Static_assert(offsetof(R7uObj_003b8710_ptr3, f_10) == 0x10, "R7uObj_003b8710_ptr3.f_10");
_Static_assert(offsetof(R7uObj_003b8710_ptr3, f_14) == 0x14, "R7uObj_003b8710_ptr3.f_14");
#endif

typedef struct R7uObj_003b8710_ptr2 {
    u32 f_0;
} R7uObj_003b8710_ptr2;

_Static_assert(offsetof(R7uObj_003b8710_ptr2, f_0) == 0x0, "R7uObj_003b8710_ptr2.f_0");

typedef struct R7uObj_003b8758_value {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    u8 pad_c[8];
    GT_PTR32(void) f_14;
} R7uObj_003b8758_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b8758_value, f_8) == 0x8, "R7uObj_003b8758_value.f_8");
_Static_assert(offsetof(R7uObj_003b8758_value, f_14) == 0x14, "R7uObj_003b8758_value.f_14");
#endif

typedef struct R7uObj_003b8758_tmp {
    u8 pad_0[108];
    GT_PTR32(void) f_6c;
    GT_PTR32(void) f_70;
    GT_PTR32(void) f_74;
    GT_PTR32(void) f_78;
} R7uObj_003b8758_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b8758_tmp, f_6c) == 0x6c, "R7uObj_003b8758_tmp.f_6c");
_Static_assert(offsetof(R7uObj_003b8758_tmp, f_70) == 0x70, "R7uObj_003b8758_tmp.f_70");
_Static_assert(offsetof(R7uObj_003b8758_tmp, f_74) == 0x74, "R7uObj_003b8758_tmp.f_74");
_Static_assert(offsetof(R7uObj_003b8758_tmp, f_78) == 0x78, "R7uObj_003b8758_tmp.f_78");
#endif

typedef struct R7uObj_003b8804_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003b8804_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b8804_ptr2, f_0) == 0x0, "R7uObj_003b8804_ptr2.f_0");
#endif

typedef struct R7uObj_003b8804_ptr5 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u8 pad_10[4];
    u32 f_14;
    u32 f_18;
} R7uObj_003b8804_ptr5;

_Static_assert(offsetof(R7uObj_003b8804_ptr5, f_0) == 0x0, "R7uObj_003b8804_ptr5.f_0");
_Static_assert(offsetof(R7uObj_003b8804_ptr5, f_4) == 0x4, "R7uObj_003b8804_ptr5.f_4");
_Static_assert(offsetof(R7uObj_003b8804_ptr5, f_8) == 0x8, "R7uObj_003b8804_ptr5.f_8");
_Static_assert(offsetof(R7uObj_003b8804_ptr5, f_c) == 0xc, "R7uObj_003b8804_ptr5.f_c");
_Static_assert(offsetof(R7uObj_003b8804_ptr5, f_14) == 0x14, "R7uObj_003b8804_ptr5.f_14");
_Static_assert(offsetof(R7uObj_003b8804_ptr5, f_18) == 0x18, "R7uObj_003b8804_ptr5.f_18");

typedef struct R7uObj_003b8804_ptr4 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
    GT_PTR32(void) f_18;
} R7uObj_003b8804_ptr4;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b8804_ptr4, f_0) == 0x0, "R7uObj_003b8804_ptr4.f_0");
_Static_assert(offsetof(R7uObj_003b8804_ptr4, f_4) == 0x4, "R7uObj_003b8804_ptr4.f_4");
_Static_assert(offsetof(R7uObj_003b8804_ptr4, f_8) == 0x8, "R7uObj_003b8804_ptr4.f_8");
_Static_assert(offsetof(R7uObj_003b8804_ptr4, f_c) == 0xc, "R7uObj_003b8804_ptr4.f_c");
_Static_assert(offsetof(R7uObj_003b8804_ptr4, f_10) == 0x10, "R7uObj_003b8804_ptr4.f_10");
_Static_assert(offsetof(R7uObj_003b8804_ptr4, f_14) == 0x14, "R7uObj_003b8804_ptr4.f_14");
_Static_assert(offsetof(R7uObj_003b8804_ptr4, f_18) == 0x18, "R7uObj_003b8804_ptr4.f_18");
#endif

typedef struct R7uObj_003b8804_ptr6 {
    u32 f_0;
} R7uObj_003b8804_ptr6;

_Static_assert(offsetof(R7uObj_003b8804_ptr6, f_0) == 0x0, "R7uObj_003b8804_ptr6.f_0");

typedef struct R7uObj_003b8804_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003b8804_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b8804_object2, f_0) == 0x0, "R7uObj_003b8804_object2.f_0");
#endif

typedef struct R7uObj_003b8804_ptr3 {
    GT_PTR32(void) f_0;
} R7uObj_003b8804_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b8804_ptr3, f_0) == 0x0, "R7uObj_003b8804_ptr3.f_0");
#endif

typedef struct R7uObj_003b9194_value {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
} R7uObj_003b9194_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b9194_value, f_c) == 0xc, "R7uObj_003b9194_value.f_c");
#endif

typedef struct R7uObj_003b9194_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003b9194_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b9194_ptr, f_0) == 0x0, "R7uObj_003b9194_ptr.f_0");
#endif

typedef struct R7uObj_003b91b8_object2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003b91b8_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b91b8_object2, f_0) == 0x0, "R7uObj_003b91b8_object2.f_0");
_Static_assert(offsetof(R7uObj_003b91b8_object2, f_4) == 0x4, "R7uObj_003b91b8_object2.f_4");
#endif

typedef struct R7uObj_003b91b8_ptr {
    s32 f_0;
} R7uObj_003b91b8_ptr;

_Static_assert(offsetof(R7uObj_003b91b8_ptr, f_0) == 0x0, "R7uObj_003b91b8_ptr.f_0");

typedef struct R7uObj_003b91b8_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003b91b8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b91b8_object, f_0) == 0x0, "R7uObj_003b91b8_object.f_0");
_Static_assert(offsetof(R7uObj_003b91b8_object, f_4) == 0x4, "R7uObj_003b91b8_object.f_4");
_Static_assert(offsetof(R7uObj_003b91b8_object, f_8) == 0x8, "R7uObj_003b91b8_object.f_8");
#endif

typedef struct R7uObj_003b91b8_tmp2 {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003b91b8_tmp2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b91b8_tmp2, f_4) == 0x4, "R7uObj_003b91b8_tmp2.f_4");
#endif

typedef struct R7uObj_003b9288_value {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
} R7uObj_003b9288_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b9288_value, f_8) == 0x8, "R7uObj_003b9288_value.f_8");
#endif

typedef struct R7uObj_003b9288_tmp {
    u8 pad_0[108];
    GT_PTR32(void) f_6c;
    GT_PTR32(void) f_70;
    GT_PTR32(void) f_74;
    GT_PTR32(void) f_78;
} R7uObj_003b9288_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b9288_tmp, f_6c) == 0x6c, "R7uObj_003b9288_tmp.f_6c");
_Static_assert(offsetof(R7uObj_003b9288_tmp, f_70) == 0x70, "R7uObj_003b9288_tmp.f_70");
_Static_assert(offsetof(R7uObj_003b9288_tmp, f_74) == 0x74, "R7uObj_003b9288_tmp.f_74");
_Static_assert(offsetof(R7uObj_003b9288_tmp, f_78) == 0x78, "R7uObj_003b9288_tmp.f_78");
#endif

typedef struct R7uObj_003b93b4_value {
    u8 pad_0[104];
    s32 f_68;
} R7uObj_003b93b4_value;

_Static_assert(offsetof(R7uObj_003b93b4_value, f_68) == 0x68, "R7uObj_003b93b4_value.f_68");

typedef struct R7uObj_003b951c_value {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
} R7uObj_003b951c_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b951c_value, f_c) == 0xc, "R7uObj_003b951c_value.f_c");
#endif

typedef struct R7uObj_003b951c_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003b951c_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b951c_ptr, f_0) == 0x0, "R7uObj_003b951c_ptr.f_0");
#endif

typedef struct R7uObj_003b9540_value {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
} R7uObj_003b9540_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b9540_value, f_c) == 0xc, "R7uObj_003b9540_value.f_c");
#endif

typedef struct R7uObj_003b9540_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003b9540_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b9540_ptr, f_0) == 0x0, "R7uObj_003b9540_ptr.f_0");
#endif

typedef struct R7uObj_003b9564_value {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
} R7uObj_003b9564_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b9564_value, f_c) == 0xc, "R7uObj_003b9564_value.f_c");
#endif

typedef struct R7uObj_003b9564_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003b9564_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b9564_ptr, f_0) == 0x0, "R7uObj_003b9564_ptr.f_0");
#endif

typedef struct R7uObj_003b9590_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003b9590_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b9590_object, f_0) == 0x0, "R7uObj_003b9590_object.f_0");
_Static_assert(offsetof(R7uObj_003b9590_object, f_4) == 0x4, "R7uObj_003b9590_object.f_4");
#endif

typedef struct R7uObj_003b95c0_object {
    GT_PTR32(void) f_0;
} R7uObj_003b95c0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b95c0_object, f_0) == 0x0, "R7uObj_003b95c0_object.f_0");
#endif

typedef struct R7uObj_003b95c8_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003b95c8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b95c8_object, f_0) == 0x0, "R7uObj_003b95c8_object.f_0");
_Static_assert(offsetof(R7uObj_003b95c8_object, f_4) == 0x4, "R7uObj_003b95c8_object.f_4");
#endif

typedef struct R7uObj_003b95f8_object {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    u32 f_10;
} R7uObj_003b95f8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b95f8_object, f_0) == 0x0, "R7uObj_003b95f8_object.f_0");
_Static_assert(offsetof(R7uObj_003b95f8_object, f_8) == 0x8, "R7uObj_003b95f8_object.f_8");
_Static_assert(offsetof(R7uObj_003b95f8_object, f_c) == 0xc, "R7uObj_003b95f8_object.f_c");
_Static_assert(offsetof(R7uObj_003b95f8_object, f_10) == 0x10, "R7uObj_003b95f8_object.f_10");
#endif

typedef struct R7uObj_003b966c_object {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    u32 f_10;
} R7uObj_003b966c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b966c_object, f_0) == 0x0, "R7uObj_003b966c_object.f_0");
_Static_assert(offsetof(R7uObj_003b966c_object, f_8) == 0x8, "R7uObj_003b966c_object.f_8");
_Static_assert(offsetof(R7uObj_003b966c_object, f_c) == 0xc, "R7uObj_003b966c_object.f_c");
_Static_assert(offsetof(R7uObj_003b966c_object, f_10) == 0x10, "R7uObj_003b966c_object.f_10");
#endif

typedef struct R7uObj_003b979c_object2 {
    u32 f_0;
} R7uObj_003b979c_object2;

_Static_assert(offsetof(R7uObj_003b979c_object2, f_0) == 0x0, "R7uObj_003b979c_object2.f_0");

typedef struct R7uObj_003b979c_object {
    GT_PTR32(void) f_0;
} R7uObj_003b979c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b979c_object, f_0) == 0x0, "R7uObj_003b979c_object.f_0");
#endif

typedef struct R7uObj_003b979c_tmp2 {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
} R7uObj_003b979c_tmp2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b979c_tmp2, f_8) == 0x8, "R7uObj_003b979c_tmp2.f_8");
#endif

typedef struct R7uObj_003b979c_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003b979c_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b979c_ptr2, f_0) == 0x0, "R7uObj_003b979c_ptr2.f_0");
#endif

typedef struct R7uObj_003b979c_ptr {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
} R7uObj_003b979c_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b979c_ptr, f_0) == 0x0, "R7uObj_003b979c_ptr.f_0");
_Static_assert(offsetof(R7uObj_003b979c_ptr, f_8) == 0x8, "R7uObj_003b979c_ptr.f_8");
#endif

typedef struct R7uObj_003b98cc_object2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003b98cc_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b98cc_object2, f_0) == 0x0, "R7uObj_003b98cc_object2.f_0");
_Static_assert(offsetof(R7uObj_003b98cc_object2, f_4) == 0x4, "R7uObj_003b98cc_object2.f_4");
#endif

typedef struct R7uObj_003b9954_value3 {
    u8 pad_0[4];
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003b9954_value3;

_Static_assert(offsetof(R7uObj_003b9954_value3, f_4) == 0x4, "R7uObj_003b9954_value3.f_4");
_Static_assert(offsetof(R7uObj_003b9954_value3, f_8) == 0x8, "R7uObj_003b9954_value3.f_8");
_Static_assert(offsetof(R7uObj_003b9954_value3, f_c) == 0xc, "R7uObj_003b9954_value3.f_c");

typedef struct R7uObj_003b9954_value {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R7uObj_003b9954_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003b9954_value, f_4) == 0x4, "R7uObj_003b9954_value.f_4");
_Static_assert(offsetof(R7uObj_003b9954_value, f_8) == 0x8, "R7uObj_003b9954_value.f_8");
_Static_assert(offsetof(R7uObj_003b9954_value, f_c) == 0xc, "R7uObj_003b9954_value.f_c");
#endif

typedef struct R7uObj_003ba6f0_object {
    GT_PTR32(void) f_0;
} R7uObj_003ba6f0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ba6f0_object, f_0) == 0x0, "R7uObj_003ba6f0_object.f_0");
#endif

typedef struct R7uObj_003ba774_value {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003ba774_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ba774_value, f_4) == 0x4, "R7uObj_003ba774_value.f_4");
#endif

typedef struct R7uObj_003ba774_tmp4 {
    u8 pad_0[4];
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003ba774_tmp4;

_Static_assert(offsetof(R7uObj_003ba774_tmp4, f_4) == 0x4, "R7uObj_003ba774_tmp4.f_4");
_Static_assert(offsetof(R7uObj_003ba774_tmp4, f_8) == 0x8, "R7uObj_003ba774_tmp4.f_8");
_Static_assert(offsetof(R7uObj_003ba774_tmp4, f_c) == 0xc, "R7uObj_003ba774_tmp4.f_c");

typedef struct R7uObj_003ba774_tmp3 {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R7uObj_003ba774_tmp3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ba774_tmp3, f_4) == 0x4, "R7uObj_003ba774_tmp3.f_4");
_Static_assert(offsetof(R7uObj_003ba774_tmp3, f_8) == 0x8, "R7uObj_003ba774_tmp3.f_8");
_Static_assert(offsetof(R7uObj_003ba774_tmp3, f_c) == 0xc, "R7uObj_003ba774_tmp3.f_c");
#endif

typedef struct R7uObj_003ba850_value3 {
    u8 pad_0[4];
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003ba850_value3;

_Static_assert(offsetof(R7uObj_003ba850_value3, f_4) == 0x4, "R7uObj_003ba850_value3.f_4");
_Static_assert(offsetof(R7uObj_003ba850_value3, f_8) == 0x8, "R7uObj_003ba850_value3.f_8");
_Static_assert(offsetof(R7uObj_003ba850_value3, f_c) == 0xc, "R7uObj_003ba850_value3.f_c");

typedef struct R7uObj_003ba850_value {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R7uObj_003ba850_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ba850_value, f_4) == 0x4, "R7uObj_003ba850_value.f_4");
_Static_assert(offsetof(R7uObj_003ba850_value, f_8) == 0x8, "R7uObj_003ba850_value.f_8");
_Static_assert(offsetof(R7uObj_003ba850_value, f_c) == 0xc, "R7uObj_003ba850_value.f_c");
#endif

typedef struct R7uObj_003ba8d0_value {
    u8 pad_0[4];
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003ba8d0_value;

_Static_assert(offsetof(R7uObj_003ba8d0_value, f_4) == 0x4, "R7uObj_003ba8d0_value.f_4");
_Static_assert(offsetof(R7uObj_003ba8d0_value, f_8) == 0x8, "R7uObj_003ba8d0_value.f_8");
_Static_assert(offsetof(R7uObj_003ba8d0_value, f_c) == 0xc, "R7uObj_003ba8d0_value.f_c");

typedef struct R7uObj_003ba8d0_value3 {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R7uObj_003ba8d0_value3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ba8d0_value3, f_4) == 0x4, "R7uObj_003ba8d0_value3.f_4");
_Static_assert(offsetof(R7uObj_003ba8d0_value3, f_8) == 0x8, "R7uObj_003ba8d0_value3.f_8");
_Static_assert(offsetof(R7uObj_003ba8d0_value3, f_c) == 0xc, "R7uObj_003ba8d0_value3.f_c");
#endif

typedef struct R7uObj_003ba958_value3 {
    u8 pad_0[4];
    u32 f_4;
    GT_PTR32(void) f_8;
    u8 f_c;
    u8 pad_d[3];
    u32 f_10;
    u32 f_14;
    u32 f_18;
    u16 f_1c;
} R7uObj_003ba958_value3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ba958_value3, f_4) == 0x4, "R7uObj_003ba958_value3.f_4");
_Static_assert(offsetof(R7uObj_003ba958_value3, f_8) == 0x8, "R7uObj_003ba958_value3.f_8");
_Static_assert(offsetof(R7uObj_003ba958_value3, f_c) == 0xc, "R7uObj_003ba958_value3.f_c");
_Static_assert(offsetof(R7uObj_003ba958_value3, f_10) == 0x10, "R7uObj_003ba958_value3.f_10");
_Static_assert(offsetof(R7uObj_003ba958_value3, f_14) == 0x14, "R7uObj_003ba958_value3.f_14");
_Static_assert(offsetof(R7uObj_003ba958_value3, f_18) == 0x18, "R7uObj_003ba958_value3.f_18");
_Static_assert(offsetof(R7uObj_003ba958_value3, f_1c) == 0x1c, "R7uObj_003ba958_value3.f_1c");
#endif

typedef struct R7uObj_003ba958_tmp {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
    GT_PTR32(void) f_18;
    GT_PTR32(void) f_1c;
    GT_PTR32(void) f_20;
    GT_PTR32(void) f_24;
} R7uObj_003ba958_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ba958_tmp, f_c) == 0xc, "R7uObj_003ba958_tmp.f_c");
_Static_assert(offsetof(R7uObj_003ba958_tmp, f_10) == 0x10, "R7uObj_003ba958_tmp.f_10");
_Static_assert(offsetof(R7uObj_003ba958_tmp, f_14) == 0x14, "R7uObj_003ba958_tmp.f_14");
_Static_assert(offsetof(R7uObj_003ba958_tmp, f_18) == 0x18, "R7uObj_003ba958_tmp.f_18");
_Static_assert(offsetof(R7uObj_003ba958_tmp, f_1c) == 0x1c, "R7uObj_003ba958_tmp.f_1c");
_Static_assert(offsetof(R7uObj_003ba958_tmp, f_20) == 0x20, "R7uObj_003ba958_tmp.f_20");
_Static_assert(offsetof(R7uObj_003ba958_tmp, f_24) == 0x24, "R7uObj_003ba958_tmp.f_24");
#endif

typedef struct R7uObj_003ba958_tmp2 {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
} R7uObj_003ba958_tmp2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ba958_tmp2, f_8) == 0x8, "R7uObj_003ba958_tmp2.f_8");
#endif

typedef struct R7uObj_003baa18_object {
    GT_PTR32(void) f_0;
} R7uObj_003baa18_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003baa18_object, f_0) == 0x0, "R7uObj_003baa18_object.f_0");
#endif

typedef struct R7uObj_003baa18_ptr {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    s32 f_8;
    u8 pad_c[4];
    GT_PTR32(void) f_10;
    s8 f_14;
    u8 pad_15[3];
    GT_PTR32(void) f_18;
} R7uObj_003baa18_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003baa18_ptr, f_0) == 0x0, "R7uObj_003baa18_ptr.f_0");
_Static_assert(offsetof(R7uObj_003baa18_ptr, f_8) == 0x8, "R7uObj_003baa18_ptr.f_8");
_Static_assert(offsetof(R7uObj_003baa18_ptr, f_10) == 0x10, "R7uObj_003baa18_ptr.f_10");
_Static_assert(offsetof(R7uObj_003baa18_ptr, f_14) == 0x14, "R7uObj_003baa18_ptr.f_14");
_Static_assert(offsetof(R7uObj_003baa18_ptr, f_18) == 0x18, "R7uObj_003baa18_ptr.f_18");
#endif

typedef struct R7uObj_003baa18_ptr4 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003baa18_ptr4;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003baa18_ptr4, f_0) == 0x0, "R7uObj_003baa18_ptr4.f_0");
_Static_assert(offsetof(R7uObj_003baa18_ptr4, f_4) == 0x4, "R7uObj_003baa18_ptr4.f_4");
#endif

typedef struct R7uObj_003baa18_ptr2 {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
} R7uObj_003baa18_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003baa18_ptr2, f_0) == 0x0, "R7uObj_003baa18_ptr2.f_0");
_Static_assert(offsetof(R7uObj_003baa18_ptr2, f_8) == 0x8, "R7uObj_003baa18_ptr2.f_8");
#endif

typedef struct R7uObj_003bab68_object2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003bab68_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bab68_object2, f_0) == 0x0, "R7uObj_003bab68_object2.f_0");
_Static_assert(offsetof(R7uObj_003bab68_object2, f_4) == 0x4, "R7uObj_003bab68_object2.f_4");
#endif

typedef struct R7uObj_003babe4_object {
    s32 f_0;
} R7uObj_003babe4_object;

_Static_assert(offsetof(R7uObj_003babe4_object, f_0) == 0x0, "R7uObj_003babe4_object.f_0");

typedef struct R7uObj_003bac68_value {
    u8 pad_0[4];
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003bac68_value;

_Static_assert(offsetof(R7uObj_003bac68_value, f_4) == 0x4, "R7uObj_003bac68_value.f_4");
_Static_assert(offsetof(R7uObj_003bac68_value, f_8) == 0x8, "R7uObj_003bac68_value.f_8");
_Static_assert(offsetof(R7uObj_003bac68_value, f_c) == 0xc, "R7uObj_003bac68_value.f_c");

typedef struct R7uObj_003bac68_value3 {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R7uObj_003bac68_value3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bac68_value3, f_4) == 0x4, "R7uObj_003bac68_value3.f_4");
_Static_assert(offsetof(R7uObj_003bac68_value3, f_8) == 0x8, "R7uObj_003bac68_value3.f_8");
_Static_assert(offsetof(R7uObj_003bac68_value3, f_c) == 0xc, "R7uObj_003bac68_value3.f_c");
#endif

typedef struct R7uObj_003baed0_value {
    u8 pad_0[16];
    GT_PTR32(void) f_10;
} R7uObj_003baed0_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003baed0_value, f_10) == 0x10, "R7uObj_003baed0_value.f_10");
#endif

typedef struct R7uObj_003baed0_value3 {
    u8 pad_0[16];
    u32 f_10;
} R7uObj_003baed0_value3;

_Static_assert(offsetof(R7uObj_003baed0_value3, f_10) == 0x10, "R7uObj_003baed0_value3.f_10");

typedef struct R7uObj_003baf50_value {
    u8 pad_0[4];
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003baf50_value;

_Static_assert(offsetof(R7uObj_003baf50_value, f_4) == 0x4, "R7uObj_003baf50_value.f_4");
_Static_assert(offsetof(R7uObj_003baf50_value, f_8) == 0x8, "R7uObj_003baf50_value.f_8");
_Static_assert(offsetof(R7uObj_003baf50_value, f_c) == 0xc, "R7uObj_003baf50_value.f_c");

typedef struct R7uObj_003baf50_value3 {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R7uObj_003baf50_value3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003baf50_value3, f_4) == 0x4, "R7uObj_003baf50_value3.f_4");
_Static_assert(offsetof(R7uObj_003baf50_value3, f_8) == 0x8, "R7uObj_003baf50_value3.f_8");
_Static_assert(offsetof(R7uObj_003baf50_value3, f_c) == 0xc, "R7uObj_003baf50_value3.f_c");
#endif

typedef struct R7uObj_003bafc8_value3 {
    u8 pad_0[4];
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003bafc8_value3;

_Static_assert(offsetof(R7uObj_003bafc8_value3, f_4) == 0x4, "R7uObj_003bafc8_value3.f_4");
_Static_assert(offsetof(R7uObj_003bafc8_value3, f_8) == 0x8, "R7uObj_003bafc8_value3.f_8");
_Static_assert(offsetof(R7uObj_003bafc8_value3, f_c) == 0xc, "R7uObj_003bafc8_value3.f_c");

typedef struct R7uObj_003bafc8_value {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R7uObj_003bafc8_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bafc8_value, f_4) == 0x4, "R7uObj_003bafc8_value.f_4");
_Static_assert(offsetof(R7uObj_003bafc8_value, f_8) == 0x8, "R7uObj_003bafc8_value.f_8");
_Static_assert(offsetof(R7uObj_003bafc8_value, f_c) == 0xc, "R7uObj_003bafc8_value.f_c");
#endif

typedef struct R7uObj_003bb048_value {
    u8 pad_0[4];
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003bb048_value;

_Static_assert(offsetof(R7uObj_003bb048_value, f_4) == 0x4, "R7uObj_003bb048_value.f_4");
_Static_assert(offsetof(R7uObj_003bb048_value, f_8) == 0x8, "R7uObj_003bb048_value.f_8");
_Static_assert(offsetof(R7uObj_003bb048_value, f_c) == 0xc, "R7uObj_003bb048_value.f_c");

typedef struct R7uObj_003bb048_value3 {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R7uObj_003bb048_value3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bb048_value3, f_4) == 0x4, "R7uObj_003bb048_value3.f_4");
_Static_assert(offsetof(R7uObj_003bb048_value3, f_8) == 0x8, "R7uObj_003bb048_value3.f_8");
_Static_assert(offsetof(R7uObj_003bb048_value3, f_c) == 0xc, "R7uObj_003bb048_value3.f_c");
#endif

typedef struct R7uObj_003bb3a8_object {
    GT_PTR32(void) f_0;
    s32 f_4;
    GT_PTR32(void) f_8;
    u8 pad_c[12];
    s32 f_18;
} R7uObj_003bb3a8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bb3a8_object, f_0) == 0x0, "R7uObj_003bb3a8_object.f_0");
_Static_assert(offsetof(R7uObj_003bb3a8_object, f_4) == 0x4, "R7uObj_003bb3a8_object.f_4");
_Static_assert(offsetof(R7uObj_003bb3a8_object, f_8) == 0x8, "R7uObj_003bb3a8_object.f_8");
_Static_assert(offsetof(R7uObj_003bb3a8_object, f_18) == 0x18, "R7uObj_003bb3a8_object.f_18");
#endif

typedef struct R7uObj_003bb46c_value {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003bb46c_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bb46c_value, f_4) == 0x4, "R7uObj_003bb46c_value.f_4");
#endif

typedef struct R7uObj_003bb46c_tmp2 {
    u8 pad_0[16];
    GT_PTR32(void) f_10;
} R7uObj_003bb46c_tmp2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bb46c_tmp2, f_10) == 0x10, "R7uObj_003bb46c_tmp2.f_10");
#endif

typedef struct R7uObj_003bb46c_ptr {
    u32 f_0;
} R7uObj_003bb46c_ptr;

_Static_assert(offsetof(R7uObj_003bb46c_ptr, f_0) == 0x0, "R7uObj_003bb46c_ptr.f_0");

typedef struct R7uObj_003bb734_object {
    GT_PTR32(void) f_0;
    s32 f_4;
    GT_PTR32(void) f_8;
    u8 pad_c[12];
    s32 f_18;
} R7uObj_003bb734_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bb734_object, f_0) == 0x0, "R7uObj_003bb734_object.f_0");
_Static_assert(offsetof(R7uObj_003bb734_object, f_4) == 0x4, "R7uObj_003bb734_object.f_4");
_Static_assert(offsetof(R7uObj_003bb734_object, f_8) == 0x8, "R7uObj_003bb734_object.f_8");
_Static_assert(offsetof(R7uObj_003bb734_object, f_18) == 0x18, "R7uObj_003bb734_object.f_18");
#endif

typedef struct R7uObj_003bbe68_object2 {
    u32 f_0;
    u8 pad_4[4];
    u32 f_8;
    u8 pad_c[4];
    GT_PTR32(void) f_10;
    u8 pad_14[4];
    GT_PTR32(void) f_18;
} R7uObj_003bbe68_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bbe68_object2, f_0) == 0x0, "R7uObj_003bbe68_object2.f_0");
_Static_assert(offsetof(R7uObj_003bbe68_object2, f_8) == 0x8, "R7uObj_003bbe68_object2.f_8");
_Static_assert(offsetof(R7uObj_003bbe68_object2, f_10) == 0x10, "R7uObj_003bbe68_object2.f_10");
_Static_assert(offsetof(R7uObj_003bbe68_object2, f_18) == 0x18, "R7uObj_003bbe68_object2.f_18");
#endif

typedef struct R7uObj_003bbe68_ptr3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003bbe68_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bbe68_ptr3, f_0) == 0x0, "R7uObj_003bbe68_ptr3.f_0");
_Static_assert(offsetof(R7uObj_003bbe68_ptr3, f_4) == 0x4, "R7uObj_003bbe68_ptr3.f_4");
#endif

typedef struct R7uObj_003bbe68_ptr {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
} R7uObj_003bbe68_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bbe68_ptr, f_0) == 0x0, "R7uObj_003bbe68_ptr.f_0");
_Static_assert(offsetof(R7uObj_003bbe68_ptr, f_8) == 0x8, "R7uObj_003bbe68_ptr.f_8");
#endif

typedef struct R7uObj_003bbf7c_object2 {
    u32 f_0;
    u8 pad_4[4];
    u32 f_8;
    u8 pad_c[4];
    GT_PTR32(void) f_10;
    u8 pad_14[4];
    GT_PTR32(void) f_18;
} R7uObj_003bbf7c_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bbf7c_object2, f_0) == 0x0, "R7uObj_003bbf7c_object2.f_0");
_Static_assert(offsetof(R7uObj_003bbf7c_object2, f_8) == 0x8, "R7uObj_003bbf7c_object2.f_8");
_Static_assert(offsetof(R7uObj_003bbf7c_object2, f_10) == 0x10, "R7uObj_003bbf7c_object2.f_10");
_Static_assert(offsetof(R7uObj_003bbf7c_object2, f_18) == 0x18, "R7uObj_003bbf7c_object2.f_18");
#endif

typedef struct R7uObj_003bbf7c_ptr3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003bbf7c_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bbf7c_ptr3, f_0) == 0x0, "R7uObj_003bbf7c_ptr3.f_0");
_Static_assert(offsetof(R7uObj_003bbf7c_ptr3, f_4) == 0x4, "R7uObj_003bbf7c_ptr3.f_4");
#endif

typedef struct R7uObj_003bbf7c_ptr {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
} R7uObj_003bbf7c_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bbf7c_ptr, f_0) == 0x0, "R7uObj_003bbf7c_ptr.f_0");
_Static_assert(offsetof(R7uObj_003bbf7c_ptr, f_8) == 0x8, "R7uObj_003bbf7c_ptr.f_8");
#endif

typedef struct R7uObj_003bc2e4_object {
    GT_PTR32(void) f_0;
    u8 pad_4[32];
    GT_PTR32(void) f_24;
    u8 pad_28[4];
    GT_PTR32(void) f_2c;
} R7uObj_003bc2e4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bc2e4_object, f_0) == 0x0, "R7uObj_003bc2e4_object.f_0");
_Static_assert(offsetof(R7uObj_003bc2e4_object, f_24) == 0x24, "R7uObj_003bc2e4_object.f_24");
_Static_assert(offsetof(R7uObj_003bc2e4_object, f_2c) == 0x2c, "R7uObj_003bc2e4_object.f_2c");
#endif

typedef struct R7uObj_003bc2e4_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003bc2e4_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bc2e4_ptr, f_0) == 0x0, "R7uObj_003bc2e4_ptr.f_0");
_Static_assert(offsetof(R7uObj_003bc2e4_ptr, f_4) == 0x4, "R7uObj_003bc2e4_ptr.f_4");
_Static_assert(offsetof(R7uObj_003bc2e4_ptr, f_8) == 0x8, "R7uObj_003bc2e4_ptr.f_8");
#endif

typedef struct R7uObj_003bc3c8_object {
    GT_PTR32(void) f_0;
    u8 pad_4[32];
    GT_PTR32(void) f_24;
    u8 pad_28[4];
    GT_PTR32(void) f_2c;
} R7uObj_003bc3c8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bc3c8_object, f_0) == 0x0, "R7uObj_003bc3c8_object.f_0");
_Static_assert(offsetof(R7uObj_003bc3c8_object, f_24) == 0x24, "R7uObj_003bc3c8_object.f_24");
_Static_assert(offsetof(R7uObj_003bc3c8_object, f_2c) == 0x2c, "R7uObj_003bc3c8_object.f_2c");
#endif

typedef struct R7uObj_003bc3c8_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003bc3c8_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bc3c8_ptr, f_0) == 0x0, "R7uObj_003bc3c8_ptr.f_0");
_Static_assert(offsetof(R7uObj_003bc3c8_ptr, f_4) == 0x4, "R7uObj_003bc3c8_ptr.f_4");
_Static_assert(offsetof(R7uObj_003bc3c8_ptr, f_8) == 0x8, "R7uObj_003bc3c8_ptr.f_8");
#endif

typedef struct R7uObj_003bc4a8_object {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
} R7uObj_003bc4a8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bc4a8_object, f_0) == 0x0, "R7uObj_003bc4a8_object.f_0");
_Static_assert(offsetof(R7uObj_003bc4a8_object, f_8) == 0x8, "R7uObj_003bc4a8_object.f_8");
#endif

typedef struct R7uObj_003bc4a8_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003bc4a8_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bc4a8_ptr, f_0) == 0x0, "R7uObj_003bc4a8_ptr.f_0");
_Static_assert(offsetof(R7uObj_003bc4a8_ptr, f_4) == 0x4, "R7uObj_003bc4a8_ptr.f_4");
_Static_assert(offsetof(R7uObj_003bc4a8_ptr, f_8) == 0x8, "R7uObj_003bc4a8_ptr.f_8");
#endif

typedef struct R7uObj_003bc554_object {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
} R7uObj_003bc554_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bc554_object, f_0) == 0x0, "R7uObj_003bc554_object.f_0");
_Static_assert(offsetof(R7uObj_003bc554_object, f_8) == 0x8, "R7uObj_003bc554_object.f_8");
#endif

typedef struct R7uObj_003bc554_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003bc554_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bc554_ptr, f_0) == 0x0, "R7uObj_003bc554_ptr.f_0");
_Static_assert(offsetof(R7uObj_003bc554_ptr, f_4) == 0x4, "R7uObj_003bc554_ptr.f_4");
_Static_assert(offsetof(R7uObj_003bc554_ptr, f_8) == 0x8, "R7uObj_003bc554_ptr.f_8");
#endif

typedef struct R7uObj_003bc5fc_object {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
} R7uObj_003bc5fc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bc5fc_object, f_0) == 0x0, "R7uObj_003bc5fc_object.f_0");
_Static_assert(offsetof(R7uObj_003bc5fc_object, f_8) == 0x8, "R7uObj_003bc5fc_object.f_8");
#endif

typedef struct R7uObj_003bc5fc_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003bc5fc_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bc5fc_ptr, f_0) == 0x0, "R7uObj_003bc5fc_ptr.f_0");
_Static_assert(offsetof(R7uObj_003bc5fc_ptr, f_4) == 0x4, "R7uObj_003bc5fc_ptr.f_4");
_Static_assert(offsetof(R7uObj_003bc5fc_ptr, f_8) == 0x8, "R7uObj_003bc5fc_ptr.f_8");
#endif

typedef struct R7uObj_003bc6a8_object {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
} R7uObj_003bc6a8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bc6a8_object, f_0) == 0x0, "R7uObj_003bc6a8_object.f_0");
_Static_assert(offsetof(R7uObj_003bc6a8_object, f_8) == 0x8, "R7uObj_003bc6a8_object.f_8");
#endif

typedef struct R7uObj_003bc6a8_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003bc6a8_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bc6a8_ptr, f_0) == 0x0, "R7uObj_003bc6a8_ptr.f_0");
_Static_assert(offsetof(R7uObj_003bc6a8_ptr, f_4) == 0x4, "R7uObj_003bc6a8_ptr.f_4");
_Static_assert(offsetof(R7uObj_003bc6a8_ptr, f_8) == 0x8, "R7uObj_003bc6a8_ptr.f_8");
#endif

typedef struct R7uObj_003bc750_value {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
    u8 pad_8[4];
    GT_PTR32(void) f_c;
} R7uObj_003bc750_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bc750_value, f_4) == 0x4, "R7uObj_003bc750_value.f_4");
_Static_assert(offsetof(R7uObj_003bc750_value, f_c) == 0xc, "R7uObj_003bc750_value.f_c");
#endif

typedef struct R7uObj_003bc750_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003bc750_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bc750_ptr, f_0) == 0x0, "R7uObj_003bc750_ptr.f_0");
_Static_assert(offsetof(R7uObj_003bc750_ptr, f_4) == 0x4, "R7uObj_003bc750_ptr.f_4");
_Static_assert(offsetof(R7uObj_003bc750_ptr, f_8) == 0x8, "R7uObj_003bc750_ptr.f_8");
#endif

typedef struct R7uObj_003bc808_object6 {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003bc808_object6;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bc808_object6, f_0) == 0x0, "R7uObj_003bc808_object6.f_0");
_Static_assert(offsetof(R7uObj_003bc808_object6, f_4) == 0x4, "R7uObj_003bc808_object6.f_4");
#endif

typedef struct R7uObj_003bc808_ptr2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003bc808_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bc808_ptr2, f_0) == 0x0, "R7uObj_003bc808_ptr2.f_0");
_Static_assert(offsetof(R7uObj_003bc808_ptr2, f_4) == 0x4, "R7uObj_003bc808_ptr2.f_4");
#endif

typedef struct R7uObj_003bc808_ptr {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
} R7uObj_003bc808_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bc808_ptr, f_0) == 0x0, "R7uObj_003bc808_ptr.f_0");
_Static_assert(offsetof(R7uObj_003bc808_ptr, f_8) == 0x8, "R7uObj_003bc808_ptr.f_8");
#endif

typedef struct R7uObj_003bc8e4_value {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003bc8e4_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bc8e4_value, f_4) == 0x4, "R7uObj_003bc8e4_value.f_4");
#endif

typedef struct R7uObj_003bc8e4_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003bc8e4_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bc8e4_ptr, f_0) == 0x0, "R7uObj_003bc8e4_ptr.f_0");
_Static_assert(offsetof(R7uObj_003bc8e4_ptr, f_4) == 0x4, "R7uObj_003bc8e4_ptr.f_4");
_Static_assert(offsetof(R7uObj_003bc8e4_ptr, f_8) == 0x8, "R7uObj_003bc8e4_ptr.f_8");
#endif

typedef struct R7uObj_003bc99c_object3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003bc99c_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bc99c_object3, f_0) == 0x0, "R7uObj_003bc99c_object3.f_0");
_Static_assert(offsetof(R7uObj_003bc99c_object3, f_4) == 0x4, "R7uObj_003bc99c_object3.f_4");
#endif

typedef struct R7uObj_003bc99c_object {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003bc99c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bc99c_object, f_0) == 0x0, "R7uObj_003bc99c_object.f_0");
_Static_assert(offsetof(R7uObj_003bc99c_object, f_4) == 0x4, "R7uObj_003bc99c_object.f_4");
#endif

typedef struct R7uObj_003bc99c_tmp {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003bc99c_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bc99c_tmp, f_4) == 0x4, "R7uObj_003bc99c_tmp.f_4");
#endif

typedef struct R7uObj_003bcdfc_value {
    u8 pad_0[40];
    GT_PTR32(void) f_28;
    GT_PTR32(void) f_2c;
} R7uObj_003bcdfc_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bcdfc_value, f_28) == 0x28, "R7uObj_003bcdfc_value.f_28");
_Static_assert(offsetof(R7uObj_003bcdfc_value, f_2c) == 0x2c, "R7uObj_003bcdfc_value.f_2c");
#endif

typedef struct R7uObj_003bcdfc_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003bcdfc_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bcdfc_ptr, f_0) == 0x0, "R7uObj_003bcdfc_ptr.f_0");
_Static_assert(offsetof(R7uObj_003bcdfc_ptr, f_4) == 0x4, "R7uObj_003bcdfc_ptr.f_4");
_Static_assert(offsetof(R7uObj_003bcdfc_ptr, f_8) == 0x8, "R7uObj_003bcdfc_ptr.f_8");
#endif

typedef struct R7uObj_003bcdfc_object2 {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003bcdfc_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bcdfc_object2, f_0) == 0x0, "R7uObj_003bcdfc_object2.f_0");
_Static_assert(offsetof(R7uObj_003bcdfc_object2, f_4) == 0x4, "R7uObj_003bcdfc_object2.f_4");
#endif

typedef struct R7uObj_003bcdfc_tmp {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003bcdfc_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bcdfc_tmp, f_4) == 0x4, "R7uObj_003bcdfc_tmp.f_4");
#endif

typedef struct R7uObj_003bcdfc_ptr2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003bcdfc_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bcdfc_ptr2, f_0) == 0x0, "R7uObj_003bcdfc_ptr2.f_0");
_Static_assert(offsetof(R7uObj_003bcdfc_ptr2, f_4) == 0x4, "R7uObj_003bcdfc_ptr2.f_4");
_Static_assert(offsetof(R7uObj_003bcdfc_ptr2, f_8) == 0x8, "R7uObj_003bcdfc_ptr2.f_8");
#endif

typedef struct R7uObj_003bd170_object3 {
    GT_PTR32(void) f_0;
} R7uObj_003bd170_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bd170_object3, f_0) == 0x0, "R7uObj_003bd170_object3.f_0");
#endif

typedef struct R7uObj_003bd170_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003bd170_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bd170_object2, f_0) == 0x0, "R7uObj_003bd170_object2.f_0");
#endif

typedef struct R7uObj_003bd170_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003bd170_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bd170_ptr, f_0) == 0x0, "R7uObj_003bd170_ptr.f_0");
#endif

typedef struct R7uObj_003bd1dc_object2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003bd1dc_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bd1dc_object2, f_0) == 0x0, "R7uObj_003bd1dc_object2.f_0");
_Static_assert(offsetof(R7uObj_003bd1dc_object2, f_4) == 0x4, "R7uObj_003bd1dc_object2.f_4");
#endif

typedef struct R7uObj_003bd1dc_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003bd1dc_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bd1dc_ptr, f_0) == 0x0, "R7uObj_003bd1dc_ptr.f_0");
#endif

typedef struct R7uObj_003bd240_object3 {
    GT_PTR32(void) f_0;
} R7uObj_003bd240_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bd240_object3, f_0) == 0x0, "R7uObj_003bd240_object3.f_0");
#endif

typedef struct R7uObj_003bd240_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003bd240_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bd240_object2, f_0) == 0x0, "R7uObj_003bd240_object2.f_0");
#endif

typedef struct R7uObj_003bd240_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003bd240_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bd240_ptr, f_0) == 0x0, "R7uObj_003bd240_ptr.f_0");
#endif

typedef struct R7uObj_003bd2ac_object {
    GT_PTR32(void) f_0;
    u8 pad_4[32];
    GT_PTR32(void) f_24;
    u8 pad_28[4];
    GT_PTR32(void) f_2c;
    u8 pad_30[84];
    GT_PTR32(void) f_84;
    u8 pad_88[4];
    GT_PTR32(void) f_8c;
    u8 pad_90[8];
    GT_PTR32(void) f_98;
    u8 pad_9c[4];
    GT_PTR32(void) f_a0;
} R7uObj_003bd2ac_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bd2ac_object, f_0) == 0x0, "R7uObj_003bd2ac_object.f_0");
_Static_assert(offsetof(R7uObj_003bd2ac_object, f_24) == 0x24, "R7uObj_003bd2ac_object.f_24");
_Static_assert(offsetof(R7uObj_003bd2ac_object, f_2c) == 0x2c, "R7uObj_003bd2ac_object.f_2c");
_Static_assert(offsetof(R7uObj_003bd2ac_object, f_84) == 0x84, "R7uObj_003bd2ac_object.f_84");
_Static_assert(offsetof(R7uObj_003bd2ac_object, f_8c) == 0x8c, "R7uObj_003bd2ac_object.f_8c");
_Static_assert(offsetof(R7uObj_003bd2ac_object, f_98) == 0x98, "R7uObj_003bd2ac_object.f_98");
_Static_assert(offsetof(R7uObj_003bd2ac_object, f_a0) == 0xa0, "R7uObj_003bd2ac_object.f_a0");
#endif

typedef struct R7uObj_003bd2ac_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003bd2ac_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bd2ac_ptr, f_0) == 0x0, "R7uObj_003bd2ac_ptr.f_0");
_Static_assert(offsetof(R7uObj_003bd2ac_ptr, f_4) == 0x4, "R7uObj_003bd2ac_ptr.f_4");
_Static_assert(offsetof(R7uObj_003bd2ac_ptr, f_8) == 0x8, "R7uObj_003bd2ac_ptr.f_8");
#endif

typedef struct R7uObj_003bd538_object {
    GT_PTR32(void) f_0;
    u8 pad_4[32];
    GT_PTR32(void) f_24;
    u8 pad_28[4];
    GT_PTR32(void) f_2c;
    u8 pad_30[84];
    GT_PTR32(void) f_84;
    u8 pad_88[4];
    GT_PTR32(void) f_8c;
    u8 pad_90[8];
    GT_PTR32(void) f_98;
    u8 pad_9c[4];
    GT_PTR32(void) f_a0;
} R7uObj_003bd538_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bd538_object, f_0) == 0x0, "R7uObj_003bd538_object.f_0");
_Static_assert(offsetof(R7uObj_003bd538_object, f_24) == 0x24, "R7uObj_003bd538_object.f_24");
_Static_assert(offsetof(R7uObj_003bd538_object, f_2c) == 0x2c, "R7uObj_003bd538_object.f_2c");
_Static_assert(offsetof(R7uObj_003bd538_object, f_84) == 0x84, "R7uObj_003bd538_object.f_84");
_Static_assert(offsetof(R7uObj_003bd538_object, f_8c) == 0x8c, "R7uObj_003bd538_object.f_8c");
_Static_assert(offsetof(R7uObj_003bd538_object, f_98) == 0x98, "R7uObj_003bd538_object.f_98");
_Static_assert(offsetof(R7uObj_003bd538_object, f_a0) == 0xa0, "R7uObj_003bd538_object.f_a0");
#endif

typedef struct R7uObj_003bd538_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003bd538_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bd538_ptr, f_0) == 0x0, "R7uObj_003bd538_ptr.f_0");
_Static_assert(offsetof(R7uObj_003bd538_ptr, f_4) == 0x4, "R7uObj_003bd538_ptr.f_4");
_Static_assert(offsetof(R7uObj_003bd538_ptr, f_8) == 0x8, "R7uObj_003bd538_ptr.f_8");
#endif

typedef struct R7uObj_003bdafc_object3 {
    GT_PTR32(void) f_0;
    u32 f_4;
} R7uObj_003bdafc_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bdafc_object3, f_0) == 0x0, "R7uObj_003bdafc_object3.f_0");
_Static_assert(offsetof(R7uObj_003bdafc_object3, f_4) == 0x4, "R7uObj_003bdafc_object3.f_4");
#endif

typedef struct R7uObj_003bdafc_object {
    GT_PTR32(void) f_0;
} R7uObj_003bdafc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bdafc_object, f_0) == 0x0, "R7uObj_003bdafc_object.f_0");
#endif

typedef struct R7uObj_003bdafc_tmp6 {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
    u8 pad_8[144];
    GT_PTR32(void) f_98;
} R7uObj_003bdafc_tmp6;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bdafc_tmp6, f_4) == 0x4, "R7uObj_003bdafc_tmp6.f_4");
_Static_assert(offsetof(R7uObj_003bdafc_tmp6, f_98) == 0x98, "R7uObj_003bdafc_tmp6.f_98");
#endif

typedef struct R7uObj_003bdafc_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003bdafc_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bdafc_object2, f_0) == 0x0, "R7uObj_003bdafc_object2.f_0");
#endif

typedef struct R7uObj_003bdafc_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
} R7uObj_003bdafc_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bdafc_ptr, f_0) == 0x0, "R7uObj_003bdafc_ptr.f_0");
_Static_assert(offsetof(R7uObj_003bdafc_ptr, f_4) == 0x4, "R7uObj_003bdafc_ptr.f_4");
_Static_assert(offsetof(R7uObj_003bdafc_ptr, f_8) == 0x8, "R7uObj_003bdafc_ptr.f_8");
_Static_assert(offsetof(R7uObj_003bdafc_ptr, f_c) == 0xc, "R7uObj_003bdafc_ptr.f_c");
_Static_assert(offsetof(R7uObj_003bdafc_ptr, f_10) == 0x10, "R7uObj_003bdafc_ptr.f_10");
#endif

typedef struct R7uObj_003bdafc_ptr2 {
    u32 f_0;
} R7uObj_003bdafc_ptr2;

_Static_assert(offsetof(R7uObj_003bdafc_ptr2, f_0) == 0x0, "R7uObj_003bdafc_ptr2.f_0");

typedef struct R7uObj_003bdafc_ptr4 {
    u8 pad_0[20];
    s8 f_14;
    u8 pad_15[3];
    GT_PTR32(void) f_18;
    GT_PTR32(void) f_1c;
    GT_PTR32(void) f_20;
} R7uObj_003bdafc_ptr4;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bdafc_ptr4, f_14) == 0x14, "R7uObj_003bdafc_ptr4.f_14");
_Static_assert(offsetof(R7uObj_003bdafc_ptr4, f_18) == 0x18, "R7uObj_003bdafc_ptr4.f_18");
_Static_assert(offsetof(R7uObj_003bdafc_ptr4, f_1c) == 0x1c, "R7uObj_003bdafc_ptr4.f_1c");
_Static_assert(offsetof(R7uObj_003bdafc_ptr4, f_20) == 0x20, "R7uObj_003bdafc_ptr4.f_20");
#endif

typedef struct R7uObj_003bdcb4_object {
    GT_PTR32(void) f_0;
} R7uObj_003bdcb4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bdcb4_object, f_0) == 0x0, "R7uObj_003bdcb4_object.f_0");
#endif

typedef struct R7uObj_003bdcb4_tmp5 {
    u8 pad_0[152];
    GT_PTR32(void) f_98;
} R7uObj_003bdcb4_tmp5;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bdcb4_tmp5, f_98) == 0x98, "R7uObj_003bdcb4_tmp5.f_98");
#endif

typedef struct R7uObj_003bdcb4_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003bdcb4_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bdcb4_object2, f_0) == 0x0, "R7uObj_003bdcb4_object2.f_0");
#endif

typedef struct R7uObj_003bdcb4_ptr3 {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
    u8 pad_c[8];
    GT_PTR32(void) f_14;
    GT_PTR32(void) f_18;
} R7uObj_003bdcb4_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bdcb4_ptr3, f_0) == 0x0, "R7uObj_003bdcb4_ptr3.f_0");
_Static_assert(offsetof(R7uObj_003bdcb4_ptr3, f_8) == 0x8, "R7uObj_003bdcb4_ptr3.f_8");
_Static_assert(offsetof(R7uObj_003bdcb4_ptr3, f_14) == 0x14, "R7uObj_003bdcb4_ptr3.f_14");
_Static_assert(offsetof(R7uObj_003bdcb4_ptr3, f_18) == 0x18, "R7uObj_003bdcb4_ptr3.f_18");
#endif

typedef struct R7uObj_003bdcb4_ptr {
    u32 f_0;
} R7uObj_003bdcb4_ptr;

_Static_assert(offsetof(R7uObj_003bdcb4_ptr, f_0) == 0x0, "R7uObj_003bdcb4_ptr.f_0");

typedef struct R7uObj_003bdcb4_ptr5 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003bdcb4_ptr5;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bdcb4_ptr5, f_0) == 0x0, "R7uObj_003bdcb4_ptr5.f_0");
_Static_assert(offsetof(R7uObj_003bdcb4_ptr5, f_4) == 0x4, "R7uObj_003bdcb4_ptr5.f_4");
#endif

typedef struct R7uObj_003bdfe8_value {
    u8 pad_0[12];
    u32 f_c;
    GT_PTR32(void) f_10;
} R7uObj_003bdfe8_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bdfe8_value, f_c) == 0xc, "R7uObj_003bdfe8_value.f_c");
_Static_assert(offsetof(R7uObj_003bdfe8_value, f_10) == 0x10, "R7uObj_003bdfe8_value.f_10");
#endif

typedef struct R7uObj_003bdfe8_tmp2 {
    u8 pad_0[104];
    s32 f_68;
} R7uObj_003bdfe8_tmp2;

_Static_assert(offsetof(R7uObj_003bdfe8_tmp2, f_68) == 0x68, "R7uObj_003bdfe8_tmp2.f_68");

typedef struct R7uObj_003be07c_value {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
} R7uObj_003be07c_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003be07c_value, f_c) == 0xc, "R7uObj_003be07c_value.f_c");
#endif

typedef struct R7uObj_003be07c_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003be07c_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003be07c_ptr, f_0) == 0x0, "R7uObj_003be07c_ptr.f_0");
_Static_assert(offsetof(R7uObj_003be07c_ptr, f_4) == 0x4, "R7uObj_003be07c_ptr.f_4");
_Static_assert(offsetof(R7uObj_003be07c_ptr, f_8) == 0x8, "R7uObj_003be07c_ptr.f_8");
#endif

typedef struct R7uObj_003be07c_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003be07c_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003be07c_ptr2, f_0) == 0x0, "R7uObj_003be07c_ptr2.f_0");
#endif

typedef struct R7uObj_003be07c_tmp {
    u8 pad_0[104];
    GT_PTR32(void) f_68;
} R7uObj_003be07c_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003be07c_tmp, f_68) == 0x68, "R7uObj_003be07c_tmp.f_68");
#endif

typedef struct R7uObj_003be224_object {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    u8 pad_10[4];
    GT_PTR32(void) f_14;
} R7uObj_003be224_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003be224_object, f_0) == 0x0, "R7uObj_003be224_object.f_0");
_Static_assert(offsetof(R7uObj_003be224_object, f_8) == 0x8, "R7uObj_003be224_object.f_8");
_Static_assert(offsetof(R7uObj_003be224_object, f_c) == 0xc, "R7uObj_003be224_object.f_c");
_Static_assert(offsetof(R7uObj_003be224_object, f_14) == 0x14, "R7uObj_003be224_object.f_14");
#endif

typedef struct R7uObj_003be224_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003be224_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003be224_ptr, f_0) == 0x0, "R7uObj_003be224_ptr.f_0");
_Static_assert(offsetof(R7uObj_003be224_ptr, f_4) == 0x4, "R7uObj_003be224_ptr.f_4");
_Static_assert(offsetof(R7uObj_003be224_ptr, f_8) == 0x8, "R7uObj_003be224_ptr.f_8");
#endif

typedef struct R7uObj_003be30c_object {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    u8 pad_10[4];
    GT_PTR32(void) f_14;
} R7uObj_003be30c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003be30c_object, f_0) == 0x0, "R7uObj_003be30c_object.f_0");
_Static_assert(offsetof(R7uObj_003be30c_object, f_8) == 0x8, "R7uObj_003be30c_object.f_8");
_Static_assert(offsetof(R7uObj_003be30c_object, f_c) == 0xc, "R7uObj_003be30c_object.f_c");
_Static_assert(offsetof(R7uObj_003be30c_object, f_14) == 0x14, "R7uObj_003be30c_object.f_14");
#endif

typedef struct R7uObj_003be30c_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003be30c_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003be30c_ptr, f_0) == 0x0, "R7uObj_003be30c_ptr.f_0");
_Static_assert(offsetof(R7uObj_003be30c_ptr, f_4) == 0x4, "R7uObj_003be30c_ptr.f_4");
_Static_assert(offsetof(R7uObj_003be30c_ptr, f_8) == 0x8, "R7uObj_003be30c_ptr.f_8");
#endif

typedef struct R7uObj_003be6b0_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    u8 pad_8[4];
    GT_PTR32(void) f_c;
    u8 pad_10[4];
    GT_PTR32(void) f_14;
    u8 pad_18[4];
    GT_PTR32(void) f_1c;
    u8 pad_20[12];
    GT_PTR32(void) f_2c;
    u8 pad_30[8];
    GT_PTR32(void) f_38;
    GT_PTR32(void) f_3c;
    u8 pad_40[44];
    GT_PTR32(void) f_6c;
    GT_PTR32(void) f_70;
    GT_PTR32(void) f_74;
    u8 pad_78[1200];
    GT_PTR32(void) f_528;
    GT_PTR32(void) f_52c;
    u8 pad_530[12];
    GT_PTR32(void) f_53c;
} R7uObj_003be6b0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003be6b0_object, f_0) == 0x0, "R7uObj_003be6b0_object.f_0");
_Static_assert(offsetof(R7uObj_003be6b0_object, f_4) == 0x4, "R7uObj_003be6b0_object.f_4");
_Static_assert(offsetof(R7uObj_003be6b0_object, f_c) == 0xc, "R7uObj_003be6b0_object.f_c");
_Static_assert(offsetof(R7uObj_003be6b0_object, f_14) == 0x14, "R7uObj_003be6b0_object.f_14");
_Static_assert(offsetof(R7uObj_003be6b0_object, f_1c) == 0x1c, "R7uObj_003be6b0_object.f_1c");
_Static_assert(offsetof(R7uObj_003be6b0_object, f_2c) == 0x2c, "R7uObj_003be6b0_object.f_2c");
_Static_assert(offsetof(R7uObj_003be6b0_object, f_38) == 0x38, "R7uObj_003be6b0_object.f_38");
_Static_assert(offsetof(R7uObj_003be6b0_object, f_3c) == 0x3c, "R7uObj_003be6b0_object.f_3c");
_Static_assert(offsetof(R7uObj_003be6b0_object, f_6c) == 0x6c, "R7uObj_003be6b0_object.f_6c");
_Static_assert(offsetof(R7uObj_003be6b0_object, f_70) == 0x70, "R7uObj_003be6b0_object.f_70");
_Static_assert(offsetof(R7uObj_003be6b0_object, f_74) == 0x74, "R7uObj_003be6b0_object.f_74");
_Static_assert(offsetof(R7uObj_003be6b0_object, f_528) == 0x528, "R7uObj_003be6b0_object.f_528");
_Static_assert(offsetof(R7uObj_003be6b0_object, f_52c) == 0x52c, "R7uObj_003be6b0_object.f_52c");
_Static_assert(offsetof(R7uObj_003be6b0_object, f_53c) == 0x53c, "R7uObj_003be6b0_object.f_53c");
#endif

typedef struct R7uObj_003be6b0_tmp {
    u8 pad_0[44];
    GT_PTR32(void) f_2c;
    GT_PTR32(void) f_30;
    GT_PTR32(void) f_34;
    GT_PTR32(void) f_38;
} R7uObj_003be6b0_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003be6b0_tmp, f_2c) == 0x2c, "R7uObj_003be6b0_tmp.f_2c");
_Static_assert(offsetof(R7uObj_003be6b0_tmp, f_30) == 0x30, "R7uObj_003be6b0_tmp.f_30");
_Static_assert(offsetof(R7uObj_003be6b0_tmp, f_34) == 0x34, "R7uObj_003be6b0_tmp.f_34");
_Static_assert(offsetof(R7uObj_003be6b0_tmp, f_38) == 0x38, "R7uObj_003be6b0_tmp.f_38");
#endif

typedef struct R7uObj_003be6b0_ptr3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003be6b0_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003be6b0_ptr3, f_0) == 0x0, "R7uObj_003be6b0_ptr3.f_0");
_Static_assert(offsetof(R7uObj_003be6b0_ptr3, f_4) == 0x4, "R7uObj_003be6b0_ptr3.f_4");
_Static_assert(offsetof(R7uObj_003be6b0_ptr3, f_8) == 0x8, "R7uObj_003be6b0_ptr3.f_8");
#endif

typedef struct R7uObj_003be6b0_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003be6b0_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003be6b0_ptr2, f_0) == 0x0, "R7uObj_003be6b0_ptr2.f_0");
#endif

typedef struct R7uObj_003beb1c_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    u8 pad_8[4];
    GT_PTR32(void) f_c;
    u8 pad_10[4];
    GT_PTR32(void) f_14;
    u8 pad_18[4];
    GT_PTR32(void) f_1c;
    u8 pad_20[12];
    GT_PTR32(void) f_2c;
    u8 pad_30[8];
    GT_PTR32(void) f_38;
    GT_PTR32(void) f_3c;
    u8 pad_40[44];
    GT_PTR32(void) f_6c;
    GT_PTR32(void) f_70;
    GT_PTR32(void) f_74;
    u8 pad_78[1200];
    GT_PTR32(void) f_528;
    GT_PTR32(void) f_52c;
    u8 pad_530[12];
    GT_PTR32(void) f_53c;
} R7uObj_003beb1c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003beb1c_object, f_0) == 0x0, "R7uObj_003beb1c_object.f_0");
_Static_assert(offsetof(R7uObj_003beb1c_object, f_4) == 0x4, "R7uObj_003beb1c_object.f_4");
_Static_assert(offsetof(R7uObj_003beb1c_object, f_c) == 0xc, "R7uObj_003beb1c_object.f_c");
_Static_assert(offsetof(R7uObj_003beb1c_object, f_14) == 0x14, "R7uObj_003beb1c_object.f_14");
_Static_assert(offsetof(R7uObj_003beb1c_object, f_1c) == 0x1c, "R7uObj_003beb1c_object.f_1c");
_Static_assert(offsetof(R7uObj_003beb1c_object, f_2c) == 0x2c, "R7uObj_003beb1c_object.f_2c");
_Static_assert(offsetof(R7uObj_003beb1c_object, f_38) == 0x38, "R7uObj_003beb1c_object.f_38");
_Static_assert(offsetof(R7uObj_003beb1c_object, f_3c) == 0x3c, "R7uObj_003beb1c_object.f_3c");
_Static_assert(offsetof(R7uObj_003beb1c_object, f_6c) == 0x6c, "R7uObj_003beb1c_object.f_6c");
_Static_assert(offsetof(R7uObj_003beb1c_object, f_70) == 0x70, "R7uObj_003beb1c_object.f_70");
_Static_assert(offsetof(R7uObj_003beb1c_object, f_74) == 0x74, "R7uObj_003beb1c_object.f_74");
_Static_assert(offsetof(R7uObj_003beb1c_object, f_528) == 0x528, "R7uObj_003beb1c_object.f_528");
_Static_assert(offsetof(R7uObj_003beb1c_object, f_52c) == 0x52c, "R7uObj_003beb1c_object.f_52c");
_Static_assert(offsetof(R7uObj_003beb1c_object, f_53c) == 0x53c, "R7uObj_003beb1c_object.f_53c");
#endif

typedef struct R7uObj_003beb1c_tmp {
    u8 pad_0[44];
    GT_PTR32(void) f_2c;
    GT_PTR32(void) f_30;
    GT_PTR32(void) f_34;
    GT_PTR32(void) f_38;
} R7uObj_003beb1c_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003beb1c_tmp, f_2c) == 0x2c, "R7uObj_003beb1c_tmp.f_2c");
_Static_assert(offsetof(R7uObj_003beb1c_tmp, f_30) == 0x30, "R7uObj_003beb1c_tmp.f_30");
_Static_assert(offsetof(R7uObj_003beb1c_tmp, f_34) == 0x34, "R7uObj_003beb1c_tmp.f_34");
_Static_assert(offsetof(R7uObj_003beb1c_tmp, f_38) == 0x38, "R7uObj_003beb1c_tmp.f_38");
#endif

typedef struct R7uObj_003beb1c_ptr3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003beb1c_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003beb1c_ptr3, f_0) == 0x0, "R7uObj_003beb1c_ptr3.f_0");
_Static_assert(offsetof(R7uObj_003beb1c_ptr3, f_4) == 0x4, "R7uObj_003beb1c_ptr3.f_4");
_Static_assert(offsetof(R7uObj_003beb1c_ptr3, f_8) == 0x8, "R7uObj_003beb1c_ptr3.f_8");
#endif

typedef struct R7uObj_003beb1c_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003beb1c_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003beb1c_ptr2, f_0) == 0x0, "R7uObj_003beb1c_ptr2.f_0");
#endif

typedef struct R7uObj_003bf074_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003bf074_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf074_ptr, f_0) == 0x0, "R7uObj_003bf074_ptr.f_0");
#endif

typedef struct R7uObj_003bf0c4_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003bf0c4_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf0c4_ptr, f_0) == 0x0, "R7uObj_003bf0c4_ptr.f_0");
#endif

typedef struct R7uObj_003bf114_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003bf114_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf114_ptr2, f_0) == 0x0, "R7uObj_003bf114_ptr2.f_0");
#endif

typedef struct R7uObj_003bf114_ptr4 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u8 pad_10[4];
    u32 f_14;
    u32 f_18;
} R7uObj_003bf114_ptr4;

_Static_assert(offsetof(R7uObj_003bf114_ptr4, f_0) == 0x0, "R7uObj_003bf114_ptr4.f_0");
_Static_assert(offsetof(R7uObj_003bf114_ptr4, f_4) == 0x4, "R7uObj_003bf114_ptr4.f_4");
_Static_assert(offsetof(R7uObj_003bf114_ptr4, f_8) == 0x8, "R7uObj_003bf114_ptr4.f_8");
_Static_assert(offsetof(R7uObj_003bf114_ptr4, f_c) == 0xc, "R7uObj_003bf114_ptr4.f_c");
_Static_assert(offsetof(R7uObj_003bf114_ptr4, f_14) == 0x14, "R7uObj_003bf114_ptr4.f_14");
_Static_assert(offsetof(R7uObj_003bf114_ptr4, f_18) == 0x18, "R7uObj_003bf114_ptr4.f_18");

typedef struct R7uObj_003bf114_ptr3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
    GT_PTR32(void) f_18;
} R7uObj_003bf114_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf114_ptr3, f_0) == 0x0, "R7uObj_003bf114_ptr3.f_0");
_Static_assert(offsetof(R7uObj_003bf114_ptr3, f_4) == 0x4, "R7uObj_003bf114_ptr3.f_4");
_Static_assert(offsetof(R7uObj_003bf114_ptr3, f_8) == 0x8, "R7uObj_003bf114_ptr3.f_8");
_Static_assert(offsetof(R7uObj_003bf114_ptr3, f_c) == 0xc, "R7uObj_003bf114_ptr3.f_c");
_Static_assert(offsetof(R7uObj_003bf114_ptr3, f_10) == 0x10, "R7uObj_003bf114_ptr3.f_10");
_Static_assert(offsetof(R7uObj_003bf114_ptr3, f_14) == 0x14, "R7uObj_003bf114_ptr3.f_14");
_Static_assert(offsetof(R7uObj_003bf114_ptr3, f_18) == 0x18, "R7uObj_003bf114_ptr3.f_18");
#endif

typedef struct R7uObj_003bf114_ptr5 {
    u32 f_0;
} R7uObj_003bf114_ptr5;

_Static_assert(offsetof(R7uObj_003bf114_ptr5, f_0) == 0x0, "R7uObj_003bf114_ptr5.f_0");

typedef struct R7uObj_003bf1a0_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
} R7uObj_003bf1a0_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf1a0_ptr, f_0) == 0x0, "R7uObj_003bf1a0_ptr.f_0");
_Static_assert(offsetof(R7uObj_003bf1a0_ptr, f_4) == 0x4, "R7uObj_003bf1a0_ptr.f_4");
_Static_assert(offsetof(R7uObj_003bf1a0_ptr, f_8) == 0x8, "R7uObj_003bf1a0_ptr.f_8");
_Static_assert(offsetof(R7uObj_003bf1a0_ptr, f_c) == 0xc, "R7uObj_003bf1a0_ptr.f_c");
_Static_assert(offsetof(R7uObj_003bf1a0_ptr, f_10) == 0x10, "R7uObj_003bf1a0_ptr.f_10");
_Static_assert(offsetof(R7uObj_003bf1a0_ptr, f_14) == 0x14, "R7uObj_003bf1a0_ptr.f_14");
#endif

typedef struct R7uObj_003bf1a0_value {
    u8 pad_0[4];
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
} R7uObj_003bf1a0_value;

_Static_assert(offsetof(R7uObj_003bf1a0_value, f_4) == 0x4, "R7uObj_003bf1a0_value.f_4");
_Static_assert(offsetof(R7uObj_003bf1a0_value, f_8) == 0x8, "R7uObj_003bf1a0_value.f_8");
_Static_assert(offsetof(R7uObj_003bf1a0_value, f_c) == 0xc, "R7uObj_003bf1a0_value.f_c");
_Static_assert(offsetof(R7uObj_003bf1a0_value, f_10) == 0x10, "R7uObj_003bf1a0_value.f_10");
_Static_assert(offsetof(R7uObj_003bf1a0_value, f_14) == 0x14, "R7uObj_003bf1a0_value.f_14");

typedef struct R7uObj_003bf1fc_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
} R7uObj_003bf1fc_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf1fc_ptr, f_0) == 0x0, "R7uObj_003bf1fc_ptr.f_0");
_Static_assert(offsetof(R7uObj_003bf1fc_ptr, f_4) == 0x4, "R7uObj_003bf1fc_ptr.f_4");
_Static_assert(offsetof(R7uObj_003bf1fc_ptr, f_8) == 0x8, "R7uObj_003bf1fc_ptr.f_8");
_Static_assert(offsetof(R7uObj_003bf1fc_ptr, f_c) == 0xc, "R7uObj_003bf1fc_ptr.f_c");
_Static_assert(offsetof(R7uObj_003bf1fc_ptr, f_10) == 0x10, "R7uObj_003bf1fc_ptr.f_10");
#endif

typedef struct R7uObj_003bf1fc_value {
    u8 pad_0[4];
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
} R7uObj_003bf1fc_value;

_Static_assert(offsetof(R7uObj_003bf1fc_value, f_4) == 0x4, "R7uObj_003bf1fc_value.f_4");
_Static_assert(offsetof(R7uObj_003bf1fc_value, f_8) == 0x8, "R7uObj_003bf1fc_value.f_8");
_Static_assert(offsetof(R7uObj_003bf1fc_value, f_c) == 0xc, "R7uObj_003bf1fc_value.f_c");
_Static_assert(offsetof(R7uObj_003bf1fc_value, f_10) == 0x10, "R7uObj_003bf1fc_value.f_10");

typedef struct R7uObj_003bf250_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003bf250_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf250_ptr2, f_0) == 0x0, "R7uObj_003bf250_ptr2.f_0");
#endif

typedef struct R7uObj_003bf250_ptr4 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u8 pad_10[4];
    u32 f_14;
} R7uObj_003bf250_ptr4;

_Static_assert(offsetof(R7uObj_003bf250_ptr4, f_0) == 0x0, "R7uObj_003bf250_ptr4.f_0");
_Static_assert(offsetof(R7uObj_003bf250_ptr4, f_4) == 0x4, "R7uObj_003bf250_ptr4.f_4");
_Static_assert(offsetof(R7uObj_003bf250_ptr4, f_8) == 0x8, "R7uObj_003bf250_ptr4.f_8");
_Static_assert(offsetof(R7uObj_003bf250_ptr4, f_c) == 0xc, "R7uObj_003bf250_ptr4.f_c");
_Static_assert(offsetof(R7uObj_003bf250_ptr4, f_14) == 0x14, "R7uObj_003bf250_ptr4.f_14");

typedef struct R7uObj_003bf250_ptr3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
} R7uObj_003bf250_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf250_ptr3, f_0) == 0x0, "R7uObj_003bf250_ptr3.f_0");
_Static_assert(offsetof(R7uObj_003bf250_ptr3, f_4) == 0x4, "R7uObj_003bf250_ptr3.f_4");
_Static_assert(offsetof(R7uObj_003bf250_ptr3, f_8) == 0x8, "R7uObj_003bf250_ptr3.f_8");
_Static_assert(offsetof(R7uObj_003bf250_ptr3, f_c) == 0xc, "R7uObj_003bf250_ptr3.f_c");
_Static_assert(offsetof(R7uObj_003bf250_ptr3, f_10) == 0x10, "R7uObj_003bf250_ptr3.f_10");
_Static_assert(offsetof(R7uObj_003bf250_ptr3, f_14) == 0x14, "R7uObj_003bf250_ptr3.f_14");
#endif

typedef struct R7uObj_003bf250_ptr5 {
    u32 f_0;
} R7uObj_003bf250_ptr5;

_Static_assert(offsetof(R7uObj_003bf250_ptr5, f_0) == 0x0, "R7uObj_003bf250_ptr5.f_0");

typedef struct R7uObj_003bf2d4_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
} R7uObj_003bf2d4_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf2d4_ptr, f_0) == 0x0, "R7uObj_003bf2d4_ptr.f_0");
_Static_assert(offsetof(R7uObj_003bf2d4_ptr, f_4) == 0x4, "R7uObj_003bf2d4_ptr.f_4");
_Static_assert(offsetof(R7uObj_003bf2d4_ptr, f_8) == 0x8, "R7uObj_003bf2d4_ptr.f_8");
_Static_assert(offsetof(R7uObj_003bf2d4_ptr, f_c) == 0xc, "R7uObj_003bf2d4_ptr.f_c");
_Static_assert(offsetof(R7uObj_003bf2d4_ptr, f_10) == 0x10, "R7uObj_003bf2d4_ptr.f_10");
#endif

typedef struct R7uObj_003bf2d4_value {
    u8 pad_0[4];
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u8 f_10;
} R7uObj_003bf2d4_value;

_Static_assert(offsetof(R7uObj_003bf2d4_value, f_4) == 0x4, "R7uObj_003bf2d4_value.f_4");
_Static_assert(offsetof(R7uObj_003bf2d4_value, f_8) == 0x8, "R7uObj_003bf2d4_value.f_8");
_Static_assert(offsetof(R7uObj_003bf2d4_value, f_c) == 0xc, "R7uObj_003bf2d4_value.f_c");
_Static_assert(offsetof(R7uObj_003bf2d4_value, f_10) == 0x10, "R7uObj_003bf2d4_value.f_10");

typedef struct R7uObj_003bf328_ptr {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R7uObj_003bf328_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf328_ptr, f_0) == 0x0, "R7uObj_003bf328_ptr.f_0");
_Static_assert(offsetof(R7uObj_003bf328_ptr, f_8) == 0x8, "R7uObj_003bf328_ptr.f_8");
_Static_assert(offsetof(R7uObj_003bf328_ptr, f_c) == 0xc, "R7uObj_003bf328_ptr.f_c");
#endif

typedef struct R7uObj_003bf328_value {
    u8 pad_0[8];
    u32 f_8;
    u32 f_c;
} R7uObj_003bf328_value;

_Static_assert(offsetof(R7uObj_003bf328_value, f_8) == 0x8, "R7uObj_003bf328_value.f_8");
_Static_assert(offsetof(R7uObj_003bf328_value, f_c) == 0xc, "R7uObj_003bf328_value.f_c");

typedef struct R7uObj_003bf36c_ptr {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R7uObj_003bf36c_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf36c_ptr, f_0) == 0x0, "R7uObj_003bf36c_ptr.f_0");
_Static_assert(offsetof(R7uObj_003bf36c_ptr, f_8) == 0x8, "R7uObj_003bf36c_ptr.f_8");
_Static_assert(offsetof(R7uObj_003bf36c_ptr, f_c) == 0xc, "R7uObj_003bf36c_ptr.f_c");
#endif

typedef struct R7uObj_003bf36c_value {
    u8 pad_0[8];
    u32 f_8;
    u32 f_c;
} R7uObj_003bf36c_value;

_Static_assert(offsetof(R7uObj_003bf36c_value, f_8) == 0x8, "R7uObj_003bf36c_value.f_8");
_Static_assert(offsetof(R7uObj_003bf36c_value, f_c) == 0xc, "R7uObj_003bf36c_value.f_c");

typedef struct R7uObj_003bf3b0_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003bf3b0_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf3b0_ptr, f_0) == 0x0, "R7uObj_003bf3b0_ptr.f_0");
_Static_assert(offsetof(R7uObj_003bf3b0_ptr, f_4) == 0x4, "R7uObj_003bf3b0_ptr.f_4");
#endif

typedef struct R7uObj_003bf3b0_value {
    u8 pad_0[4];
    u8 f_4;
} R7uObj_003bf3b0_value;

_Static_assert(offsetof(R7uObj_003bf3b0_value, f_4) == 0x4, "R7uObj_003bf3b0_value.f_4");

typedef struct R7uObj_003bf3ec_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003bf3ec_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf3ec_ptr, f_0) == 0x0, "R7uObj_003bf3ec_ptr.f_0");
_Static_assert(offsetof(R7uObj_003bf3ec_ptr, f_4) == 0x4, "R7uObj_003bf3ec_ptr.f_4");
#endif

typedef struct R7uObj_003bf3ec_value {
    u8 pad_0[4];
    u32 f_4;
} R7uObj_003bf3ec_value;

_Static_assert(offsetof(R7uObj_003bf3ec_value, f_4) == 0x4, "R7uObj_003bf3ec_value.f_4");

typedef struct R7uObj_003bf428_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003bf428_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf428_ptr, f_0) == 0x0, "R7uObj_003bf428_ptr.f_0");
_Static_assert(offsetof(R7uObj_003bf428_ptr, f_4) == 0x4, "R7uObj_003bf428_ptr.f_4");
#endif

typedef struct R7uObj_003bf428_value {
    u8 pad_0[4];
    u16 f_4;
} R7uObj_003bf428_value;

_Static_assert(offsetof(R7uObj_003bf428_value, f_4) == 0x4, "R7uObj_003bf428_value.f_4");

typedef struct R7uObj_003bf464_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003bf464_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf464_ptr, f_0) == 0x0, "R7uObj_003bf464_ptr.f_0");
_Static_assert(offsetof(R7uObj_003bf464_ptr, f_4) == 0x4, "R7uObj_003bf464_ptr.f_4");
#endif

typedef struct R7uObj_003bf464_value {
    u8 pad_0[4];
    u8 f_4;
} R7uObj_003bf464_value;

_Static_assert(offsetof(R7uObj_003bf464_value, f_4) == 0x4, "R7uObj_003bf464_value.f_4");

typedef struct R7uObj_003bf4a0_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003bf4a0_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf4a0_ptr, f_0) == 0x0, "R7uObj_003bf4a0_ptr.f_0");
_Static_assert(offsetof(R7uObj_003bf4a0_ptr, f_4) == 0x4, "R7uObj_003bf4a0_ptr.f_4");
#endif

typedef struct R7uObj_003bf4a0_value {
    u8 pad_0[4];
    u16 f_4;
} R7uObj_003bf4a0_value;

_Static_assert(offsetof(R7uObj_003bf4a0_value, f_4) == 0x4, "R7uObj_003bf4a0_value.f_4");

typedef struct R7uObj_003bf4dc_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003bf4dc_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf4dc_ptr, f_0) == 0x0, "R7uObj_003bf4dc_ptr.f_0");
_Static_assert(offsetof(R7uObj_003bf4dc_ptr, f_4) == 0x4, "R7uObj_003bf4dc_ptr.f_4");
#endif

typedef struct R7uObj_003bf4dc_value {
    u8 pad_0[4];
    u8 f_4;
} R7uObj_003bf4dc_value;

_Static_assert(offsetof(R7uObj_003bf4dc_value, f_4) == 0x4, "R7uObj_003bf4dc_value.f_4");

typedef struct R7uObj_003bf538_ptr {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R7uObj_003bf538_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf538_ptr, f_0) == 0x0, "R7uObj_003bf538_ptr.f_0");
_Static_assert(offsetof(R7uObj_003bf538_ptr, f_8) == 0x8, "R7uObj_003bf538_ptr.f_8");
_Static_assert(offsetof(R7uObj_003bf538_ptr, f_c) == 0xc, "R7uObj_003bf538_ptr.f_c");
#endif

typedef struct R7uObj_003bf538_object3 {
    u32 f_0;
    u32 f_4;
} R7uObj_003bf538_object3;

_Static_assert(offsetof(R7uObj_003bf538_object3, f_0) == 0x0, "R7uObj_003bf538_object3.f_0");
_Static_assert(offsetof(R7uObj_003bf538_object3, f_4) == 0x4, "R7uObj_003bf538_object3.f_4");

typedef struct R7uObj_003bf538_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003bf538_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf538_object2, f_0) == 0x0, "R7uObj_003bf538_object2.f_0");
#endif

typedef struct R7uObj_003bf538_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003bf538_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf538_ptr2, f_0) == 0x0, "R7uObj_003bf538_ptr2.f_0");
#endif

typedef struct R7uObj_003bf5d4_ptr {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R7uObj_003bf5d4_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf5d4_ptr, f_0) == 0x0, "R7uObj_003bf5d4_ptr.f_0");
_Static_assert(offsetof(R7uObj_003bf5d4_ptr, f_8) == 0x8, "R7uObj_003bf5d4_ptr.f_8");
_Static_assert(offsetof(R7uObj_003bf5d4_ptr, f_c) == 0xc, "R7uObj_003bf5d4_ptr.f_c");
#endif

typedef struct R7uObj_003bf5d4_object3 {
    u32 f_0;
    u32 f_4;
} R7uObj_003bf5d4_object3;

_Static_assert(offsetof(R7uObj_003bf5d4_object3, f_0) == 0x0, "R7uObj_003bf5d4_object3.f_0");
_Static_assert(offsetof(R7uObj_003bf5d4_object3, f_4) == 0x4, "R7uObj_003bf5d4_object3.f_4");

typedef struct R7uObj_003bf5d4_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003bf5d4_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf5d4_object2, f_0) == 0x0, "R7uObj_003bf5d4_object2.f_0");
#endif

typedef struct R7uObj_003bf5d4_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003bf5d4_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf5d4_ptr2, f_0) == 0x0, "R7uObj_003bf5d4_ptr2.f_0");
#endif

typedef struct R7uObj_003bf670_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003bf670_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf670_ptr, f_0) == 0x0, "R7uObj_003bf670_ptr.f_0");
_Static_assert(offsetof(R7uObj_003bf670_ptr, f_4) == 0x4, "R7uObj_003bf670_ptr.f_4");
#endif

typedef struct R7uObj_003bf670_object3 {
    u32 f_0;
} R7uObj_003bf670_object3;

_Static_assert(offsetof(R7uObj_003bf670_object3, f_0) == 0x0, "R7uObj_003bf670_object3.f_0");

typedef struct R7uObj_003bf670_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003bf670_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf670_object2, f_0) == 0x0, "R7uObj_003bf670_object2.f_0");
#endif

typedef struct R7uObj_003bf670_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003bf670_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf670_ptr2, f_0) == 0x0, "R7uObj_003bf670_ptr2.f_0");
#endif

typedef struct R7uObj_003bf704_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003bf704_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf704_ptr, f_0) == 0x0, "R7uObj_003bf704_ptr.f_0");
_Static_assert(offsetof(R7uObj_003bf704_ptr, f_4) == 0x4, "R7uObj_003bf704_ptr.f_4");
#endif

typedef struct R7uObj_003bf704_object3 {
    u16 f_0;
} R7uObj_003bf704_object3;

_Static_assert(offsetof(R7uObj_003bf704_object3, f_0) == 0x0, "R7uObj_003bf704_object3.f_0");

typedef struct R7uObj_003bf704_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003bf704_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf704_object2, f_0) == 0x0, "R7uObj_003bf704_object2.f_0");
#endif

typedef struct R7uObj_003bf704_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003bf704_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf704_ptr2, f_0) == 0x0, "R7uObj_003bf704_ptr2.f_0");
#endif

typedef struct R7uObj_003bf798_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003bf798_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf798_ptr, f_0) == 0x0, "R7uObj_003bf798_ptr.f_0");
_Static_assert(offsetof(R7uObj_003bf798_ptr, f_4) == 0x4, "R7uObj_003bf798_ptr.f_4");
#endif

typedef struct R7uObj_003bf798_object3 {
    u16 f_0;
} R7uObj_003bf798_object3;

_Static_assert(offsetof(R7uObj_003bf798_object3, f_0) == 0x0, "R7uObj_003bf798_object3.f_0");

typedef struct R7uObj_003bf798_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003bf798_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf798_object2, f_0) == 0x0, "R7uObj_003bf798_object2.f_0");
#endif

typedef struct R7uObj_003bf798_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003bf798_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf798_ptr2, f_0) == 0x0, "R7uObj_003bf798_ptr2.f_0");
#endif

typedef struct R7uObj_003bf82c_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003bf82c_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf82c_ptr, f_0) == 0x0, "R7uObj_003bf82c_ptr.f_0");
_Static_assert(offsetof(R7uObj_003bf82c_ptr, f_4) == 0x4, "R7uObj_003bf82c_ptr.f_4");
#endif

typedef struct R7uObj_003bf82c_object3 {
    u8 f_0;
} R7uObj_003bf82c_object3;

_Static_assert(offsetof(R7uObj_003bf82c_object3, f_0) == 0x0, "R7uObj_003bf82c_object3.f_0");

typedef struct R7uObj_003bf82c_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003bf82c_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf82c_object2, f_0) == 0x0, "R7uObj_003bf82c_object2.f_0");
#endif

typedef struct R7uObj_003bf82c_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003bf82c_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf82c_ptr2, f_0) == 0x0, "R7uObj_003bf82c_ptr2.f_0");
#endif

typedef struct R7uObj_003bf8c0_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003bf8c0_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf8c0_ptr, f_0) == 0x0, "R7uObj_003bf8c0_ptr.f_0");
_Static_assert(offsetof(R7uObj_003bf8c0_ptr, f_4) == 0x4, "R7uObj_003bf8c0_ptr.f_4");
#endif

typedef struct R7uObj_003bf8c0_object3 {
    u8 f_0;
} R7uObj_003bf8c0_object3;

_Static_assert(offsetof(R7uObj_003bf8c0_object3, f_0) == 0x0, "R7uObj_003bf8c0_object3.f_0");

typedef struct R7uObj_003bf8c0_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003bf8c0_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf8c0_object2, f_0) == 0x0, "R7uObj_003bf8c0_object2.f_0");
#endif

typedef struct R7uObj_003bf8c0_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003bf8c0_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf8c0_ptr2, f_0) == 0x0, "R7uObj_003bf8c0_ptr2.f_0");
#endif

typedef struct R7uObj_003bf954_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003bf954_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf954_ptr, f_0) == 0x0, "R7uObj_003bf954_ptr.f_0");
_Static_assert(offsetof(R7uObj_003bf954_ptr, f_4) == 0x4, "R7uObj_003bf954_ptr.f_4");
#endif

typedef struct R7uObj_003bf954_object3 {
    u8 f_0;
} R7uObj_003bf954_object3;

_Static_assert(offsetof(R7uObj_003bf954_object3, f_0) == 0x0, "R7uObj_003bf954_object3.f_0");

typedef struct R7uObj_003bf954_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003bf954_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf954_object2, f_0) == 0x0, "R7uObj_003bf954_object2.f_0");
#endif

typedef struct R7uObj_003bf954_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003bf954_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf954_ptr2, f_0) == 0x0, "R7uObj_003bf954_ptr2.f_0");
#endif

typedef struct R7uObj_003bf9c8_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003bf9c8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bf9c8_object, f_0) == 0x0, "R7uObj_003bf9c8_object.f_0");
_Static_assert(offsetof(R7uObj_003bf9c8_object, f_4) == 0x4, "R7uObj_003bf9c8_object.f_4");
#endif

typedef struct R7uObj_003bfa40_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003bfa40_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bfa40_object, f_0) == 0x0, "R7uObj_003bfa40_object.f_0");
_Static_assert(offsetof(R7uObj_003bfa40_object, f_4) == 0x4, "R7uObj_003bfa40_object.f_4");
#endif

typedef struct R7uObj_003bfac0_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003bfac0_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bfac0_ptr, f_0) == 0x0, "R7uObj_003bfac0_ptr.f_0");
#endif

typedef struct R7uObj_003bfac0_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003bfac0_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bfac0_object2, f_0) == 0x0, "R7uObj_003bfac0_object2.f_0");
#endif

typedef struct R7uObj_003bfac0_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003bfac0_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bfac0_ptr2, f_0) == 0x0, "R7uObj_003bfac0_ptr2.f_0");
#endif

typedef struct R7uObj_003bfb48_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003bfb48_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bfb48_object, f_0) == 0x0, "R7uObj_003bfb48_object.f_0");
_Static_assert(offsetof(R7uObj_003bfb48_object, f_4) == 0x4, "R7uObj_003bfb48_object.f_4");
#endif

typedef struct R7uObj_003bfbc0_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003bfbc0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bfbc0_object, f_0) == 0x0, "R7uObj_003bfbc0_object.f_0");
_Static_assert(offsetof(R7uObj_003bfbc0_object, f_4) == 0x4, "R7uObj_003bfbc0_object.f_4");
#endif

typedef struct R7uObj_003bfc40_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003bfc40_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bfc40_ptr, f_0) == 0x0, "R7uObj_003bfc40_ptr.f_0");
#endif

typedef struct R7uObj_003bfc40_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003bfc40_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bfc40_object2, f_0) == 0x0, "R7uObj_003bfc40_object2.f_0");
#endif

typedef struct R7uObj_003bfc40_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003bfc40_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bfc40_ptr2, f_0) == 0x0, "R7uObj_003bfc40_ptr2.f_0");
#endif

typedef struct R7uObj_003bfce8_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
} R7uObj_003bfce8_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bfce8_ptr, f_0) == 0x0, "R7uObj_003bfce8_ptr.f_0");
_Static_assert(offsetof(R7uObj_003bfce8_ptr, f_4) == 0x4, "R7uObj_003bfce8_ptr.f_4");
_Static_assert(offsetof(R7uObj_003bfce8_ptr, f_8) == 0x8, "R7uObj_003bfce8_ptr.f_8");
_Static_assert(offsetof(R7uObj_003bfce8_ptr, f_c) == 0xc, "R7uObj_003bfce8_ptr.f_c");
_Static_assert(offsetof(R7uObj_003bfce8_ptr, f_10) == 0x10, "R7uObj_003bfce8_ptr.f_10");
#endif

typedef struct R7uObj_003bfce8_object3 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u8 f_c;
} R7uObj_003bfce8_object3;

_Static_assert(offsetof(R7uObj_003bfce8_object3, f_0) == 0x0, "R7uObj_003bfce8_object3.f_0");
_Static_assert(offsetof(R7uObj_003bfce8_object3, f_4) == 0x4, "R7uObj_003bfce8_object3.f_4");
_Static_assert(offsetof(R7uObj_003bfce8_object3, f_8) == 0x8, "R7uObj_003bfce8_object3.f_8");
_Static_assert(offsetof(R7uObj_003bfce8_object3, f_c) == 0xc, "R7uObj_003bfce8_object3.f_c");

typedef struct R7uObj_003bfce8_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003bfce8_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bfce8_object2, f_0) == 0x0, "R7uObj_003bfce8_object2.f_0");
#endif

typedef struct R7uObj_003bfce8_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003bfce8_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bfce8_ptr2, f_0) == 0x0, "R7uObj_003bfce8_ptr2.f_0");
#endif

typedef struct R7uObj_003bfd94_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
} R7uObj_003bfd94_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bfd94_ptr, f_0) == 0x0, "R7uObj_003bfd94_ptr.f_0");
_Static_assert(offsetof(R7uObj_003bfd94_ptr, f_4) == 0x4, "R7uObj_003bfd94_ptr.f_4");
_Static_assert(offsetof(R7uObj_003bfd94_ptr, f_8) == 0x8, "R7uObj_003bfd94_ptr.f_8");
_Static_assert(offsetof(R7uObj_003bfd94_ptr, f_c) == 0xc, "R7uObj_003bfd94_ptr.f_c");
_Static_assert(offsetof(R7uObj_003bfd94_ptr, f_10) == 0x10, "R7uObj_003bfd94_ptr.f_10");
_Static_assert(offsetof(R7uObj_003bfd94_ptr, f_14) == 0x14, "R7uObj_003bfd94_ptr.f_14");
#endif

typedef struct R7uObj_003bfd94_object3 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
} R7uObj_003bfd94_object3;

_Static_assert(offsetof(R7uObj_003bfd94_object3, f_0) == 0x0, "R7uObj_003bfd94_object3.f_0");
_Static_assert(offsetof(R7uObj_003bfd94_object3, f_4) == 0x4, "R7uObj_003bfd94_object3.f_4");
_Static_assert(offsetof(R7uObj_003bfd94_object3, f_8) == 0x8, "R7uObj_003bfd94_object3.f_8");
_Static_assert(offsetof(R7uObj_003bfd94_object3, f_c) == 0xc, "R7uObj_003bfd94_object3.f_c");
_Static_assert(offsetof(R7uObj_003bfd94_object3, f_10) == 0x10, "R7uObj_003bfd94_object3.f_10");

typedef struct R7uObj_003bfd94_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003bfd94_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bfd94_object2, f_0) == 0x0, "R7uObj_003bfd94_object2.f_0");
#endif

typedef struct R7uObj_003bfd94_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003bfd94_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bfd94_ptr2, f_0) == 0x0, "R7uObj_003bfd94_ptr2.f_0");
#endif

typedef struct R7uObj_003bfe48_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003bfe48_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bfe48_ptr2, f_0) == 0x0, "R7uObj_003bfe48_ptr2.f_0");
#endif

typedef struct R7uObj_003bfe48_ptr5 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u8 pad_10[4];
    u32 f_14;
} R7uObj_003bfe48_ptr5;

_Static_assert(offsetof(R7uObj_003bfe48_ptr5, f_0) == 0x0, "R7uObj_003bfe48_ptr5.f_0");
_Static_assert(offsetof(R7uObj_003bfe48_ptr5, f_4) == 0x4, "R7uObj_003bfe48_ptr5.f_4");
_Static_assert(offsetof(R7uObj_003bfe48_ptr5, f_8) == 0x8, "R7uObj_003bfe48_ptr5.f_8");
_Static_assert(offsetof(R7uObj_003bfe48_ptr5, f_c) == 0xc, "R7uObj_003bfe48_ptr5.f_c");
_Static_assert(offsetof(R7uObj_003bfe48_ptr5, f_14) == 0x14, "R7uObj_003bfe48_ptr5.f_14");

typedef struct R7uObj_003bfe48_ptr4 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
} R7uObj_003bfe48_ptr4;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bfe48_ptr4, f_0) == 0x0, "R7uObj_003bfe48_ptr4.f_0");
_Static_assert(offsetof(R7uObj_003bfe48_ptr4, f_4) == 0x4, "R7uObj_003bfe48_ptr4.f_4");
_Static_assert(offsetof(R7uObj_003bfe48_ptr4, f_8) == 0x8, "R7uObj_003bfe48_ptr4.f_8");
_Static_assert(offsetof(R7uObj_003bfe48_ptr4, f_c) == 0xc, "R7uObj_003bfe48_ptr4.f_c");
_Static_assert(offsetof(R7uObj_003bfe48_ptr4, f_10) == 0x10, "R7uObj_003bfe48_ptr4.f_10");
_Static_assert(offsetof(R7uObj_003bfe48_ptr4, f_14) == 0x14, "R7uObj_003bfe48_ptr4.f_14");
#endif

typedef struct R7uObj_003bfe48_ptr6 {
    u32 f_0;
} R7uObj_003bfe48_ptr6;

_Static_assert(offsetof(R7uObj_003bfe48_ptr6, f_0) == 0x0, "R7uObj_003bfe48_ptr6.f_0");

typedef struct R7uObj_003bfe48_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003bfe48_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bfe48_object2, f_0) == 0x0, "R7uObj_003bfe48_object2.f_0");
#endif

typedef struct R7uObj_003bfe48_ptr3 {
    GT_PTR32(void) f_0;
} R7uObj_003bfe48_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bfe48_ptr3, f_0) == 0x0, "R7uObj_003bfe48_ptr3.f_0");
#endif

typedef struct R7uObj_003bff18_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
} R7uObj_003bff18_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bff18_ptr, f_0) == 0x0, "R7uObj_003bff18_ptr.f_0");
_Static_assert(offsetof(R7uObj_003bff18_ptr, f_4) == 0x4, "R7uObj_003bff18_ptr.f_4");
_Static_assert(offsetof(R7uObj_003bff18_ptr, f_8) == 0x8, "R7uObj_003bff18_ptr.f_8");
_Static_assert(offsetof(R7uObj_003bff18_ptr, f_c) == 0xc, "R7uObj_003bff18_ptr.f_c");
_Static_assert(offsetof(R7uObj_003bff18_ptr, f_10) == 0x10, "R7uObj_003bff18_ptr.f_10");
#endif

typedef struct R7uObj_003bff18_object3 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003bff18_object3;

_Static_assert(offsetof(R7uObj_003bff18_object3, f_0) == 0x0, "R7uObj_003bff18_object3.f_0");
_Static_assert(offsetof(R7uObj_003bff18_object3, f_4) == 0x4, "R7uObj_003bff18_object3.f_4");
_Static_assert(offsetof(R7uObj_003bff18_object3, f_8) == 0x8, "R7uObj_003bff18_object3.f_8");
_Static_assert(offsetof(R7uObj_003bff18_object3, f_c) == 0xc, "R7uObj_003bff18_object3.f_c");

typedef struct R7uObj_003bff18_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003bff18_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bff18_object2, f_0) == 0x0, "R7uObj_003bff18_object2.f_0");
#endif

typedef struct R7uObj_003bff18_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003bff18_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003bff18_ptr2, f_0) == 0x0, "R7uObj_003bff18_ptr2.f_0");
#endif

extern float r7u_callee_003b7e94(void *);
extern u32 r7u_callee2_00330888(void *);
extern u32 r7u_callee_00373b1c(void *);
extern u32 r7u_data_003adb08;
extern u32 r7u_data_003adb40;
extern u32 r7u_data_003bbf84;
extern u32 r7u_data_00571298;
extern u32 r7u_data_005712a4;
extern u32 r7u_data_00571f5c;
extern u32 r7u_data_00571f60;
extern u32 r7u_data_00571f64;
extern u32 r7u_data_00571f6c;
extern u32 r7u_data_00571f78;
extern u32 r7u_data_00571f7c;
extern u32 r7u_data_00571f80;
extern u32 r7u_data_00571f9c;
extern u32 r7u_data_00571fa0;
extern u32 r7u_data_00571fa4;
extern u32 r7u_data_00571fa8;
extern u32 r7u_data_00571fac;
extern u32 r7u_data_00571fb0;
extern u32 r7u_data_00571fb4;
extern u32 r7u_data_00571fb8;
extern u32 r7u_data_00571fbc;
extern u32 r7u_data_00571fc0;
extern u32 r7u_data_00571fc4;
extern u32 r7u_data_00571fc8;
extern u32 r7u_data_00571fcc;
extern u32 r7u_data_00571fd0;
extern u32 r7u_data_00571fd4;
extern u32 r7u_data_00573498;
extern u8 r7u_data_00571f50;
extern u8 r7u_data_00571f90;
extern void * r7u_callee2_003ab828(void *, void *, void *, void *);
extern void * r7u_callee_000aafd4(void *, void *);
extern void * r7u_callee_000b1d6c(void *, void *);
extern void * r7u_callee_002ffbb4(void *, s32);
extern void * r7u_callee_003273ec(u32);
extern void * r7u_callee_003291a8(void *);
extern void * r7u_callee_00331da0(u32);
extern void * r7u_callee_00332170(void *, void *, s32);
extern void * r7u_callee_0035b100(void *);
extern void * r7u_callee_0035b174(void *);
extern void * r7u_callee_0035c804(void *, s32);
extern void * r7u_callee_003ab828(void *, s32, void *, void *);
extern void * r7u_callee_003ab940(void *, void *);
extern void * r7u_callee_003ad180(void);
extern void * r7u_callee_003add0c(void *, s32, void *, void *);
extern void * r7u_callee_003adf48(void);
extern void * r7u_callee_003b490c(void);
extern void * r7u_callee_003b91b8(void *, void *);
extern GT_PTR32(void) r7u_ptr_004bb488;
extern GT_PTR32(void) r7u_ptr_004bd6a0;
extern GT_PTR32(void) r7u_ptr_004be460;
extern GT_PTR32(void) r7u_ptr_004be530;
extern GT_PTR32(void) r7u_ptr_004be590;
extern GT_PTR32(void) r7u_ptr_004be6b4;
extern GT_PTR32(void) r7u_ptr_004be800;
extern GT_PTR32(void) r7u_ptr_004be898;
extern GT_PTR32(void) r7u_ptr_004becb8;
extern GT_PTR32(void) r7u_ptr_004beddc;
extern GT_PTR32(void) r7u_ptr_004bef78;
extern GT_PTR32(void) r7u_ptr_004bef90;
extern GT_PTR32(void) r7u_ptr_004befa8;
extern GT_PTR32(void) r7u_ptr_004befc0;
extern GT_PTR32(void) r7u_ptr_004befe0;
extern GT_PTR32(void) r7u_ptr_004bf0a0;
extern GT_PTR32(void) r7u_ptr_004bf0b8;
extern GT_PTR32(void) r7u_ptr_004bfb30;
extern GT_PTR32(void) r7u_ptr_004bfcc8;
extern GT_PTR32(void) r7u_ptr_004bfd88;
extern GT_PTR32(void) r7u_ptr_004bff08;
extern GT_PTR32(void) r7u_ptr_004bff38;
extern GT_PTR32(void) r7u_ptr_004bff68;
extern GT_PTR32(void) r7u_ptr_004bffa0;
extern GT_PTR32(void) r7u_ptr_004bffbc;
extern GT_PTR32(void) r7u_ptr_004c00c0;
extern GT_PTR32(void) r7u_ptr_004c0200;
extern GT_PTR32(void) r7u_ptr_004c0250;
extern GT_PTR32(void) r7u_ptr_004c0264;
extern GT_PTR32(void) r7u_ptr_004c0310;
extern GT_PTR32(void) r7u_ptr_004c0388;
extern GT_PTR32(void) r7u_ptr_004c03e8;
extern GT_PTR32(void) r7u_ptr_004c0458;
extern GT_PTR32(void) r7u_ptr_004c0590;
extern GT_PTR32(void) r7u_ptr_004c0970;
extern GT_PTR32(void) r7u_ptr_004c0d00;
extern GT_PTR32(void) r7u_ptr_004c0f08;
extern GT_PTR32(void) r7u_ptr_004c0f50;
extern GT_PTR32(void) r7u_ptr_004c0f98;
extern GT_PTR32(void) r7u_ptr_004c0fe0;
extern GT_PTR32(void) r7u_ptr_004c1028;
extern GT_PTR32(void) r7u_ptr_004c1070;
extern GT_PTR32(void) r7u_ptr_004c10b8;
extern GT_PTR32(void) r7u_ptr_004c1100;
extern GT_PTR32(void) r7u_ptr_004c1148;
extern GT_PTR32(void) r7u_ptr_004c1190;
extern GT_PTR32(void) r7u_ptr_004c11d0;
extern GT_PTR32(void) r7u_ptr_004c1200;
extern GT_PTR32(void) r7u_ptr_004c1220;
extern GT_PTR32(void) r7u_ptr_004c12d0;
extern GT_PTR32(void) r7u_ptr_004c1438;
extern GT_PTR32(void) r7u_ptr_004c1454;
extern GT_PTR32(void) r7u_ptr_004d3118;
extern GT_PTR32(void) r7u_ptr_00571f68;
extern GT_PTR32(void) r7u_ptr_00571f70;
extern GT_PTR32(void) r7u_ptr_00571f74;
extern void r7u_callee2_002ee0e8(void *);
extern void r7u_callee2_00331254(s32);
extern void r7u_callee3_00331254(void *);
extern void r7u_callee4_00360654(void *, void *);
extern void r7u_callee_0009a9f4(void *);
extern void r7u_callee_0009f22c(void);
extern void r7u_callee_000a1450(void *, s32);
extern void r7u_callee_000a33e4(void *);
extern void r7u_callee_000abaf0(void *);
extern void r7u_callee_000abb14(void *);
extern void r7u_callee_000f2284(void *);
extern void r7u_callee_00101a94(void *, u32);
extern void r7u_callee_0015d928(void *, u32, void *, s32, void *, s32, void *);
extern void r7u_callee_00328e7c(void *, s32);
extern void r7u_callee_003306b4(void *);
extern void r7u_callee_00330888(void *);
extern void r7u_callee_00330b2c(void *);
extern void r7u_callee_00330c1c(void *);
extern void r7u_callee_00330ca0(void *);
extern void r7u_callee_00358078(void *, s32);
extern void r7u_callee_00358094(void *);
extern void r7u_callee_0035b2b8(void *, void *, void *, void *);
extern void r7u_callee_00375bac(void *, void *, u32);
extern void r7u_callee_0039032c(void *, u32);
extern void r7u_callee_003903a0(void *, s32, s32, s32);
extern void r7u_callee_003ad314(void *, void *, void *);
extern void r7u_callee_003ad91c(void *, s32, s32, u32, void *);
extern void r7u_callee_003adb8c(void *, void *, void *);
extern void r7u_callee_003adc1c(void *, void *, void *);
extern void r7u_callee_003adff0(void *);
extern void r7u_callee_003ae4b0(void *, void *, void *);
extern void r7u_callee_003ae7bc(void *, void *, void *);
extern void r7u_callee_003ae95c(void *, void *, void *);
extern void r7u_callee_003aeb00(void *, void *, void *);
extern void r7u_callee_003aecfc(void *, void *);
extern void r7u_callee_003af5fc(void);
extern void r7u_callee_003b004c(void *, s32, void *, void *);
extern void r7u_callee_003b669c(void *, void *, void *);
extern void r7u_callee_003b6e24(u32, u32, void *);
extern void r7u_callee_003b76e8(void *, void *, void *);
extern void r7u_callee_003b7838(u32, u32, void *);
extern void r7u_callee_003b78f8(void *, void *, void *);
extern void r7u_callee_003b7a34(u32, u32, void *);
extern void r7u_callee_003b7ecc(void *, void *, void *);
extern void r7u_callee_003b80a0(void *);
extern void r7u_callee_003b8fa0(void *);
extern void r7u_callee_003ba6f0(void *, void *, void *);
extern void r7u_callee_003baa18(void *, void *);
extern void r7u_callee_003babe4(void *, void *, void *);
extern void r7u_callee_003bacf0(void *, void *);
extern void r7u_callee_003bb3a8(void *, void *, void *);
extern void r7u_callee_003bc750(void *, void *, void *);
extern void r7u_callee_0047064c(void *, u32);
extern void r7u_fn_000ae76c(void);
extern void r7u_fn_000b42dc(void);
extern void r7u_fn_000f82fc(void);
extern void r7u_fn_003ab064(void);
extern void r7u_fn_003ab170(void);
extern void r7u_fn_003ab270(void);
extern void r7u_fn_003ab588(void);
extern void r7u_fn_003bc090(void);
extern void r7u_fn_003bc190(void);
extern void r7u_fn_003bcf50(void);
extern void sceKernelDeleteLwMutex(void *);

R7uCode r7u_world_003ae7bc(R7uObj_003ae7bc_object *object, s32 *object2, R7uCode object3);
R7uCode r7u_world_003ae95c(R7uObj_003ae95c_value *value, void *value2, R7uCode object3);
R7uObj_003aa1e8_ptr *r7u_world_003aa1e8(u32 value);
R7uObj_003aaf98_object *r7u_world_003aaf98(R7uObj_003aaf98_object *object, R7uObj_003aaf98_object2 *object2);
R7uObj_003ab828_tmp2 *r7u_world_003ab828(R7uObj_003ab828_value *value, u8 *value2, R7uObj_003ab828_value3 *value3, R7uObj_003ab828_object4 *object4);
R7uObj_003aba9c_tmp2 *r7u_world_003aba9c(R7uObj_003aba9c_value *value, R7uObj_003aba9c_value2 *value2, R7uObj_003aba9c_object3 *object3);
R7uObj_003ad180_object *r7u_world_003ad180(R7uObj_003ad180_object *object, s32 *object2, R7uObj_003ad180_object3 *object3);
R7uObj_003ad2ac_ptr *r7u_world_003ad2ac(u32 value, s32 *object2, R7uObj_003ad2ac_object3 *object3);
R7uObj_003ad3a4_object3 *r7u_world_003ad3a4(R7uObj_003ad3a4_object *object, u32 *object2, R7uObj_003ad3a4_object3 *object3);
R7uObj_003adb5c_object3 *r7u_world_003adb5c(R7uObj_003adb5c_object *object, u32 *object2, R7uObj_003adb5c_object3 *object3);
R7uObj_003adcac_object3 *r7u_world_003adcac(R7uObj_003adcac_object *object, u32 *object2, R7uObj_003adcac_object3 *object3);
R7uObj_003adcdc_object3 *r7u_world_003adcdc(R7uObj_003adcdc_object *object, u32 *object2, R7uObj_003adcdc_object3 *object3);
R7uObj_003add9c_object *r7u_world_003add9c(R7uObj_003add9c_object *object, s32 *object2, void *value3);
R7uObj_003ae620_object3 *r7u_world_003ae620(R7uObj_003ae620_object *object, s32 *object2, R7uObj_003ae620_object3 *object3);
R7uObj_003ae660_object *r7u_world_003ae660(R7uObj_003ae660_object *object, R7uObj_003ae660_object2 *object2);
R7uObj_003b490c_object *r7u_world_003b490c(R7uObj_003b490c_object *object, s16 *object2, R7uObj_003b490c_object3 *object3);
R7uObj_003b4a64_ptr *r7u_world_003b4a64(u32 value, s16 *object2, R7uObj_003b4a64_object3 *object3);
R7uObj_003b67e4_object3 *r7u_world_003b67e4(R7uObj_003b67e4_object *object, u32 *object2, R7uObj_003b67e4_object3 *object3);
R7uObj_003b6e34_object3 *r7u_world_003b6e34(R7uObj_003b6e34_object *object, u32 *object2, R7uObj_003b6e34_object3 *object3);
R7uObj_003b6f0c_object3 *r7u_world_003b6f0c(R7uObj_003b6f0c_object *object, u32 *object2, R7uObj_003b6f0c_object3 *object3);
R7uObj_003ba8d0_value3 *r7u_world_003ba8d0(R7uObj_003ba8d0_value *value, void *value2, R7uObj_003ba8d0_value3 *value3);
R7uObj_003ba958_tmp *r7u_world_003ba958(u32 value, u32 value2, R7uObj_003ba958_value3 *value3);
R7uObj_003bac68_value3 *r7u_world_003bac68(R7uObj_003bac68_value *value, void *value2, R7uObj_003bac68_value3 *value3);
R7uObj_003baf50_value3 *r7u_world_003baf50(R7uObj_003baf50_value *value, void *value2, R7uObj_003baf50_value3 *value3);
R7uObj_003bb048_value3 *r7u_world_003bb048(R7uObj_003bb048_value *value, void *value2, R7uObj_003bb048_value3 *value3);
R7uObj_003bc99c_object3 *r7u_world_003bc99c(R7uObj_003bc99c_object *object, u32 *object2, R7uObj_003bc99c_object3 *object3);
R7uObj_003bf074_ptr *r7u_world_003bf074(s32 value);
R7uObj_003bf0c4_ptr *r7u_world_003bf0c4(s32 value);
R7uObj_003bf114_ptr2 *r7u_world_003bf114(u8 *value);
R7uObj_003bf250_ptr2 *r7u_world_003bf250(u8 *value);
s32 *r7u_world_003aeb00(R7uObj_003aeb00_value *value, s32 *object2, R7uObj_003aeb00_object3 *object3);
s32 r7u_world_003afae4(R7uObj_003afae4_object *object, u32 *object2, R7uObj_003afae4_object3 *object3);
s32 r7u_world_003b4ee0(u8 *value, s32 value2);
s32 r7u_world_003b7144(R7uObj_003b7144_value *value);
u16 *r7u_world_003b76f8(R7uObj_003b76f8_value *value, u16 *object2, u16 *object3);
u16 *r7u_world_003b7848(R7uObj_003b7848_object *object, u16 *object2, u16 *object3);
u16 *r7u_world_003b7c8c(R7uObj_003b7c8c_value *value, u16 *object2);
u32 *r7u_world_003ad544(void);
u32 *r7u_world_003add0c(u32 *object, s32 value2, R7uObj_003add0c_object3 *object3, R7uCode object4);
u32 *r7u_world_003adf48(void);
u32 *r7u_world_003b66ac(R7uObj_003b66ac_value *value, u32 *object2, u32 *object3);
u32 r7u_world_003b6f7c(R7uObj_003b6f7c_value *value, s32 value2, u16 *object3);
u64 r7u_world_003aa278(u32 value, u32 value2);
u64 r7u_world_003ab940(R7uObj_003ab940_value *value, R7uObj_003ab940_object2 *object2);
u64 r7u_world_003b91b8(R7uObj_003b91b8_object *object, R7uObj_003b91b8_object2 *object2);
u8 *r7u_world_003acc98(R7uObj_003acc98_object *object, s32 *object2, R7uObj_003acc98_object3 *object3);
u8 *r7u_world_003b40ec(R7uObj_003b40ec_value *value, void *value2);
u8 *r7u_world_003b4eac(R7uObj_003b4eac_value *value, u32 value2);
u8 *r7u_world_003b7790(u8 *value, u8 *value2, R7uObj_003b7790_object3 *object3);
u8 *r7u_world_003b7988(R7uObj_003b7988_value *value, s32 value2, s16 *object3);
u8 *r7u_world_003b7bf0(R7uObj_003b7bf0_value *value, s32 value2, s16 *object3);
u8 *r7u_world_003bbe68(u32 value, R7uObj_003bbe68_object2 *object2);
u8 *r7u_world_003bbf7c(u32 value, R7uObj_003bbf7c_object2 *object2);
u8 *r7u_world_003bdafc(R7uObj_003bdafc_object *object, R7uObj_003bdafc_object2 *object2, R7uObj_003bdafc_object3 *object3, u8 *value4);
void *r7u_world_003aac74(void);
void *r7u_world_003aad18(R7uObj_003aad18_value *value, R7uObj_003aad18_object2 *object2);
void *r7u_world_003aae1c(R7uObj_003aae1c_value *value, R7uObj_003aae1c_object2 *object2);
void *r7u_world_003ad324(R7uObj_003ad324_value *value, void *value2, void *value3);
void *r7u_world_003adb9c(R7uObj_003adb9c_value *value, void *value2, void *value3);
void *r7u_world_003adc2c(R7uObj_003adc2c_value *value, void *value2, void *value3);
void *r7u_world_003b7908(R7uObj_003b7908_value *value, void *value2, void *value3);
void *r7u_world_003b8788(void);
void *r7u_world_003ba774(R7uObj_003ba774_value *value, void *value2, void *value3);
void *r7u_world_003bb46c(R7uObj_003bb46c_value *value, void *value2, void *value3);
void r7u_world_003a9358(u32 value, R7uObj_003a9358_value2 *value2);
void r7u_world_003a94a8(u32 value, R7uObj_003a94a8_object2 *object2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10);
void r7u_world_003a9568(R7uObj_003a9568_object *object);
void r7u_world_003a9614(R7uObj_003a9614_object *object);
void r7u_world_003a96dc(R7uObj_003a96dc_object *object);
void r7u_world_003a97f0(R7uObj_003a97f0_object *object);
void r7u_world_003a9950(R7uObj_003a9950_object *object, R7uObj_003a9950_object2 *object2);
void r7u_world_003a9978(R7uObj_003a9978_object *object, R7uObj_003a9978_object2 *object2);
void r7u_world_003a99b4(R7uObj_003a99b4_object *object);
void r7u_world_003a9aa8(R7uObj_003a9aa8_object *object, R7uObj_003a9aa8_object2 *object2);
void r7u_world_003a9adc(R7uObj_003a9adc_object *object, R7uObj_003a9adc_object2 *object2);
void r7u_world_003a9b0c(R7uObj_003a9b0c_object *object);
void r7u_world_003a9db4(u32 value, R7uObj_003a9db4_object2 *object2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10);
void r7u_world_003a9e6c(R7uObj_003a9e6c_object *object);
void r7u_world_003aa120(u32 value, R7uObj_003aa120_object2 *object2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10);
void r7u_world_003aa598(R7uObj_003aa598_object *object);
void r7u_world_003aa6ac(R7uObj_003aa6ac_object *object);
void r7u_world_003aa8e0(u32 value, R7uObj_003aa8e0_value2 *value2);
void r7u_world_003aac44(R7uObj_003aac44_value *value);
void r7u_world_003aac80(R7uObj_003aac80_object *object);
void r7u_world_003aaebc(R7uObj_003aaebc_value *value);
void r7u_world_003aaf34(R7uObj_003aaf34_value *value, s8 value2);
void r7u_world_003ab3c4(R7uObj_003ab3c4_object *object);
void r7u_world_003ab4a8(R7uObj_003ab4a8_object *object);
void r7u_world_003ab6d4(R7uObj_003ab6d4_value *value, R7uObj_003ab6d4_object2 *object2);
void r7u_world_003abf30(R7uObj_003abf30_object *object);
void r7u_world_003abf8c(R7uObj_003abf8c_object *object);
void r7u_world_003ac17c(R7uObj_003ac17c_object *object);
void r7u_world_003ac360(R7uObj_003ac360_object *object);
void r7u_world_003ac408(R7uObj_003ac408_object *object);
void r7u_world_003ac4b4(R7uObj_003ac4b4_object *object);
void r7u_world_003ac55c(R7uObj_003ac55c_object *object);
void r7u_world_003ac608(R7uObj_003ac608_object *object);
void r7u_world_003ac860(R7uObj_003ac860_object *object);
void r7u_world_003ad5dc(R7uObj_003ad5dc_object *object);
void r7u_world_003ad91c(u8 *value, s32 value2, s32 value3, u32 value4, R7uCode object5);
void r7u_world_003ada00(u8 *value, s32 value2, s32 value3, u32 value4, R7uCode object5);
void r7u_world_003adff0(R7uObj_003adff0_object *object);
void r7u_world_003ae340(R7uObj_003ae340_object *object, u32 *object2);
void r7u_world_003ae4b0(R7uObj_003ae4b0_object *object, u32 *object2);
void r7u_world_003aefb4(R7uObj_003aefb4_value *value);
void r7u_world_003b0368(R7uObj_003b0368_value *value, R7uObj_003b0368_object2 *object2);
void r7u_world_003b4090(R7uObj_003b4090_object *object);
void r7u_world_003b4098(R7uObj_003b4098_object *object);
void r7u_world_003b40a0(R7uObj_003b40a0_object *object);
void r7u_world_003b411c(R7uObj_003b411c_object *object);
void r7u_world_003b4fa8(R7uObj_003b4fa8_object *object);
void r7u_world_003b5044(u32 value, R7uObj_003b5044_object2 *object2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10);
void r7u_world_003b5a54(R7uObj_003b5a54_value *value);
void r7u_world_003b5aa8(R7uObj_003b5aa8_value *value);
void r7u_world_003b5b04(u32 value, R7uObj_003b5b04_object2 *object2, R7uObj_003b5b04_object3 *object3);
void r7u_world_003b5bb0(u32 value, R7uObj_003b5bb0_object2 *object2, R7uObj_003b5bb0_object3 *object3);
void r7u_world_003b665c(u32 value, R7uObj_003b665c_object2 *object2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10);
void r7u_world_003b667c(u32 value, R7uObj_003b667c_object2 *object2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10);
void r7u_world_003b677c(R7uObj_003b677c_object *object, u32 *object2, R7uObj_003b677c_object3 *object3);
void r7u_world_003b6854(R7uObj_003b6854_object *object, u8 *value2, R7uObj_003b6854_object3 *object3);
void r7u_world_003b6ea0(R7uObj_003b6ea0_object *object, u8 *value2, R7uObj_003b6ea0_object3 *object3);
void r7u_world_003b7070(R7uObj_003b7070_object *object, u32 value2, u32 value3);
void r7u_world_003b70dc(R7uObj_003b70dc_object *object, u32 value2, u32 value3, float fvalue4);
void r7u_world_003b7460(R7uObj_003b7460_object *object);
void r7u_world_003b7550(R7uObj_003b7550_object *object);
void r7u_world_003b7628(R7uObj_003b7628_object *object);
void r7u_world_003b76c8(u32 value, R7uObj_003b76c8_object2 *object2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10);
void r7u_world_003b7d1c(R7uObj_003b7d1c_object *object);
void r7u_world_003b7d9c(R7uObj_003b7d9c_object *object);
void r7u_world_003b7ef8(void *value, void *value2);
void r7u_world_003b8334(u32 value, R7uObj_003b8334_object2 *object2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10);
void r7u_world_003b8354(u32 value, R7uObj_003b8354_object2 *object2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10);
void r7u_world_003b83ac(u32 value, u32 *object2, u32 *object3);
void r7u_world_003b8710(u32 value, u32 *object2, u32 *object3);
void r7u_world_003b8758(R7uObj_003b8758_value *value);
void r7u_world_003b8804(u32 value, R7uObj_003b8804_object2 *object2, u32 *object3);
void r7u_world_003b9194(R7uObj_003b9194_value *value, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10);
void r7u_world_003b9288(R7uObj_003b9288_value *value, s8 value2);
void r7u_world_003b93b4(R7uObj_003b93b4_value *value, u32 value2);
void r7u_world_003b951c(R7uObj_003b951c_value *value, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10);
void r7u_world_003b9540(R7uObj_003b9540_value *value, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10);
void r7u_world_003b9564(R7uObj_003b9564_value *value, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10);
void r7u_world_003b9590(R7uObj_003b9590_object *object);
void r7u_world_003b95c0(R7uObj_003b95c0_object *object);
void r7u_world_003b95c8(R7uObj_003b95c8_object *object);
void r7u_world_003b95f8(R7uObj_003b95f8_object *object);
void r7u_world_003b966c(R7uObj_003b966c_object *object);
void r7u_world_003b979c(R7uObj_003b979c_object *object, R7uObj_003b979c_object2 *object2, u32 value3);
void r7u_world_003b98cc(u32 value, R7uObj_003b98cc_object2 *object2);
void r7u_world_003b9954(R7uObj_003b9954_value *value, void *value2, R7uObj_003b9954_value3 *value3);
void r7u_world_003ba6f0(R7uObj_003ba6f0_object *object, s32 *object2);
void r7u_world_003ba850(R7uObj_003ba850_value *value, u8 *value2, R7uObj_003ba850_value3 *value3);
void r7u_world_003baa18(R7uObj_003baa18_object *object);
void r7u_world_003bab68(u32 value, R7uObj_003bab68_object2 *object2);
void r7u_world_003babe4(R7uObj_003babe4_object *object, s32 *object2);
void r7u_world_003baed0(R7uObj_003baed0_value *value, void *value2, R7uObj_003baed0_value3 *value3);
void r7u_world_003bafc8(R7uObj_003bafc8_value *value, u8 *value2, R7uObj_003bafc8_value3 *value3);
void r7u_world_003bb3a8(R7uObj_003bb3a8_object *object, s32 *object2);
void r7u_world_003bb734(R7uObj_003bb734_object *object, s32 *object2);
void r7u_world_003bc2e4(R7uObj_003bc2e4_object *object);
void r7u_world_003bc3c8(R7uObj_003bc3c8_object *object);
void r7u_world_003bc4a8(R7uObj_003bc4a8_object *object);
void r7u_world_003bc554(R7uObj_003bc554_object *object);
void r7u_world_003bc5fc(R7uObj_003bc5fc_object *object);
void r7u_world_003bc6a8(R7uObj_003bc6a8_object *object);
void r7u_world_003bc750(R7uObj_003bc750_value *value, void *value2);
void r7u_world_003bc808(u32 value, void *value2, u32 value3, void *value4, u32 value5, R7uObj_003bc808_object6 *object6);
void r7u_world_003bc8e4(R7uObj_003bc8e4_value *value, void *value2);
void r7u_world_003bcdfc(R7uObj_003bcdfc_value *value, R7uObj_003bcdfc_object2 *object2);
void r7u_world_003bd170(u32 value, R7uObj_003bd170_object2 *object2, R7uObj_003bd170_object3 *object3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10);
void r7u_world_003bd1dc(u32 value, R7uObj_003bd1dc_object2 *object2);
void r7u_world_003bd240(u32 value, R7uObj_003bd240_object2 *object2, R7uObj_003bd240_object3 *object3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10);
void r7u_world_003bd2ac(R7uObj_003bd2ac_object *object);
void r7u_world_003bd538(R7uObj_003bd538_object *object);
void r7u_world_003bdcb4(R7uObj_003bdcb4_object *object, R7uObj_003bdcb4_object2 *object2);
void r7u_world_003bdfe8(R7uObj_003bdfe8_value *value);
void r7u_world_003be07c(R7uObj_003be07c_value *value);
void r7u_world_003be224(R7uObj_003be224_object *object);
void r7u_world_003be30c(R7uObj_003be30c_object *object);
void r7u_world_003be6b0(R7uObj_003be6b0_object *object);
void r7u_world_003beb1c(R7uObj_003beb1c_object *object);
void r7u_world_003bf1a0(R7uObj_003bf1a0_value *value);
void r7u_world_003bf1fc(R7uObj_003bf1fc_value *value);
void r7u_world_003bf2d4(R7uObj_003bf2d4_value *value);
void r7u_world_003bf328(R7uObj_003bf328_value *value);
void r7u_world_003bf36c(R7uObj_003bf36c_value *value);
void r7u_world_003bf3b0(R7uObj_003bf3b0_value *value);
void r7u_world_003bf3ec(R7uObj_003bf3ec_value *value);
void r7u_world_003bf428(R7uObj_003bf428_value *value);
void r7u_world_003bf464(R7uObj_003bf464_value *value);
void r7u_world_003bf4a0(R7uObj_003bf4a0_value *value);
void r7u_world_003bf4dc(R7uObj_003bf4dc_value *value);
void r7u_world_003bf538(u32 value, R7uObj_003bf538_object2 *object2, R7uObj_003bf538_object3 *object3);
void r7u_world_003bf5d4(u32 value, R7uObj_003bf5d4_object2 *object2, R7uObj_003bf5d4_object3 *object3);
void r7u_world_003bf670(u32 value, R7uObj_003bf670_object2 *object2, R7uObj_003bf670_object3 *object3);
void r7u_world_003bf704(u32 value, R7uObj_003bf704_object2 *object2, R7uObj_003bf704_object3 *object3);
void r7u_world_003bf798(u32 value, R7uObj_003bf798_object2 *object2, R7uObj_003bf798_object3 *object3);
void r7u_world_003bf82c(u32 value, R7uObj_003bf82c_object2 *object2, R7uObj_003bf82c_object3 *object3);
void r7u_world_003bf8c0(u32 value, R7uObj_003bf8c0_object2 *object2, R7uObj_003bf8c0_object3 *object3);
void r7u_world_003bf954(u32 value, R7uObj_003bf954_object2 *object2, R7uObj_003bf954_object3 *object3);
void r7u_world_003bf9c8(R7uObj_003bf9c8_object *object);
void r7u_world_003bfa40(R7uObj_003bfa40_object *object);
void r7u_world_003bfac0(u32 value, R7uObj_003bfac0_object2 *object2, void *value3);
void r7u_world_003bfb48(R7uObj_003bfb48_object *object);
void r7u_world_003bfbc0(R7uObj_003bfbc0_object *object);
void r7u_world_003bfc40(u32 value, R7uObj_003bfc40_object2 *object2, void *value3);
void r7u_world_003bfce8(u32 value, R7uObj_003bfce8_object2 *object2, R7uObj_003bfce8_object3 *object3);
void r7u_world_003bfd94(u32 value, R7uObj_003bfd94_object2 *object2, R7uObj_003bfd94_object3 *object3);
void r7u_world_003bfe48(u32 value, R7uObj_003bfe48_object2 *object2, u32 *object3);
void r7u_world_003bff18(u32 value, R7uObj_003bff18_object2 *object2, R7uObj_003bff18_object3 *object3);
#endif
