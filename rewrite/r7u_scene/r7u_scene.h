/* GT PSP EBOOT (EU UCES01245 v2.00) - Range 7u scene helpers. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef GT_R7U_SCENE_H
#define GT_R7U_SCENE_H
#include "../include/gt_types.h"

typedef void (*R7uCode)(void);

typedef struct R7uObj_003c0094_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c0094_object;

_Static_assert(offsetof(R7uObj_003c0094_object, f_0) == 0x0, "R7uObj_003c0094_object.f_0");
_Static_assert(offsetof(R7uObj_003c0094_object, f_4) == 0x4, "R7uObj_003c0094_object.f_4");
_Static_assert(offsetof(R7uObj_003c0094_object, f_8) == 0x8, "R7uObj_003c0094_object.f_8");

typedef struct R7uObj_003c00e8_tmp {
    u8 pad_0[8];
    u32 f_8;
} R7uObj_003c00e8_tmp;

_Static_assert(offsetof(R7uObj_003c00e8_tmp, f_8) == 0x8, "R7uObj_003c00e8_tmp.f_8");

typedef struct R7uObj_003c00e8_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c00e8_object;

_Static_assert(offsetof(R7uObj_003c00e8_object, f_0) == 0x0, "R7uObj_003c00e8_object.f_0");
_Static_assert(offsetof(R7uObj_003c00e8_object, f_4) == 0x4, "R7uObj_003c00e8_object.f_4");
_Static_assert(offsetof(R7uObj_003c00e8_object, f_8) == 0x8, "R7uObj_003c00e8_object.f_8");

typedef struct R7uObj_003c013c_object {
    GT_PTR32(void) f_0;
} R7uObj_003c013c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c013c_object, f_0) == 0x0, "R7uObj_003c013c_object.f_0");
#endif

typedef struct R7uObj_003c014c_object {
    GT_PTR32(void) f_0;
} R7uObj_003c014c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c014c_object, f_0) == 0x0, "R7uObj_003c014c_object.f_0");
#endif

typedef struct R7uObj_003c020c_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c020c_object;

_Static_assert(offsetof(R7uObj_003c020c_object, f_0) == 0x0, "R7uObj_003c020c_object.f_0");
_Static_assert(offsetof(R7uObj_003c020c_object, f_4) == 0x4, "R7uObj_003c020c_object.f_4");
_Static_assert(offsetof(R7uObj_003c020c_object, f_8) == 0x8, "R7uObj_003c020c_object.f_8");

typedef struct R7uObj_003c0260_tmp {
    u8 pad_0[8];
    u32 f_8;
} R7uObj_003c0260_tmp;

_Static_assert(offsetof(R7uObj_003c0260_tmp, f_8) == 0x8, "R7uObj_003c0260_tmp.f_8");

typedef struct R7uObj_003c0260_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c0260_object;

_Static_assert(offsetof(R7uObj_003c0260_object, f_0) == 0x0, "R7uObj_003c0260_object.f_0");
_Static_assert(offsetof(R7uObj_003c0260_object, f_4) == 0x4, "R7uObj_003c0260_object.f_4");
_Static_assert(offsetof(R7uObj_003c0260_object, f_8) == 0x8, "R7uObj_003c0260_object.f_8");

typedef struct R7uObj_003c02b4_object {
    GT_PTR32(void) f_0;
} R7uObj_003c02b4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c02b4_object, f_0) == 0x0, "R7uObj_003c02b4_object.f_0");
#endif

typedef struct R7uObj_003c02c4_object {
    GT_PTR32(void) f_0;
} R7uObj_003c02c4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c02c4_object, f_0) == 0x0, "R7uObj_003c02c4_object.f_0");
#endif

typedef struct R7uObj_003c0384_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c0384_object;

_Static_assert(offsetof(R7uObj_003c0384_object, f_0) == 0x0, "R7uObj_003c0384_object.f_0");
_Static_assert(offsetof(R7uObj_003c0384_object, f_4) == 0x4, "R7uObj_003c0384_object.f_4");
_Static_assert(offsetof(R7uObj_003c0384_object, f_8) == 0x8, "R7uObj_003c0384_object.f_8");

typedef struct R7uObj_003c03d8_tmp {
    u8 pad_0[4];
    u32 f_4;
} R7uObj_003c03d8_tmp;

_Static_assert(offsetof(R7uObj_003c03d8_tmp, f_4) == 0x4, "R7uObj_003c03d8_tmp.f_4");

typedef struct R7uObj_003c03d8_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c03d8_object;

_Static_assert(offsetof(R7uObj_003c03d8_object, f_0) == 0x0, "R7uObj_003c03d8_object.f_0");
_Static_assert(offsetof(R7uObj_003c03d8_object, f_4) == 0x4, "R7uObj_003c03d8_object.f_4");
_Static_assert(offsetof(R7uObj_003c03d8_object, f_8) == 0x8, "R7uObj_003c03d8_object.f_8");

typedef struct R7uObj_003c042c_object {
    GT_PTR32(void) f_0;
} R7uObj_003c042c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c042c_object, f_0) == 0x0, "R7uObj_003c042c_object.f_0");
#endif

typedef struct R7uObj_003c043c_object {
    GT_PTR32(void) f_0;
} R7uObj_003c043c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c043c_object, f_0) == 0x0, "R7uObj_003c043c_object.f_0");
#endif

typedef struct R7uObj_003c04fc_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c04fc_object;

_Static_assert(offsetof(R7uObj_003c04fc_object, f_0) == 0x0, "R7uObj_003c04fc_object.f_0");
_Static_assert(offsetof(R7uObj_003c04fc_object, f_4) == 0x4, "R7uObj_003c04fc_object.f_4");
_Static_assert(offsetof(R7uObj_003c04fc_object, f_8) == 0x8, "R7uObj_003c04fc_object.f_8");

typedef struct R7uObj_003c0550_tmp {
    u8 pad_0[4];
    u32 f_4;
} R7uObj_003c0550_tmp;

_Static_assert(offsetof(R7uObj_003c0550_tmp, f_4) == 0x4, "R7uObj_003c0550_tmp.f_4");

typedef struct R7uObj_003c0550_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c0550_object;

_Static_assert(offsetof(R7uObj_003c0550_object, f_0) == 0x0, "R7uObj_003c0550_object.f_0");
_Static_assert(offsetof(R7uObj_003c0550_object, f_4) == 0x4, "R7uObj_003c0550_object.f_4");
_Static_assert(offsetof(R7uObj_003c0550_object, f_8) == 0x8, "R7uObj_003c0550_object.f_8");

typedef struct R7uObj_003c05a4_object {
    GT_PTR32(void) f_0;
} R7uObj_003c05a4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c05a4_object, f_0) == 0x0, "R7uObj_003c05a4_object.f_0");
#endif

typedef struct R7uObj_003c05b4_object {
    GT_PTR32(void) f_0;
} R7uObj_003c05b4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c05b4_object, f_0) == 0x0, "R7uObj_003c05b4_object.f_0");
#endif

typedef struct R7uObj_003c0674_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c0674_object;

_Static_assert(offsetof(R7uObj_003c0674_object, f_0) == 0x0, "R7uObj_003c0674_object.f_0");
_Static_assert(offsetof(R7uObj_003c0674_object, f_4) == 0x4, "R7uObj_003c0674_object.f_4");
_Static_assert(offsetof(R7uObj_003c0674_object, f_8) == 0x8, "R7uObj_003c0674_object.f_8");

typedef struct R7uObj_003c06c8_tmp {
    u8 pad_0[4];
    u32 f_4;
} R7uObj_003c06c8_tmp;

_Static_assert(offsetof(R7uObj_003c06c8_tmp, f_4) == 0x4, "R7uObj_003c06c8_tmp.f_4");

typedef struct R7uObj_003c06c8_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c06c8_object;

_Static_assert(offsetof(R7uObj_003c06c8_object, f_0) == 0x0, "R7uObj_003c06c8_object.f_0");
_Static_assert(offsetof(R7uObj_003c06c8_object, f_4) == 0x4, "R7uObj_003c06c8_object.f_4");
_Static_assert(offsetof(R7uObj_003c06c8_object, f_8) == 0x8, "R7uObj_003c06c8_object.f_8");

typedef struct R7uObj_003c071c_object {
    GT_PTR32(void) f_0;
} R7uObj_003c071c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c071c_object, f_0) == 0x0, "R7uObj_003c071c_object.f_0");
#endif

typedef struct R7uObj_003c072c_object {
    GT_PTR32(void) f_0;
} R7uObj_003c072c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c072c_object, f_0) == 0x0, "R7uObj_003c072c_object.f_0");
#endif

typedef struct R7uObj_003c07ec_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c07ec_object;

_Static_assert(offsetof(R7uObj_003c07ec_object, f_0) == 0x0, "R7uObj_003c07ec_object.f_0");
_Static_assert(offsetof(R7uObj_003c07ec_object, f_4) == 0x4, "R7uObj_003c07ec_object.f_4");
_Static_assert(offsetof(R7uObj_003c07ec_object, f_8) == 0x8, "R7uObj_003c07ec_object.f_8");

typedef struct R7uObj_003c0840_tmp {
    u8 pad_0[4];
    u32 f_4;
} R7uObj_003c0840_tmp;

_Static_assert(offsetof(R7uObj_003c0840_tmp, f_4) == 0x4, "R7uObj_003c0840_tmp.f_4");

typedef struct R7uObj_003c0840_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c0840_object;

_Static_assert(offsetof(R7uObj_003c0840_object, f_0) == 0x0, "R7uObj_003c0840_object.f_0");
_Static_assert(offsetof(R7uObj_003c0840_object, f_4) == 0x4, "R7uObj_003c0840_object.f_4");
_Static_assert(offsetof(R7uObj_003c0840_object, f_8) == 0x8, "R7uObj_003c0840_object.f_8");

typedef struct R7uObj_003c0894_object {
    GT_PTR32(void) f_0;
} R7uObj_003c0894_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c0894_object, f_0) == 0x0, "R7uObj_003c0894_object.f_0");
#endif

typedef struct R7uObj_003c08a4_object {
    GT_PTR32(void) f_0;
} R7uObj_003c08a4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c08a4_object, f_0) == 0x0, "R7uObj_003c08a4_object.f_0");
#endif

typedef struct R7uObj_003c0964_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c0964_object;

_Static_assert(offsetof(R7uObj_003c0964_object, f_0) == 0x0, "R7uObj_003c0964_object.f_0");
_Static_assert(offsetof(R7uObj_003c0964_object, f_4) == 0x4, "R7uObj_003c0964_object.f_4");
_Static_assert(offsetof(R7uObj_003c0964_object, f_8) == 0x8, "R7uObj_003c0964_object.f_8");

typedef struct R7uObj_003c09b8_tmp {
    u8 pad_0[4];
    u32 f_4;
} R7uObj_003c09b8_tmp;

_Static_assert(offsetof(R7uObj_003c09b8_tmp, f_4) == 0x4, "R7uObj_003c09b8_tmp.f_4");

typedef struct R7uObj_003c09b8_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c09b8_object;

_Static_assert(offsetof(R7uObj_003c09b8_object, f_0) == 0x0, "R7uObj_003c09b8_object.f_0");
_Static_assert(offsetof(R7uObj_003c09b8_object, f_4) == 0x4, "R7uObj_003c09b8_object.f_4");
_Static_assert(offsetof(R7uObj_003c09b8_object, f_8) == 0x8, "R7uObj_003c09b8_object.f_8");

typedef struct R7uObj_003c0a0c_object {
    GT_PTR32(void) f_0;
} R7uObj_003c0a0c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c0a0c_object, f_0) == 0x0, "R7uObj_003c0a0c_object.f_0");
#endif

typedef struct R7uObj_003c0a1c_object {
    GT_PTR32(void) f_0;
} R7uObj_003c0a1c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c0a1c_object, f_0) == 0x0, "R7uObj_003c0a1c_object.f_0");
#endif

typedef struct R7uObj_003c0adc_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c0adc_object;

_Static_assert(offsetof(R7uObj_003c0adc_object, f_0) == 0x0, "R7uObj_003c0adc_object.f_0");
_Static_assert(offsetof(R7uObj_003c0adc_object, f_4) == 0x4, "R7uObj_003c0adc_object.f_4");
_Static_assert(offsetof(R7uObj_003c0adc_object, f_8) == 0x8, "R7uObj_003c0adc_object.f_8");

typedef struct R7uObj_003c0b30_tmp {
    u8 pad_0[4];
    u32 f_4;
} R7uObj_003c0b30_tmp;

_Static_assert(offsetof(R7uObj_003c0b30_tmp, f_4) == 0x4, "R7uObj_003c0b30_tmp.f_4");

typedef struct R7uObj_003c0b30_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c0b30_object;

_Static_assert(offsetof(R7uObj_003c0b30_object, f_0) == 0x0, "R7uObj_003c0b30_object.f_0");
_Static_assert(offsetof(R7uObj_003c0b30_object, f_4) == 0x4, "R7uObj_003c0b30_object.f_4");
_Static_assert(offsetof(R7uObj_003c0b30_object, f_8) == 0x8, "R7uObj_003c0b30_object.f_8");

typedef struct R7uObj_003c0b84_object {
    GT_PTR32(void) f_0;
} R7uObj_003c0b84_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c0b84_object, f_0) == 0x0, "R7uObj_003c0b84_object.f_0");
#endif

typedef struct R7uObj_003c0b94_object {
    GT_PTR32(void) f_0;
} R7uObj_003c0b94_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c0b94_object, f_0) == 0x0, "R7uObj_003c0b94_object.f_0");
#endif

typedef struct R7uObj_003c0c54_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c0c54_object;

_Static_assert(offsetof(R7uObj_003c0c54_object, f_0) == 0x0, "R7uObj_003c0c54_object.f_0");
_Static_assert(offsetof(R7uObj_003c0c54_object, f_4) == 0x4, "R7uObj_003c0c54_object.f_4");
_Static_assert(offsetof(R7uObj_003c0c54_object, f_8) == 0x8, "R7uObj_003c0c54_object.f_8");

typedef struct R7uObj_003c0d0c_object {
    GT_PTR32(void) f_0;
} R7uObj_003c0d0c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c0d0c_object, f_0) == 0x0, "R7uObj_003c0d0c_object.f_0");
#endif

typedef struct R7uObj_003c0d1c_object {
    GT_PTR32(void) f_0;
} R7uObj_003c0d1c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c0d1c_object, f_0) == 0x0, "R7uObj_003c0d1c_object.f_0");
#endif

typedef struct R7uObj_003c0ddc_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c0ddc_object;

_Static_assert(offsetof(R7uObj_003c0ddc_object, f_0) == 0x0, "R7uObj_003c0ddc_object.f_0");
_Static_assert(offsetof(R7uObj_003c0ddc_object, f_4) == 0x4, "R7uObj_003c0ddc_object.f_4");
_Static_assert(offsetof(R7uObj_003c0ddc_object, f_8) == 0x8, "R7uObj_003c0ddc_object.f_8");

typedef struct R7uObj_003c0e94_object {
    GT_PTR32(void) f_0;
} R7uObj_003c0e94_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c0e94_object, f_0) == 0x0, "R7uObj_003c0e94_object.f_0");
#endif

typedef struct R7uObj_003c0ea4_object {
    GT_PTR32(void) f_0;
} R7uObj_003c0ea4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c0ea4_object, f_0) == 0x0, "R7uObj_003c0ea4_object.f_0");
#endif

typedef struct R7uObj_003c0f64_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c0f64_object;

_Static_assert(offsetof(R7uObj_003c0f64_object, f_0) == 0x0, "R7uObj_003c0f64_object.f_0");
_Static_assert(offsetof(R7uObj_003c0f64_object, f_4) == 0x4, "R7uObj_003c0f64_object.f_4");
_Static_assert(offsetof(R7uObj_003c0f64_object, f_8) == 0x8, "R7uObj_003c0f64_object.f_8");

typedef struct R7uObj_003c1010_object {
    GT_PTR32(void) f_0;
} R7uObj_003c1010_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c1010_object, f_0) == 0x0, "R7uObj_003c1010_object.f_0");
#endif

typedef struct R7uObj_003c1020_object {
    GT_PTR32(void) f_0;
} R7uObj_003c1020_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c1020_object, f_0) == 0x0, "R7uObj_003c1020_object.f_0");
#endif

typedef struct R7uObj_003c1030_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_003c1030_value2;

_Static_assert(offsetof(R7uObj_003c1030_value2, f_c) == 0xc, "R7uObj_003c1030_value2.f_c");

typedef struct R7uObj_003c1030_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c1030_object;

_Static_assert(offsetof(R7uObj_003c1030_object, f_0) == 0x0, "R7uObj_003c1030_object.f_0");
_Static_assert(offsetof(R7uObj_003c1030_object, f_4) == 0x4, "R7uObj_003c1030_object.f_4");
_Static_assert(offsetof(R7uObj_003c1030_object, f_8) == 0x8, "R7uObj_003c1030_object.f_8");

typedef struct R7uObj_003c108c_object {
    GT_PTR32(void) f_0;
} R7uObj_003c108c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c108c_object, f_0) == 0x0, "R7uObj_003c108c_object.f_0");
#endif

typedef struct R7uObj_003c109c_object {
    GT_PTR32(void) f_0;
} R7uObj_003c109c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c109c_object, f_0) == 0x0, "R7uObj_003c109c_object.f_0");
#endif

typedef struct R7uObj_003c1178_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c1178_object;

_Static_assert(offsetof(R7uObj_003c1178_object, f_0) == 0x0, "R7uObj_003c1178_object.f_0");
_Static_assert(offsetof(R7uObj_003c1178_object, f_4) == 0x4, "R7uObj_003c1178_object.f_4");
_Static_assert(offsetof(R7uObj_003c1178_object, f_8) == 0x8, "R7uObj_003c1178_object.f_8");

typedef struct R7uObj_003c11cc_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_003c11cc_value2;

_Static_assert(offsetof(R7uObj_003c11cc_value2, f_c) == 0xc, "R7uObj_003c11cc_value2.f_c");

typedef struct R7uObj_003c11cc_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c11cc_object;

_Static_assert(offsetof(R7uObj_003c11cc_object, f_0) == 0x0, "R7uObj_003c11cc_object.f_0");
_Static_assert(offsetof(R7uObj_003c11cc_object, f_4) == 0x4, "R7uObj_003c11cc_object.f_4");
_Static_assert(offsetof(R7uObj_003c11cc_object, f_8) == 0x8, "R7uObj_003c11cc_object.f_8");

typedef struct R7uObj_003c120c_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003c120c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c120c_object, f_0) == 0x0, "R7uObj_003c120c_object.f_0");
_Static_assert(offsetof(R7uObj_003c120c_object, f_4) == 0x4, "R7uObj_003c120c_object.f_4");
_Static_assert(offsetof(R7uObj_003c120c_object, f_8) == 0x8, "R7uObj_003c120c_object.f_8");
_Static_assert(offsetof(R7uObj_003c120c_object, f_c) == 0xc, "R7uObj_003c120c_object.f_c");
#endif

typedef struct R7uObj_003c1250_tmp {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    u8 pad_c[32];
    u32 f_2c;
    u32 f_30;
} R7uObj_003c1250_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c1250_tmp, f_8) == 0x8, "R7uObj_003c1250_tmp.f_8");
_Static_assert(offsetof(R7uObj_003c1250_tmp, f_2c) == 0x2c, "R7uObj_003c1250_tmp.f_2c");
_Static_assert(offsetof(R7uObj_003c1250_tmp, f_30) == 0x30, "R7uObj_003c1250_tmp.f_30");
#endif

typedef struct R7uObj_003c136c_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003c136c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c136c_object, f_0) == 0x0, "R7uObj_003c136c_object.f_0");
_Static_assert(offsetof(R7uObj_003c136c_object, f_4) == 0x4, "R7uObj_003c136c_object.f_4");
_Static_assert(offsetof(R7uObj_003c136c_object, f_8) == 0x8, "R7uObj_003c136c_object.f_8");
_Static_assert(offsetof(R7uObj_003c136c_object, f_c) == 0xc, "R7uObj_003c136c_object.f_c");
#endif

typedef struct R7uObj_003c143c_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003c143c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c143c_object, f_0) == 0x0, "R7uObj_003c143c_object.f_0");
_Static_assert(offsetof(R7uObj_003c143c_object, f_4) == 0x4, "R7uObj_003c143c_object.f_4");
_Static_assert(offsetof(R7uObj_003c143c_object, f_8) == 0x8, "R7uObj_003c143c_object.f_8");
_Static_assert(offsetof(R7uObj_003c143c_object, f_c) == 0xc, "R7uObj_003c143c_object.f_c");
#endif

typedef struct R7uObj_003c150c_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003c150c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c150c_object, f_0) == 0x0, "R7uObj_003c150c_object.f_0");
_Static_assert(offsetof(R7uObj_003c150c_object, f_4) == 0x4, "R7uObj_003c150c_object.f_4");
_Static_assert(offsetof(R7uObj_003c150c_object, f_8) == 0x8, "R7uObj_003c150c_object.f_8");
_Static_assert(offsetof(R7uObj_003c150c_object, f_c) == 0xc, "R7uObj_003c150c_object.f_c");
#endif

typedef struct R7uObj_003c1698_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_003c1698_value2;

_Static_assert(offsetof(R7uObj_003c1698_value2, f_c) == 0xc, "R7uObj_003c1698_value2.f_c");

typedef struct R7uObj_003c1698_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c1698_object;

_Static_assert(offsetof(R7uObj_003c1698_object, f_0) == 0x0, "R7uObj_003c1698_object.f_0");
_Static_assert(offsetof(R7uObj_003c1698_object, f_4) == 0x4, "R7uObj_003c1698_object.f_4");
_Static_assert(offsetof(R7uObj_003c1698_object, f_8) == 0x8, "R7uObj_003c1698_object.f_8");

typedef struct R7uObj_003c16f4_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_003c16f4_value2;

_Static_assert(offsetof(R7uObj_003c16f4_value2, f_c) == 0xc, "R7uObj_003c16f4_value2.f_c");

typedef struct R7uObj_003c16f4_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c16f4_object;

_Static_assert(offsetof(R7uObj_003c16f4_object, f_0) == 0x0, "R7uObj_003c16f4_object.f_0");
_Static_assert(offsetof(R7uObj_003c16f4_object, f_4) == 0x4, "R7uObj_003c16f4_object.f_4");
_Static_assert(offsetof(R7uObj_003c16f4_object, f_8) == 0x8, "R7uObj_003c16f4_object.f_8");

typedef struct R7uObj_003c1734_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_003c1734_value2;

_Static_assert(offsetof(R7uObj_003c1734_value2, f_c) == 0xc, "R7uObj_003c1734_value2.f_c");

typedef struct R7uObj_003c1734_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c1734_object;

_Static_assert(offsetof(R7uObj_003c1734_object, f_0) == 0x0, "R7uObj_003c1734_object.f_0");
_Static_assert(offsetof(R7uObj_003c1734_object, f_4) == 0x4, "R7uObj_003c1734_object.f_4");
_Static_assert(offsetof(R7uObj_003c1734_object, f_8) == 0x8, "R7uObj_003c1734_object.f_8");

typedef struct R7uObj_003c1774_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_003c1774_value2;

_Static_assert(offsetof(R7uObj_003c1774_value2, f_c) == 0xc, "R7uObj_003c1774_value2.f_c");

typedef struct R7uObj_003c1774_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c1774_object;

_Static_assert(offsetof(R7uObj_003c1774_object, f_0) == 0x0, "R7uObj_003c1774_object.f_0");
_Static_assert(offsetof(R7uObj_003c1774_object, f_4) == 0x4, "R7uObj_003c1774_object.f_4");
_Static_assert(offsetof(R7uObj_003c1774_object, f_8) == 0x8, "R7uObj_003c1774_object.f_8");

typedef struct R7uObj_003c17b4_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_003c17b4_value2;

_Static_assert(offsetof(R7uObj_003c17b4_value2, f_c) == 0xc, "R7uObj_003c17b4_value2.f_c");

typedef struct R7uObj_003c17b4_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c17b4_object;

_Static_assert(offsetof(R7uObj_003c17b4_object, f_0) == 0x0, "R7uObj_003c17b4_object.f_0");
_Static_assert(offsetof(R7uObj_003c17b4_object, f_4) == 0x4, "R7uObj_003c17b4_object.f_4");
_Static_assert(offsetof(R7uObj_003c17b4_object, f_8) == 0x8, "R7uObj_003c17b4_object.f_8");

typedef struct R7uObj_003c17f4_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_003c17f4_value2;

_Static_assert(offsetof(R7uObj_003c17f4_value2, f_c) == 0xc, "R7uObj_003c17f4_value2.f_c");

typedef struct R7uObj_003c17f4_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c17f4_object;

_Static_assert(offsetof(R7uObj_003c17f4_object, f_0) == 0x0, "R7uObj_003c17f4_object.f_0");
_Static_assert(offsetof(R7uObj_003c17f4_object, f_4) == 0x4, "R7uObj_003c17f4_object.f_4");
_Static_assert(offsetof(R7uObj_003c17f4_object, f_8) == 0x8, "R7uObj_003c17f4_object.f_8");

typedef struct R7uObj_003c1834_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_003c1834_value2;

_Static_assert(offsetof(R7uObj_003c1834_value2, f_c) == 0xc, "R7uObj_003c1834_value2.f_c");

typedef struct R7uObj_003c1834_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c1834_object;

_Static_assert(offsetof(R7uObj_003c1834_object, f_0) == 0x0, "R7uObj_003c1834_object.f_0");
_Static_assert(offsetof(R7uObj_003c1834_object, f_4) == 0x4, "R7uObj_003c1834_object.f_4");
_Static_assert(offsetof(R7uObj_003c1834_object, f_8) == 0x8, "R7uObj_003c1834_object.f_8");

typedef struct R7uObj_003c191c_object {
    GT_PTR32(void) f_0;
} R7uObj_003c191c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c191c_object, f_0) == 0x0, "R7uObj_003c191c_object.f_0");
#endif

typedef struct R7uObj_003c192c_object {
    GT_PTR32(void) f_0;
} R7uObj_003c192c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c192c_object, f_0) == 0x0, "R7uObj_003c192c_object.f_0");
#endif

typedef struct R7uObj_003c1a08_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c1a08_object;

_Static_assert(offsetof(R7uObj_003c1a08_object, f_0) == 0x0, "R7uObj_003c1a08_object.f_0");
_Static_assert(offsetof(R7uObj_003c1a08_object, f_4) == 0x4, "R7uObj_003c1a08_object.f_4");
_Static_assert(offsetof(R7uObj_003c1a08_object, f_8) == 0x8, "R7uObj_003c1a08_object.f_8");

typedef struct R7uObj_003c1a5c_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_003c1a5c_value2;

_Static_assert(offsetof(R7uObj_003c1a5c_value2, f_c) == 0xc, "R7uObj_003c1a5c_value2.f_c");

typedef struct R7uObj_003c1a5c_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c1a5c_object;

_Static_assert(offsetof(R7uObj_003c1a5c_object, f_0) == 0x0, "R7uObj_003c1a5c_object.f_0");
_Static_assert(offsetof(R7uObj_003c1a5c_object, f_4) == 0x4, "R7uObj_003c1a5c_object.f_4");
_Static_assert(offsetof(R7uObj_003c1a5c_object, f_8) == 0x8, "R7uObj_003c1a5c_object.f_8");

typedef struct R7uObj_003c1a9c_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003c1a9c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c1a9c_object, f_0) == 0x0, "R7uObj_003c1a9c_object.f_0");
_Static_assert(offsetof(R7uObj_003c1a9c_object, f_4) == 0x4, "R7uObj_003c1a9c_object.f_4");
_Static_assert(offsetof(R7uObj_003c1a9c_object, f_8) == 0x8, "R7uObj_003c1a9c_object.f_8");
_Static_assert(offsetof(R7uObj_003c1a9c_object, f_c) == 0xc, "R7uObj_003c1a9c_object.f_c");
#endif

typedef struct R7uObj_003c1ae0_tmp {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    u8 pad_c[32];
    u32 f_2c;
    u32 f_30;
} R7uObj_003c1ae0_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c1ae0_tmp, f_8) == 0x8, "R7uObj_003c1ae0_tmp.f_8");
_Static_assert(offsetof(R7uObj_003c1ae0_tmp, f_2c) == 0x2c, "R7uObj_003c1ae0_tmp.f_2c");
_Static_assert(offsetof(R7uObj_003c1ae0_tmp, f_30) == 0x30, "R7uObj_003c1ae0_tmp.f_30");
#endif

typedef struct R7uObj_003c1c10_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003c1c10_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c1c10_object, f_0) == 0x0, "R7uObj_003c1c10_object.f_0");
_Static_assert(offsetof(R7uObj_003c1c10_object, f_4) == 0x4, "R7uObj_003c1c10_object.f_4");
_Static_assert(offsetof(R7uObj_003c1c10_object, f_8) == 0x8, "R7uObj_003c1c10_object.f_8");
_Static_assert(offsetof(R7uObj_003c1c10_object, f_c) == 0xc, "R7uObj_003c1c10_object.f_c");
#endif

typedef struct R7uObj_003c1d88_object {
    GT_PTR32(void) f_0;
} R7uObj_003c1d88_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c1d88_object, f_0) == 0x0, "R7uObj_003c1d88_object.f_0");
#endif

typedef struct R7uObj_003c1d98_object {
    GT_PTR32(void) f_0;
} R7uObj_003c1d98_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c1d98_object, f_0) == 0x0, "R7uObj_003c1d98_object.f_0");
#endif

typedef struct R7uObj_003c1e74_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c1e74_object;

_Static_assert(offsetof(R7uObj_003c1e74_object, f_0) == 0x0, "R7uObj_003c1e74_object.f_0");
_Static_assert(offsetof(R7uObj_003c1e74_object, f_4) == 0x4, "R7uObj_003c1e74_object.f_4");
_Static_assert(offsetof(R7uObj_003c1e74_object, f_8) == 0x8, "R7uObj_003c1e74_object.f_8");

typedef struct R7uObj_003c1ec8_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_003c1ec8_value2;

_Static_assert(offsetof(R7uObj_003c1ec8_value2, f_c) == 0xc, "R7uObj_003c1ec8_value2.f_c");

typedef struct R7uObj_003c1ec8_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c1ec8_object;

_Static_assert(offsetof(R7uObj_003c1ec8_object, f_0) == 0x0, "R7uObj_003c1ec8_object.f_0");
_Static_assert(offsetof(R7uObj_003c1ec8_object, f_4) == 0x4, "R7uObj_003c1ec8_object.f_4");
_Static_assert(offsetof(R7uObj_003c1ec8_object, f_8) == 0x8, "R7uObj_003c1ec8_object.f_8");

typedef struct R7uObj_003c1f08_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003c1f08_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c1f08_object, f_0) == 0x0, "R7uObj_003c1f08_object.f_0");
_Static_assert(offsetof(R7uObj_003c1f08_object, f_4) == 0x4, "R7uObj_003c1f08_object.f_4");
_Static_assert(offsetof(R7uObj_003c1f08_object, f_8) == 0x8, "R7uObj_003c1f08_object.f_8");
_Static_assert(offsetof(R7uObj_003c1f08_object, f_c) == 0xc, "R7uObj_003c1f08_object.f_c");
#endif

typedef struct R7uObj_003c1f4c_tmp {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    u8 pad_c[32];
    u32 f_2c;
    u32 f_30;
} R7uObj_003c1f4c_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c1f4c_tmp, f_8) == 0x8, "R7uObj_003c1f4c_tmp.f_8");
_Static_assert(offsetof(R7uObj_003c1f4c_tmp, f_2c) == 0x2c, "R7uObj_003c1f4c_tmp.f_2c");
_Static_assert(offsetof(R7uObj_003c1f4c_tmp, f_30) == 0x30, "R7uObj_003c1f4c_tmp.f_30");
#endif

typedef struct R7uObj_003c1ff8_object {
    GT_PTR32(void) f_0;
} R7uObj_003c1ff8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c1ff8_object, f_0) == 0x0, "R7uObj_003c1ff8_object.f_0");
#endif

typedef struct R7uObj_003c2008_object {
    GT_PTR32(void) f_0;
} R7uObj_003c2008_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c2008_object, f_0) == 0x0, "R7uObj_003c2008_object.f_0");
#endif

typedef struct R7uObj_003c20e4_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c20e4_object;

_Static_assert(offsetof(R7uObj_003c20e4_object, f_0) == 0x0, "R7uObj_003c20e4_object.f_0");
_Static_assert(offsetof(R7uObj_003c20e4_object, f_4) == 0x4, "R7uObj_003c20e4_object.f_4");
_Static_assert(offsetof(R7uObj_003c20e4_object, f_8) == 0x8, "R7uObj_003c20e4_object.f_8");

typedef struct R7uObj_003c2138_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_003c2138_value2;

_Static_assert(offsetof(R7uObj_003c2138_value2, f_c) == 0xc, "R7uObj_003c2138_value2.f_c");

typedef struct R7uObj_003c2138_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c2138_object;

_Static_assert(offsetof(R7uObj_003c2138_object, f_0) == 0x0, "R7uObj_003c2138_object.f_0");
_Static_assert(offsetof(R7uObj_003c2138_object, f_4) == 0x4, "R7uObj_003c2138_object.f_4");
_Static_assert(offsetof(R7uObj_003c2138_object, f_8) == 0x8, "R7uObj_003c2138_object.f_8");

typedef struct R7uObj_003c2178_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003c2178_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c2178_object, f_0) == 0x0, "R7uObj_003c2178_object.f_0");
_Static_assert(offsetof(R7uObj_003c2178_object, f_4) == 0x4, "R7uObj_003c2178_object.f_4");
_Static_assert(offsetof(R7uObj_003c2178_object, f_8) == 0x8, "R7uObj_003c2178_object.f_8");
_Static_assert(offsetof(R7uObj_003c2178_object, f_c) == 0xc, "R7uObj_003c2178_object.f_c");
#endif

typedef struct R7uObj_003c21bc_tmp {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    u8 pad_c[32];
    u32 f_2c;
    u32 f_30;
} R7uObj_003c21bc_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c21bc_tmp, f_8) == 0x8, "R7uObj_003c21bc_tmp.f_8");
_Static_assert(offsetof(R7uObj_003c21bc_tmp, f_2c) == 0x2c, "R7uObj_003c21bc_tmp.f_2c");
_Static_assert(offsetof(R7uObj_003c21bc_tmp, f_30) == 0x30, "R7uObj_003c21bc_tmp.f_30");
#endif

typedef struct R7uObj_003c2550_tmp {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    u8 pad_c[32];
    u32 f_2c;
    u32 f_30;
} R7uObj_003c2550_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c2550_tmp, f_8) == 0x8, "R7uObj_003c2550_tmp.f_8");
_Static_assert(offsetof(R7uObj_003c2550_tmp, f_2c) == 0x2c, "R7uObj_003c2550_tmp.f_2c");
_Static_assert(offsetof(R7uObj_003c2550_tmp, f_30) == 0x30, "R7uObj_003c2550_tmp.f_30");
#endif

typedef struct R7uObj_003c3724_object {
    GT_PTR32(void) f_0;
} R7uObj_003c3724_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c3724_object, f_0) == 0x0, "R7uObj_003c3724_object.f_0");
#endif

typedef struct R7uObj_003c3734_object {
    GT_PTR32(void) f_0;
} R7uObj_003c3734_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c3734_object, f_0) == 0x0, "R7uObj_003c3734_object.f_0");
#endif

typedef struct R7uObj_003c5ed8_object {
    GT_PTR32(void) f_0;
} R7uObj_003c5ed8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c5ed8_object, f_0) == 0x0, "R7uObj_003c5ed8_object.f_0");
#endif

typedef struct R7uObj_003c5ee8_object {
    GT_PTR32(void) f_0;
} R7uObj_003c5ee8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c5ee8_object, f_0) == 0x0, "R7uObj_003c5ee8_object.f_0");
#endif

typedef struct R7uObj_003c5ef8_object {
    GT_PTR32(void) f_0;
} R7uObj_003c5ef8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c5ef8_object, f_0) == 0x0, "R7uObj_003c5ef8_object.f_0");
#endif

typedef struct R7uObj_003c5f08_object {
    GT_PTR32(void) f_0;
} R7uObj_003c5f08_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c5f08_object, f_0) == 0x0, "R7uObj_003c5f08_object.f_0");
#endif

typedef struct R7uObj_003c6018_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c6018_object;

_Static_assert(offsetof(R7uObj_003c6018_object, f_0) == 0x0, "R7uObj_003c6018_object.f_0");
_Static_assert(offsetof(R7uObj_003c6018_object, f_4) == 0x4, "R7uObj_003c6018_object.f_4");
_Static_assert(offsetof(R7uObj_003c6018_object, f_8) == 0x8, "R7uObj_003c6018_object.f_8");

typedef struct R7uObj_003c6178_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c6178_object;

_Static_assert(offsetof(R7uObj_003c6178_object, f_0) == 0x0, "R7uObj_003c6178_object.f_0");
_Static_assert(offsetof(R7uObj_003c6178_object, f_4) == 0x4, "R7uObj_003c6178_object.f_4");
_Static_assert(offsetof(R7uObj_003c6178_object, f_8) == 0x8, "R7uObj_003c6178_object.f_8");

typedef struct R7uObj_003c62d8_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c62d8_object;

_Static_assert(offsetof(R7uObj_003c62d8_object, f_0) == 0x0, "R7uObj_003c62d8_object.f_0");
_Static_assert(offsetof(R7uObj_003c62d8_object, f_4) == 0x4, "R7uObj_003c62d8_object.f_4");
_Static_assert(offsetof(R7uObj_003c62d8_object, f_8) == 0x8, "R7uObj_003c62d8_object.f_8");

typedef struct R7uObj_003c6438_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c6438_object;

_Static_assert(offsetof(R7uObj_003c6438_object, f_0) == 0x0, "R7uObj_003c6438_object.f_0");
_Static_assert(offsetof(R7uObj_003c6438_object, f_4) == 0x4, "R7uObj_003c6438_object.f_4");
_Static_assert(offsetof(R7uObj_003c6438_object, f_8) == 0x8, "R7uObj_003c6438_object.f_8");

typedef struct R7uObj_003c6598_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c6598_object;

_Static_assert(offsetof(R7uObj_003c6598_object, f_0) == 0x0, "R7uObj_003c6598_object.f_0");
_Static_assert(offsetof(R7uObj_003c6598_object, f_4) == 0x4, "R7uObj_003c6598_object.f_4");
_Static_assert(offsetof(R7uObj_003c6598_object, f_8) == 0x8, "R7uObj_003c6598_object.f_8");

typedef struct R7uObj_003c66f8_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c66f8_object;

_Static_assert(offsetof(R7uObj_003c66f8_object, f_0) == 0x0, "R7uObj_003c66f8_object.f_0");
_Static_assert(offsetof(R7uObj_003c66f8_object, f_4) == 0x4, "R7uObj_003c66f8_object.f_4");
_Static_assert(offsetof(R7uObj_003c66f8_object, f_8) == 0x8, "R7uObj_003c66f8_object.f_8");

typedef struct R7uObj_003c6858_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c6858_object;

_Static_assert(offsetof(R7uObj_003c6858_object, f_0) == 0x0, "R7uObj_003c6858_object.f_0");
_Static_assert(offsetof(R7uObj_003c6858_object, f_4) == 0x4, "R7uObj_003c6858_object.f_4");
_Static_assert(offsetof(R7uObj_003c6858_object, f_8) == 0x8, "R7uObj_003c6858_object.f_8");

typedef struct R7uObj_003c69b8_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c69b8_object;

_Static_assert(offsetof(R7uObj_003c69b8_object, f_0) == 0x0, "R7uObj_003c69b8_object.f_0");
_Static_assert(offsetof(R7uObj_003c69b8_object, f_4) == 0x4, "R7uObj_003c69b8_object.f_4");
_Static_assert(offsetof(R7uObj_003c69b8_object, f_8) == 0x8, "R7uObj_003c69b8_object.f_8");

typedef struct R7uObj_003c6b18_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c6b18_object;

_Static_assert(offsetof(R7uObj_003c6b18_object, f_0) == 0x0, "R7uObj_003c6b18_object.f_0");
_Static_assert(offsetof(R7uObj_003c6b18_object, f_4) == 0x4, "R7uObj_003c6b18_object.f_4");
_Static_assert(offsetof(R7uObj_003c6b18_object, f_8) == 0x8, "R7uObj_003c6b18_object.f_8");

typedef struct R7uObj_003c6c78_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c6c78_object;

_Static_assert(offsetof(R7uObj_003c6c78_object, f_0) == 0x0, "R7uObj_003c6c78_object.f_0");
_Static_assert(offsetof(R7uObj_003c6c78_object, f_4) == 0x4, "R7uObj_003c6c78_object.f_4");
_Static_assert(offsetof(R7uObj_003c6c78_object, f_8) == 0x8, "R7uObj_003c6c78_object.f_8");

typedef struct R7uObj_003c6dd8_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c6dd8_object;

_Static_assert(offsetof(R7uObj_003c6dd8_object, f_0) == 0x0, "R7uObj_003c6dd8_object.f_0");
_Static_assert(offsetof(R7uObj_003c6dd8_object, f_4) == 0x4, "R7uObj_003c6dd8_object.f_4");
_Static_assert(offsetof(R7uObj_003c6dd8_object, f_8) == 0x8, "R7uObj_003c6dd8_object.f_8");

typedef struct R7uObj_003c6f38_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c6f38_object;

_Static_assert(offsetof(R7uObj_003c6f38_object, f_0) == 0x0, "R7uObj_003c6f38_object.f_0");
_Static_assert(offsetof(R7uObj_003c6f38_object, f_4) == 0x4, "R7uObj_003c6f38_object.f_4");
_Static_assert(offsetof(R7uObj_003c6f38_object, f_8) == 0x8, "R7uObj_003c6f38_object.f_8");

typedef struct R7uObj_003c7098_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c7098_object;

_Static_assert(offsetof(R7uObj_003c7098_object, f_0) == 0x0, "R7uObj_003c7098_object.f_0");
_Static_assert(offsetof(R7uObj_003c7098_object, f_4) == 0x4, "R7uObj_003c7098_object.f_4");
_Static_assert(offsetof(R7uObj_003c7098_object, f_8) == 0x8, "R7uObj_003c7098_object.f_8");

typedef struct R7uObj_003c71f8_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c71f8_object;

_Static_assert(offsetof(R7uObj_003c71f8_object, f_0) == 0x0, "R7uObj_003c71f8_object.f_0");
_Static_assert(offsetof(R7uObj_003c71f8_object, f_4) == 0x4, "R7uObj_003c71f8_object.f_4");
_Static_assert(offsetof(R7uObj_003c71f8_object, f_8) == 0x8, "R7uObj_003c71f8_object.f_8");

typedef struct R7uObj_003c7358_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c7358_object;

_Static_assert(offsetof(R7uObj_003c7358_object, f_0) == 0x0, "R7uObj_003c7358_object.f_0");
_Static_assert(offsetof(R7uObj_003c7358_object, f_4) == 0x4, "R7uObj_003c7358_object.f_4");
_Static_assert(offsetof(R7uObj_003c7358_object, f_8) == 0x8, "R7uObj_003c7358_object.f_8");

typedef struct R7uObj_003c73b8_object {
    GT_PTR32(void) f_0;
} R7uObj_003c73b8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c73b8_object, f_0) == 0x0, "R7uObj_003c73b8_object.f_0");
#endif

typedef struct R7uObj_003c73c8_object {
    GT_PTR32(void) f_0;
} R7uObj_003c73c8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c73c8_object, f_0) == 0x0, "R7uObj_003c73c8_object.f_0");
#endif

typedef struct R7uObj_003c73d8_object {
    GT_PTR32(void) f_0;
} R7uObj_003c73d8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c73d8_object, f_0) == 0x0, "R7uObj_003c73d8_object.f_0");
#endif

typedef struct R7uObj_003c73e8_object {
    GT_PTR32(void) f_0;
} R7uObj_003c73e8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c73e8_object, f_0) == 0x0, "R7uObj_003c73e8_object.f_0");
#endif

typedef struct R7uObj_003c73f8_object {
    GT_PTR32(void) f_0;
} R7uObj_003c73f8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c73f8_object, f_0) == 0x0, "R7uObj_003c73f8_object.f_0");
#endif

typedef struct R7uObj_003c7408_object {
    GT_PTR32(void) f_0;
} R7uObj_003c7408_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c7408_object, f_0) == 0x0, "R7uObj_003c7408_object.f_0");
#endif

typedef struct R7uObj_003c7418_object {
    GT_PTR32(void) f_0;
} R7uObj_003c7418_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c7418_object, f_0) == 0x0, "R7uObj_003c7418_object.f_0");
#endif

typedef struct R7uObj_003c7428_object {
    GT_PTR32(void) f_0;
} R7uObj_003c7428_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c7428_object, f_0) == 0x0, "R7uObj_003c7428_object.f_0");
#endif

typedef struct R7uObj_003c7438_object {
    GT_PTR32(void) f_0;
} R7uObj_003c7438_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c7438_object, f_0) == 0x0, "R7uObj_003c7438_object.f_0");
#endif

typedef struct R7uObj_003c7448_object {
    GT_PTR32(void) f_0;
} R7uObj_003c7448_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c7448_object, f_0) == 0x0, "R7uObj_003c7448_object.f_0");
#endif

typedef struct R7uObj_003c7458_object {
    GT_PTR32(void) f_0;
} R7uObj_003c7458_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c7458_object, f_0) == 0x0, "R7uObj_003c7458_object.f_0");
#endif

typedef struct R7uObj_003c7468_object {
    GT_PTR32(void) f_0;
} R7uObj_003c7468_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c7468_object, f_0) == 0x0, "R7uObj_003c7468_object.f_0");
#endif

typedef struct R7uObj_003c7478_object {
    GT_PTR32(void) f_0;
} R7uObj_003c7478_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c7478_object, f_0) == 0x0, "R7uObj_003c7478_object.f_0");
#endif

typedef struct R7uObj_003c7488_object {
    GT_PTR32(void) f_0;
} R7uObj_003c7488_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c7488_object, f_0) == 0x0, "R7uObj_003c7488_object.f_0");
#endif

typedef struct R7uObj_003c7498_object {
    GT_PTR32(void) f_0;
} R7uObj_003c7498_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c7498_object, f_0) == 0x0, "R7uObj_003c7498_object.f_0");
#endif

typedef struct R7uObj_003c74a8_object {
    GT_PTR32(void) f_0;
} R7uObj_003c74a8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c74a8_object, f_0) == 0x0, "R7uObj_003c74a8_object.f_0");
#endif

typedef struct R7uObj_003c74b8_object {
    GT_PTR32(void) f_0;
} R7uObj_003c74b8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c74b8_object, f_0) == 0x0, "R7uObj_003c74b8_object.f_0");
#endif

typedef struct R7uObj_003c74c8_object {
    GT_PTR32(void) f_0;
} R7uObj_003c74c8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c74c8_object, f_0) == 0x0, "R7uObj_003c74c8_object.f_0");
#endif

typedef struct R7uObj_003c74d8_object {
    GT_PTR32(void) f_0;
} R7uObj_003c74d8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c74d8_object, f_0) == 0x0, "R7uObj_003c74d8_object.f_0");
#endif

typedef struct R7uObj_003c74e8_object {
    GT_PTR32(void) f_0;
} R7uObj_003c74e8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c74e8_object, f_0) == 0x0, "R7uObj_003c74e8_object.f_0");
#endif

typedef struct R7uObj_003c74f8_object {
    GT_PTR32(void) f_0;
} R7uObj_003c74f8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c74f8_object, f_0) == 0x0, "R7uObj_003c74f8_object.f_0");
#endif

typedef struct R7uObj_003c7508_object {
    GT_PTR32(void) f_0;
} R7uObj_003c7508_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c7508_object, f_0) == 0x0, "R7uObj_003c7508_object.f_0");
#endif

typedef struct R7uObj_003c7518_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003c7518_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c7518_object, f_0) == 0x0, "R7uObj_003c7518_object.f_0");
_Static_assert(offsetof(R7uObj_003c7518_object, f_4) == 0x4, "R7uObj_003c7518_object.f_4");
_Static_assert(offsetof(R7uObj_003c7518_object, f_8) == 0x8, "R7uObj_003c7518_object.f_8");
_Static_assert(offsetof(R7uObj_003c7518_object, f_c) == 0xc, "R7uObj_003c7518_object.f_c");
#endif

typedef struct R7uObj_003c75e8_object {
    GT_PTR32(void) f_0;
} R7uObj_003c75e8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c75e8_object, f_0) == 0x0, "R7uObj_003c75e8_object.f_0");
#endif

typedef struct R7uObj_003c75f8_object {
    GT_PTR32(void) f_0;
} R7uObj_003c75f8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c75f8_object, f_0) == 0x0, "R7uObj_003c75f8_object.f_0");
#endif

typedef struct R7uObj_003c7608_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003c7608_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c7608_object, f_0) == 0x0, "R7uObj_003c7608_object.f_0");
_Static_assert(offsetof(R7uObj_003c7608_object, f_4) == 0x4, "R7uObj_003c7608_object.f_4");
_Static_assert(offsetof(R7uObj_003c7608_object, f_8) == 0x8, "R7uObj_003c7608_object.f_8");
_Static_assert(offsetof(R7uObj_003c7608_object, f_c) == 0xc, "R7uObj_003c7608_object.f_c");
#endif

typedef struct R7uObj_003c76d8_object {
    GT_PTR32(void) f_0;
} R7uObj_003c76d8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c76d8_object, f_0) == 0x0, "R7uObj_003c76d8_object.f_0");
#endif

typedef struct R7uObj_003c76e8_object {
    GT_PTR32(void) f_0;
} R7uObj_003c76e8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c76e8_object, f_0) == 0x0, "R7uObj_003c76e8_object.f_0");
#endif

typedef struct R7uObj_003c76f8_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003c76f8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c76f8_object, f_0) == 0x0, "R7uObj_003c76f8_object.f_0");
_Static_assert(offsetof(R7uObj_003c76f8_object, f_4) == 0x4, "R7uObj_003c76f8_object.f_4");
_Static_assert(offsetof(R7uObj_003c76f8_object, f_8) == 0x8, "R7uObj_003c76f8_object.f_8");
_Static_assert(offsetof(R7uObj_003c76f8_object, f_c) == 0xc, "R7uObj_003c76f8_object.f_c");
#endif

typedef struct R7uObj_003c77c8_object {
    GT_PTR32(void) f_0;
} R7uObj_003c77c8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c77c8_object, f_0) == 0x0, "R7uObj_003c77c8_object.f_0");
#endif

typedef struct R7uObj_003c77d8_object {
    GT_PTR32(void) f_0;
} R7uObj_003c77d8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c77d8_object, f_0) == 0x0, "R7uObj_003c77d8_object.f_0");
#endif

typedef struct R7uObj_003c77e8_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003c77e8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c77e8_object, f_0) == 0x0, "R7uObj_003c77e8_object.f_0");
_Static_assert(offsetof(R7uObj_003c77e8_object, f_4) == 0x4, "R7uObj_003c77e8_object.f_4");
_Static_assert(offsetof(R7uObj_003c77e8_object, f_8) == 0x8, "R7uObj_003c77e8_object.f_8");
_Static_assert(offsetof(R7uObj_003c77e8_object, f_c) == 0xc, "R7uObj_003c77e8_object.f_c");
#endif

typedef struct R7uObj_003c78b8_object {
    GT_PTR32(void) f_0;
} R7uObj_003c78b8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c78b8_object, f_0) == 0x0, "R7uObj_003c78b8_object.f_0");
#endif

typedef struct R7uObj_003c78c8_object {
    GT_PTR32(void) f_0;
} R7uObj_003c78c8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c78c8_object, f_0) == 0x0, "R7uObj_003c78c8_object.f_0");
#endif

typedef struct R7uObj_003c78d8_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003c78d8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c78d8_object, f_0) == 0x0, "R7uObj_003c78d8_object.f_0");
_Static_assert(offsetof(R7uObj_003c78d8_object, f_4) == 0x4, "R7uObj_003c78d8_object.f_4");
_Static_assert(offsetof(R7uObj_003c78d8_object, f_8) == 0x8, "R7uObj_003c78d8_object.f_8");
_Static_assert(offsetof(R7uObj_003c78d8_object, f_c) == 0xc, "R7uObj_003c78d8_object.f_c");
#endif

typedef struct R7uObj_003c79a8_object {
    GT_PTR32(void) f_0;
} R7uObj_003c79a8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c79a8_object, f_0) == 0x0, "R7uObj_003c79a8_object.f_0");
#endif

typedef struct R7uObj_003c79b8_object {
    GT_PTR32(void) f_0;
} R7uObj_003c79b8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c79b8_object, f_0) == 0x0, "R7uObj_003c79b8_object.f_0");
#endif

typedef struct R7uObj_003c79c8_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003c79c8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c79c8_object, f_0) == 0x0, "R7uObj_003c79c8_object.f_0");
_Static_assert(offsetof(R7uObj_003c79c8_object, f_4) == 0x4, "R7uObj_003c79c8_object.f_4");
_Static_assert(offsetof(R7uObj_003c79c8_object, f_8) == 0x8, "R7uObj_003c79c8_object.f_8");
_Static_assert(offsetof(R7uObj_003c79c8_object, f_c) == 0xc, "R7uObj_003c79c8_object.f_c");
#endif

typedef struct R7uObj_003c7a98_object {
    GT_PTR32(void) f_0;
} R7uObj_003c7a98_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c7a98_object, f_0) == 0x0, "R7uObj_003c7a98_object.f_0");
#endif

typedef struct R7uObj_003c7aa8_object {
    GT_PTR32(void) f_0;
} R7uObj_003c7aa8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c7aa8_object, f_0) == 0x0, "R7uObj_003c7aa8_object.f_0");
#endif

typedef struct R7uObj_003c7ab8_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003c7ab8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c7ab8_object, f_0) == 0x0, "R7uObj_003c7ab8_object.f_0");
_Static_assert(offsetof(R7uObj_003c7ab8_object, f_4) == 0x4, "R7uObj_003c7ab8_object.f_4");
_Static_assert(offsetof(R7uObj_003c7ab8_object, f_8) == 0x8, "R7uObj_003c7ab8_object.f_8");
_Static_assert(offsetof(R7uObj_003c7ab8_object, f_c) == 0xc, "R7uObj_003c7ab8_object.f_c");
#endif

typedef struct R7uObj_003c7b88_object {
    GT_PTR32(void) f_0;
} R7uObj_003c7b88_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c7b88_object, f_0) == 0x0, "R7uObj_003c7b88_object.f_0");
#endif

typedef struct R7uObj_003c7b98_object {
    GT_PTR32(void) f_0;
} R7uObj_003c7b98_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c7b98_object, f_0) == 0x0, "R7uObj_003c7b98_object.f_0");
#endif

typedef struct R7uObj_003c7ba8_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003c7ba8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c7ba8_object, f_0) == 0x0, "R7uObj_003c7ba8_object.f_0");
_Static_assert(offsetof(R7uObj_003c7ba8_object, f_4) == 0x4, "R7uObj_003c7ba8_object.f_4");
_Static_assert(offsetof(R7uObj_003c7ba8_object, f_8) == 0x8, "R7uObj_003c7ba8_object.f_8");
_Static_assert(offsetof(R7uObj_003c7ba8_object, f_c) == 0xc, "R7uObj_003c7ba8_object.f_c");
#endif

typedef struct R7uObj_003c7c78_object {
    GT_PTR32(void) f_0;
} R7uObj_003c7c78_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c7c78_object, f_0) == 0x0, "R7uObj_003c7c78_object.f_0");
#endif

typedef struct R7uObj_003c7c88_object {
    GT_PTR32(void) f_0;
} R7uObj_003c7c88_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c7c88_object, f_0) == 0x0, "R7uObj_003c7c88_object.f_0");
#endif

typedef struct R7uObj_003c7c98_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003c7c98_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c7c98_object, f_0) == 0x0, "R7uObj_003c7c98_object.f_0");
_Static_assert(offsetof(R7uObj_003c7c98_object, f_4) == 0x4, "R7uObj_003c7c98_object.f_4");
_Static_assert(offsetof(R7uObj_003c7c98_object, f_8) == 0x8, "R7uObj_003c7c98_object.f_8");
_Static_assert(offsetof(R7uObj_003c7c98_object, f_c) == 0xc, "R7uObj_003c7c98_object.f_c");
#endif

typedef struct R7uObj_003c7ee8_object {
    GT_PTR32(void) f_0;
} R7uObj_003c7ee8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c7ee8_object, f_0) == 0x0, "R7uObj_003c7ee8_object.f_0");
#endif

typedef struct R7uObj_003c7ef8_object {
    GT_PTR32(void) f_0;
} R7uObj_003c7ef8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c7ef8_object, f_0) == 0x0, "R7uObj_003c7ef8_object.f_0");
#endif

typedef struct R7uObj_003c7f08_object {
    GT_PTR32(void) f_0;
} R7uObj_003c7f08_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c7f08_object, f_0) == 0x0, "R7uObj_003c7f08_object.f_0");
#endif

typedef struct R7uObj_003c7f18_object {
    GT_PTR32(void) f_0;
} R7uObj_003c7f18_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c7f18_object, f_0) == 0x0, "R7uObj_003c7f18_object.f_0");
#endif

typedef struct R7uObj_003c7f28_object {
    GT_PTR32(void) f_0;
} R7uObj_003c7f28_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c7f28_object, f_0) == 0x0, "R7uObj_003c7f28_object.f_0");
#endif

typedef struct R7uObj_003c7f38_object {
    GT_PTR32(void) f_0;
} R7uObj_003c7f38_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c7f38_object, f_0) == 0x0, "R7uObj_003c7f38_object.f_0");
#endif

typedef struct R7uObj_003c7f48_object {
    GT_PTR32(void) f_0;
} R7uObj_003c7f48_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c7f48_object, f_0) == 0x0, "R7uObj_003c7f48_object.f_0");
#endif

typedef struct R7uObj_003c7f58_object {
    GT_PTR32(void) f_0;
} R7uObj_003c7f58_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c7f58_object, f_0) == 0x0, "R7uObj_003c7f58_object.f_0");
#endif

typedef struct R7uObj_003c7f68_object {
    GT_PTR32(void) f_0;
} R7uObj_003c7f68_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c7f68_object, f_0) == 0x0, "R7uObj_003c7f68_object.f_0");
#endif

typedef struct R7uObj_003c7f78_object {
    GT_PTR32(void) f_0;
} R7uObj_003c7f78_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c7f78_object, f_0) == 0x0, "R7uObj_003c7f78_object.f_0");
#endif

typedef struct R7uObj_003c7f88_object {
    GT_PTR32(void) f_0;
} R7uObj_003c7f88_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c7f88_object, f_0) == 0x0, "R7uObj_003c7f88_object.f_0");
#endif

typedef struct R7uObj_003c7f98_object {
    GT_PTR32(void) f_0;
} R7uObj_003c7f98_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c7f98_object, f_0) == 0x0, "R7uObj_003c7f98_object.f_0");
#endif

typedef struct R7uObj_003c7fa8_object {
    GT_PTR32(void) f_0;
} R7uObj_003c7fa8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c7fa8_object, f_0) == 0x0, "R7uObj_003c7fa8_object.f_0");
#endif

typedef struct R7uObj_003c7fb8_object {
    GT_PTR32(void) f_0;
} R7uObj_003c7fb8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c7fb8_object, f_0) == 0x0, "R7uObj_003c7fb8_object.f_0");
#endif

typedef struct R7uObj_003c7fc8_object {
    GT_PTR32(void) f_0;
} R7uObj_003c7fc8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c7fc8_object, f_0) == 0x0, "R7uObj_003c7fc8_object.f_0");
#endif

typedef struct R7uObj_003c7fd8_object {
    GT_PTR32(void) f_0;
} R7uObj_003c7fd8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c7fd8_object, f_0) == 0x0, "R7uObj_003c7fd8_object.f_0");
#endif

typedef struct R7uObj_003c7fe8_object {
    GT_PTR32(void) f_0;
} R7uObj_003c7fe8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c7fe8_object, f_0) == 0x0, "R7uObj_003c7fe8_object.f_0");
#endif

typedef struct R7uObj_003c7ff8_object {
    GT_PTR32(void) f_0;
} R7uObj_003c7ff8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c7ff8_object, f_0) == 0x0, "R7uObj_003c7ff8_object.f_0");
#endif

typedef struct R7uObj_003c8008_object {
    GT_PTR32(void) f_0;
} R7uObj_003c8008_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c8008_object, f_0) == 0x0, "R7uObj_003c8008_object.f_0");
#endif

typedef struct R7uObj_003c8018_object {
    GT_PTR32(void) f_0;
} R7uObj_003c8018_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c8018_object, f_0) == 0x0, "R7uObj_003c8018_object.f_0");
#endif

typedef struct R7uObj_003c8028_object {
    GT_PTR32(void) f_0;
} R7uObj_003c8028_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c8028_object, f_0) == 0x0, "R7uObj_003c8028_object.f_0");
#endif

typedef struct R7uObj_003c8038_object {
    GT_PTR32(void) f_0;
} R7uObj_003c8038_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c8038_object, f_0) == 0x0, "R7uObj_003c8038_object.f_0");
#endif

typedef struct R7uObj_003c8048_object {
    GT_PTR32(void) f_0;
} R7uObj_003c8048_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c8048_object, f_0) == 0x0, "R7uObj_003c8048_object.f_0");
#endif

typedef struct R7uObj_003c8058_object {
    GT_PTR32(void) f_0;
} R7uObj_003c8058_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c8058_object, f_0) == 0x0, "R7uObj_003c8058_object.f_0");
#endif

typedef struct R7uObj_003c8068_object {
    GT_PTR32(void) f_0;
} R7uObj_003c8068_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c8068_object, f_0) == 0x0, "R7uObj_003c8068_object.f_0");
#endif

typedef struct R7uObj_003c8078_object {
    GT_PTR32(void) f_0;
} R7uObj_003c8078_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c8078_object, f_0) == 0x0, "R7uObj_003c8078_object.f_0");
#endif

typedef struct R7uObj_003c8088_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003c8088_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c8088_object, f_0) == 0x0, "R7uObj_003c8088_object.f_0");
_Static_assert(offsetof(R7uObj_003c8088_object, f_4) == 0x4, "R7uObj_003c8088_object.f_4");
_Static_assert(offsetof(R7uObj_003c8088_object, f_8) == 0x8, "R7uObj_003c8088_object.f_8");
_Static_assert(offsetof(R7uObj_003c8088_object, f_c) == 0xc, "R7uObj_003c8088_object.f_c");
#endif

typedef struct R7uObj_003c8158_object {
    GT_PTR32(void) f_0;
} R7uObj_003c8158_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c8158_object, f_0) == 0x0, "R7uObj_003c8158_object.f_0");
#endif

typedef struct R7uObj_003c8168_object {
    GT_PTR32(void) f_0;
} R7uObj_003c8168_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c8168_object, f_0) == 0x0, "R7uObj_003c8168_object.f_0");
#endif

typedef struct R7uObj_003c8178_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003c8178_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c8178_object, f_0) == 0x0, "R7uObj_003c8178_object.f_0");
_Static_assert(offsetof(R7uObj_003c8178_object, f_4) == 0x4, "R7uObj_003c8178_object.f_4");
_Static_assert(offsetof(R7uObj_003c8178_object, f_8) == 0x8, "R7uObj_003c8178_object.f_8");
_Static_assert(offsetof(R7uObj_003c8178_object, f_c) == 0xc, "R7uObj_003c8178_object.f_c");
#endif

typedef struct R7uObj_003c8248_object {
    GT_PTR32(void) f_0;
} R7uObj_003c8248_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c8248_object, f_0) == 0x0, "R7uObj_003c8248_object.f_0");
#endif

typedef struct R7uObj_003c8258_object {
    GT_PTR32(void) f_0;
} R7uObj_003c8258_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c8258_object, f_0) == 0x0, "R7uObj_003c8258_object.f_0");
#endif

typedef struct R7uObj_003c8268_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003c8268_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c8268_object, f_0) == 0x0, "R7uObj_003c8268_object.f_0");
_Static_assert(offsetof(R7uObj_003c8268_object, f_4) == 0x4, "R7uObj_003c8268_object.f_4");
_Static_assert(offsetof(R7uObj_003c8268_object, f_8) == 0x8, "R7uObj_003c8268_object.f_8");
_Static_assert(offsetof(R7uObj_003c8268_object, f_c) == 0xc, "R7uObj_003c8268_object.f_c");
#endif

typedef struct R7uObj_003c8338_object {
    GT_PTR32(void) f_0;
} R7uObj_003c8338_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c8338_object, f_0) == 0x0, "R7uObj_003c8338_object.f_0");
#endif

typedef struct R7uObj_003c8348_object {
    GT_PTR32(void) f_0;
} R7uObj_003c8348_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c8348_object, f_0) == 0x0, "R7uObj_003c8348_object.f_0");
#endif

typedef struct R7uObj_003c8358_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003c8358_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c8358_object, f_0) == 0x0, "R7uObj_003c8358_object.f_0");
_Static_assert(offsetof(R7uObj_003c8358_object, f_4) == 0x4, "R7uObj_003c8358_object.f_4");
_Static_assert(offsetof(R7uObj_003c8358_object, f_8) == 0x8, "R7uObj_003c8358_object.f_8");
_Static_assert(offsetof(R7uObj_003c8358_object, f_c) == 0xc, "R7uObj_003c8358_object.f_c");
#endif

typedef struct R7uObj_003c8428_object {
    GT_PTR32(void) f_0;
} R7uObj_003c8428_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c8428_object, f_0) == 0x0, "R7uObj_003c8428_object.f_0");
#endif

typedef struct R7uObj_003c8438_object {
    GT_PTR32(void) f_0;
} R7uObj_003c8438_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c8438_object, f_0) == 0x0, "R7uObj_003c8438_object.f_0");
#endif

typedef struct R7uObj_003c8448_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003c8448_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c8448_object, f_0) == 0x0, "R7uObj_003c8448_object.f_0");
_Static_assert(offsetof(R7uObj_003c8448_object, f_4) == 0x4, "R7uObj_003c8448_object.f_4");
_Static_assert(offsetof(R7uObj_003c8448_object, f_8) == 0x8, "R7uObj_003c8448_object.f_8");
_Static_assert(offsetof(R7uObj_003c8448_object, f_c) == 0xc, "R7uObj_003c8448_object.f_c");
#endif

typedef struct R7uObj_003c8518_object {
    GT_PTR32(void) f_0;
} R7uObj_003c8518_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c8518_object, f_0) == 0x0, "R7uObj_003c8518_object.f_0");
#endif

typedef struct R7uObj_003c8528_object {
    GT_PTR32(void) f_0;
} R7uObj_003c8528_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c8528_object, f_0) == 0x0, "R7uObj_003c8528_object.f_0");
#endif

typedef struct R7uObj_003c8538_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003c8538_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c8538_object, f_0) == 0x0, "R7uObj_003c8538_object.f_0");
_Static_assert(offsetof(R7uObj_003c8538_object, f_4) == 0x4, "R7uObj_003c8538_object.f_4");
_Static_assert(offsetof(R7uObj_003c8538_object, f_8) == 0x8, "R7uObj_003c8538_object.f_8");
_Static_assert(offsetof(R7uObj_003c8538_object, f_c) == 0xc, "R7uObj_003c8538_object.f_c");
#endif

typedef struct R7uObj_003c8608_object {
    GT_PTR32(void) f_0;
} R7uObj_003c8608_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c8608_object, f_0) == 0x0, "R7uObj_003c8608_object.f_0");
#endif

typedef struct R7uObj_003c8618_object {
    GT_PTR32(void) f_0;
} R7uObj_003c8618_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c8618_object, f_0) == 0x0, "R7uObj_003c8618_object.f_0");
#endif

typedef struct R7uObj_003c8628_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003c8628_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c8628_object, f_0) == 0x0, "R7uObj_003c8628_object.f_0");
_Static_assert(offsetof(R7uObj_003c8628_object, f_4) == 0x4, "R7uObj_003c8628_object.f_4");
_Static_assert(offsetof(R7uObj_003c8628_object, f_8) == 0x8, "R7uObj_003c8628_object.f_8");
_Static_assert(offsetof(R7uObj_003c8628_object, f_c) == 0xc, "R7uObj_003c8628_object.f_c");
#endif

typedef struct R7uObj_003c86f8_object {
    GT_PTR32(void) f_0;
} R7uObj_003c86f8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c86f8_object, f_0) == 0x0, "R7uObj_003c86f8_object.f_0");
#endif

typedef struct R7uObj_003c8708_object {
    GT_PTR32(void) f_0;
} R7uObj_003c8708_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c8708_object, f_0) == 0x0, "R7uObj_003c8708_object.f_0");
#endif

typedef struct R7uObj_003c8718_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003c8718_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c8718_object, f_0) == 0x0, "R7uObj_003c8718_object.f_0");
_Static_assert(offsetof(R7uObj_003c8718_object, f_4) == 0x4, "R7uObj_003c8718_object.f_4");
_Static_assert(offsetof(R7uObj_003c8718_object, f_8) == 0x8, "R7uObj_003c8718_object.f_8");
_Static_assert(offsetof(R7uObj_003c8718_object, f_c) == 0xc, "R7uObj_003c8718_object.f_c");
#endif

typedef struct R7uObj_003c87e8_object {
    GT_PTR32(void) f_0;
} R7uObj_003c87e8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c87e8_object, f_0) == 0x0, "R7uObj_003c87e8_object.f_0");
#endif

typedef struct R7uObj_003c87f8_object {
    GT_PTR32(void) f_0;
} R7uObj_003c87f8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c87f8_object, f_0) == 0x0, "R7uObj_003c87f8_object.f_0");
#endif

typedef struct R7uObj_003c8808_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003c8808_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c8808_object, f_0) == 0x0, "R7uObj_003c8808_object.f_0");
_Static_assert(offsetof(R7uObj_003c8808_object, f_4) == 0x4, "R7uObj_003c8808_object.f_4");
_Static_assert(offsetof(R7uObj_003c8808_object, f_8) == 0x8, "R7uObj_003c8808_object.f_8");
_Static_assert(offsetof(R7uObj_003c8808_object, f_c) == 0xc, "R7uObj_003c8808_object.f_c");
#endif

typedef struct R7uObj_003c88d8_object {
    GT_PTR32(void) f_0;
} R7uObj_003c88d8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c88d8_object, f_0) == 0x0, "R7uObj_003c88d8_object.f_0");
#endif

typedef struct R7uObj_003c88e8_object {
    GT_PTR32(void) f_0;
} R7uObj_003c88e8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c88e8_object, f_0) == 0x0, "R7uObj_003c88e8_object.f_0");
#endif

typedef struct R7uObj_003c88f8_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_003c88f8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c88f8_object, f_0) == 0x0, "R7uObj_003c88f8_object.f_0");
_Static_assert(offsetof(R7uObj_003c88f8_object, f_4) == 0x4, "R7uObj_003c88f8_object.f_4");
_Static_assert(offsetof(R7uObj_003c88f8_object, f_8) == 0x8, "R7uObj_003c88f8_object.f_8");
_Static_assert(offsetof(R7uObj_003c88f8_object, f_c) == 0xc, "R7uObj_003c88f8_object.f_c");
#endif

typedef struct R7uObj_003c8dc4_object {
    GT_PTR32(void) f_0;
} R7uObj_003c8dc4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c8dc4_object, f_0) == 0x0, "R7uObj_003c8dc4_object.f_0");
#endif

typedef struct R7uObj_003c8dd4_object {
    GT_PTR32(void) f_0;
} R7uObj_003c8dd4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c8dd4_object, f_0) == 0x0, "R7uObj_003c8dd4_object.f_0");
#endif

typedef struct R7uObj_003c9f6c_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_003c9f6c_value2;

_Static_assert(offsetof(R7uObj_003c9f6c_value2, f_c) == 0xc, "R7uObj_003c9f6c_value2.f_c");

typedef struct R7uObj_003c9f6c_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c9f6c_object;

_Static_assert(offsetof(R7uObj_003c9f6c_object, f_0) == 0x0, "R7uObj_003c9f6c_object.f_0");
_Static_assert(offsetof(R7uObj_003c9f6c_object, f_4) == 0x4, "R7uObj_003c9f6c_object.f_4");
_Static_assert(offsetof(R7uObj_003c9f6c_object, f_8) == 0x8, "R7uObj_003c9f6c_object.f_8");

typedef struct R7uObj_003c9fac_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_003c9fac_value2;

_Static_assert(offsetof(R7uObj_003c9fac_value2, f_c) == 0xc, "R7uObj_003c9fac_value2.f_c");

typedef struct R7uObj_003c9fac_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c9fac_object;

_Static_assert(offsetof(R7uObj_003c9fac_object, f_0) == 0x0, "R7uObj_003c9fac_object.f_0");
_Static_assert(offsetof(R7uObj_003c9fac_object, f_4) == 0x4, "R7uObj_003c9fac_object.f_4");
_Static_assert(offsetof(R7uObj_003c9fac_object, f_8) == 0x8, "R7uObj_003c9fac_object.f_8");

typedef struct R7uObj_003c9fec_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_003c9fec_value2;

_Static_assert(offsetof(R7uObj_003c9fec_value2, f_c) == 0xc, "R7uObj_003c9fec_value2.f_c");

typedef struct R7uObj_003c9fec_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003c9fec_object;

_Static_assert(offsetof(R7uObj_003c9fec_object, f_0) == 0x0, "R7uObj_003c9fec_object.f_0");
_Static_assert(offsetof(R7uObj_003c9fec_object, f_4) == 0x4, "R7uObj_003c9fec_object.f_4");
_Static_assert(offsetof(R7uObj_003c9fec_object, f_8) == 0x8, "R7uObj_003c9fec_object.f_8");

typedef struct R7uObj_003ca02c_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_003ca02c_value2;

_Static_assert(offsetof(R7uObj_003ca02c_value2, f_c) == 0xc, "R7uObj_003ca02c_value2.f_c");

typedef struct R7uObj_003ca02c_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003ca02c_object;

_Static_assert(offsetof(R7uObj_003ca02c_object, f_0) == 0x0, "R7uObj_003ca02c_object.f_0");
_Static_assert(offsetof(R7uObj_003ca02c_object, f_4) == 0x4, "R7uObj_003ca02c_object.f_4");
_Static_assert(offsetof(R7uObj_003ca02c_object, f_8) == 0x8, "R7uObj_003ca02c_object.f_8");

typedef struct R7uObj_003ca06c_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_003ca06c_value2;

_Static_assert(offsetof(R7uObj_003ca06c_value2, f_c) == 0xc, "R7uObj_003ca06c_value2.f_c");

typedef struct R7uObj_003ca06c_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003ca06c_object;

_Static_assert(offsetof(R7uObj_003ca06c_object, f_0) == 0x0, "R7uObj_003ca06c_object.f_0");
_Static_assert(offsetof(R7uObj_003ca06c_object, f_4) == 0x4, "R7uObj_003ca06c_object.f_4");
_Static_assert(offsetof(R7uObj_003ca06c_object, f_8) == 0x8, "R7uObj_003ca06c_object.f_8");

typedef struct R7uObj_003ca0b4_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_003ca0b4_value2;

_Static_assert(offsetof(R7uObj_003ca0b4_value2, f_c) == 0xc, "R7uObj_003ca0b4_value2.f_c");

typedef struct R7uObj_003ca0b4_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003ca0b4_object;

_Static_assert(offsetof(R7uObj_003ca0b4_object, f_0) == 0x0, "R7uObj_003ca0b4_object.f_0");
_Static_assert(offsetof(R7uObj_003ca0b4_object, f_4) == 0x4, "R7uObj_003ca0b4_object.f_4");
_Static_assert(offsetof(R7uObj_003ca0b4_object, f_8) == 0x8, "R7uObj_003ca0b4_object.f_8");

typedef struct R7uObj_003ca0f4_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_003ca0f4_value2;

_Static_assert(offsetof(R7uObj_003ca0f4_value2, f_c) == 0xc, "R7uObj_003ca0f4_value2.f_c");

typedef struct R7uObj_003ca0f4_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003ca0f4_object;

_Static_assert(offsetof(R7uObj_003ca0f4_object, f_0) == 0x0, "R7uObj_003ca0f4_object.f_0");
_Static_assert(offsetof(R7uObj_003ca0f4_object, f_4) == 0x4, "R7uObj_003ca0f4_object.f_4");
_Static_assert(offsetof(R7uObj_003ca0f4_object, f_8) == 0x8, "R7uObj_003ca0f4_object.f_8");

typedef struct R7uObj_003ca134_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_003ca134_value2;

_Static_assert(offsetof(R7uObj_003ca134_value2, f_c) == 0xc, "R7uObj_003ca134_value2.f_c");

typedef struct R7uObj_003ca134_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003ca134_object;

_Static_assert(offsetof(R7uObj_003ca134_object, f_0) == 0x0, "R7uObj_003ca134_object.f_0");
_Static_assert(offsetof(R7uObj_003ca134_object, f_4) == 0x4, "R7uObj_003ca134_object.f_4");
_Static_assert(offsetof(R7uObj_003ca134_object, f_8) == 0x8, "R7uObj_003ca134_object.f_8");

typedef struct R7uObj_003ca174_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_003ca174_value2;

_Static_assert(offsetof(R7uObj_003ca174_value2, f_c) == 0xc, "R7uObj_003ca174_value2.f_c");

typedef struct R7uObj_003ca174_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003ca174_object;

_Static_assert(offsetof(R7uObj_003ca174_object, f_0) == 0x0, "R7uObj_003ca174_object.f_0");
_Static_assert(offsetof(R7uObj_003ca174_object, f_4) == 0x4, "R7uObj_003ca174_object.f_4");
_Static_assert(offsetof(R7uObj_003ca174_object, f_8) == 0x8, "R7uObj_003ca174_object.f_8");

typedef struct R7uObj_003ca1b4_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_003ca1b4_value2;

_Static_assert(offsetof(R7uObj_003ca1b4_value2, f_c) == 0xc, "R7uObj_003ca1b4_value2.f_c");

typedef struct R7uObj_003ca1b4_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003ca1b4_object;

_Static_assert(offsetof(R7uObj_003ca1b4_object, f_0) == 0x0, "R7uObj_003ca1b4_object.f_0");
_Static_assert(offsetof(R7uObj_003ca1b4_object, f_4) == 0x4, "R7uObj_003ca1b4_object.f_4");
_Static_assert(offsetof(R7uObj_003ca1b4_object, f_8) == 0x8, "R7uObj_003ca1b4_object.f_8");

typedef struct R7uObj_003ca1f4_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_003ca1f4_value2;

_Static_assert(offsetof(R7uObj_003ca1f4_value2, f_c) == 0xc, "R7uObj_003ca1f4_value2.f_c");

typedef struct R7uObj_003ca1f4_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003ca1f4_object;

_Static_assert(offsetof(R7uObj_003ca1f4_object, f_0) == 0x0, "R7uObj_003ca1f4_object.f_0");
_Static_assert(offsetof(R7uObj_003ca1f4_object, f_4) == 0x4, "R7uObj_003ca1f4_object.f_4");
_Static_assert(offsetof(R7uObj_003ca1f4_object, f_8) == 0x8, "R7uObj_003ca1f4_object.f_8");

typedef struct R7uObj_003ca234_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_003ca234_value2;

_Static_assert(offsetof(R7uObj_003ca234_value2, f_c) == 0xc, "R7uObj_003ca234_value2.f_c");

typedef struct R7uObj_003ca234_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003ca234_object;

_Static_assert(offsetof(R7uObj_003ca234_object, f_0) == 0x0, "R7uObj_003ca234_object.f_0");
_Static_assert(offsetof(R7uObj_003ca234_object, f_4) == 0x4, "R7uObj_003ca234_object.f_4");
_Static_assert(offsetof(R7uObj_003ca234_object, f_8) == 0x8, "R7uObj_003ca234_object.f_8");

typedef struct R7uObj_003ca274_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_003ca274_value2;

_Static_assert(offsetof(R7uObj_003ca274_value2, f_c) == 0xc, "R7uObj_003ca274_value2.f_c");

typedef struct R7uObj_003ca274_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003ca274_object;

_Static_assert(offsetof(R7uObj_003ca274_object, f_0) == 0x0, "R7uObj_003ca274_object.f_0");
_Static_assert(offsetof(R7uObj_003ca274_object, f_4) == 0x4, "R7uObj_003ca274_object.f_4");
_Static_assert(offsetof(R7uObj_003ca274_object, f_8) == 0x8, "R7uObj_003ca274_object.f_8");

typedef struct R7uObj_003ca2b4_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_003ca2b4_value2;

_Static_assert(offsetof(R7uObj_003ca2b4_value2, f_c) == 0xc, "R7uObj_003ca2b4_value2.f_c");

typedef struct R7uObj_003ca2b4_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003ca2b4_object;

_Static_assert(offsetof(R7uObj_003ca2b4_object, f_0) == 0x0, "R7uObj_003ca2b4_object.f_0");
_Static_assert(offsetof(R7uObj_003ca2b4_object, f_4) == 0x4, "R7uObj_003ca2b4_object.f_4");
_Static_assert(offsetof(R7uObj_003ca2b4_object, f_8) == 0x8, "R7uObj_003ca2b4_object.f_8");

typedef struct R7uObj_003ca2f4_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_003ca2f4_value2;

_Static_assert(offsetof(R7uObj_003ca2f4_value2, f_c) == 0xc, "R7uObj_003ca2f4_value2.f_c");

typedef struct R7uObj_003ca2f4_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003ca2f4_object;

_Static_assert(offsetof(R7uObj_003ca2f4_object, f_0) == 0x0, "R7uObj_003ca2f4_object.f_0");
_Static_assert(offsetof(R7uObj_003ca2f4_object, f_4) == 0x4, "R7uObj_003ca2f4_object.f_4");
_Static_assert(offsetof(R7uObj_003ca2f4_object, f_8) == 0x8, "R7uObj_003ca2f4_object.f_8");

typedef struct R7uObj_003ca334_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_003ca334_value2;

_Static_assert(offsetof(R7uObj_003ca334_value2, f_c) == 0xc, "R7uObj_003ca334_value2.f_c");

typedef struct R7uObj_003ca334_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003ca334_object;

_Static_assert(offsetof(R7uObj_003ca334_object, f_0) == 0x0, "R7uObj_003ca334_object.f_0");
_Static_assert(offsetof(R7uObj_003ca334_object, f_4) == 0x4, "R7uObj_003ca334_object.f_4");
_Static_assert(offsetof(R7uObj_003ca334_object, f_8) == 0x8, "R7uObj_003ca334_object.f_8");

typedef struct R7uObj_003cc310_value2 {
    u8 pad_0[32];
    u32 f_20;
    GT_PTR32(void) f_24;
} R7uObj_003cc310_value2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cc310_value2, f_20) == 0x20, "R7uObj_003cc310_value2.f_20");
_Static_assert(offsetof(R7uObj_003cc310_value2, f_24) == 0x24, "R7uObj_003cc310_value2.f_24");
#endif

typedef struct R7uObj_003cc310_object {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003cc310_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cc310_object, f_0) == 0x0, "R7uObj_003cc310_object.f_0");
_Static_assert(offsetof(R7uObj_003cc310_object, f_4) == 0x4, "R7uObj_003cc310_object.f_4");
#endif

typedef struct R7uObj_003cc310_tmp4 {
    u8 pad_0[4];
    s32 f_4;
} R7uObj_003cc310_tmp4;

_Static_assert(offsetof(R7uObj_003cc310_tmp4, f_4) == 0x4, "R7uObj_003cc310_tmp4.f_4");

typedef struct R7uObj_003ceadc_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003ceadc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ceadc_object, f_0) == 0x0, "R7uObj_003ceadc_object.f_0");
_Static_assert(offsetof(R7uObj_003ceadc_object, f_4) == 0x4, "R7uObj_003ceadc_object.f_4");
_Static_assert(offsetof(R7uObj_003ceadc_object, f_8) == 0x8, "R7uObj_003ceadc_object.f_8");
#endif

typedef struct R7uObj_003ceb48_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_003ceb48_object;

_Static_assert(offsetof(R7uObj_003ceb48_object, f_0) == 0x0, "R7uObj_003ceb48_object.f_0");
_Static_assert(offsetof(R7uObj_003ceb48_object, f_4) == 0x4, "R7uObj_003ceb48_object.f_4");
_Static_assert(offsetof(R7uObj_003ceb48_object, f_8) == 0x8, "R7uObj_003ceb48_object.f_8");

typedef struct R7uObj_003ceb90_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003ceb90_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ceb90_object, f_0) == 0x0, "R7uObj_003ceb90_object.f_0");
_Static_assert(offsetof(R7uObj_003ceb90_object, f_4) == 0x4, "R7uObj_003ceb90_object.f_4");
_Static_assert(offsetof(R7uObj_003ceb90_object, f_8) == 0x8, "R7uObj_003ceb90_object.f_8");
#endif

typedef struct R7uObj_003cebb8_object {
    GT_PTR32(void) f_0;
} R7uObj_003cebb8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cebb8_object, f_0) == 0x0, "R7uObj_003cebb8_object.f_0");
#endif

typedef struct R7uObj_003cebc8_object {
    GT_PTR32(void) f_0;
} R7uObj_003cebc8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cebc8_object, f_0) == 0x0, "R7uObj_003cebc8_object.f_0");
#endif

typedef struct R7uObj_003cebd8_object {
    s32 f_0;
} R7uObj_003cebd8_object;

_Static_assert(offsetof(R7uObj_003cebd8_object, f_0) == 0x0, "R7uObj_003cebd8_object.f_0");

typedef struct R7uObj_003cebf0_object {
    s32 f_0;
} R7uObj_003cebf0_object;

_Static_assert(offsetof(R7uObj_003cebf0_object, f_0) == 0x0, "R7uObj_003cebf0_object.f_0");

typedef struct R7uObj_003cec08_object {
    s32 f_0;
} R7uObj_003cec08_object;

_Static_assert(offsetof(R7uObj_003cec08_object, f_0) == 0x0, "R7uObj_003cec08_object.f_0");

typedef struct R7uObj_003cec20_object {
    s32 f_0;
} R7uObj_003cec20_object;

_Static_assert(offsetof(R7uObj_003cec20_object, f_0) == 0x0, "R7uObj_003cec20_object.f_0");

typedef struct R7uObj_003cec38_object {
    s32 f_0;
} R7uObj_003cec38_object;

_Static_assert(offsetof(R7uObj_003cec38_object, f_0) == 0x0, "R7uObj_003cec38_object.f_0");

typedef struct R7uObj_003cec68_object {
    s32 f_0;
} R7uObj_003cec68_object;

_Static_assert(offsetof(R7uObj_003cec68_object, f_0) == 0x0, "R7uObj_003cec68_object.f_0");

typedef struct R7uObj_003cecb8_object {
    s32 f_0;
} R7uObj_003cecb8_object;

_Static_assert(offsetof(R7uObj_003cecb8_object, f_0) == 0x0, "R7uObj_003cecb8_object.f_0");

typedef struct R7uObj_003cecdc_object {
    s32 f_0;
} R7uObj_003cecdc_object;

_Static_assert(offsetof(R7uObj_003cecdc_object, f_0) == 0x0, "R7uObj_003cecdc_object.f_0");

typedef struct R7uObj_003ced00_object {
    s32 f_0;
} R7uObj_003ced00_object;

_Static_assert(offsetof(R7uObj_003ced00_object, f_0) == 0x0, "R7uObj_003ced00_object.f_0");

typedef struct R7uObj_003ced24_object {
    s32 f_0;
} R7uObj_003ced24_object;

_Static_assert(offsetof(R7uObj_003ced24_object, f_0) == 0x0, "R7uObj_003ced24_object.f_0");

typedef struct R7uObj_003ceddc_object {
    GT_PTR32(void) f_0;
} R7uObj_003ceddc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ceddc_object, f_0) == 0x0, "R7uObj_003ceddc_object.f_0");
#endif

typedef struct R7uObj_003cedf4_object2 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
} R7uObj_003cedf4_object2;

_Static_assert(offsetof(R7uObj_003cedf4_object2, f_0) == 0x0, "R7uObj_003cedf4_object2.f_0");
_Static_assert(offsetof(R7uObj_003cedf4_object2, f_4) == 0x4, "R7uObj_003cedf4_object2.f_4");
_Static_assert(offsetof(R7uObj_003cedf4_object2, f_8) == 0x8, "R7uObj_003cedf4_object2.f_8");

typedef struct R7uObj_003cee04_object2 {
    u32 f_0;
} R7uObj_003cee04_object2;

_Static_assert(offsetof(R7uObj_003cee04_object2, f_0) == 0x0, "R7uObj_003cee04_object2.f_0");

typedef struct R7uObj_003cef04_object {
    GT_PTR32(void) f_0;
} R7uObj_003cef04_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cef04_object, f_0) == 0x0, "R7uObj_003cef04_object.f_0");
#endif

typedef struct R7uObj_003cef48_object {
    GT_PTR32(void) f_0;
} R7uObj_003cef48_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cef48_object, f_0) == 0x0, "R7uObj_003cef48_object.f_0");
#endif

typedef struct R7uObj_003cf07c_value {
    u8 pad_0[4];
    u32 f_4;
    u16 f_8;
} R7uObj_003cf07c_value;

_Static_assert(offsetof(R7uObj_003cf07c_value, f_4) == 0x4, "R7uObj_003cf07c_value.f_4");
_Static_assert(offsetof(R7uObj_003cf07c_value, f_8) == 0x8, "R7uObj_003cf07c_value.f_8");

typedef struct R7uObj_003cf190_value {
    u8 pad_0[4];
    u32 f_4;
    u32 f_8;
} R7uObj_003cf190_value;

_Static_assert(offsetof(R7uObj_003cf190_value, f_4) == 0x4, "R7uObj_003cf190_value.f_4");
_Static_assert(offsetof(R7uObj_003cf190_value, f_8) == 0x8, "R7uObj_003cf190_value.f_8");

typedef struct R7uObj_003cf1ac_value2 {
    u8 pad_0[104];
    u32 f_68;
} R7uObj_003cf1ac_value2;

_Static_assert(offsetof(R7uObj_003cf1ac_value2, f_68) == 0x68, "R7uObj_003cf1ac_value2.f_68");

typedef struct R7uObj_003cf1ac_value {
    u8 pad_0[4];
    u32 f_4;
} R7uObj_003cf1ac_value;

_Static_assert(offsetof(R7uObj_003cf1ac_value, f_4) == 0x4, "R7uObj_003cf1ac_value.f_4");

typedef struct R7uObj_003cf1c0_value2 {
    u8 pad_0[104];
    u32 f_68;
} R7uObj_003cf1c0_value2;

_Static_assert(offsetof(R7uObj_003cf1c0_value2, f_68) == 0x68, "R7uObj_003cf1c0_value2.f_68");

typedef struct R7uObj_003cf1c0_value {
    u8 pad_0[4];
    u32 f_4;
} R7uObj_003cf1c0_value;

_Static_assert(offsetof(R7uObj_003cf1c0_value, f_4) == 0x4, "R7uObj_003cf1c0_value.f_4");

typedef struct R7uObj_003cf43c_object2 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
} R7uObj_003cf43c_object2;

_Static_assert(offsetof(R7uObj_003cf43c_object2, f_0) == 0x0, "R7uObj_003cf43c_object2.f_0");
_Static_assert(offsetof(R7uObj_003cf43c_object2, f_4) == 0x4, "R7uObj_003cf43c_object2.f_4");
_Static_assert(offsetof(R7uObj_003cf43c_object2, f_8) == 0x8, "R7uObj_003cf43c_object2.f_8");

typedef struct R7uObj_003cfc3c_value2 {
    u8 pad_0[32];
    u32 f_20;
    GT_PTR32(void) f_24;
} R7uObj_003cfc3c_value2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cfc3c_value2, f_20) == 0x20, "R7uObj_003cfc3c_value2.f_20");
_Static_assert(offsetof(R7uObj_003cfc3c_value2, f_24) == 0x24, "R7uObj_003cfc3c_value2.f_24");
#endif

typedef struct R7uObj_003cfc3c_object {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003cfc3c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cfc3c_object, f_0) == 0x0, "R7uObj_003cfc3c_object.f_0");
_Static_assert(offsetof(R7uObj_003cfc3c_object, f_4) == 0x4, "R7uObj_003cfc3c_object.f_4");
#endif

typedef struct R7uObj_003cfc3c_tmp4 {
    u8 pad_0[4];
    s32 f_4;
} R7uObj_003cfc3c_tmp4;

_Static_assert(offsetof(R7uObj_003cfc3c_tmp4, f_4) == 0x4, "R7uObj_003cfc3c_tmp4.f_4");

typedef struct R7uObj_003cfedc_object {
    GT_PTR32(void) f_0;
} R7uObj_003cfedc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cfedc_object, f_0) == 0x0, "R7uObj_003cfedc_object.f_0");
#endif

typedef struct R7uObj_003cfeec_object {
    GT_PTR32(void) f_0;
} R7uObj_003cfeec_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cfeec_object, f_0) == 0x0, "R7uObj_003cfeec_object.f_0");
#endif

typedef struct R7uObj_003d1374_object {
    GT_PTR32(void) f_0;
} R7uObj_003d1374_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d1374_object, f_0) == 0x0, "R7uObj_003d1374_object.f_0");
#endif

typedef struct R7uObj_003d1384_object {
    GT_PTR32(void) f_0;
} R7uObj_003d1384_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d1384_object, f_0) == 0x0, "R7uObj_003d1384_object.f_0");
#endif

typedef struct R7uObj_003d1af4_object2 {
    s32 f_0;
} R7uObj_003d1af4_object2;

_Static_assert(offsetof(R7uObj_003d1af4_object2, f_0) == 0x0, "R7uObj_003d1af4_object2.f_0");

typedef struct R7uObj_003d1b0c_object2 {
    s32 f_0;
} R7uObj_003d1b0c_object2;

_Static_assert(offsetof(R7uObj_003d1b0c_object2, f_0) == 0x0, "R7uObj_003d1b0c_object2.f_0");

typedef struct R7uObj_003d1b24_object2 {
    s32 f_0;
} R7uObj_003d1b24_object2;

_Static_assert(offsetof(R7uObj_003d1b24_object2, f_0) == 0x0, "R7uObj_003d1b24_object2.f_0");

typedef struct R7uObj_003d1b3c_object2 {
    s32 f_0;
} R7uObj_003d1b3c_object2;

_Static_assert(offsetof(R7uObj_003d1b3c_object2, f_0) == 0x0, "R7uObj_003d1b3c_object2.f_0");

typedef struct R7uObj_003d1b54_object2 {
    s32 f_0;
} R7uObj_003d1b54_object2;

_Static_assert(offsetof(R7uObj_003d1b54_object2, f_0) == 0x0, "R7uObj_003d1b54_object2.f_0");

typedef struct R7uObj_003d1b6c_object2 {
    s32 f_0;
} R7uObj_003d1b6c_object2;

_Static_assert(offsetof(R7uObj_003d1b6c_object2, f_0) == 0x0, "R7uObj_003d1b6c_object2.f_0");

typedef struct R7uObj_003d1bec_object2 {
    s32 f_0;
} R7uObj_003d1bec_object2;

_Static_assert(offsetof(R7uObj_003d1bec_object2, f_0) == 0x0, "R7uObj_003d1bec_object2.f_0");

typedef struct R7uObj_003d1c04_object2 {
    s32 f_0;
} R7uObj_003d1c04_object2;

_Static_assert(offsetof(R7uObj_003d1c04_object2, f_0) == 0x0, "R7uObj_003d1c04_object2.f_0");

typedef struct R7uObj_003d1c88_object2 {
    s32 f_0;
} R7uObj_003d1c88_object2;

_Static_assert(offsetof(R7uObj_003d1c88_object2, f_0) == 0x0, "R7uObj_003d1c88_object2.f_0");

typedef struct R7uObj_003d3468_value2 {
    u8 pad_0[32];
    u32 f_20;
    GT_PTR32(void) f_24;
} R7uObj_003d3468_value2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d3468_value2, f_20) == 0x20, "R7uObj_003d3468_value2.f_20");
_Static_assert(offsetof(R7uObj_003d3468_value2, f_24) == 0x24, "R7uObj_003d3468_value2.f_24");
#endif

typedef struct R7uObj_003d3468_object {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003d3468_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d3468_object, f_0) == 0x0, "R7uObj_003d3468_object.f_0");
_Static_assert(offsetof(R7uObj_003d3468_object, f_4) == 0x4, "R7uObj_003d3468_object.f_4");
#endif

typedef struct R7uObj_003d3468_tmp4 {
    u8 pad_0[4];
    s32 f_4;
} R7uObj_003d3468_tmp4;

_Static_assert(offsetof(R7uObj_003d3468_tmp4, f_4) == 0x4, "R7uObj_003d3468_tmp4.f_4");

typedef struct R7uObj_003d3828_value2 {
    u8 pad_0[32];
    u32 f_20;
    GT_PTR32(void) f_24;
} R7uObj_003d3828_value2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d3828_value2, f_20) == 0x20, "R7uObj_003d3828_value2.f_20");
_Static_assert(offsetof(R7uObj_003d3828_value2, f_24) == 0x24, "R7uObj_003d3828_value2.f_24");
#endif

typedef struct R7uObj_003d3828_object {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003d3828_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d3828_object, f_0) == 0x0, "R7uObj_003d3828_object.f_0");
_Static_assert(offsetof(R7uObj_003d3828_object, f_4) == 0x4, "R7uObj_003d3828_object.f_4");
#endif

typedef struct R7uObj_003d3828_tmp4 {
    u8 pad_0[4];
    s32 f_4;
} R7uObj_003d3828_tmp4;

_Static_assert(offsetof(R7uObj_003d3828_tmp4, f_4) == 0x4, "R7uObj_003d3828_tmp4.f_4");

typedef struct R7uObj_003d63cc_object {
    GT_PTR32(void) f_0;
} R7uObj_003d63cc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d63cc_object, f_0) == 0x0, "R7uObj_003d63cc_object.f_0");
#endif

typedef struct R7uObj_003d63dc_object {
    GT_PTR32(void) f_0;
} R7uObj_003d63dc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d63dc_object, f_0) == 0x0, "R7uObj_003d63dc_object.f_0");
#endif

extern s32 r7u_callee_003c5f18(void *);
extern s32 r7u_callee_003c6078(void *);
extern s32 r7u_callee_003c61d8(void *);
extern s32 r7u_callee_003c6338(void *);
extern s32 r7u_callee_003c6498(void *);
extern s32 r7u_callee_003c65f8(void *);
extern s32 r7u_callee_003c6758(void *);
extern s32 r7u_callee_003c68b8(void *);
extern s32 r7u_callee_003c6a18(void *);
extern s32 r7u_callee_003c6b78(void *);
extern s32 r7u_callee_003c6cd8(void *);
extern s32 r7u_callee_003c6e38(void *);
extern s32 r7u_callee_003c6f98(void *);
extern s32 r7u_callee_003c70f8(void *);
extern s32 r7u_callee_003c7258(void *);
extern u32 r7u_callee2_002ee954(void *);
extern u32 r7u_callee2_003b9034(void);
extern u32 r7u_callee_002ee724(u32);
extern u32 r7u_callee_002ee954(void *);
extern u32 r7u_callee_0036041c(void *);
extern u32 r7u_callee_0039a208(void);
extern u32 r7u_callee_003b942c(void);
extern u32 r7u_callee_003bffe4(void);
extern u32 r7u_callee_003c015c(void);
extern u32 r7u_callee_003c02d4(void);
extern u32 r7u_callee_003c044c(void);
extern u32 r7u_callee_003c05c4(void);
extern u32 r7u_callee_003c073c(void);
extern u32 r7u_callee_003c08b4(void);
extern u32 r7u_callee_003c0a2c(void);
extern u32 r7u_callee_003c0ba4(void);
extern u32 r7u_callee_003c0d2c(void);
extern u32 r7u_callee_003c0eb4(void);
extern u32 r7u_callee_003c10ac(void);
extern u32 r7u_callee_003c193c(void);
extern u32 r7u_callee_003c1da8(void);
extern u32 r7u_callee_003c2018(void);
extern u32 r7u_data_005724d4;
extern u32 r7u_data_005724dc;
extern u32 r7u_data_005724e0;
extern u32 r7u_data_005724e4;
extern u32 r7u_data_005724ec;
extern u32 r7u_data_005724f0;
extern u32 r7u_data_005724f4;
extern u32 r7u_data_005724fc;
extern u32 r7u_data_00572500;
extern u32 r7u_data_00572508;
extern u32 r7u_data_00572510;
extern u32 r7u_data_00572514;
extern u32 r7u_data_00572518;
extern u32 r7u_data_00572520;
extern u32 r7u_data_00572524;
extern u32 r7u_data_00572528;
extern u32 r7u_data_00572530;
extern u32 r7u_data_00572534;
extern u32 r7u_data_0057253c;
extern u32 r7u_data_00572544;
extern u32 r7u_data_00572548;
extern u32 r7u_data_0057254c;
extern u32 r7u_data_00572554;
extern u32 r7u_data_00572558;
extern u32 r7u_data_0057255c;
extern u32 r7u_data_00572564;
extern u32 r7u_data_00572568;
extern u32 r7u_data_00572570;
extern u32 r7u_data_00572578;
extern u32 r7u_data_0057257c;
extern u32 r7u_data_00572580;
extern u32 r7u_data_00572588;
extern u32 r7u_data_0057258c;
extern u32 r7u_data_00572590;
extern u32 r7u_data_00572598;
extern u32 r7u_data_0057259c;
extern u32 r7u_data_005725a4;
extern u32 r7u_data_005725ac;
extern u32 r7u_data_005725b0;
extern u32 r7u_data_005725b4;
extern u32 r7u_data_005725bc;
extern u32 r7u_data_005725c0;
extern u32 r7u_data_005725c4;
extern u32 r7u_data_005725cc;
extern u32 r7u_data_005725d0;
extern u32 r7u_data_005725d8;
extern u32 r7u_data_005725e0;
extern u32 r7u_data_005725e4;
extern u32 r7u_data_005725e8;
extern u32 r7u_data_005725f0;
extern u32 r7u_data_005725f4;
extern u32 r7u_data_005725f8;
extern u32 r7u_data_00572600;
extern u32 r7u_data_00572604;
extern u32 r7u_data_0057260c;
extern u32 r7u_data_00572614;
extern u32 r7u_data_00572618;
extern u32 r7u_data_0057261c;
extern u32 r7u_data_00572624;
extern u32 r7u_data_00572628;
extern u32 r7u_data_0057262c;
extern u32 r7u_data_00572634;
extern u32 r7u_data_00572638;
extern u32 r7u_data_00572640;
extern u32 r7u_data_00572648;
extern u32 r7u_data_0057264c;
extern u32 r7u_data_00572650;
extern u32 r7u_data_00572658;
extern u32 r7u_data_0057265c;
extern u32 r7u_data_00572660;
extern u32 r7u_data_00572668;
extern u32 r7u_data_0057266c;
extern u32 r7u_data_00572674;
extern u32 r7u_data_0057267c;
extern u32 r7u_data_00572680;
extern u32 r7u_data_00572684;
extern u32 r7u_data_0057268c;
extern u32 r7u_data_00572690;
extern u32 r7u_data_00572694;
extern u32 r7u_data_0057269c;
extern u32 r7u_data_005726a0;
extern u32 r7u_data_005726a8;
extern u32 r7u_data_005726b0;
extern u32 r7u_data_005726b4;
extern u32 r7u_data_005726b8;
extern u32 r7u_data_005726c0;
extern u32 r7u_data_005726c4;
extern u32 r7u_data_005726c8;
extern u32 r7u_data_005726d0;
extern u32 r7u_data_005726d4;
extern u32 r7u_data_00572798;
extern u32 r7u_data_0057282c;
extern u8 r7u_data_0048647c;
extern u8 r7u_data_0049cdfc;
extern u8 r7u_data_0049ce04;
extern u8 r7u_data_0049ce08;
extern u8 r7u_data_0049ce48;
extern u8 r7u_data_00572168;
extern u8 r7u_data_00572170;
extern u8 r7u_data_00572178;
extern u8 r7u_data_00572180;
extern u8 r7u_data_00572188;
extern u8 r7u_data_00572190;
extern u8 r7u_data_00572198;
extern u8 r7u_data_005721a0;
extern u8 r7u_data_005721a8;
extern u8 r7u_data_005721c8;
extern u8 r7u_data_005721d0;
extern u8 r7u_data_005721d8;
extern u8 r7u_data_005721e0;
extern u8 r7u_data_005721e8;
extern u8 r7u_data_00572200;
extern u8 r7u_data_00572210;
extern u8 r7u_data_00572218;
extern u8 r7u_data_00572220;
extern u8 r7u_data_00572228;
extern u8 r7u_data_00572230;
extern u8 r7u_data_00572238;
extern u8 r7u_data_00572240;
extern u8 r7u_data_00572248;
extern u8 r7u_data_00572250;
extern u8 r7u_data_00572258;
extern u8 r7u_data_00572278;
extern u8 r7u_data_00572280;
extern u8 r7u_data_00572288;
extern u8 r7u_data_00572290;
extern u8 r7u_data_00572298;
extern u8 r7u_data_005722a0;
extern u8 r7u_data_005722a8;
extern u8 r7u_data_005722e0;
extern u8 r7u_data_005722e8;
extern u8 r7u_data_005722f0;
extern u8 r7u_data_005722f8;
extern u8 r7u_data_00572300;
extern u8 r7u_data_00572308;
extern u8 r7u_data_00572310;
extern u8 r7u_data_00572318;
extern u8 r7u_data_00572320;
extern u8 r7u_data_00572328;
extern u8 r7u_data_00572330;
extern u8 r7u_data_00572988;
extern u8 r7u_str_0049cdf4[];
extern u8 r7u_str_0049ce10[];
extern u8 r7u_str_0049ce50[];
extern u8 r7u_str_0049ce58[];
extern u8 r7u_str_0049ce70[];
extern u8 r7u_str_0049ce80[];
extern u8 r7u_str_0049ce8c[];
extern u8 r7u_str_0049ced8[];
extern u8 r7u_str_0049cfb4[];
extern u8 r7u_str_0049cfd0[];
extern u8 r7u_str_0049cfe4[];
extern u8 r7u_str_0049d004[];
extern u8 r7u_str_0049d01c[];
extern u8 r7u_str_0049d03c[];
extern u8 r7u_str_0049d054[];
extern u8 r7u_str_0049d06c[];
extern u8 r7u_str_0049d07c[];
extern u8 r7u_str_0049d094[];
extern u8 r7u_str_0049d108[];
extern u8 r7u_str_0049d138[];
extern u8 r7u_str_0049d140[];
extern u8 r7u_str_0049d14c[];
extern u8 r7u_str_0049d158[];
extern u8 r7u_str_0049d164[];
extern u8 r7u_str_0049d174[];
extern u8 r7u_str_0049d180[];
extern u8 r7u_str_0049d18c[];
extern u8 r7u_str_0049d19c[];
extern u8 r7u_str_0049d1ac[];
extern void * r7u_callee2_0036041c(void *);
extern void * r7u_callee2_003c10ac(void);
extern void * r7u_callee2_003c193c(void);
extern void * r7u_callee2_003c1da8(void);
extern void * r7u_callee2_003c2018(void);
extern void * r7u_callee_0035e344(s32);
extern void * r7u_callee_003b9034(void);
extern GT_PTR32(void) r7u_ptr_004bb488;
extern GT_PTR32(void) r7u_ptr_004bbf88;
extern GT_PTR32(void) r7u_ptr_004bc0c0;
extern GT_PTR32(void) r7u_ptr_004bd730;
extern GT_PTR32(void) r7u_ptr_004c0320;
extern GT_PTR32(void) r7u_ptr_004c0338;
extern GT_PTR32(void) r7u_ptr_004c0358;
extern GT_PTR32(void) r7u_ptr_004c0400;
extern GT_PTR32(void) r7u_ptr_004c0470;
extern GT_PTR32(void) r7u_ptr_004c04c0;
extern GT_PTR32(void) r7u_ptr_004c0538;
extern GT_PTR32(void) r7u_ptr_004c05a8;
extern GT_PTR32(void) r7u_ptr_004c05f8;
extern GT_PTR32(void) r7u_ptr_004c0620;
extern GT_PTR32(void) r7u_ptr_004c0648;
extern GT_PTR32(void) r7u_ptr_004c0670;
extern GT_PTR32(void) r7u_ptr_004c0698;
extern GT_PTR32(void) r7u_ptr_004c06c0;
extern GT_PTR32(void) r7u_ptr_004c06e8;
extern GT_PTR32(void) r7u_ptr_004c0710;
extern GT_PTR32(void) r7u_ptr_004c0738;
extern GT_PTR32(void) r7u_ptr_004c0760;
extern GT_PTR32(void) r7u_ptr_004c0788;
extern GT_PTR32(void) r7u_ptr_004c07b0;
extern GT_PTR32(void) r7u_ptr_004c07d8;
extern GT_PTR32(void) r7u_ptr_004c0800;
extern GT_PTR32(void) r7u_ptr_004c0828;
extern GT_PTR32(void) r7u_ptr_004c0850;
extern GT_PTR32(void) r7u_ptr_004c0878;
extern GT_PTR32(void) r7u_ptr_004c08a0;
extern GT_PTR32(void) r7u_ptr_004c08c8;
extern GT_PTR32(void) r7u_ptr_004c08f0;
extern GT_PTR32(void) r7u_ptr_004c0918;
extern GT_PTR32(void) r7u_ptr_004c0988;
extern GT_PTR32(void) r7u_ptr_004c09d8;
extern GT_PTR32(void) r7u_ptr_004c0a00;
extern GT_PTR32(void) r7u_ptr_004c0a28;
extern GT_PTR32(void) r7u_ptr_004c0a50;
extern GT_PTR32(void) r7u_ptr_004c0a78;
extern GT_PTR32(void) r7u_ptr_004c0aa0;
extern GT_PTR32(void) r7u_ptr_004c0ac8;
extern GT_PTR32(void) r7u_ptr_004c0af0;
extern GT_PTR32(void) r7u_ptr_004c0b18;
extern GT_PTR32(void) r7u_ptr_004c0b40;
extern GT_PTR32(void) r7u_ptr_004c0b68;
extern GT_PTR32(void) r7u_ptr_004c0b90;
extern GT_PTR32(void) r7u_ptr_004c0bb8;
extern GT_PTR32(void) r7u_ptr_004c0be0;
extern GT_PTR32(void) r7u_ptr_004c0c08;
extern GT_PTR32(void) r7u_ptr_004c0c30;
extern GT_PTR32(void) r7u_ptr_004c0c58;
extern GT_PTR32(void) r7u_ptr_004c0c80;
extern GT_PTR32(void) r7u_ptr_004c0ca8;
extern GT_PTR32(void) r7u_ptr_004c0d18;
extern GT_PTR32(void) r7u_ptr_004c0d68;
extern GT_PTR32(void) r7u_ptr_004c0d90;
extern GT_PTR32(void) r7u_ptr_004c0db8;
extern GT_PTR32(void) r7u_ptr_004c0de0;
extern GT_PTR32(void) r7u_ptr_004c0e08;
extern GT_PTR32(void) r7u_ptr_004c0e30;
extern GT_PTR32(void) r7u_ptr_004c0e58;
extern GT_PTR32(void) r7u_ptr_004c0e80;
extern GT_PTR32(void) r7u_ptr_004c0ea8;
extern GT_PTR32(void) r7u_ptr_004c0ed8;
extern GT_PTR32(void) r7u_ptr_004c0f20;
extern GT_PTR32(void) r7u_ptr_004c0f68;
extern GT_PTR32(void) r7u_ptr_004c0fb0;
extern GT_PTR32(void) r7u_ptr_004c0ff8;
extern GT_PTR32(void) r7u_ptr_004c1040;
extern GT_PTR32(void) r7u_ptr_004c1088;
extern GT_PTR32(void) r7u_ptr_004c10d0;
extern GT_PTR32(void) r7u_ptr_004c1118;
extern GT_PTR32(void) r7u_ptr_004c1370;
extern GT_PTR32(void) r7u_ptr_004c14c8;
extern GT_PTR32(void) r7u_ptr_004c1500;
extern GT_PTR32(void) r7u_ptr_004c1678;
extern GT_PTR32(void) r7u_ptr_004d3118;
extern GT_PTR32(void) r7u_ptr_005724d0;
extern GT_PTR32(void) r7u_ptr_005724d8;
extern GT_PTR32(void) r7u_ptr_00572504;
extern GT_PTR32(void) r7u_ptr_0057250c;
extern GT_PTR32(void) r7u_ptr_00572538;
extern GT_PTR32(void) r7u_ptr_00572540;
extern GT_PTR32(void) r7u_ptr_0057256c;
extern GT_PTR32(void) r7u_ptr_00572574;
extern GT_PTR32(void) r7u_ptr_005725a0;
extern GT_PTR32(void) r7u_ptr_005725a8;
extern GT_PTR32(void) r7u_ptr_005725d4;
extern GT_PTR32(void) r7u_ptr_005725dc;
extern GT_PTR32(void) r7u_ptr_00572608;
extern GT_PTR32(void) r7u_ptr_00572610;
extern GT_PTR32(void) r7u_ptr_0057263c;
extern GT_PTR32(void) r7u_ptr_00572644;
extern GT_PTR32(void) r7u_ptr_00572670;
extern GT_PTR32(void) r7u_ptr_00572678;
extern GT_PTR32(void) r7u_ptr_005726a4;
extern GT_PTR32(void) r7u_ptr_005726ac;
extern GT_PTR32(void) r7u_ptr_00572710;
extern GT_PTR32(void) r7u_ptr_00572720;
extern GT_PTR32(void) r7u_ptr_00572730;
extern GT_PTR32(void) r7u_ptr_00572740;
extern GT_PTR32(void) r7u_ptr_00572788;
extern GT_PTR32(void) r7u_ptr_0057279c;
extern GT_PTR32(void) r7u_ptr_0057281c;
extern GT_PTR32(void) r7u_ptr_00572834;
extern GT_PTR32(void) r7u_ptr_00572844;
extern GT_PTR32(void) r7u_ptr_00572854;
extern GT_PTR32(void) r7u_ptr_00572864;
extern GT_PTR32(void) r7u_ptr_00572874;
extern GT_PTR32(void) r7u_ptr_00572884;
extern GT_PTR32(void) r7u_ptr_00572894;
extern GT_PTR32(void) r7u_ptr_005728a4;
extern GT_PTR32(void) r7u_ptr_005728b4;
extern GT_PTR32(void) r7u_ptr_005728c4;
extern GT_PTR32(void) r7u_ptr_005728d4;
extern GT_PTR32(void) r7u_ptr_005728e4;
extern GT_PTR32(void) r7u_ptr_005728f4;
extern GT_PTR32(void) r7u_ptr_00572904;
extern GT_PTR32(void) r7u_ptr_00572914;
extern GT_PTR32(void) r7u_ptr_00572924;
extern GT_PTR32(void) r7u_ptr_00572934;
extern GT_PTR32(void) r7u_ptr_00572944;
extern GT_PTR32(void) r7u_ptr_00572954;
extern GT_PTR32(void) r7u_ptr_00572964;
extern GT_PTR32(void) r7u_ptr_00572974;
extern GT_PTR32(void) r7u_ptr_00572990;
extern void r7u_callee2_003c0094(void *, u32, u32);
extern void r7u_callee2_003c020c(void *, u32, u32);
extern void r7u_callee2_003c0384(void *, u32, u32);
extern void r7u_callee2_003c04fc(void *, u32, u32);
extern void r7u_callee2_003c0674(void *, u32, u32);
extern void r7u_callee2_003c07ec(void *, u32, u32);
extern void r7u_callee2_003c0964(void *, u32, u32);
extern void r7u_callee2_003c0adc(void *, u32, u32);
extern void r7u_callee2_003c0c54(void *, u32, u32);
extern void r7u_callee2_003c0ddc(void *, u32, u32);
extern void r7u_callee2_003c0f64(void *, u32, u32);
extern void r7u_callee_000fc158(u32, u32, void *);
extern void r7u_callee_000fc2e8(u32, void *);
extern void r7u_callee_000ff958(s32);
extern void r7u_callee_00104ef0(s32, u32);
extern void r7u_callee_00104f00(s32, u32);
extern void r7u_callee_00104f54(s32);
extern void r7u_callee_00105cb4(s32);
extern void r7u_callee_0010a41c(s32, u32, u32);
extern void *r7u_callee_002ee0e8(void *);
extern u32 r7u_callee_000fc13c(s32, u32);
extern void r7u_callee_002f35a0(void *);
extern void r7u_callee_002f4ab0(u32, u32);
extern void r7u_callee_002f58f0(s32, s32);
extern void r7u_callee_00314dc4(s32, void *);
extern void r7u_callee_00314dfc(s32);
extern void r7u_callee_003565e0(u32, u32, u32, u32, u32);
extern void r7u_callee_00360494(void *);
extern u32 r7u_callee_00360654(s32);
extern void r7u_callee_00398f6c(void *, u32, u32);
extern void r7u_callee_00399e60(void *, u32, u32);
extern void r7u_callee_003b5718(void *, u32, u32);
extern void r7u_callee_003b592c(void *, u32, u32);
extern void r7u_callee_003b90e4(u32, u32, u32);
extern void r7u_callee_003be64c(void *, void *, u32);
extern void r7u_callee_003c0094(void *, void *, u32);
extern void r7u_callee_003c020c(void *, void *, u32);
extern void r7u_callee_003c0384(void *, void *, u32);
extern void r7u_callee_003c04fc(void *, void *, u32);
extern void r7u_callee_003c0674(void *, void *, u32);
extern void r7u_callee_003c07ec(void *, void *, u32);
extern void r7u_callee_003c0964(void *, void *, u32);
extern void r7u_callee_003c0adc(void *, void *, u32);
extern void r7u_callee_003c1178(void *, u32, u32);
extern void r7u_callee_003c120c(void *, void *, u32);
extern void r7u_callee_003c1250(void);
extern void r7u_callee_003c136c(void *, void *, u32);
extern void r7u_callee_003c143c(void *, void *, u32);
extern void r7u_callee_003c150c(void *, void *, u32);
extern void r7u_callee_003c1a08(void *, u32, u32);
extern void r7u_callee_003c1a9c(void *, void *, u32);
extern void r7u_callee_003c1ae0(void);
extern void r7u_callee_003c1c10(void *, void *, u32);
extern void r7u_callee_003c1e74(void *, u32, u32);
extern void r7u_callee_003c1f08(void *, void *, u32);
extern void r7u_callee_003c1f4c(void);
extern void r7u_callee_003c20e4(void *, u32, u32);
extern void r7u_callee_003c2178(void *, void *, u32);
extern void r7u_callee_003c21bc(void);
extern void r7u_callee_003c2550(void);
extern void r7u_callee_003c7518(void *, void *, u32);
extern void r7u_callee_003c7608(void *, void *, u32);
extern void r7u_callee_003c76f8(void *, void *, u32);
extern void r7u_callee_003c77e8(void *, void *, u32);
extern void r7u_callee_003c78d8(void *, void *, u32);
extern void r7u_callee_003c79c8(void *, void *, u32);
extern void r7u_callee_003c7ab8(void *, void *, u32);
extern void r7u_callee_003c7ba8(void *, void *, u32);
extern void r7u_callee_003c7c98(void *, void *, u32);
extern void r7u_callee_003c8088(void *, void *, u32);
extern void r7u_callee_003c8178(void *, void *, u32);
extern void r7u_callee_003c8268(void *, void *, u32);
extern void r7u_callee_003c8358(void *, void *, u32);
extern void r7u_callee_003c8448(void *, void *, u32);
extern void r7u_callee_003c8538(void *, void *, u32);
extern void r7u_callee_003c8628(void *, void *, u32);
extern void r7u_callee_003c8718(void *, void *, u32);
extern void r7u_callee_003c8808(void *, void *, u32);
extern void r7u_callee_003c88f8(void *, void *, u32);
extern void r7u_callee_003ceb14(void *, u32, u32);
extern void r7u_callee_003cf008(s32, u32, u32);
extern void r7u_callee_003cf11c(s32, u32, u32);
extern void r7u_callee_003d1b24(s32, void *);
extern void r7u_callee_003d1b3c(s32, void *);
extern void r7u_callee_003d1b54(s32, u32);
extern void r7u_callee_003d1bec(s32, void *);

R7uObj_003c00e8_object *r7u_scene_003c00e8(R7uObj_003c00e8_object *object);
R7uObj_003c0260_object *r7u_scene_003c0260(R7uObj_003c0260_object *object);
R7uObj_003c03d8_object *r7u_scene_003c03d8(R7uObj_003c03d8_object *object);
R7uObj_003c0550_object *r7u_scene_003c0550(R7uObj_003c0550_object *object);
R7uObj_003c06c8_object *r7u_scene_003c06c8(R7uObj_003c06c8_object *object);
R7uObj_003c0840_object *r7u_scene_003c0840(R7uObj_003c0840_object *object);
R7uObj_003c09b8_object *r7u_scene_003c09b8(R7uObj_003c09b8_object *object);
R7uObj_003c0b30_object *r7u_scene_003c0b30(R7uObj_003c0b30_object *object);
R7uObj_003c1030_object *r7u_scene_003c1030(R7uObj_003c1030_object *object, R7uObj_003c1030_value2 *value2, s32 value3);
R7uObj_003c11cc_object *r7u_scene_003c11cc(R7uObj_003c11cc_object *object, R7uObj_003c11cc_value2 *value2, s32 value3);
R7uObj_003c1698_object *r7u_scene_003c1698(R7uObj_003c1698_object *object, R7uObj_003c1698_value2 *value2, s32 value3);
R7uObj_003c16f4_object *r7u_scene_003c16f4(R7uObj_003c16f4_object *object, R7uObj_003c16f4_value2 *value2, s32 value3);
R7uObj_003c1734_object *r7u_scene_003c1734(R7uObj_003c1734_object *object, R7uObj_003c1734_value2 *value2, s32 value3);
R7uObj_003c1774_object *r7u_scene_003c1774(R7uObj_003c1774_object *object, R7uObj_003c1774_value2 *value2, s32 value3);
R7uObj_003c17b4_object *r7u_scene_003c17b4(R7uObj_003c17b4_object *object, R7uObj_003c17b4_value2 *value2, s32 value3);
R7uObj_003c17f4_object *r7u_scene_003c17f4(R7uObj_003c17f4_object *object, R7uObj_003c17f4_value2 *value2, s32 value3);
R7uObj_003c1834_object *r7u_scene_003c1834(R7uObj_003c1834_object *object, R7uObj_003c1834_value2 *value2, s32 value3);
R7uObj_003c1a5c_object *r7u_scene_003c1a5c(R7uObj_003c1a5c_object *object, R7uObj_003c1a5c_value2 *value2, s32 value3);
R7uObj_003c1ec8_object *r7u_scene_003c1ec8(R7uObj_003c1ec8_object *object, R7uObj_003c1ec8_value2 *value2, s32 value3);
R7uObj_003c2138_object *r7u_scene_003c2138(R7uObj_003c2138_object *object, R7uObj_003c2138_value2 *value2, s32 value3);
R7uObj_003c6018_object *r7u_scene_003c6018(R7uObj_003c6018_object *object, u32 value2, void *value3);
R7uObj_003c6178_object *r7u_scene_003c6178(R7uObj_003c6178_object *object, u32 value2, void *value3);
R7uObj_003c62d8_object *r7u_scene_003c62d8(R7uObj_003c62d8_object *object, u32 value2, void *value3);
R7uObj_003c6438_object *r7u_scene_003c6438(R7uObj_003c6438_object *object, u32 value2, void *value3);
R7uObj_003c6598_object *r7u_scene_003c6598(R7uObj_003c6598_object *object, u32 value2, void *value3);
R7uObj_003c66f8_object *r7u_scene_003c66f8(R7uObj_003c66f8_object *object, u32 value2, void *value3);
R7uObj_003c6858_object *r7u_scene_003c6858(R7uObj_003c6858_object *object, u32 value2, void *value3);
R7uObj_003c69b8_object *r7u_scene_003c69b8(R7uObj_003c69b8_object *object, u32 value2, void *value3);
R7uObj_003c6b18_object *r7u_scene_003c6b18(R7uObj_003c6b18_object *object, u32 value2, void *value3);
R7uObj_003c6c78_object *r7u_scene_003c6c78(R7uObj_003c6c78_object *object, u32 value2, void *value3);
R7uObj_003c6dd8_object *r7u_scene_003c6dd8(R7uObj_003c6dd8_object *object, u32 value2, void *value3);
R7uObj_003c6f38_object *r7u_scene_003c6f38(R7uObj_003c6f38_object *object, u32 value2, void *value3);
R7uObj_003c7098_object *r7u_scene_003c7098(R7uObj_003c7098_object *object, u32 value2, void *value3);
R7uObj_003c71f8_object *r7u_scene_003c71f8(R7uObj_003c71f8_object *object, u32 value2, void *value3);
R7uObj_003c7358_object *r7u_scene_003c7358(R7uObj_003c7358_object *object, u32 value2, void *value3);
R7uObj_003c9f6c_object *r7u_scene_003c9f6c(R7uObj_003c9f6c_object *object, R7uObj_003c9f6c_value2 *value2, s32 value3);
R7uObj_003c9fac_object *r7u_scene_003c9fac(R7uObj_003c9fac_object *object, R7uObj_003c9fac_value2 *value2, s32 value3);
R7uObj_003c9fec_object *r7u_scene_003c9fec(R7uObj_003c9fec_object *object, R7uObj_003c9fec_value2 *value2, s32 value3);
R7uObj_003ca02c_object *r7u_scene_003ca02c(R7uObj_003ca02c_object *object, R7uObj_003ca02c_value2 *value2, s32 value3);
R7uObj_003ca06c_object *r7u_scene_003ca06c(R7uObj_003ca06c_object *object, R7uObj_003ca06c_value2 *value2, s32 value3, s32 value4);
R7uObj_003ca0b4_object *r7u_scene_003ca0b4(R7uObj_003ca0b4_object *object, R7uObj_003ca0b4_value2 *value2, s32 value3);
R7uObj_003ca0f4_object *r7u_scene_003ca0f4(R7uObj_003ca0f4_object *object, R7uObj_003ca0f4_value2 *value2, s32 value3);
R7uObj_003ca134_object *r7u_scene_003ca134(R7uObj_003ca134_object *object, R7uObj_003ca134_value2 *value2, s32 value3);
R7uObj_003ca174_object *r7u_scene_003ca174(R7uObj_003ca174_object *object, R7uObj_003ca174_value2 *value2, s32 value3);
R7uObj_003ca1b4_object *r7u_scene_003ca1b4(R7uObj_003ca1b4_object *object, R7uObj_003ca1b4_value2 *value2, s32 value3);
R7uObj_003ca1f4_object *r7u_scene_003ca1f4(R7uObj_003ca1f4_object *object, R7uObj_003ca1f4_value2 *value2, s32 value3);
R7uObj_003ca234_object *r7u_scene_003ca234(R7uObj_003ca234_object *object, R7uObj_003ca234_value2 *value2, s32 value3);
R7uObj_003ca274_object *r7u_scene_003ca274(R7uObj_003ca274_object *object, R7uObj_003ca274_value2 *value2, s32 value3);
R7uObj_003ca2b4_object *r7u_scene_003ca2b4(R7uObj_003ca2b4_object *object, R7uObj_003ca2b4_value2 *value2, s32 value3);
R7uObj_003ca2f4_object *r7u_scene_003ca2f4(R7uObj_003ca2f4_object *object, R7uObj_003ca2f4_value2 *value2, s32 value3);
R7uObj_003ca334_object *r7u_scene_003ca334(R7uObj_003ca334_object *object, R7uObj_003ca334_value2 *value2, s32 value3, s32 value4);
R7uObj_003cc310_object *r7u_scene_003cc310(R7uObj_003cc310_object *object, R7uObj_003cc310_value2 *value2);
R7uObj_003ceb48_object *r7u_scene_003ceb48(R7uObj_003ceb48_object *object, u32 value2);
R7uObj_003cfc3c_object *r7u_scene_003cfc3c(R7uObj_003cfc3c_object *object, R7uObj_003cfc3c_value2 *value2);
R7uObj_003d3468_object *r7u_scene_003d3468(R7uObj_003d3468_object *object, R7uObj_003d3468_value2 *value2);
R7uObj_003d3828_object *r7u_scene_003d3828(R7uObj_003d3828_object *object, R7uObj_003d3828_value2 *value2);
s32 r7u_scene_003cedc4(u32 value, s32 value2);
s32 r7u_scene_003ceddc(R7uObj_003ceddc_object *object, s32 value2);
u32 r7u_scene_003cee04(u32 value, R7uObj_003cee04_object2 *object2, s8 value3);
u32 r7u_scene_003cee5c(u32 value, u32 value2, s8 value3);
GT_PTR32(void) *r7u_scene_003c015c(void);
GT_PTR32(void) *r7u_scene_003c02d4(void);
GT_PTR32(void) *r7u_scene_003c044c(void);
GT_PTR32(void) *r7u_scene_003c05c4(void);
GT_PTR32(void) *r7u_scene_003c073c(void);
GT_PTR32(void) *r7u_scene_003c08b4(void);
GT_PTR32(void) *r7u_scene_003c0a2c(void);
GT_PTR32(void) *r7u_scene_003c0ba4(void);
GT_PTR32(void) *r7u_scene_003c0d2c(void);
GT_PTR32(void) *r7u_scene_003c0eb4(void);
GT_PTR32(void) *r7u_scene_003cb75c(void);
void fn_str_afterfirecolor_003c224c(void);
void fn_str_ambientintensityoffset_003c782c(void);
void fn_str_constant_003c1550(void);
void fn_str_coursemisc_003c21bc(void);
void fn_str_coursemisc_003c89c8(void);
void fn_str_envintensityoffset_003c764c(void);
void fn_str_environment_003c2550(void);
void fn_str_flatshadowalphascale_003c1c54(void);
void fn_str_intensityoffset_003c7bec(void);
void fn_str_roadintensity_003c1f4c(void);
void fn_str_roadintensity_003c893c(void);
void fn_str_shadowambientintensityoffset_003c773c(void);
void fn_str_shadowenvintensityoffset_003c755c(void);
void fn_str_shadowintensityoffset_003c7afc(void);
void fn_str_shadowintensityscale_003c7cdc(void);
void fn_str_shadowscale_003c7d68(void);
void fn_str_shadowspecularintensityoffse_003c791c(void);
void fn_str_smoke_dirt_003c839c(void);
void fn_str_smoke_gravel_003c848c(void);
void fn_str_smoke_green_003c866c(void);
void fn_str_smoke_light_003c81bc(void);
void fn_str_smoke_sand_003c857c(void);
void fn_str_smoke_tarmac_003c875c(void);
void fn_str_smoke_water_003c82ac(void);
void fn_str_specularintensityoffset_003c7a0c(void);
void *r7u_scene_003c0094(R7uObj_003c0094_object *object, u32 value2);
void r7u_scene_003c013c(R7uObj_003c013c_object *object);
void r7u_scene_003c014c(R7uObj_003c014c_object *object);
void *r7u_scene_003c020c(R7uObj_003c020c_object *object, u32 value2);
void r7u_scene_003c02b4(R7uObj_003c02b4_object *object);
void r7u_scene_003c02c4(R7uObj_003c02c4_object *object);
void *r7u_scene_003c0384(R7uObj_003c0384_object *object, u32 value2);
void r7u_scene_003c042c(R7uObj_003c042c_object *object);
void r7u_scene_003c043c(R7uObj_003c043c_object *object);
void *r7u_scene_003c04fc(R7uObj_003c04fc_object *object, u32 value2);
void r7u_scene_003c05a4(R7uObj_003c05a4_object *object);
void r7u_scene_003c05b4(R7uObj_003c05b4_object *object);
void *r7u_scene_003c0674(R7uObj_003c0674_object *object, u32 value2);
void r7u_scene_003c071c(R7uObj_003c071c_object *object);
void r7u_scene_003c072c(R7uObj_003c072c_object *object);
void *r7u_scene_003c07ec(R7uObj_003c07ec_object *object, u32 value2);
void r7u_scene_003c0894(R7uObj_003c0894_object *object);
void r7u_scene_003c08a4(R7uObj_003c08a4_object *object);
void *r7u_scene_003c0964(R7uObj_003c0964_object *object, u32 value2);
void r7u_scene_003c0a0c(R7uObj_003c0a0c_object *object);
void r7u_scene_003c0a1c(R7uObj_003c0a1c_object *object);
void *r7u_scene_003c0adc(R7uObj_003c0adc_object *object, u32 value2);
void r7u_scene_003c0b84(R7uObj_003c0b84_object *object);
void r7u_scene_003c0b94(R7uObj_003c0b94_object *object);
void *r7u_scene_003c0c54(R7uObj_003c0c54_object *object, u32 value2);
void r7u_scene_003c0d0c(R7uObj_003c0d0c_object *object);
void r7u_scene_003c0d1c(R7uObj_003c0d1c_object *object);
void *r7u_scene_003c0ddc(R7uObj_003c0ddc_object *object, u32 value2);
void r7u_scene_003c0e94(R7uObj_003c0e94_object *object);
void r7u_scene_003c0ea4(R7uObj_003c0ea4_object *object);
void *r7u_scene_003c0f64(R7uObj_003c0f64_object *object, u32 value2);
void r7u_scene_003c1010(R7uObj_003c1010_object *object);
void r7u_scene_003c1020(R7uObj_003c1020_object *object);
void r7u_scene_003c108c(R7uObj_003c108c_object *object);
void r7u_scene_003c109c(R7uObj_003c109c_object *object);
void *r7u_scene_003c1178(R7uObj_003c1178_object *object, u32 value2);
void r7u_scene_003c120c(R7uObj_003c120c_object *object, u32 value2, u32 value3);
void r7u_scene_003c1250(void);
void r7u_scene_003c12e0(void);
void r7u_scene_003c136c(R7uObj_003c136c_object *object, u32 value2, u32 value3);
void r7u_scene_003c13b0(void);
void r7u_scene_003c143c(R7uObj_003c143c_object *object, u32 value2, u32 value3);
void r7u_scene_003c1480(void);
void r7u_scene_003c150c(R7uObj_003c150c_object *object, u32 value2, u32 value3);
void r7u_scene_003c191c(R7uObj_003c191c_object *object);
void r7u_scene_003c192c(R7uObj_003c192c_object *object);
void *r7u_scene_003c1a08(R7uObj_003c1a08_object *object, u32 value2);
void r7u_scene_003c1a9c(R7uObj_003c1a9c_object *object, u32 value2, u32 value3);
void r7u_scene_003c1ae0(void);
void r7u_scene_003c1b70(void);
void r7u_scene_003c1c10(R7uObj_003c1c10_object *object, u32 value2, u32 value3);
void r7u_scene_003c1d88(R7uObj_003c1d88_object *object);
void r7u_scene_003c1d98(R7uObj_003c1d98_object *object);
void *r7u_scene_003c1e74(R7uObj_003c1e74_object *object, u32 value2);
void r7u_scene_003c1f08(R7uObj_003c1f08_object *object, u32 value2, u32 value3);
void r7u_scene_003c1ff8(R7uObj_003c1ff8_object *object);
void r7u_scene_003c2008(R7uObj_003c2008_object *object);
void *r7u_scene_003c20e4(R7uObj_003c20e4_object *object, u32 value2);
void r7u_scene_003c2178(R7uObj_003c2178_object *object, u32 value2, u32 value3);
void r7u_scene_003c3724(R7uObj_003c3724_object *object);
void r7u_scene_003c3734(R7uObj_003c3734_object *object);
void r7u_scene_003c5ed8(R7uObj_003c5ed8_object *object);
void r7u_scene_003c5ee8(R7uObj_003c5ee8_object *object);
void r7u_scene_003c5ef8(R7uObj_003c5ef8_object *object);
void r7u_scene_003c5f08(R7uObj_003c5f08_object *object);
void r7u_scene_003c73b8(R7uObj_003c73b8_object *object);
void r7u_scene_003c73c8(R7uObj_003c73c8_object *object);
void r7u_scene_003c73d8(R7uObj_003c73d8_object *object);
void r7u_scene_003c73e8(R7uObj_003c73e8_object *object);
void r7u_scene_003c73f8(R7uObj_003c73f8_object *object);
void r7u_scene_003c7408(R7uObj_003c7408_object *object);
void r7u_scene_003c7418(R7uObj_003c7418_object *object);
void r7u_scene_003c7428(R7uObj_003c7428_object *object);
void r7u_scene_003c7438(R7uObj_003c7438_object *object);
void r7u_scene_003c7448(R7uObj_003c7448_object *object);
void r7u_scene_003c7458(R7uObj_003c7458_object *object);
void r7u_scene_003c7468(R7uObj_003c7468_object *object);
void r7u_scene_003c7478(R7uObj_003c7478_object *object);
void r7u_scene_003c7488(R7uObj_003c7488_object *object);
void r7u_scene_003c7498(R7uObj_003c7498_object *object);
void r7u_scene_003c74a8(R7uObj_003c74a8_object *object);
void r7u_scene_003c74b8(R7uObj_003c74b8_object *object);
void r7u_scene_003c74c8(R7uObj_003c74c8_object *object);
void r7u_scene_003c74d8(R7uObj_003c74d8_object *object);
void r7u_scene_003c74e8(R7uObj_003c74e8_object *object);
void r7u_scene_003c74f8(R7uObj_003c74f8_object *object);
void r7u_scene_003c7508(R7uObj_003c7508_object *object);
void r7u_scene_003c7518(R7uObj_003c7518_object *object, u32 value2, u32 value3);
void r7u_scene_003c75e8(R7uObj_003c75e8_object *object);
void r7u_scene_003c75f8(R7uObj_003c75f8_object *object);
void r7u_scene_003c7608(R7uObj_003c7608_object *object, u32 value2, u32 value3);
void r7u_scene_003c76d8(R7uObj_003c76d8_object *object);
void r7u_scene_003c76e8(R7uObj_003c76e8_object *object);
void r7u_scene_003c76f8(R7uObj_003c76f8_object *object, u32 value2, u32 value3);
void r7u_scene_003c77c8(R7uObj_003c77c8_object *object);
void r7u_scene_003c77d8(R7uObj_003c77d8_object *object);
void r7u_scene_003c77e8(R7uObj_003c77e8_object *object, u32 value2, u32 value3);
void r7u_scene_003c78b8(R7uObj_003c78b8_object *object);
void r7u_scene_003c78c8(R7uObj_003c78c8_object *object);
void r7u_scene_003c78d8(R7uObj_003c78d8_object *object, u32 value2, u32 value3);
void r7u_scene_003c79a8(R7uObj_003c79a8_object *object);
void r7u_scene_003c79b8(R7uObj_003c79b8_object *object);
void r7u_scene_003c79c8(R7uObj_003c79c8_object *object, u32 value2, u32 value3);
void r7u_scene_003c7a98(R7uObj_003c7a98_object *object);
void r7u_scene_003c7aa8(R7uObj_003c7aa8_object *object);
void r7u_scene_003c7ab8(R7uObj_003c7ab8_object *object, u32 value2, u32 value3);
void r7u_scene_003c7b88(R7uObj_003c7b88_object *object);
void r7u_scene_003c7b98(R7uObj_003c7b98_object *object);
void r7u_scene_003c7ba8(R7uObj_003c7ba8_object *object, u32 value2, u32 value3);
void r7u_scene_003c7c78(R7uObj_003c7c78_object *object);
void r7u_scene_003c7c88(R7uObj_003c7c88_object *object);
void r7u_scene_003c7c98(R7uObj_003c7c98_object *object, u32 value2, u32 value3);
void r7u_scene_003c7ee8(R7uObj_003c7ee8_object *object);
void r7u_scene_003c7ef8(R7uObj_003c7ef8_object *object);
void r7u_scene_003c7f08(R7uObj_003c7f08_object *object);
void r7u_scene_003c7f18(R7uObj_003c7f18_object *object);
void r7u_scene_003c7f28(R7uObj_003c7f28_object *object);
void r7u_scene_003c7f38(R7uObj_003c7f38_object *object);
void r7u_scene_003c7f48(R7uObj_003c7f48_object *object);
void r7u_scene_003c7f58(R7uObj_003c7f58_object *object);
void r7u_scene_003c7f68(R7uObj_003c7f68_object *object);
void r7u_scene_003c7f78(R7uObj_003c7f78_object *object);
void r7u_scene_003c7f88(R7uObj_003c7f88_object *object);
void r7u_scene_003c7f98(R7uObj_003c7f98_object *object);
void r7u_scene_003c7fa8(R7uObj_003c7fa8_object *object);
void r7u_scene_003c7fb8(R7uObj_003c7fb8_object *object);
void r7u_scene_003c7fc8(R7uObj_003c7fc8_object *object);
void r7u_scene_003c7fd8(R7uObj_003c7fd8_object *object);
void r7u_scene_003c7fe8(R7uObj_003c7fe8_object *object);
void r7u_scene_003c7ff8(R7uObj_003c7ff8_object *object);
void r7u_scene_003c8008(R7uObj_003c8008_object *object);
void r7u_scene_003c8018(R7uObj_003c8018_object *object);
void r7u_scene_003c8028(R7uObj_003c8028_object *object);
void r7u_scene_003c8038(R7uObj_003c8038_object *object);
void r7u_scene_003c8048(R7uObj_003c8048_object *object);
void r7u_scene_003c8058(R7uObj_003c8058_object *object);
void r7u_scene_003c8068(R7uObj_003c8068_object *object);
void r7u_scene_003c8078(R7uObj_003c8078_object *object);
void r7u_scene_003c8088(R7uObj_003c8088_object *object, u32 value2, u32 value3);
void r7u_scene_003c80cc(void);
void r7u_scene_003c8158(R7uObj_003c8158_object *object);
void r7u_scene_003c8168(R7uObj_003c8168_object *object);
void r7u_scene_003c8178(R7uObj_003c8178_object *object, u32 value2, u32 value3);
void r7u_scene_003c8248(R7uObj_003c8248_object *object);
void r7u_scene_003c8258(R7uObj_003c8258_object *object);
void r7u_scene_003c8268(R7uObj_003c8268_object *object, u32 value2, u32 value3);
void r7u_scene_003c8338(R7uObj_003c8338_object *object);
void r7u_scene_003c8348(R7uObj_003c8348_object *object);
void r7u_scene_003c8358(R7uObj_003c8358_object *object, u32 value2, u32 value3);
void r7u_scene_003c8428(R7uObj_003c8428_object *object);
void r7u_scene_003c8438(R7uObj_003c8438_object *object);
void r7u_scene_003c8448(R7uObj_003c8448_object *object, u32 value2, u32 value3);
void r7u_scene_003c8518(R7uObj_003c8518_object *object);
void r7u_scene_003c8528(R7uObj_003c8528_object *object);
void r7u_scene_003c8538(R7uObj_003c8538_object *object, u32 value2, u32 value3);
void r7u_scene_003c8608(R7uObj_003c8608_object *object);
void r7u_scene_003c8618(R7uObj_003c8618_object *object);
void r7u_scene_003c8628(R7uObj_003c8628_object *object, u32 value2, u32 value3);
void r7u_scene_003c86f8(R7uObj_003c86f8_object *object);
void r7u_scene_003c8708(R7uObj_003c8708_object *object);
void r7u_scene_003c8718(R7uObj_003c8718_object *object, u32 value2, u32 value3);
void r7u_scene_003c87e8(R7uObj_003c87e8_object *object);
void r7u_scene_003c87f8(R7uObj_003c87f8_object *object);
void r7u_scene_003c8808(R7uObj_003c8808_object *object, u32 value2, u32 value3);
void r7u_scene_003c884c(void);
void r7u_scene_003c88d8(R7uObj_003c88d8_object *object);
void r7u_scene_003c88e8(R7uObj_003c88e8_object *object);
void r7u_scene_003c88f8(R7uObj_003c88f8_object *object, u32 value2, u32 value3);
void r7u_scene_003c8dc4(R7uObj_003c8dc4_object *object);
void r7u_scene_003c8dd4(R7uObj_003c8dd4_object *object);
u32 r7u_scene_003ceac4(s32 value, u32 value2);
u32 r7u_scene_003ceadc(R7uObj_003ceadc_object *object);
void r7u_scene_003ceb04(s32 value, u32 value2, void *object3);
void r7u_scene_003ceb0c(s32 value, void *object2);
void r7u_scene_003ceb14(u32 value, u32 value2);
void r7u_scene_003ceb90(R7uObj_003ceb90_object *object);
void r7u_scene_003cebb8(R7uObj_003cebb8_object *object);
void r7u_scene_003cebc8(R7uObj_003cebc8_object *object);
void r7u_scene_003cebd8(R7uObj_003cebd8_object *object, s32 value2);
void r7u_scene_003cebf0(R7uObj_003cebf0_object *object, s32 value2);
void r7u_scene_003cec08(R7uObj_003cec08_object *object, s32 value2);
void r7u_scene_003cec20(R7uObj_003cec20_object *object, s32 value2);
void r7u_scene_003cec38(R7uObj_003cec38_object *object, s32 value2);
void r7u_scene_003cec50(s32 value);
void r7u_scene_003cec68(R7uObj_003cec68_object *object, s32 value2);
extern void r7u_callee_000f7acc(u32, s32, void *, u32);
void r7u_scene_003cecb8(R7uObj_003cecb8_object *object, s32 value2);
void r7u_scene_003cecdc(R7uObj_003cecdc_object *object, s32 value2);
void r7u_scene_003ced00(R7uObj_003ced00_object *object, s32 value2);
void r7u_scene_003ced24(R7uObj_003ced24_object *object, s32 value2);
void r7u_scene_003ced48(s32 value);
void r7u_scene_003ced60(void);
void r7u_scene_003cedf4(u32 value, R7uObj_003cedf4_object2 *object2);
void *r7u_scene_003cef04(R7uObj_003cef04_object *object);
void *r7u_scene_003cef48(R7uObj_003cef48_object *object);
void r7u_scene_003cf07c(R7uObj_003cf07c_value *value, u32 value2);
void r7u_scene_003cf190(R7uObj_003cf190_value *value, u32 value2);
void r7u_scene_003cf1ac(R7uObj_003cf1ac_value *value, R7uObj_003cf1ac_value2 *value2);
void r7u_scene_003cf1c0(R7uObj_003cf1c0_value *value, R7uObj_003cf1c0_value2 *value2);
void r7u_scene_003cf43c(u32 value, R7uObj_003cf43c_object2 *object2);
void *r7u_scene_003cfedc(R7uObj_003cfedc_object *object);
void *r7u_scene_003cfeec(R7uObj_003cfeec_object *object);
void r7u_scene_003d1374(R7uObj_003d1374_object *object);
void r7u_scene_003d1384(R7uObj_003d1384_object *object);
void r7u_scene_003d1af4(s32 value, R7uObj_003d1af4_object2 *object2);
void r7u_scene_003d1b0c(s32 value, R7uObj_003d1b0c_object2 *object2);
void r7u_scene_003d1b24(s32 value, R7uObj_003d1b24_object2 *object2);
void r7u_scene_003d1b3c(s32 value, R7uObj_003d1b3c_object2 *object2);
void r7u_scene_003d1b54(s32 value, R7uObj_003d1b54_object2 *object2);
void r7u_scene_003d1b6c(u32 value, R7uObj_003d1b6c_object2 *object2, s32 value3);
void r7u_scene_003d1bec(s32 value, R7uObj_003d1bec_object2 *object2);
void r7u_scene_003d1c04(u32 value, R7uObj_003d1c04_object2 *object2, s32 value3);
void r7u_scene_003d1c88(u32 value, R7uObj_003d1c88_object2 *object2, s32 value3);
void r7u_scene_003d63cc(R7uObj_003d63cc_object *object);
void r7u_scene_003d63dc(R7uObj_003d63dc_object *object);

typedef void (*R7uFn_void_vp)(void *, void *, void *, void *, u32, float, float, u32, float, float);
typedef void (*R7uFn_void_vp_vp)(void *, void *);
typedef void (*R7uFn_void_void)(void);
typedef void (*R7uFn_void_vp_u32)(void *, u32);

typedef struct R7uObj_003c0ca8_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003c0ca8_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c0ca8_ptr, f_0) == 0x0, "R7uObj_003c0ca8_ptr.f_0");
_Static_assert(offsetof(R7uObj_003c0ca8_ptr, f_4) == 0x4, "R7uObj_003c0ca8_ptr.f_4");
#endif

typedef struct R7uObj_003c0ca8_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003c0ca8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c0ca8_object, f_0) == 0x0, "R7uObj_003c0ca8_object.f_0");
_Static_assert(offsetof(R7uObj_003c0ca8_object, f_4) == 0x4, "R7uObj_003c0ca8_object.f_4");
_Static_assert(offsetof(R7uObj_003c0ca8_object, f_8) == 0x8, "R7uObj_003c0ca8_object.f_8");
#endif

typedef struct R7uObj_003c0e30_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003c0e30_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c0e30_ptr, f_0) == 0x0, "R7uObj_003c0e30_ptr.f_0");
_Static_assert(offsetof(R7uObj_003c0e30_ptr, f_4) == 0x4, "R7uObj_003c0e30_ptr.f_4");
#endif

typedef struct R7uObj_003c0e30_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003c0e30_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c0e30_object, f_0) == 0x0, "R7uObj_003c0e30_object.f_0");
_Static_assert(offsetof(R7uObj_003c0e30_object, f_4) == 0x4, "R7uObj_003c0e30_object.f_4");
_Static_assert(offsetof(R7uObj_003c0e30_object, f_8) == 0x8, "R7uObj_003c0e30_object.f_8");
#endif

typedef struct R7uObj_003c0fb8_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003c0fb8_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c0fb8_ptr, f_0) == 0x0, "R7uObj_003c0fb8_ptr.f_0");
_Static_assert(offsetof(R7uObj_003c0fb8_ptr, f_4) == 0x4, "R7uObj_003c0fb8_ptr.f_4");
#endif

typedef struct R7uObj_003c0fb8_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003c0fb8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c0fb8_object, f_0) == 0x0, "R7uObj_003c0fb8_object.f_0");
_Static_assert(offsetof(R7uObj_003c0fb8_object, f_4) == 0x4, "R7uObj_003c0fb8_object.f_4");
_Static_assert(offsetof(R7uObj_003c0fb8_object, f_8) == 0x8, "R7uObj_003c0fb8_object.f_8");
#endif

typedef struct R7uObj_003c15dc_ptr {
    u32 f_0;
    u32 f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
} R7uObj_003c15dc_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c15dc_ptr, f_0) == 0x0, "R7uObj_003c15dc_ptr.f_0");
_Static_assert(offsetof(R7uObj_003c15dc_ptr, f_4) == 0x4, "R7uObj_003c15dc_ptr.f_4");
_Static_assert(offsetof(R7uObj_003c15dc_ptr, f_8) == 0x8, "R7uObj_003c15dc_ptr.f_8");
_Static_assert(offsetof(R7uObj_003c15dc_ptr, f_c) == 0xc, "R7uObj_003c15dc_ptr.f_c");
_Static_assert(offsetof(R7uObj_003c15dc_ptr, f_10) == 0x10, "R7uObj_003c15dc_ptr.f_10");
#endif

typedef struct R7uObj_003c15dc_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003c15dc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c15dc_object, f_0) == 0x0, "R7uObj_003c15dc_object.f_0");
_Static_assert(offsetof(R7uObj_003c15dc_object, f_4) == 0x4, "R7uObj_003c15dc_object.f_4");
_Static_assert(offsetof(R7uObj_003c15dc_object, f_8) == 0x8, "R7uObj_003c15dc_object.f_8");
#endif

typedef struct R7uObj_003c1ce0_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    u32 f_c;
    u32 f_10;
    GT_PTR32(void) f_14;
} R7uObj_003c1ce0_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c1ce0_ptr, f_0) == 0x0, "R7uObj_003c1ce0_ptr.f_0");
_Static_assert(offsetof(R7uObj_003c1ce0_ptr, f_4) == 0x4, "R7uObj_003c1ce0_ptr.f_4");
_Static_assert(offsetof(R7uObj_003c1ce0_ptr, f_8) == 0x8, "R7uObj_003c1ce0_ptr.f_8");
_Static_assert(offsetof(R7uObj_003c1ce0_ptr, f_c) == 0xc, "R7uObj_003c1ce0_ptr.f_c");
_Static_assert(offsetof(R7uObj_003c1ce0_ptr, f_10) == 0x10, "R7uObj_003c1ce0_ptr.f_10");
_Static_assert(offsetof(R7uObj_003c1ce0_ptr, f_14) == 0x14, "R7uObj_003c1ce0_ptr.f_14");
#endif

typedef struct R7uObj_003c1ce0_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003c1ce0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c1ce0_object, f_0) == 0x0, "R7uObj_003c1ce0_object.f_0");
_Static_assert(offsetof(R7uObj_003c1ce0_object, f_4) == 0x4, "R7uObj_003c1ce0_object.f_4");
_Static_assert(offsetof(R7uObj_003c1ce0_object, f_8) == 0x8, "R7uObj_003c1ce0_object.f_8");
#endif

typedef struct R7uObj_003c22ec_ptr {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    GT_PTR32(void) f_10;
} R7uObj_003c22ec_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c22ec_ptr, f_0) == 0x0, "R7uObj_003c22ec_ptr.f_0");
_Static_assert(offsetof(R7uObj_003c22ec_ptr, f_4) == 0x4, "R7uObj_003c22ec_ptr.f_4");
_Static_assert(offsetof(R7uObj_003c22ec_ptr, f_8) == 0x8, "R7uObj_003c22ec_ptr.f_8");
_Static_assert(offsetof(R7uObj_003c22ec_ptr, f_c) == 0xc, "R7uObj_003c22ec_ptr.f_c");
_Static_assert(offsetof(R7uObj_003c22ec_ptr, f_10) == 0x10, "R7uObj_003c22ec_ptr.f_10");
#endif

typedef struct R7uObj_003c22ec_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003c22ec_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c22ec_object, f_0) == 0x0, "R7uObj_003c22ec_object.f_0");
_Static_assert(offsetof(R7uObj_003c22ec_object, f_4) == 0x4, "R7uObj_003c22ec_object.f_4");
_Static_assert(offsetof(R7uObj_003c22ec_object, f_8) == 0x8, "R7uObj_003c22ec_object.f_8");
#endif

typedef struct R7uObj_003c3138_object {
    GT_PTR32(void) f_0;
    u8 pad_4[16];
    GT_PTR32(void) f_14;
} R7uObj_003c3138_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c3138_object, f_0) == 0x0, "R7uObj_003c3138_object.f_0");
_Static_assert(offsetof(R7uObj_003c3138_object, f_14) == 0x14, "R7uObj_003c3138_object.f_14");
#endif

typedef struct R7uObj_003c3138_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003c3138_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c3138_ptr, f_0) == 0x0, "R7uObj_003c3138_ptr.f_0");
_Static_assert(offsetof(R7uObj_003c3138_ptr, f_4) == 0x4, "R7uObj_003c3138_ptr.f_4");
_Static_assert(offsetof(R7uObj_003c3138_ptr, f_8) == 0x8, "R7uObj_003c3138_ptr.f_8");
#endif

typedef struct R7uObj_003c31e0_object {
    GT_PTR32(void) f_0;
    u8 pad_4[16];
    GT_PTR32(void) f_14;
} R7uObj_003c31e0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c31e0_object, f_0) == 0x0, "R7uObj_003c31e0_object.f_0");
_Static_assert(offsetof(R7uObj_003c31e0_object, f_14) == 0x14, "R7uObj_003c31e0_object.f_14");
#endif

typedef struct R7uObj_003c31e0_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003c31e0_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c31e0_ptr, f_0) == 0x0, "R7uObj_003c31e0_ptr.f_0");
_Static_assert(offsetof(R7uObj_003c31e0_ptr, f_4) == 0x4, "R7uObj_003c31e0_ptr.f_4");
_Static_assert(offsetof(R7uObj_003c31e0_ptr, f_8) == 0x8, "R7uObj_003c31e0_ptr.f_8");
#endif

typedef struct R7uObj_003c328c_object2 {
    s32 f_0;
} R7uObj_003c328c_object2;

_Static_assert(offsetof(R7uObj_003c328c_object2, f_0) == 0x0, "R7uObj_003c328c_object2.f_0");

typedef struct R7uObj_003c328c_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003c328c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c328c_object, f_0) == 0x0, "R7uObj_003c328c_object.f_0");
_Static_assert(offsetof(R7uObj_003c328c_object, f_4) == 0x4, "R7uObj_003c328c_object.f_4");
#endif

typedef struct R7uObj_003c328c_ptr8 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003c328c_ptr8;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c328c_ptr8, f_0) == 0x0, "R7uObj_003c328c_ptr8.f_0");
_Static_assert(offsetof(R7uObj_003c328c_ptr8, f_4) == 0x4, "R7uObj_003c328c_ptr8.f_4");
#endif

typedef struct R7uObj_003c328c_tmp6 {
    u8 pad_0[104];
    s32 f_68;
    u8 pad_6c[44];
    GT_PTR32(void) f_98;
} R7uObj_003c328c_tmp6;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c328c_tmp6, f_68) == 0x68, "R7uObj_003c328c_tmp6.f_68");
_Static_assert(offsetof(R7uObj_003c328c_tmp6, f_98) == 0x98, "R7uObj_003c328c_tmp6.f_98");
#endif

typedef struct R7uObj_003c328c_object3 {
    GT_PTR32(void) f_0;
} R7uObj_003c328c_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c328c_object3, f_0) == 0x0, "R7uObj_003c328c_object3.f_0");
#endif

typedef struct R7uObj_003c328c_ptr {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
} R7uObj_003c328c_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c328c_ptr, f_0) == 0x0, "R7uObj_003c328c_ptr.f_0");
_Static_assert(offsetof(R7uObj_003c328c_ptr, f_8) == 0x8, "R7uObj_003c328c_ptr.f_8");
#endif

typedef struct R7uObj_003c328c_ptr2 {
    u32 f_0;
} R7uObj_003c328c_ptr2;

_Static_assert(offsetof(R7uObj_003c328c_ptr2, f_0) == 0x0, "R7uObj_003c328c_ptr2.f_0");

typedef struct R7uObj_003c328c_ptr4 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003c328c_ptr4;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c328c_ptr4, f_0) == 0x0, "R7uObj_003c328c_ptr4.f_0");
_Static_assert(offsetof(R7uObj_003c328c_ptr4, f_4) == 0x4, "R7uObj_003c328c_ptr4.f_4");
_Static_assert(offsetof(R7uObj_003c328c_ptr4, f_8) == 0x8, "R7uObj_003c328c_ptr4.f_8");
#endif

typedef struct R7uObj_003c328c_ptr3 {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
} R7uObj_003c328c_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c328c_ptr3, f_0) == 0x0, "R7uObj_003c328c_ptr3.f_0");
_Static_assert(offsetof(R7uObj_003c328c_ptr3, f_8) == 0x8, "R7uObj_003c328c_ptr3.f_8");
#endif

typedef struct R7uObj_003c328c_ptr7 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
} R7uObj_003c328c_ptr7;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c328c_ptr7, f_0) == 0x0, "R7uObj_003c328c_ptr7.f_0");
_Static_assert(offsetof(R7uObj_003c328c_ptr7, f_4) == 0x4, "R7uObj_003c328c_ptr7.f_4");
_Static_assert(offsetof(R7uObj_003c328c_ptr7, f_8) == 0x8, "R7uObj_003c328c_ptr7.f_8");
_Static_assert(offsetof(R7uObj_003c328c_ptr7, f_c) == 0xc, "R7uObj_003c328c_ptr7.f_c");
_Static_assert(offsetof(R7uObj_003c328c_ptr7, f_10) == 0x10, "R7uObj_003c328c_ptr7.f_10");
_Static_assert(offsetof(R7uObj_003c328c_ptr7, f_14) == 0x14, "R7uObj_003c328c_ptr7.f_14");
#endif

typedef struct R7uObj_003c328c_ptr6 {
    GT_PTR32(void) f_0;
    u8 pad_4[8];
    GT_PTR32(void) f_c;
} R7uObj_003c328c_ptr6;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c328c_ptr6, f_0) == 0x0, "R7uObj_003c328c_ptr6.f_0");
_Static_assert(offsetof(R7uObj_003c328c_ptr6, f_c) == 0xc, "R7uObj_003c328c_ptr6.f_c");
#endif

typedef struct R7uObj_003c3744_ptr {
    GT_PTR32(void) f_0;
    u32 f_4;
    GT_PTR32(void) f_8;
} R7uObj_003c3744_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c3744_ptr, f_0) == 0x0, "R7uObj_003c3744_ptr.f_0");
_Static_assert(offsetof(R7uObj_003c3744_ptr, f_4) == 0x4, "R7uObj_003c3744_ptr.f_4");
_Static_assert(offsetof(R7uObj_003c3744_ptr, f_8) == 0x8, "R7uObj_003c3744_ptr.f_8");
#endif

typedef struct R7uObj_003c3744_object3 {
    u32 f_0;
} R7uObj_003c3744_object3;

_Static_assert(offsetof(R7uObj_003c3744_object3, f_0) == 0x0, "R7uObj_003c3744_object3.f_0");

typedef struct R7uObj_003c3744_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003c3744_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c3744_object, f_0) == 0x0, "R7uObj_003c3744_object.f_0");
_Static_assert(offsetof(R7uObj_003c3744_object, f_4) == 0x4, "R7uObj_003c3744_object.f_4");
#endif

typedef struct R7uObj_003c3744_ptr2 {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    GT_PTR32(void) f_c;
} R7uObj_003c3744_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c3744_ptr2, f_0) == 0x0, "R7uObj_003c3744_ptr2.f_0");
_Static_assert(offsetof(R7uObj_003c3744_ptr2, f_4) == 0x4, "R7uObj_003c3744_ptr2.f_4");
_Static_assert(offsetof(R7uObj_003c3744_ptr2, f_8) == 0x8, "R7uObj_003c3744_ptr2.f_8");
_Static_assert(offsetof(R7uObj_003c3744_ptr2, f_c) == 0xc, "R7uObj_003c3744_ptr2.f_c");
#endif

typedef struct R7uObj_003c37f4_object {
    GT_PTR32(void) f_0;
    u8 pad_4[16];
    GT_PTR32(void) f_14;
} R7uObj_003c37f4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c37f4_object, f_0) == 0x0, "R7uObj_003c37f4_object.f_0");
_Static_assert(offsetof(R7uObj_003c37f4_object, f_14) == 0x14, "R7uObj_003c37f4_object.f_14");
#endif

typedef struct R7uObj_003c37f4_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003c37f4_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c37f4_ptr, f_0) == 0x0, "R7uObj_003c37f4_ptr.f_0");
_Static_assert(offsetof(R7uObj_003c37f4_ptr, f_4) == 0x4, "R7uObj_003c37f4_ptr.f_4");
_Static_assert(offsetof(R7uObj_003c37f4_ptr, f_8) == 0x8, "R7uObj_003c37f4_ptr.f_8");
#endif

typedef struct R7uObj_003c389c_object {
    GT_PTR32(void) f_0;
    u8 pad_4[16];
    GT_PTR32(void) f_14;
} R7uObj_003c389c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c389c_object, f_0) == 0x0, "R7uObj_003c389c_object.f_0");
_Static_assert(offsetof(R7uObj_003c389c_object, f_14) == 0x14, "R7uObj_003c389c_object.f_14");
#endif

typedef struct R7uObj_003c389c_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003c389c_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c389c_ptr, f_0) == 0x0, "R7uObj_003c389c_ptr.f_0");
_Static_assert(offsetof(R7uObj_003c389c_ptr, f_4) == 0x4, "R7uObj_003c389c_ptr.f_4");
_Static_assert(offsetof(R7uObj_003c389c_ptr, f_8) == 0x8, "R7uObj_003c389c_ptr.f_8");
#endif

typedef struct R7uObj_003c57c8_object {
    GT_PTR32(void) f_0;
    u8 pad_4[12];
    GT_PTR32(void) f_10;
} R7uObj_003c57c8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c57c8_object, f_0) == 0x0, "R7uObj_003c57c8_object.f_0");
_Static_assert(offsetof(R7uObj_003c57c8_object, f_10) == 0x10, "R7uObj_003c57c8_object.f_10");
#endif

typedef struct R7uObj_003c57c8_tmp {
    u8 pad_0[44];
    GT_PTR32(void) f_2c;
    s8 f_30;
    u8 pad_31[3];
    GT_PTR32(void) f_34;
    GT_PTR32(void) f_38;
} R7uObj_003c57c8_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c57c8_tmp, f_2c) == 0x2c, "R7uObj_003c57c8_tmp.f_2c");
_Static_assert(offsetof(R7uObj_003c57c8_tmp, f_30) == 0x30, "R7uObj_003c57c8_tmp.f_30");
_Static_assert(offsetof(R7uObj_003c57c8_tmp, f_34) == 0x34, "R7uObj_003c57c8_tmp.f_34");
_Static_assert(offsetof(R7uObj_003c57c8_tmp, f_38) == 0x38, "R7uObj_003c57c8_tmp.f_38");
#endif

typedef struct R7uObj_003c57c8_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003c57c8_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c57c8_ptr2, f_0) == 0x0, "R7uObj_003c57c8_ptr2.f_0");
#endif

typedef struct R7uObj_003c57c8_ptr3 {
    GT_PTR32(void) f_0;
} R7uObj_003c57c8_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c57c8_ptr3, f_0) == 0x0, "R7uObj_003c57c8_ptr3.f_0");
#endif

typedef struct R7uObj_003c58fc_object {
    GT_PTR32(void) f_0;
    u8 pad_4[12];
    GT_PTR32(void) f_10;
} R7uObj_003c58fc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c58fc_object, f_0) == 0x0, "R7uObj_003c58fc_object.f_0");
_Static_assert(offsetof(R7uObj_003c58fc_object, f_10) == 0x10, "R7uObj_003c58fc_object.f_10");
#endif

typedef struct R7uObj_003c58fc_tmp {
    u8 pad_0[44];
    GT_PTR32(void) f_2c;
    s8 f_30;
    u8 pad_31[3];
    GT_PTR32(void) f_34;
    GT_PTR32(void) f_38;
} R7uObj_003c58fc_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c58fc_tmp, f_2c) == 0x2c, "R7uObj_003c58fc_tmp.f_2c");
_Static_assert(offsetof(R7uObj_003c58fc_tmp, f_30) == 0x30, "R7uObj_003c58fc_tmp.f_30");
_Static_assert(offsetof(R7uObj_003c58fc_tmp, f_34) == 0x34, "R7uObj_003c58fc_tmp.f_34");
_Static_assert(offsetof(R7uObj_003c58fc_tmp, f_38) == 0x38, "R7uObj_003c58fc_tmp.f_38");
#endif

typedef struct R7uObj_003c58fc_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003c58fc_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c58fc_ptr2, f_0) == 0x0, "R7uObj_003c58fc_ptr2.f_0");
#endif

typedef struct R7uObj_003c58fc_ptr3 {
    GT_PTR32(void) f_0;
} R7uObj_003c58fc_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c58fc_ptr3, f_0) == 0x0, "R7uObj_003c58fc_ptr3.f_0");
#endif

typedef struct R7uObj_003c5a34_ptr {
    GT_PTR32(void) f_0;
    u8 pad_4[28];
    GT_PTR32(void) f_20;
    GT_PTR32(void) f_24;
    GT_PTR32(void) f_28;
    GT_PTR32(void) f_2c;
    s32 f_30;
    GT_PTR32(void) f_34;
    s32 f_38;
    u8 pad_3c[68];
    GT_PTR32(void) f_80;
    GT_PTR32(void) f_84;
    GT_PTR32(void) f_88;
    GT_PTR32(void) f_8c;
    u8 pad_90[4];
    GT_PTR32(void) f_94;
    GT_PTR32(void) f_98;
    GT_PTR32(void) f_9c;
    GT_PTR32(void) f_a0;
} R7uObj_003c5a34_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c5a34_ptr, f_0) == 0x0, "R7uObj_003c5a34_ptr.f_0");
_Static_assert(offsetof(R7uObj_003c5a34_ptr, f_20) == 0x20, "R7uObj_003c5a34_ptr.f_20");
_Static_assert(offsetof(R7uObj_003c5a34_ptr, f_24) == 0x24, "R7uObj_003c5a34_ptr.f_24");
_Static_assert(offsetof(R7uObj_003c5a34_ptr, f_28) == 0x28, "R7uObj_003c5a34_ptr.f_28");
_Static_assert(offsetof(R7uObj_003c5a34_ptr, f_2c) == 0x2c, "R7uObj_003c5a34_ptr.f_2c");
_Static_assert(offsetof(R7uObj_003c5a34_ptr, f_30) == 0x30, "R7uObj_003c5a34_ptr.f_30");
_Static_assert(offsetof(R7uObj_003c5a34_ptr, f_34) == 0x34, "R7uObj_003c5a34_ptr.f_34");
_Static_assert(offsetof(R7uObj_003c5a34_ptr, f_38) == 0x38, "R7uObj_003c5a34_ptr.f_38");
_Static_assert(offsetof(R7uObj_003c5a34_ptr, f_80) == 0x80, "R7uObj_003c5a34_ptr.f_80");
_Static_assert(offsetof(R7uObj_003c5a34_ptr, f_84) == 0x84, "R7uObj_003c5a34_ptr.f_84");
_Static_assert(offsetof(R7uObj_003c5a34_ptr, f_88) == 0x88, "R7uObj_003c5a34_ptr.f_88");
_Static_assert(offsetof(R7uObj_003c5a34_ptr, f_8c) == 0x8c, "R7uObj_003c5a34_ptr.f_8c");
_Static_assert(offsetof(R7uObj_003c5a34_ptr, f_94) == 0x94, "R7uObj_003c5a34_ptr.f_94");
_Static_assert(offsetof(R7uObj_003c5a34_ptr, f_98) == 0x98, "R7uObj_003c5a34_ptr.f_98");
_Static_assert(offsetof(R7uObj_003c5a34_ptr, f_9c) == 0x9c, "R7uObj_003c5a34_ptr.f_9c");
_Static_assert(offsetof(R7uObj_003c5a34_ptr, f_a0) == 0xa0, "R7uObj_003c5a34_ptr.f_a0");
#endif

typedef struct R7uObj_003c5a34_object5 {
    GT_PTR32(void) f_0;
} R7uObj_003c5a34_object5;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c5a34_object5, f_0) == 0x0, "R7uObj_003c5a34_object5.f_0");
#endif

typedef struct R7uObj_003c5a34_tmp3 {
    u8 pad_0[44];
    GT_PTR32(void) f_2c;
    s8 f_30;
    u8 pad_31[3];
    GT_PTR32(void) f_34;
    GT_PTR32(void) f_38;
} R7uObj_003c5a34_tmp3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c5a34_tmp3, f_2c) == 0x2c, "R7uObj_003c5a34_tmp3.f_2c");
_Static_assert(offsetof(R7uObj_003c5a34_tmp3, f_30) == 0x30, "R7uObj_003c5a34_tmp3.f_30");
_Static_assert(offsetof(R7uObj_003c5a34_tmp3, f_34) == 0x34, "R7uObj_003c5a34_tmp3.f_34");
_Static_assert(offsetof(R7uObj_003c5a34_tmp3, f_38) == 0x38, "R7uObj_003c5a34_tmp3.f_38");
#endif

typedef struct R7uObj_003c5a34_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003c5a34_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c5a34_object, f_0) == 0x0, "R7uObj_003c5a34_object.f_0");
_Static_assert(offsetof(R7uObj_003c5a34_object, f_4) == 0x4, "R7uObj_003c5a34_object.f_4");
#endif

typedef struct R7uObj_003c5a34_ptr2 {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
} R7uObj_003c5a34_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c5a34_ptr2, f_0) == 0x0, "R7uObj_003c5a34_ptr2.f_0");
_Static_assert(offsetof(R7uObj_003c5a34_ptr2, f_4) == 0x4, "R7uObj_003c5a34_ptr2.f_4");
_Static_assert(offsetof(R7uObj_003c5a34_ptr2, f_8) == 0x8, "R7uObj_003c5a34_ptr2.f_8");
_Static_assert(offsetof(R7uObj_003c5a34_ptr2, f_c) == 0xc, "R7uObj_003c5a34_ptr2.f_c");
_Static_assert(offsetof(R7uObj_003c5a34_ptr2, f_10) == 0x10, "R7uObj_003c5a34_ptr2.f_10");
#endif

typedef struct R7uObj_003c5a34_ptr4 {
    s32 f_0;
} R7uObj_003c5a34_ptr4;

_Static_assert(offsetof(R7uObj_003c5a34_ptr4, f_0) == 0x0, "R7uObj_003c5a34_ptr4.f_0");

typedef struct R7uObj_003c5a34_ptr5 {
    GT_PTR32(void) f_0;
} R7uObj_003c5a34_ptr5;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c5a34_ptr5, f_0) == 0x0, "R7uObj_003c5a34_ptr5.f_0");
#endif

typedef struct R7uObj_003c7df4_ptr {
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
    GT_PTR32(void) f_28;
} R7uObj_003c7df4_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c7df4_ptr, f_0) == 0x0, "R7uObj_003c7df4_ptr.f_0");
_Static_assert(offsetof(R7uObj_003c7df4_ptr, f_4) == 0x4, "R7uObj_003c7df4_ptr.f_4");
_Static_assert(offsetof(R7uObj_003c7df4_ptr, f_8) == 0x8, "R7uObj_003c7df4_ptr.f_8");
_Static_assert(offsetof(R7uObj_003c7df4_ptr, f_c) == 0xc, "R7uObj_003c7df4_ptr.f_c");
_Static_assert(offsetof(R7uObj_003c7df4_ptr, f_10) == 0x10, "R7uObj_003c7df4_ptr.f_10");
_Static_assert(offsetof(R7uObj_003c7df4_ptr, f_14) == 0x14, "R7uObj_003c7df4_ptr.f_14");
_Static_assert(offsetof(R7uObj_003c7df4_ptr, f_18) == 0x18, "R7uObj_003c7df4_ptr.f_18");
_Static_assert(offsetof(R7uObj_003c7df4_ptr, f_1c) == 0x1c, "R7uObj_003c7df4_ptr.f_1c");
_Static_assert(offsetof(R7uObj_003c7df4_ptr, f_20) == 0x20, "R7uObj_003c7df4_ptr.f_20");
_Static_assert(offsetof(R7uObj_003c7df4_ptr, f_24) == 0x24, "R7uObj_003c7df4_ptr.f_24");
_Static_assert(offsetof(R7uObj_003c7df4_ptr, f_28) == 0x28, "R7uObj_003c7df4_ptr.f_28");
#endif

typedef struct R7uObj_003c7df4_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003c7df4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c7df4_object, f_0) == 0x0, "R7uObj_003c7df4_object.f_0");
_Static_assert(offsetof(R7uObj_003c7df4_object, f_4) == 0x4, "R7uObj_003c7df4_object.f_4");
_Static_assert(offsetof(R7uObj_003c7df4_object, f_8) == 0x8, "R7uObj_003c7df4_object.f_8");
#endif

typedef struct R7uObj_003c8a54_tmp {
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
    u32 f_3ec;
    u32 f_3f0;
    u32 f_3f4;
    u32 f_3f8;
    u32 f_3fc;
    u32 f_400;
    u32 f_404;
    u32 f_408;
    u32 f_40c;
    u32 f_410;
    u32 f_414;
    u32 f_418;
    u32 f_41c;
    u32 f_420;
    GT_PTR32(void) f_424;
    GT_PTR32(void) f_428;
    GT_PTR32(void) f_42c;
    u32 f_430;
    u32 f_434;
    u8 pad_438[100];
    u32 f_49c;
    u32 f_4a0;
    GT_PTR32(void) f_4a4;
    GT_PTR32(void) f_4a8;
    GT_PTR32(void) f_4ac;
} R7uObj_003c8a54_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c8a54_tmp, f_4) == 0x4, "R7uObj_003c8a54_tmp.f_4");
_Static_assert(offsetof(R7uObj_003c8a54_tmp, f_8) == 0x8, "R7uObj_003c8a54_tmp.f_8");
_Static_assert(offsetof(R7uObj_003c8a54_tmp, f_c) == 0xc, "R7uObj_003c8a54_tmp.f_c");
_Static_assert(offsetof(R7uObj_003c8a54_tmp, f_10) == 0x10, "R7uObj_003c8a54_tmp.f_10");
_Static_assert(offsetof(R7uObj_003c8a54_tmp, f_14) == 0x14, "R7uObj_003c8a54_tmp.f_14");
_Static_assert(offsetof(R7uObj_003c8a54_tmp, f_18) == 0x18, "R7uObj_003c8a54_tmp.f_18");
_Static_assert(offsetof(R7uObj_003c8a54_tmp, f_1c) == 0x1c, "R7uObj_003c8a54_tmp.f_1c");
_Static_assert(offsetof(R7uObj_003c8a54_tmp, f_30) == 0x30, "R7uObj_003c8a54_tmp.f_30");
_Static_assert(offsetof(R7uObj_003c8a54_tmp, f_34) == 0x34, "R7uObj_003c8a54_tmp.f_34");
_Static_assert(offsetof(R7uObj_003c8a54_tmp, f_38) == 0x38, "R7uObj_003c8a54_tmp.f_38");
_Static_assert(offsetof(R7uObj_003c8a54_tmp, f_3ec) == 0x3ec, "R7uObj_003c8a54_tmp.f_3ec");
_Static_assert(offsetof(R7uObj_003c8a54_tmp, f_3f0) == 0x3f0, "R7uObj_003c8a54_tmp.f_3f0");
_Static_assert(offsetof(R7uObj_003c8a54_tmp, f_3f4) == 0x3f4, "R7uObj_003c8a54_tmp.f_3f4");
_Static_assert(offsetof(R7uObj_003c8a54_tmp, f_3f8) == 0x3f8, "R7uObj_003c8a54_tmp.f_3f8");
_Static_assert(offsetof(R7uObj_003c8a54_tmp, f_3fc) == 0x3fc, "R7uObj_003c8a54_tmp.f_3fc");
_Static_assert(offsetof(R7uObj_003c8a54_tmp, f_400) == 0x400, "R7uObj_003c8a54_tmp.f_400");
_Static_assert(offsetof(R7uObj_003c8a54_tmp, f_404) == 0x404, "R7uObj_003c8a54_tmp.f_404");
_Static_assert(offsetof(R7uObj_003c8a54_tmp, f_408) == 0x408, "R7uObj_003c8a54_tmp.f_408");
_Static_assert(offsetof(R7uObj_003c8a54_tmp, f_40c) == 0x40c, "R7uObj_003c8a54_tmp.f_40c");
_Static_assert(offsetof(R7uObj_003c8a54_tmp, f_410) == 0x410, "R7uObj_003c8a54_tmp.f_410");
_Static_assert(offsetof(R7uObj_003c8a54_tmp, f_414) == 0x414, "R7uObj_003c8a54_tmp.f_414");
_Static_assert(offsetof(R7uObj_003c8a54_tmp, f_418) == 0x418, "R7uObj_003c8a54_tmp.f_418");
_Static_assert(offsetof(R7uObj_003c8a54_tmp, f_41c) == 0x41c, "R7uObj_003c8a54_tmp.f_41c");
_Static_assert(offsetof(R7uObj_003c8a54_tmp, f_420) == 0x420, "R7uObj_003c8a54_tmp.f_420");
_Static_assert(offsetof(R7uObj_003c8a54_tmp, f_424) == 0x424, "R7uObj_003c8a54_tmp.f_424");
_Static_assert(offsetof(R7uObj_003c8a54_tmp, f_428) == 0x428, "R7uObj_003c8a54_tmp.f_428");
_Static_assert(offsetof(R7uObj_003c8a54_tmp, f_42c) == 0x42c, "R7uObj_003c8a54_tmp.f_42c");
_Static_assert(offsetof(R7uObj_003c8a54_tmp, f_430) == 0x430, "R7uObj_003c8a54_tmp.f_430");
_Static_assert(offsetof(R7uObj_003c8a54_tmp, f_434) == 0x434, "R7uObj_003c8a54_tmp.f_434");
_Static_assert(offsetof(R7uObj_003c8a54_tmp, f_49c) == 0x49c, "R7uObj_003c8a54_tmp.f_49c");
_Static_assert(offsetof(R7uObj_003c8a54_tmp, f_4a0) == 0x4a0, "R7uObj_003c8a54_tmp.f_4a0");
_Static_assert(offsetof(R7uObj_003c8a54_tmp, f_4a4) == 0x4a4, "R7uObj_003c8a54_tmp.f_4a4");
_Static_assert(offsetof(R7uObj_003c8a54_tmp, f_4a8) == 0x4a8, "R7uObj_003c8a54_tmp.f_4a8");
_Static_assert(offsetof(R7uObj_003c8a54_tmp, f_4ac) == 0x4ac, "R7uObj_003c8a54_tmp.f_4ac");
#endif

typedef struct R7uObj_003c8a54_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003c8a54_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c8a54_object, f_0) == 0x0, "R7uObj_003c8a54_object.f_0");
_Static_assert(offsetof(R7uObj_003c8a54_object, f_4) == 0x4, "R7uObj_003c8a54_object.f_4");
_Static_assert(offsetof(R7uObj_003c8a54_object, f_8) == 0x8, "R7uObj_003c8a54_object.f_8");
#endif

typedef struct R7uObj_003c8de4_object {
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
} R7uObj_003c8de4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c8de4_object, f_0) == 0x0, "R7uObj_003c8de4_object.f_0");
_Static_assert(offsetof(R7uObj_003c8de4_object, f_4) == 0x4, "R7uObj_003c8de4_object.f_4");
_Static_assert(offsetof(R7uObj_003c8de4_object, f_c) == 0xc, "R7uObj_003c8de4_object.f_c");
_Static_assert(offsetof(R7uObj_003c8de4_object, f_14) == 0x14, "R7uObj_003c8de4_object.f_14");
_Static_assert(offsetof(R7uObj_003c8de4_object, f_1c) == 0x1c, "R7uObj_003c8de4_object.f_1c");
_Static_assert(offsetof(R7uObj_003c8de4_object, f_2c) == 0x2c, "R7uObj_003c8de4_object.f_2c");
_Static_assert(offsetof(R7uObj_003c8de4_object, f_38) == 0x38, "R7uObj_003c8de4_object.f_38");
_Static_assert(offsetof(R7uObj_003c8de4_object, f_3c) == 0x3c, "R7uObj_003c8de4_object.f_3c");
_Static_assert(offsetof(R7uObj_003c8de4_object, f_6c) == 0x6c, "R7uObj_003c8de4_object.f_6c");
_Static_assert(offsetof(R7uObj_003c8de4_object, f_70) == 0x70, "R7uObj_003c8de4_object.f_70");
_Static_assert(offsetof(R7uObj_003c8de4_object, f_74) == 0x74, "R7uObj_003c8de4_object.f_74");
_Static_assert(offsetof(R7uObj_003c8de4_object, f_528) == 0x528, "R7uObj_003c8de4_object.f_528");
_Static_assert(offsetof(R7uObj_003c8de4_object, f_52c) == 0x52c, "R7uObj_003c8de4_object.f_52c");
_Static_assert(offsetof(R7uObj_003c8de4_object, f_53c) == 0x53c, "R7uObj_003c8de4_object.f_53c");
#endif

typedef struct R7uObj_003c8de4_tmp {
    u8 pad_0[44];
    GT_PTR32(void) f_2c;
    GT_PTR32(void) f_30;
    GT_PTR32(void) f_34;
    GT_PTR32(void) f_38;
} R7uObj_003c8de4_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c8de4_tmp, f_2c) == 0x2c, "R7uObj_003c8de4_tmp.f_2c");
_Static_assert(offsetof(R7uObj_003c8de4_tmp, f_30) == 0x30, "R7uObj_003c8de4_tmp.f_30");
_Static_assert(offsetof(R7uObj_003c8de4_tmp, f_34) == 0x34, "R7uObj_003c8de4_tmp.f_34");
_Static_assert(offsetof(R7uObj_003c8de4_tmp, f_38) == 0x38, "R7uObj_003c8de4_tmp.f_38");
#endif

typedef struct R7uObj_003c8de4_ptr3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003c8de4_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c8de4_ptr3, f_0) == 0x0, "R7uObj_003c8de4_ptr3.f_0");
_Static_assert(offsetof(R7uObj_003c8de4_ptr3, f_4) == 0x4, "R7uObj_003c8de4_ptr3.f_4");
_Static_assert(offsetof(R7uObj_003c8de4_ptr3, f_8) == 0x8, "R7uObj_003c8de4_ptr3.f_8");
#endif

typedef struct R7uObj_003c8de4_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003c8de4_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c8de4_ptr2, f_0) == 0x0, "R7uObj_003c8de4_ptr2.f_0");
#endif

typedef struct R7uObj_003c9250_object {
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
} R7uObj_003c9250_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c9250_object, f_0) == 0x0, "R7uObj_003c9250_object.f_0");
_Static_assert(offsetof(R7uObj_003c9250_object, f_4) == 0x4, "R7uObj_003c9250_object.f_4");
_Static_assert(offsetof(R7uObj_003c9250_object, f_c) == 0xc, "R7uObj_003c9250_object.f_c");
_Static_assert(offsetof(R7uObj_003c9250_object, f_14) == 0x14, "R7uObj_003c9250_object.f_14");
_Static_assert(offsetof(R7uObj_003c9250_object, f_1c) == 0x1c, "R7uObj_003c9250_object.f_1c");
_Static_assert(offsetof(R7uObj_003c9250_object, f_2c) == 0x2c, "R7uObj_003c9250_object.f_2c");
_Static_assert(offsetof(R7uObj_003c9250_object, f_38) == 0x38, "R7uObj_003c9250_object.f_38");
_Static_assert(offsetof(R7uObj_003c9250_object, f_3c) == 0x3c, "R7uObj_003c9250_object.f_3c");
_Static_assert(offsetof(R7uObj_003c9250_object, f_6c) == 0x6c, "R7uObj_003c9250_object.f_6c");
_Static_assert(offsetof(R7uObj_003c9250_object, f_70) == 0x70, "R7uObj_003c9250_object.f_70");
_Static_assert(offsetof(R7uObj_003c9250_object, f_74) == 0x74, "R7uObj_003c9250_object.f_74");
_Static_assert(offsetof(R7uObj_003c9250_object, f_528) == 0x528, "R7uObj_003c9250_object.f_528");
_Static_assert(offsetof(R7uObj_003c9250_object, f_52c) == 0x52c, "R7uObj_003c9250_object.f_52c");
_Static_assert(offsetof(R7uObj_003c9250_object, f_53c) == 0x53c, "R7uObj_003c9250_object.f_53c");
#endif

typedef struct R7uObj_003c9250_tmp {
    u8 pad_0[44];
    GT_PTR32(void) f_2c;
    GT_PTR32(void) f_30;
    GT_PTR32(void) f_34;
    GT_PTR32(void) f_38;
} R7uObj_003c9250_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c9250_tmp, f_2c) == 0x2c, "R7uObj_003c9250_tmp.f_2c");
_Static_assert(offsetof(R7uObj_003c9250_tmp, f_30) == 0x30, "R7uObj_003c9250_tmp.f_30");
_Static_assert(offsetof(R7uObj_003c9250_tmp, f_34) == 0x34, "R7uObj_003c9250_tmp.f_34");
_Static_assert(offsetof(R7uObj_003c9250_tmp, f_38) == 0x38, "R7uObj_003c9250_tmp.f_38");
#endif

typedef struct R7uObj_003c9250_ptr3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003c9250_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c9250_ptr3, f_0) == 0x0, "R7uObj_003c9250_ptr3.f_0");
_Static_assert(offsetof(R7uObj_003c9250_ptr3, f_4) == 0x4, "R7uObj_003c9250_ptr3.f_4");
_Static_assert(offsetof(R7uObj_003c9250_ptr3, f_8) == 0x8, "R7uObj_003c9250_ptr3.f_8");
#endif

typedef struct R7uObj_003c9250_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003c9250_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c9250_ptr2, f_0) == 0x0, "R7uObj_003c9250_ptr2.f_0");
#endif

typedef struct R7uObj_003c96a8_object {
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
} R7uObj_003c96a8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c96a8_object, f_0) == 0x0, "R7uObj_003c96a8_object.f_0");
_Static_assert(offsetof(R7uObj_003c96a8_object, f_4) == 0x4, "R7uObj_003c96a8_object.f_4");
_Static_assert(offsetof(R7uObj_003c96a8_object, f_c) == 0xc, "R7uObj_003c96a8_object.f_c");
_Static_assert(offsetof(R7uObj_003c96a8_object, f_14) == 0x14, "R7uObj_003c96a8_object.f_14");
_Static_assert(offsetof(R7uObj_003c96a8_object, f_1c) == 0x1c, "R7uObj_003c96a8_object.f_1c");
_Static_assert(offsetof(R7uObj_003c96a8_object, f_2c) == 0x2c, "R7uObj_003c96a8_object.f_2c");
_Static_assert(offsetof(R7uObj_003c96a8_object, f_38) == 0x38, "R7uObj_003c96a8_object.f_38");
_Static_assert(offsetof(R7uObj_003c96a8_object, f_3c) == 0x3c, "R7uObj_003c96a8_object.f_3c");
_Static_assert(offsetof(R7uObj_003c96a8_object, f_6c) == 0x6c, "R7uObj_003c96a8_object.f_6c");
_Static_assert(offsetof(R7uObj_003c96a8_object, f_70) == 0x70, "R7uObj_003c96a8_object.f_70");
_Static_assert(offsetof(R7uObj_003c96a8_object, f_74) == 0x74, "R7uObj_003c96a8_object.f_74");
_Static_assert(offsetof(R7uObj_003c96a8_object, f_528) == 0x528, "R7uObj_003c96a8_object.f_528");
_Static_assert(offsetof(R7uObj_003c96a8_object, f_52c) == 0x52c, "R7uObj_003c96a8_object.f_52c");
_Static_assert(offsetof(R7uObj_003c96a8_object, f_53c) == 0x53c, "R7uObj_003c96a8_object.f_53c");
#endif

typedef struct R7uObj_003c96a8_tmp {
    u8 pad_0[44];
    GT_PTR32(void) f_2c;
    GT_PTR32(void) f_30;
    GT_PTR32(void) f_34;
    GT_PTR32(void) f_38;
} R7uObj_003c96a8_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c96a8_tmp, f_2c) == 0x2c, "R7uObj_003c96a8_tmp.f_2c");
_Static_assert(offsetof(R7uObj_003c96a8_tmp, f_30) == 0x30, "R7uObj_003c96a8_tmp.f_30");
_Static_assert(offsetof(R7uObj_003c96a8_tmp, f_34) == 0x34, "R7uObj_003c96a8_tmp.f_34");
_Static_assert(offsetof(R7uObj_003c96a8_tmp, f_38) == 0x38, "R7uObj_003c96a8_tmp.f_38");
#endif

typedef struct R7uObj_003c96a8_ptr3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003c96a8_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c96a8_ptr3, f_0) == 0x0, "R7uObj_003c96a8_ptr3.f_0");
_Static_assert(offsetof(R7uObj_003c96a8_ptr3, f_4) == 0x4, "R7uObj_003c96a8_ptr3.f_4");
_Static_assert(offsetof(R7uObj_003c96a8_ptr3, f_8) == 0x8, "R7uObj_003c96a8_ptr3.f_8");
#endif

typedef struct R7uObj_003c96a8_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003c96a8_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c96a8_ptr2, f_0) == 0x0, "R7uObj_003c96a8_ptr2.f_0");
#endif

typedef struct R7uObj_003c9b14_object {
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
} R7uObj_003c9b14_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c9b14_object, f_0) == 0x0, "R7uObj_003c9b14_object.f_0");
_Static_assert(offsetof(R7uObj_003c9b14_object, f_4) == 0x4, "R7uObj_003c9b14_object.f_4");
_Static_assert(offsetof(R7uObj_003c9b14_object, f_c) == 0xc, "R7uObj_003c9b14_object.f_c");
_Static_assert(offsetof(R7uObj_003c9b14_object, f_14) == 0x14, "R7uObj_003c9b14_object.f_14");
_Static_assert(offsetof(R7uObj_003c9b14_object, f_1c) == 0x1c, "R7uObj_003c9b14_object.f_1c");
_Static_assert(offsetof(R7uObj_003c9b14_object, f_2c) == 0x2c, "R7uObj_003c9b14_object.f_2c");
_Static_assert(offsetof(R7uObj_003c9b14_object, f_38) == 0x38, "R7uObj_003c9b14_object.f_38");
_Static_assert(offsetof(R7uObj_003c9b14_object, f_3c) == 0x3c, "R7uObj_003c9b14_object.f_3c");
_Static_assert(offsetof(R7uObj_003c9b14_object, f_6c) == 0x6c, "R7uObj_003c9b14_object.f_6c");
_Static_assert(offsetof(R7uObj_003c9b14_object, f_70) == 0x70, "R7uObj_003c9b14_object.f_70");
_Static_assert(offsetof(R7uObj_003c9b14_object, f_74) == 0x74, "R7uObj_003c9b14_object.f_74");
_Static_assert(offsetof(R7uObj_003c9b14_object, f_528) == 0x528, "R7uObj_003c9b14_object.f_528");
_Static_assert(offsetof(R7uObj_003c9b14_object, f_52c) == 0x52c, "R7uObj_003c9b14_object.f_52c");
_Static_assert(offsetof(R7uObj_003c9b14_object, f_53c) == 0x53c, "R7uObj_003c9b14_object.f_53c");
#endif

typedef struct R7uObj_003c9b14_tmp {
    u8 pad_0[44];
    GT_PTR32(void) f_2c;
    GT_PTR32(void) f_30;
    GT_PTR32(void) f_34;
    GT_PTR32(void) f_38;
} R7uObj_003c9b14_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c9b14_tmp, f_2c) == 0x2c, "R7uObj_003c9b14_tmp.f_2c");
_Static_assert(offsetof(R7uObj_003c9b14_tmp, f_30) == 0x30, "R7uObj_003c9b14_tmp.f_30");
_Static_assert(offsetof(R7uObj_003c9b14_tmp, f_34) == 0x34, "R7uObj_003c9b14_tmp.f_34");
_Static_assert(offsetof(R7uObj_003c9b14_tmp, f_38) == 0x38, "R7uObj_003c9b14_tmp.f_38");
#endif

typedef struct R7uObj_003c9b14_ptr3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003c9b14_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c9b14_ptr3, f_0) == 0x0, "R7uObj_003c9b14_ptr3.f_0");
_Static_assert(offsetof(R7uObj_003c9b14_ptr3, f_4) == 0x4, "R7uObj_003c9b14_ptr3.f_4");
_Static_assert(offsetof(R7uObj_003c9b14_ptr3, f_8) == 0x8, "R7uObj_003c9b14_ptr3.f_8");
#endif

typedef struct R7uObj_003c9b14_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003c9b14_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003c9b14_ptr2, f_0) == 0x0, "R7uObj_003c9b14_ptr2.f_0");
#endif

typedef struct R7uObj_003cb5d8_object {
    GT_PTR32(void) f_0;
} R7uObj_003cb5d8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cb5d8_object, f_0) == 0x0, "R7uObj_003cb5d8_object.f_0");
#endif

typedef struct R7uObj_003cb8e0_object {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    u32 f_10;
} R7uObj_003cb8e0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cb8e0_object, f_0) == 0x0, "R7uObj_003cb8e0_object.f_0");
_Static_assert(offsetof(R7uObj_003cb8e0_object, f_8) == 0x8, "R7uObj_003cb8e0_object.f_8");
_Static_assert(offsetof(R7uObj_003cb8e0_object, f_c) == 0xc, "R7uObj_003cb8e0_object.f_c");
_Static_assert(offsetof(R7uObj_003cb8e0_object, f_10) == 0x10, "R7uObj_003cb8e0_object.f_10");
#endif

typedef struct R7uObj_003cb958_object2 {
    u32 f_0;
} R7uObj_003cb958_object2;

_Static_assert(offsetof(R7uObj_003cb958_object2, f_0) == 0x0, "R7uObj_003cb958_object2.f_0");

typedef struct R7uObj_003cb958_object {
    GT_PTR32(void) f_0;
} R7uObj_003cb958_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cb958_object, f_0) == 0x0, "R7uObj_003cb958_object.f_0");
#endif

typedef struct R7uObj_003cb958_tmp2 {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
} R7uObj_003cb958_tmp2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cb958_tmp2, f_8) == 0x8, "R7uObj_003cb958_tmp2.f_8");
#endif

typedef struct R7uObj_003cb958_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003cb958_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cb958_ptr2, f_0) == 0x0, "R7uObj_003cb958_ptr2.f_0");
#endif

typedef struct R7uObj_003cb958_ptr {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
} R7uObj_003cb958_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cb958_ptr, f_0) == 0x0, "R7uObj_003cb958_ptr.f_0");
_Static_assert(offsetof(R7uObj_003cb958_ptr, f_8) == 0x8, "R7uObj_003cb958_ptr.f_8");
#endif

typedef struct R7uObj_003cb9e4_object6 {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003cb9e4_object6;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cb9e4_object6, f_0) == 0x0, "R7uObj_003cb9e4_object6.f_0");
_Static_assert(offsetof(R7uObj_003cb9e4_object6, f_4) == 0x4, "R7uObj_003cb9e4_object6.f_4");
#endif

typedef struct R7uObj_003cb9e4_ptr2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003cb9e4_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cb9e4_ptr2, f_0) == 0x0, "R7uObj_003cb9e4_ptr2.f_0");
_Static_assert(offsetof(R7uObj_003cb9e4_ptr2, f_4) == 0x4, "R7uObj_003cb9e4_ptr2.f_4");
#endif

typedef struct R7uObj_003cb9e4_ptr {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
} R7uObj_003cb9e4_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cb9e4_ptr, f_0) == 0x0, "R7uObj_003cb9e4_ptr.f_0");
_Static_assert(offsetof(R7uObj_003cb9e4_ptr, f_8) == 0x8, "R7uObj_003cb9e4_ptr.f_8");
#endif

typedef struct R7uObj_003cbac0_value2 {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
    u8 pad_10[4];
    GT_PTR32(void) f_14;
    u8 pad_18[4];
    GT_PTR32(void) f_1c;
    u8 pad_20[4];
    GT_PTR32(void) f_24;
    u8 pad_28[4];
    GT_PTR32(void) f_2c;
    u8 pad_30[8];
    GT_PTR32(void) f_38;
    u8 pad_3c[4];
    GT_PTR32(void) f_40;
} R7uObj_003cbac0_value2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cbac0_value2, f_c) == 0xc, "R7uObj_003cbac0_value2.f_c");
_Static_assert(offsetof(R7uObj_003cbac0_value2, f_14) == 0x14, "R7uObj_003cbac0_value2.f_14");
_Static_assert(offsetof(R7uObj_003cbac0_value2, f_1c) == 0x1c, "R7uObj_003cbac0_value2.f_1c");
_Static_assert(offsetof(R7uObj_003cbac0_value2, f_24) == 0x24, "R7uObj_003cbac0_value2.f_24");
_Static_assert(offsetof(R7uObj_003cbac0_value2, f_2c) == 0x2c, "R7uObj_003cbac0_value2.f_2c");
_Static_assert(offsetof(R7uObj_003cbac0_value2, f_38) == 0x38, "R7uObj_003cbac0_value2.f_38");
_Static_assert(offsetof(R7uObj_003cbac0_value2, f_40) == 0x40, "R7uObj_003cbac0_value2.f_40");
#endif

typedef struct R7uObj_003cbac0_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003cbac0_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cbac0_ptr, f_0) == 0x0, "R7uObj_003cbac0_ptr.f_0");
_Static_assert(offsetof(R7uObj_003cbac0_ptr, f_4) == 0x4, "R7uObj_003cbac0_ptr.f_4");
_Static_assert(offsetof(R7uObj_003cbac0_ptr, f_8) == 0x8, "R7uObj_003cbac0_ptr.f_8");
#endif

typedef struct R7uObj_003cc14c_object {
    GT_PTR32(void) f_0;
    u8 pad_4[32];
    GT_PTR32(void) f_24;
    u8 pad_28[4];
    GT_PTR32(void) f_2c;
} R7uObj_003cc14c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cc14c_object, f_0) == 0x0, "R7uObj_003cc14c_object.f_0");
_Static_assert(offsetof(R7uObj_003cc14c_object, f_24) == 0x24, "R7uObj_003cc14c_object.f_24");
_Static_assert(offsetof(R7uObj_003cc14c_object, f_2c) == 0x2c, "R7uObj_003cc14c_object.f_2c");
#endif

typedef struct R7uObj_003cc14c_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003cc14c_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cc14c_ptr, f_0) == 0x0, "R7uObj_003cc14c_ptr.f_0");
_Static_assert(offsetof(R7uObj_003cc14c_ptr, f_4) == 0x4, "R7uObj_003cc14c_ptr.f_4");
_Static_assert(offsetof(R7uObj_003cc14c_ptr, f_8) == 0x8, "R7uObj_003cc14c_ptr.f_8");
#endif

typedef struct R7uObj_003cc230_object {
    GT_PTR32(void) f_0;
    u8 pad_4[32];
    GT_PTR32(void) f_24;
    u8 pad_28[4];
    GT_PTR32(void) f_2c;
} R7uObj_003cc230_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cc230_object, f_0) == 0x0, "R7uObj_003cc230_object.f_0");
_Static_assert(offsetof(R7uObj_003cc230_object, f_24) == 0x24, "R7uObj_003cc230_object.f_24");
_Static_assert(offsetof(R7uObj_003cc230_object, f_2c) == 0x2c, "R7uObj_003cc230_object.f_2c");
#endif

typedef struct R7uObj_003cc230_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003cc230_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cc230_ptr, f_0) == 0x0, "R7uObj_003cc230_ptr.f_0");
_Static_assert(offsetof(R7uObj_003cc230_ptr, f_4) == 0x4, "R7uObj_003cc230_ptr.f_4");
_Static_assert(offsetof(R7uObj_003cc230_ptr, f_8) == 0x8, "R7uObj_003cc230_ptr.f_8");
#endif

typedef struct R7uObj_003cc45c_object {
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
} R7uObj_003cc45c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cc45c_object, f_0) == 0x0, "R7uObj_003cc45c_object.f_0");
_Static_assert(offsetof(R7uObj_003cc45c_object, f_24) == 0x24, "R7uObj_003cc45c_object.f_24");
_Static_assert(offsetof(R7uObj_003cc45c_object, f_2c) == 0x2c, "R7uObj_003cc45c_object.f_2c");
_Static_assert(offsetof(R7uObj_003cc45c_object, f_84) == 0x84, "R7uObj_003cc45c_object.f_84");
_Static_assert(offsetof(R7uObj_003cc45c_object, f_8c) == 0x8c, "R7uObj_003cc45c_object.f_8c");
_Static_assert(offsetof(R7uObj_003cc45c_object, f_98) == 0x98, "R7uObj_003cc45c_object.f_98");
_Static_assert(offsetof(R7uObj_003cc45c_object, f_a0) == 0xa0, "R7uObj_003cc45c_object.f_a0");
#endif

typedef struct R7uObj_003cc45c_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003cc45c_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cc45c_ptr, f_0) == 0x0, "R7uObj_003cc45c_ptr.f_0");
_Static_assert(offsetof(R7uObj_003cc45c_ptr, f_4) == 0x4, "R7uObj_003cc45c_ptr.f_4");
_Static_assert(offsetof(R7uObj_003cc45c_ptr, f_8) == 0x8, "R7uObj_003cc45c_ptr.f_8");
#endif

typedef struct R7uObj_003cc6e8_object {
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
} R7uObj_003cc6e8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cc6e8_object, f_0) == 0x0, "R7uObj_003cc6e8_object.f_0");
_Static_assert(offsetof(R7uObj_003cc6e8_object, f_24) == 0x24, "R7uObj_003cc6e8_object.f_24");
_Static_assert(offsetof(R7uObj_003cc6e8_object, f_2c) == 0x2c, "R7uObj_003cc6e8_object.f_2c");
_Static_assert(offsetof(R7uObj_003cc6e8_object, f_84) == 0x84, "R7uObj_003cc6e8_object.f_84");
_Static_assert(offsetof(R7uObj_003cc6e8_object, f_8c) == 0x8c, "R7uObj_003cc6e8_object.f_8c");
_Static_assert(offsetof(R7uObj_003cc6e8_object, f_98) == 0x98, "R7uObj_003cc6e8_object.f_98");
_Static_assert(offsetof(R7uObj_003cc6e8_object, f_a0) == 0xa0, "R7uObj_003cc6e8_object.f_a0");
#endif

typedef struct R7uObj_003cc6e8_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003cc6e8_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cc6e8_ptr, f_0) == 0x0, "R7uObj_003cc6e8_ptr.f_0");
_Static_assert(offsetof(R7uObj_003cc6e8_ptr, f_4) == 0x4, "R7uObj_003cc6e8_ptr.f_4");
_Static_assert(offsetof(R7uObj_003cc6e8_ptr, f_8) == 0x8, "R7uObj_003cc6e8_ptr.f_8");
#endif

typedef struct R7uObj_003cc978_object3 {
    GT_PTR32(void) f_0;
    u32 f_4;
} R7uObj_003cc978_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cc978_object3, f_0) == 0x0, "R7uObj_003cc978_object3.f_0");
_Static_assert(offsetof(R7uObj_003cc978_object3, f_4) == 0x4, "R7uObj_003cc978_object3.f_4");
#endif

typedef struct R7uObj_003cc978_object {
    GT_PTR32(void) f_0;
} R7uObj_003cc978_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cc978_object, f_0) == 0x0, "R7uObj_003cc978_object.f_0");
#endif

typedef struct R7uObj_003cc978_tmp6 {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
    u8 pad_8[144];
    GT_PTR32(void) f_98;
} R7uObj_003cc978_tmp6;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cc978_tmp6, f_4) == 0x4, "R7uObj_003cc978_tmp6.f_4");
_Static_assert(offsetof(R7uObj_003cc978_tmp6, f_98) == 0x98, "R7uObj_003cc978_tmp6.f_98");
#endif

typedef struct R7uObj_003cc978_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003cc978_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cc978_object2, f_0) == 0x0, "R7uObj_003cc978_object2.f_0");
#endif

typedef struct R7uObj_003cc978_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
} R7uObj_003cc978_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cc978_ptr, f_0) == 0x0, "R7uObj_003cc978_ptr.f_0");
_Static_assert(offsetof(R7uObj_003cc978_ptr, f_4) == 0x4, "R7uObj_003cc978_ptr.f_4");
_Static_assert(offsetof(R7uObj_003cc978_ptr, f_8) == 0x8, "R7uObj_003cc978_ptr.f_8");
_Static_assert(offsetof(R7uObj_003cc978_ptr, f_c) == 0xc, "R7uObj_003cc978_ptr.f_c");
_Static_assert(offsetof(R7uObj_003cc978_ptr, f_10) == 0x10, "R7uObj_003cc978_ptr.f_10");
#endif

typedef struct R7uObj_003cc978_ptr2 {
    u32 f_0;
} R7uObj_003cc978_ptr2;

_Static_assert(offsetof(R7uObj_003cc978_ptr2, f_0) == 0x0, "R7uObj_003cc978_ptr2.f_0");

typedef struct R7uObj_003cc978_ptr4 {
    u8 pad_0[20];
    s8 f_14;
    u8 pad_15[3];
    GT_PTR32(void) f_18;
    GT_PTR32(void) f_1c;
    GT_PTR32(void) f_20;
} R7uObj_003cc978_ptr4;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cc978_ptr4, f_14) == 0x14, "R7uObj_003cc978_ptr4.f_14");
_Static_assert(offsetof(R7uObj_003cc978_ptr4, f_18) == 0x18, "R7uObj_003cc978_ptr4.f_18");
_Static_assert(offsetof(R7uObj_003cc978_ptr4, f_1c) == 0x1c, "R7uObj_003cc978_ptr4.f_1c");
_Static_assert(offsetof(R7uObj_003cc978_ptr4, f_20) == 0x20, "R7uObj_003cc978_ptr4.f_20");
#endif

typedef struct R7uObj_003ccb30_value {
    u8 pad_0[40];
    GT_PTR32(void) f_28;
    GT_PTR32(void) f_2c;
} R7uObj_003ccb30_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ccb30_value, f_28) == 0x28, "R7uObj_003ccb30_value.f_28");
_Static_assert(offsetof(R7uObj_003ccb30_value, f_2c) == 0x2c, "R7uObj_003ccb30_value.f_2c");
#endif

typedef struct R7uObj_003ccb30_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003ccb30_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ccb30_ptr, f_0) == 0x0, "R7uObj_003ccb30_ptr.f_0");
_Static_assert(offsetof(R7uObj_003ccb30_ptr, f_4) == 0x4, "R7uObj_003ccb30_ptr.f_4");
_Static_assert(offsetof(R7uObj_003ccb30_ptr, f_8) == 0x8, "R7uObj_003ccb30_ptr.f_8");
#endif

typedef struct R7uObj_003ccb30_object2 {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003ccb30_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ccb30_object2, f_0) == 0x0, "R7uObj_003ccb30_object2.f_0");
_Static_assert(offsetof(R7uObj_003ccb30_object2, f_4) == 0x4, "R7uObj_003ccb30_object2.f_4");
#endif

typedef struct R7uObj_003ccb30_tmp {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003ccb30_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ccb30_tmp, f_4) == 0x4, "R7uObj_003ccb30_tmp.f_4");
#endif

typedef struct R7uObj_003ccb30_ptr2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003ccb30_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ccb30_ptr2, f_0) == 0x0, "R7uObj_003ccb30_ptr2.f_0");
_Static_assert(offsetof(R7uObj_003ccb30_ptr2, f_4) == 0x4, "R7uObj_003ccb30_ptr2.f_4");
_Static_assert(offsetof(R7uObj_003ccb30_ptr2, f_8) == 0x8, "R7uObj_003ccb30_ptr2.f_8");
#endif

typedef struct R7uObj_003ce378_object {
    GT_PTR32(void) f_0;
    u8 pad_4[12];
    GT_PTR32(void) f_10;
} R7uObj_003ce378_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ce378_object, f_0) == 0x0, "R7uObj_003ce378_object.f_0");
_Static_assert(offsetof(R7uObj_003ce378_object, f_10) == 0x10, "R7uObj_003ce378_object.f_10");
#endif

typedef struct R7uObj_003ce378_tmp {
    u8 pad_0[44];
    GT_PTR32(void) f_2c;
    s8 f_30;
    u8 pad_31[3];
    GT_PTR32(void) f_34;
    GT_PTR32(void) f_38;
} R7uObj_003ce378_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ce378_tmp, f_2c) == 0x2c, "R7uObj_003ce378_tmp.f_2c");
_Static_assert(offsetof(R7uObj_003ce378_tmp, f_30) == 0x30, "R7uObj_003ce378_tmp.f_30");
_Static_assert(offsetof(R7uObj_003ce378_tmp, f_34) == 0x34, "R7uObj_003ce378_tmp.f_34");
_Static_assert(offsetof(R7uObj_003ce378_tmp, f_38) == 0x38, "R7uObj_003ce378_tmp.f_38");
#endif

typedef struct R7uObj_003ce378_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003ce378_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ce378_ptr2, f_0) == 0x0, "R7uObj_003ce378_ptr2.f_0");
#endif

typedef struct R7uObj_003ce378_ptr3 {
    GT_PTR32(void) f_0;
} R7uObj_003ce378_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ce378_ptr3, f_0) == 0x0, "R7uObj_003ce378_ptr3.f_0");
#endif

typedef struct R7uObj_003ce4ac_object {
    GT_PTR32(void) f_0;
    u8 pad_4[12];
    GT_PTR32(void) f_10;
} R7uObj_003ce4ac_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ce4ac_object, f_0) == 0x0, "R7uObj_003ce4ac_object.f_0");
_Static_assert(offsetof(R7uObj_003ce4ac_object, f_10) == 0x10, "R7uObj_003ce4ac_object.f_10");
#endif

typedef struct R7uObj_003ce4ac_tmp {
    u8 pad_0[44];
    GT_PTR32(void) f_2c;
    s8 f_30;
    u8 pad_31[3];
    GT_PTR32(void) f_34;
    GT_PTR32(void) f_38;
} R7uObj_003ce4ac_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ce4ac_tmp, f_2c) == 0x2c, "R7uObj_003ce4ac_tmp.f_2c");
_Static_assert(offsetof(R7uObj_003ce4ac_tmp, f_30) == 0x30, "R7uObj_003ce4ac_tmp.f_30");
_Static_assert(offsetof(R7uObj_003ce4ac_tmp, f_34) == 0x34, "R7uObj_003ce4ac_tmp.f_34");
_Static_assert(offsetof(R7uObj_003ce4ac_tmp, f_38) == 0x38, "R7uObj_003ce4ac_tmp.f_38");
#endif

typedef struct R7uObj_003ce4ac_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003ce4ac_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ce4ac_ptr2, f_0) == 0x0, "R7uObj_003ce4ac_ptr2.f_0");
#endif

typedef struct R7uObj_003ce4ac_ptr3 {
    GT_PTR32(void) f_0;
} R7uObj_003ce4ac_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ce4ac_ptr3, f_0) == 0x0, "R7uObj_003ce4ac_ptr3.f_0");
#endif

typedef struct R7uObj_003ce5e4_ptr {
    GT_PTR32(void) f_0;
    u8 pad_4[28];
    GT_PTR32(void) f_20;
    GT_PTR32(void) f_24;
    GT_PTR32(void) f_28;
    GT_PTR32(void) f_2c;
    s32 f_30;
    GT_PTR32(void) f_34;
    s32 f_38;
    u8 pad_3c[68];
    GT_PTR32(void) f_80;
    GT_PTR32(void) f_84;
    GT_PTR32(void) f_88;
    GT_PTR32(void) f_8c;
    u8 pad_90[4];
    GT_PTR32(void) f_94;
    GT_PTR32(void) f_98;
    GT_PTR32(void) f_9c;
    GT_PTR32(void) f_a0;
} R7uObj_003ce5e4_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ce5e4_ptr, f_0) == 0x0, "R7uObj_003ce5e4_ptr.f_0");
_Static_assert(offsetof(R7uObj_003ce5e4_ptr, f_20) == 0x20, "R7uObj_003ce5e4_ptr.f_20");
_Static_assert(offsetof(R7uObj_003ce5e4_ptr, f_24) == 0x24, "R7uObj_003ce5e4_ptr.f_24");
_Static_assert(offsetof(R7uObj_003ce5e4_ptr, f_28) == 0x28, "R7uObj_003ce5e4_ptr.f_28");
_Static_assert(offsetof(R7uObj_003ce5e4_ptr, f_2c) == 0x2c, "R7uObj_003ce5e4_ptr.f_2c");
_Static_assert(offsetof(R7uObj_003ce5e4_ptr, f_30) == 0x30, "R7uObj_003ce5e4_ptr.f_30");
_Static_assert(offsetof(R7uObj_003ce5e4_ptr, f_34) == 0x34, "R7uObj_003ce5e4_ptr.f_34");
_Static_assert(offsetof(R7uObj_003ce5e4_ptr, f_38) == 0x38, "R7uObj_003ce5e4_ptr.f_38");
_Static_assert(offsetof(R7uObj_003ce5e4_ptr, f_80) == 0x80, "R7uObj_003ce5e4_ptr.f_80");
_Static_assert(offsetof(R7uObj_003ce5e4_ptr, f_84) == 0x84, "R7uObj_003ce5e4_ptr.f_84");
_Static_assert(offsetof(R7uObj_003ce5e4_ptr, f_88) == 0x88, "R7uObj_003ce5e4_ptr.f_88");
_Static_assert(offsetof(R7uObj_003ce5e4_ptr, f_8c) == 0x8c, "R7uObj_003ce5e4_ptr.f_8c");
_Static_assert(offsetof(R7uObj_003ce5e4_ptr, f_94) == 0x94, "R7uObj_003ce5e4_ptr.f_94");
_Static_assert(offsetof(R7uObj_003ce5e4_ptr, f_98) == 0x98, "R7uObj_003ce5e4_ptr.f_98");
_Static_assert(offsetof(R7uObj_003ce5e4_ptr, f_9c) == 0x9c, "R7uObj_003ce5e4_ptr.f_9c");
_Static_assert(offsetof(R7uObj_003ce5e4_ptr, f_a0) == 0xa0, "R7uObj_003ce5e4_ptr.f_a0");
#endif

typedef struct R7uObj_003ce5e4_object5 {
    GT_PTR32(void) f_0;
} R7uObj_003ce5e4_object5;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ce5e4_object5, f_0) == 0x0, "R7uObj_003ce5e4_object5.f_0");
#endif

typedef struct R7uObj_003ce5e4_tmp2 {
    u8 pad_0[44];
    GT_PTR32(void) f_2c;
    s8 f_30;
    u8 pad_31[3];
    GT_PTR32(void) f_34;
    GT_PTR32(void) f_38;
} R7uObj_003ce5e4_tmp2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ce5e4_tmp2, f_2c) == 0x2c, "R7uObj_003ce5e4_tmp2.f_2c");
_Static_assert(offsetof(R7uObj_003ce5e4_tmp2, f_30) == 0x30, "R7uObj_003ce5e4_tmp2.f_30");
_Static_assert(offsetof(R7uObj_003ce5e4_tmp2, f_34) == 0x34, "R7uObj_003ce5e4_tmp2.f_34");
_Static_assert(offsetof(R7uObj_003ce5e4_tmp2, f_38) == 0x38, "R7uObj_003ce5e4_tmp2.f_38");
#endif

typedef struct R7uObj_003ce5e4_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003ce5e4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ce5e4_object, f_0) == 0x0, "R7uObj_003ce5e4_object.f_0");
_Static_assert(offsetof(R7uObj_003ce5e4_object, f_4) == 0x4, "R7uObj_003ce5e4_object.f_4");
#endif

typedef struct R7uObj_003ce5e4_ptr2 {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
} R7uObj_003ce5e4_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ce5e4_ptr2, f_0) == 0x0, "R7uObj_003ce5e4_ptr2.f_0");
_Static_assert(offsetof(R7uObj_003ce5e4_ptr2, f_4) == 0x4, "R7uObj_003ce5e4_ptr2.f_4");
_Static_assert(offsetof(R7uObj_003ce5e4_ptr2, f_8) == 0x8, "R7uObj_003ce5e4_ptr2.f_8");
_Static_assert(offsetof(R7uObj_003ce5e4_ptr2, f_c) == 0xc, "R7uObj_003ce5e4_ptr2.f_c");
_Static_assert(offsetof(R7uObj_003ce5e4_ptr2, f_10) == 0x10, "R7uObj_003ce5e4_ptr2.f_10");
#endif

typedef struct R7uObj_003ce5e4_ptr4 {
    s32 f_0;
} R7uObj_003ce5e4_ptr4;

_Static_assert(offsetof(R7uObj_003ce5e4_ptr4, f_0) == 0x0, "R7uObj_003ce5e4_ptr4.f_0");

typedef struct R7uObj_003ce5e4_ptr5 {
    GT_PTR32(void) f_0;
} R7uObj_003ce5e4_ptr5;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ce5e4_ptr5, f_0) == 0x0, "R7uObj_003ce5e4_ptr5.f_0");
#endif

typedef struct R7uObj_003cea58_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003cea58_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cea58_object, f_0) == 0x0, "R7uObj_003cea58_object.f_0");
_Static_assert(offsetof(R7uObj_003cea58_object, f_4) == 0x4, "R7uObj_003cea58_object.f_4");
_Static_assert(offsetof(R7uObj_003cea58_object, f_8) == 0x8, "R7uObj_003cea58_object.f_8");
#endif

typedef struct R7uObj_003cea58_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003cea58_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cea58_object2, f_0) == 0x0, "R7uObj_003cea58_object2.f_0");
#endif

typedef struct R7uObj_003cea80_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R7uObj_003cea80_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cea80_object, f_0) == 0x0, "R7uObj_003cea80_object.f_0");
_Static_assert(offsetof(R7uObj_003cea80_object, f_4) == 0x4, "R7uObj_003cea80_object.f_4");
_Static_assert(offsetof(R7uObj_003cea80_object, f_8) == 0x8, "R7uObj_003cea80_object.f_8");
_Static_assert(offsetof(R7uObj_003cea80_object, f_c) == 0xc, "R7uObj_003cea80_object.f_c");
#endif

typedef struct R7uObj_003cea80_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003cea80_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cea80_object2, f_0) == 0x0, "R7uObj_003cea80_object2.f_0");
#endif

typedef struct R7uObj_003ceacc_object {
    GT_PTR32(void) f_0;
} R7uObj_003ceacc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ceacc_object, f_0) == 0x0, "R7uObj_003ceacc_object.f_0");
#endif

typedef struct R7uObj_003cead4_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003cead4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cead4_object, f_0) == 0x0, "R7uObj_003cead4_object.f_0");
_Static_assert(offsetof(R7uObj_003cead4_object, f_4) == 0x4, "R7uObj_003cead4_object.f_4");
#endif

typedef struct R7uObj_003ceb88_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003ceb88_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ceb88_object, f_0) == 0x0, "R7uObj_003ceb88_object.f_0");
_Static_assert(offsetof(R7uObj_003ceb88_object, f_4) == 0x4, "R7uObj_003ceb88_object.f_4");
#endif

typedef struct R7uObj_003ced88_value {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    u8 pad_c[8];
    GT_PTR32(void) f_14;
} R7uObj_003ced88_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ced88_value, f_8) == 0x8, "R7uObj_003ced88_value.f_8");
_Static_assert(offsetof(R7uObj_003ced88_value, f_14) == 0x14, "R7uObj_003ced88_value.f_14");
#endif

typedef struct R7uObj_003ced88_tmp {
    u8 pad_0[108];
    GT_PTR32(void) f_6c;
    GT_PTR32(void) f_70;
    u8 pad_74[4];
    GT_PTR32(void) f_78;
} R7uObj_003ced88_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ced88_tmp, f_6c) == 0x6c, "R7uObj_003ced88_tmp.f_6c");
_Static_assert(offsetof(R7uObj_003ced88_tmp, f_70) == 0x70, "R7uObj_003ced88_tmp.f_70");
_Static_assert(offsetof(R7uObj_003ced88_tmp, f_78) == 0x78, "R7uObj_003ced88_tmp.f_78");
#endif

typedef struct R7uObj_003ceeb4_object2 {
    u32 f_0;
} R7uObj_003ceeb4_object2;

_Static_assert(offsetof(R7uObj_003ceeb4_object2, f_0) == 0x0, "R7uObj_003ceeb4_object2.f_0");

typedef struct R7uObj_003ceeb4_ptr {
    GT_PTR32(void) f_0;
    u32 f_4;
    GT_PTR32(void) f_8;
} R7uObj_003ceeb4_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003ceeb4_ptr, f_0) == 0x0, "R7uObj_003ceeb4_ptr.f_0");
_Static_assert(offsetof(R7uObj_003ceeb4_ptr, f_4) == 0x4, "R7uObj_003ceeb4_ptr.f_4");
_Static_assert(offsetof(R7uObj_003ceeb4_ptr, f_8) == 0x8, "R7uObj_003ceeb4_ptr.f_8");
#endif

typedef struct R7uObj_003cef8c_object4 {
    GT_PTR32(void) f_0;
    u32 f_4;
} R7uObj_003cef8c_object4;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cef8c_object4, f_0) == 0x0, "R7uObj_003cef8c_object4.f_0");
_Static_assert(offsetof(R7uObj_003cef8c_object4, f_4) == 0x4, "R7uObj_003cef8c_object4.f_4");
#endif

typedef struct R7uObj_003cef8c_object2 {
    u16 f_0;
} R7uObj_003cef8c_object2;

_Static_assert(offsetof(R7uObj_003cef8c_object2, f_0) == 0x0, "R7uObj_003cef8c_object2.f_0");

typedef struct R7uObj_003cef8c_ptr {
    u32 f_0;
} R7uObj_003cef8c_ptr;

_Static_assert(offsetof(R7uObj_003cef8c_ptr, f_0) == 0x0, "R7uObj_003cef8c_ptr.f_0");

typedef struct R7uObj_003cef8c_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003cef8c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cef8c_object, f_0) == 0x0, "R7uObj_003cef8c_object.f_0");
_Static_assert(offsetof(R7uObj_003cef8c_object, f_4) == 0x4, "R7uObj_003cef8c_object.f_4");
#endif

typedef struct R7uObj_003cf008_value {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
    u8 pad_8[28];
    s8 f_24;
} R7uObj_003cf008_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cf008_value, f_4) == 0x4, "R7uObj_003cf008_value.f_4");
_Static_assert(offsetof(R7uObj_003cf008_value, f_24) == 0x24, "R7uObj_003cf008_value.f_24");
#endif

typedef struct R7uObj_003cf008_ptr {
    u32 f_0;
} R7uObj_003cf008_ptr;

_Static_assert(offsetof(R7uObj_003cf008_ptr, f_0) == 0x0, "R7uObj_003cf008_ptr.f_0");

typedef struct R7uObj_003cf088_object4 {
    u32 f_0;
    GT_PTR32(void) f_4;
    u8 f_8;
} R7uObj_003cf088_object4;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cf088_object4, f_0) == 0x0, "R7uObj_003cf088_object4.f_0");
_Static_assert(offsetof(R7uObj_003cf088_object4, f_4) == 0x4, "R7uObj_003cf088_object4.f_4");
_Static_assert(offsetof(R7uObj_003cf088_object4, f_8) == 0x8, "R7uObj_003cf088_object4.f_8");
#endif

typedef struct R7uObj_003cf088_object2 {
    u16 f_0;
} R7uObj_003cf088_object2;

_Static_assert(offsetof(R7uObj_003cf088_object2, f_0) == 0x0, "R7uObj_003cf088_object2.f_0");

typedef struct R7uObj_003cf088_ptr {
    u32 f_0;
} R7uObj_003cf088_ptr;

_Static_assert(offsetof(R7uObj_003cf088_ptr, f_0) == 0x0, "R7uObj_003cf088_ptr.f_0");

typedef struct R7uObj_003cf088_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003cf088_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cf088_object, f_0) == 0x0, "R7uObj_003cf088_object.f_0");
_Static_assert(offsetof(R7uObj_003cf088_object, f_4) == 0x4, "R7uObj_003cf088_object.f_4");
_Static_assert(offsetof(R7uObj_003cf088_object, f_8) == 0x8, "R7uObj_003cf088_object.f_8");
#endif

typedef struct R7uObj_003cf11c_value {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
    u8 pad_8[12];
    s8 f_14;
} R7uObj_003cf11c_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cf11c_value, f_4) == 0x4, "R7uObj_003cf11c_value.f_4");
_Static_assert(offsetof(R7uObj_003cf11c_value, f_14) == 0x14, "R7uObj_003cf11c_value.f_14");
#endif

typedef struct R7uObj_003cf11c_ptr {
    u32 f_0;
} R7uObj_003cf11c_ptr;

_Static_assert(offsetof(R7uObj_003cf11c_ptr, f_0) == 0x0, "R7uObj_003cf11c_ptr.f_0");

typedef struct R7uObj_003cf1d4_value2 {
    u8 pad_0[104];
    GT_PTR32(void) f_68;
} R7uObj_003cf1d4_value2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cf1d4_value2, f_68) == 0x68, "R7uObj_003cf1d4_value2.f_68");
#endif

typedef struct R7uObj_003cf210_value {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003cf210_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cf210_value, f_4) == 0x4, "R7uObj_003cf210_value.f_4");
#endif

typedef struct R7uObj_003cf210_ptr2 {
    u32 f_0;
    u32 f_4;
} R7uObj_003cf210_ptr2;

_Static_assert(offsetof(R7uObj_003cf210_ptr2, f_0) == 0x0, "R7uObj_003cf210_ptr2.f_0");
_Static_assert(offsetof(R7uObj_003cf210_ptr2, f_4) == 0x4, "R7uObj_003cf210_ptr2.f_4");

typedef struct R7uObj_003cf210_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003cf210_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cf210_ptr, f_0) == 0x0, "R7uObj_003cf210_ptr.f_0");
_Static_assert(offsetof(R7uObj_003cf210_ptr, f_4) == 0x4, "R7uObj_003cf210_ptr.f_4");
#endif

typedef struct R7uObj_003cf2a8_object2 {
    u16 f_0;
} R7uObj_003cf2a8_object2;

_Static_assert(offsetof(R7uObj_003cf2a8_object2, f_0) == 0x0, "R7uObj_003cf2a8_object2.f_0");

typedef struct R7uObj_003cf2a8_ptr {
    GT_PTR32(void) f_0;
    u32 f_4;
    GT_PTR32(void) f_8;
} R7uObj_003cf2a8_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cf2a8_ptr, f_0) == 0x0, "R7uObj_003cf2a8_ptr.f_0");
_Static_assert(offsetof(R7uObj_003cf2a8_ptr, f_4) == 0x4, "R7uObj_003cf2a8_ptr.f_4");
_Static_assert(offsetof(R7uObj_003cf2a8_ptr, f_8) == 0x8, "R7uObj_003cf2a8_ptr.f_8");
#endif

typedef struct R7uObj_003cf2f8_object4 {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
} R7uObj_003cf2f8_object4;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cf2f8_object4, f_0) == 0x0, "R7uObj_003cf2f8_object4.f_0");
_Static_assert(offsetof(R7uObj_003cf2f8_object4, f_4) == 0x4, "R7uObj_003cf2f8_object4.f_4");
_Static_assert(offsetof(R7uObj_003cf2f8_object4, f_8) == 0x8, "R7uObj_003cf2f8_object4.f_8");
_Static_assert(offsetof(R7uObj_003cf2f8_object4, f_c) == 0xc, "R7uObj_003cf2f8_object4.f_c");
_Static_assert(offsetof(R7uObj_003cf2f8_object4, f_10) == 0x10, "R7uObj_003cf2f8_object4.f_10");
#endif

typedef struct R7uObj_003cf2f8_object2 {
    u16 f_0;
} R7uObj_003cf2f8_object2;

_Static_assert(offsetof(R7uObj_003cf2f8_object2, f_0) == 0x0, "R7uObj_003cf2f8_object2.f_0");

typedef struct R7uObj_003cf2f8_tmp3 {
    u8 pad_0[48];
    GT_PTR32(void) f_30;
} R7uObj_003cf2f8_tmp3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cf2f8_tmp3, f_30) == 0x30, "R7uObj_003cf2f8_tmp3.f_30");
#endif

typedef struct R7uObj_003cf2f8_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
} R7uObj_003cf2f8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cf2f8_object, f_0) == 0x0, "R7uObj_003cf2f8_object.f_0");
_Static_assert(offsetof(R7uObj_003cf2f8_object, f_4) == 0x4, "R7uObj_003cf2f8_object.f_4");
_Static_assert(offsetof(R7uObj_003cf2f8_object, f_8) == 0x8, "R7uObj_003cf2f8_object.f_8");
_Static_assert(offsetof(R7uObj_003cf2f8_object, f_c) == 0xc, "R7uObj_003cf2f8_object.f_c");
_Static_assert(offsetof(R7uObj_003cf2f8_object, f_10) == 0x10, "R7uObj_003cf2f8_object.f_10");
#endif

typedef struct R7uObj_003cf400_value2 {
    u8 pad_0[104];
    GT_PTR32(void) f_68;
} R7uObj_003cf400_value2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cf400_value2, f_68) == 0x68, "R7uObj_003cf400_value2.f_68");
#endif

typedef struct R7uObj_003cf44c_object4 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
} R7uObj_003cf44c_object4;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cf44c_object4, f_0) == 0x0, "R7uObj_003cf44c_object4.f_0");
_Static_assert(offsetof(R7uObj_003cf44c_object4, f_4) == 0x4, "R7uObj_003cf44c_object4.f_4");
_Static_assert(offsetof(R7uObj_003cf44c_object4, f_8) == 0x8, "R7uObj_003cf44c_object4.f_8");
_Static_assert(offsetof(R7uObj_003cf44c_object4, f_c) == 0xc, "R7uObj_003cf44c_object4.f_c");
_Static_assert(offsetof(R7uObj_003cf44c_object4, f_10) == 0x10, "R7uObj_003cf44c_object4.f_10");
#endif

typedef struct R7uObj_003cf44c_object2 {
    u16 f_0;
} R7uObj_003cf44c_object2;

_Static_assert(offsetof(R7uObj_003cf44c_object2, f_0) == 0x0, "R7uObj_003cf44c_object2.f_0");

typedef struct R7uObj_003cf44c_tmp3 {
    u8 pad_0[48];
    GT_PTR32(void) f_30;
} R7uObj_003cf44c_tmp3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cf44c_tmp3, f_30) == 0x30, "R7uObj_003cf44c_tmp3.f_30");
#endif

typedef struct R7uObj_003cf44c_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
} R7uObj_003cf44c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cf44c_object, f_0) == 0x0, "R7uObj_003cf44c_object.f_0");
_Static_assert(offsetof(R7uObj_003cf44c_object, f_4) == 0x4, "R7uObj_003cf44c_object.f_4");
_Static_assert(offsetof(R7uObj_003cf44c_object, f_8) == 0x8, "R7uObj_003cf44c_object.f_8");
_Static_assert(offsetof(R7uObj_003cf44c_object, f_c) == 0xc, "R7uObj_003cf44c_object.f_c");
_Static_assert(offsetof(R7uObj_003cf44c_object, f_10) == 0x10, "R7uObj_003cf44c_object.f_10");
#endif

typedef struct R7uObj_003cf554_value3 {
    u8 pad_0[29492];
    GT_PTR32(void) f_7334;
} R7uObj_003cf554_value3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cf554_value3, f_7334) == 0x7334, "R7uObj_003cf554_value3.f_7334");
#endif

typedef struct R7uObj_003cf554_ptr {
    u32 f_0;
} R7uObj_003cf554_ptr;

_Static_assert(offsetof(R7uObj_003cf554_ptr, f_0) == 0x0, "R7uObj_003cf554_ptr.f_0");

typedef struct R7uObj_003cf5b4_value {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
} R7uObj_003cf5b4_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cf5b4_value, f_8) == 0x8, "R7uObj_003cf5b4_value.f_8");
#endif

typedef struct R7uObj_003cf5b4_tmp {
    u8 pad_0[108];
    GT_PTR32(void) f_6c;
    GT_PTR32(void) f_70;
    u8 pad_74[4];
    GT_PTR32(void) f_78;
} R7uObj_003cf5b4_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cf5b4_tmp, f_6c) == 0x6c, "R7uObj_003cf5b4_tmp.f_6c");
_Static_assert(offsetof(R7uObj_003cf5b4_tmp, f_70) == 0x70, "R7uObj_003cf5b4_tmp.f_70");
_Static_assert(offsetof(R7uObj_003cf5b4_tmp, f_78) == 0x78, "R7uObj_003cf5b4_tmp.f_78");
#endif

typedef struct R7uObj_003cf608_value {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
} R7uObj_003cf608_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cf608_value, f_c) == 0xc, "R7uObj_003cf608_value.f_c");
#endif

typedef struct R7uObj_003cf608_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003cf608_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cf608_ptr, f_0) == 0x0, "R7uObj_003cf608_ptr.f_0");
#endif

typedef struct R7uObj_003cf62c_value {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
} R7uObj_003cf62c_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cf62c_value, f_c) == 0xc, "R7uObj_003cf62c_value.f_c");
#endif

typedef struct R7uObj_003cf62c_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003cf62c_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cf62c_ptr, f_0) == 0x0, "R7uObj_003cf62c_ptr.f_0");
#endif

typedef struct R7uObj_003cf68c_object2 {
    u32 f_0;
} R7uObj_003cf68c_object2;

_Static_assert(offsetof(R7uObj_003cf68c_object2, f_0) == 0x0, "R7uObj_003cf68c_object2.f_0");

typedef struct R7uObj_003cf68c_object {
    GT_PTR32(void) f_0;
} R7uObj_003cf68c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cf68c_object, f_0) == 0x0, "R7uObj_003cf68c_object.f_0");
#endif

typedef struct R7uObj_003cf68c_tmp2 {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
} R7uObj_003cf68c_tmp2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cf68c_tmp2, f_8) == 0x8, "R7uObj_003cf68c_tmp2.f_8");
#endif

typedef struct R7uObj_003cf68c_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003cf68c_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cf68c_ptr2, f_0) == 0x0, "R7uObj_003cf68c_ptr2.f_0");
#endif

typedef struct R7uObj_003cf68c_ptr {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
} R7uObj_003cf68c_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cf68c_ptr, f_0) == 0x0, "R7uObj_003cf68c_ptr.f_0");
_Static_assert(offsetof(R7uObj_003cf68c_ptr, f_8) == 0x8, "R7uObj_003cf68c_ptr.f_8");
#endif

typedef struct R7uObj_003cfa78_object {
    GT_PTR32(void) f_0;
    u8 pad_4[32];
    GT_PTR32(void) f_24;
    u8 pad_28[4];
    GT_PTR32(void) f_2c;
} R7uObj_003cfa78_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cfa78_object, f_0) == 0x0, "R7uObj_003cfa78_object.f_0");
_Static_assert(offsetof(R7uObj_003cfa78_object, f_24) == 0x24, "R7uObj_003cfa78_object.f_24");
_Static_assert(offsetof(R7uObj_003cfa78_object, f_2c) == 0x2c, "R7uObj_003cfa78_object.f_2c");
#endif

typedef struct R7uObj_003cfa78_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003cfa78_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cfa78_ptr, f_0) == 0x0, "R7uObj_003cfa78_ptr.f_0");
_Static_assert(offsetof(R7uObj_003cfa78_ptr, f_4) == 0x4, "R7uObj_003cfa78_ptr.f_4");
_Static_assert(offsetof(R7uObj_003cfa78_ptr, f_8) == 0x8, "R7uObj_003cfa78_ptr.f_8");
#endif

typedef struct R7uObj_003cfb5c_object {
    GT_PTR32(void) f_0;
    u8 pad_4[32];
    GT_PTR32(void) f_24;
    u8 pad_28[4];
    GT_PTR32(void) f_2c;
} R7uObj_003cfb5c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cfb5c_object, f_0) == 0x0, "R7uObj_003cfb5c_object.f_0");
_Static_assert(offsetof(R7uObj_003cfb5c_object, f_24) == 0x24, "R7uObj_003cfb5c_object.f_24");
_Static_assert(offsetof(R7uObj_003cfb5c_object, f_2c) == 0x2c, "R7uObj_003cfb5c_object.f_2c");
#endif

typedef struct R7uObj_003cfb5c_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003cfb5c_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cfb5c_ptr, f_0) == 0x0, "R7uObj_003cfb5c_ptr.f_0");
_Static_assert(offsetof(R7uObj_003cfb5c_ptr, f_4) == 0x4, "R7uObj_003cfb5c_ptr.f_4");
_Static_assert(offsetof(R7uObj_003cfb5c_ptr, f_8) == 0x8, "R7uObj_003cfb5c_ptr.f_8");
#endif

typedef struct R7uObj_003cfc90_value {
    u8 pad_0[40];
    GT_PTR32(void) f_28;
    GT_PTR32(void) f_2c;
} R7uObj_003cfc90_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cfc90_value, f_28) == 0x28, "R7uObj_003cfc90_value.f_28");
_Static_assert(offsetof(R7uObj_003cfc90_value, f_2c) == 0x2c, "R7uObj_003cfc90_value.f_2c");
#endif

typedef struct R7uObj_003cfc90_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003cfc90_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cfc90_ptr, f_0) == 0x0, "R7uObj_003cfc90_ptr.f_0");
_Static_assert(offsetof(R7uObj_003cfc90_ptr, f_4) == 0x4, "R7uObj_003cfc90_ptr.f_4");
_Static_assert(offsetof(R7uObj_003cfc90_ptr, f_8) == 0x8, "R7uObj_003cfc90_ptr.f_8");
#endif

typedef struct R7uObj_003cfc90_object2 {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003cfc90_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cfc90_object2, f_0) == 0x0, "R7uObj_003cfc90_object2.f_0");
_Static_assert(offsetof(R7uObj_003cfc90_object2, f_4) == 0x4, "R7uObj_003cfc90_object2.f_4");
#endif

typedef struct R7uObj_003cfc90_tmp {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003cfc90_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cfc90_tmp, f_4) == 0x4, "R7uObj_003cfc90_tmp.f_4");
#endif

typedef struct R7uObj_003cfc90_ptr2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003cfc90_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cfc90_ptr2, f_0) == 0x0, "R7uObj_003cfc90_ptr2.f_0");
_Static_assert(offsetof(R7uObj_003cfc90_ptr2, f_4) == 0x4, "R7uObj_003cfc90_ptr2.f_4");
_Static_assert(offsetof(R7uObj_003cfc90_ptr2, f_8) == 0x8, "R7uObj_003cfc90_ptr2.f_8");
#endif

typedef struct R7uObj_003cff30_object5 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
} R7uObj_003cff30_object5;

_Static_assert(offsetof(R7uObj_003cff30_object5, f_0) == 0x0, "R7uObj_003cff30_object5.f_0");
_Static_assert(offsetof(R7uObj_003cff30_object5, f_4) == 0x4, "R7uObj_003cff30_object5.f_4");
_Static_assert(offsetof(R7uObj_003cff30_object5, f_8) == 0x8, "R7uObj_003cff30_object5.f_8");
_Static_assert(offsetof(R7uObj_003cff30_object5, f_c) == 0xc, "R7uObj_003cff30_object5.f_c");
_Static_assert(offsetof(R7uObj_003cff30_object5, f_10) == 0x10, "R7uObj_003cff30_object5.f_10");

typedef struct R7uObj_003cffc4_object {
    GT_PTR32(void) f_0;
    u8 pad_4[32];
    GT_PTR32(void) f_24;
    u8 pad_28[4];
    GT_PTR32(void) f_2c;
    u8 pad_30[84];
    GT_PTR32(void) f_84;
} R7uObj_003cffc4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cffc4_object, f_0) == 0x0, "R7uObj_003cffc4_object.f_0");
_Static_assert(offsetof(R7uObj_003cffc4_object, f_24) == 0x24, "R7uObj_003cffc4_object.f_24");
_Static_assert(offsetof(R7uObj_003cffc4_object, f_2c) == 0x2c, "R7uObj_003cffc4_object.f_2c");
_Static_assert(offsetof(R7uObj_003cffc4_object, f_84) == 0x84, "R7uObj_003cffc4_object.f_84");
#endif

typedef struct R7uObj_003cffc4_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003cffc4_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003cffc4_ptr, f_0) == 0x0, "R7uObj_003cffc4_ptr.f_0");
_Static_assert(offsetof(R7uObj_003cffc4_ptr, f_4) == 0x4, "R7uObj_003cffc4_ptr.f_4");
_Static_assert(offsetof(R7uObj_003cffc4_ptr, f_8) == 0x8, "R7uObj_003cffc4_ptr.f_8");
#endif

typedef struct R7uObj_003d0118_object {
    GT_PTR32(void) f_0;
    u8 pad_4[32];
    GT_PTR32(void) f_24;
    u8 pad_28[4];
    GT_PTR32(void) f_2c;
    u8 pad_30[84];
    GT_PTR32(void) f_84;
} R7uObj_003d0118_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d0118_object, f_0) == 0x0, "R7uObj_003d0118_object.f_0");
_Static_assert(offsetof(R7uObj_003d0118_object, f_24) == 0x24, "R7uObj_003d0118_object.f_24");
_Static_assert(offsetof(R7uObj_003d0118_object, f_2c) == 0x2c, "R7uObj_003d0118_object.f_2c");
_Static_assert(offsetof(R7uObj_003d0118_object, f_84) == 0x84, "R7uObj_003d0118_object.f_84");
#endif

typedef struct R7uObj_003d0118_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003d0118_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d0118_ptr, f_0) == 0x0, "R7uObj_003d0118_ptr.f_0");
_Static_assert(offsetof(R7uObj_003d0118_ptr, f_4) == 0x4, "R7uObj_003d0118_ptr.f_4");
_Static_assert(offsetof(R7uObj_003d0118_ptr, f_8) == 0x8, "R7uObj_003d0118_ptr.f_8");
#endif

typedef struct R7uObj_003d0270_value {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
    u8 pad_8[24];
    s32 f_20;
    s8 f_24;
} R7uObj_003d0270_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d0270_value, f_4) == 0x4, "R7uObj_003d0270_value.f_4");
_Static_assert(offsetof(R7uObj_003d0270_value, f_20) == 0x20, "R7uObj_003d0270_value.f_20");
_Static_assert(offsetof(R7uObj_003d0270_value, f_24) == 0x24, "R7uObj_003d0270_value.f_24");
#endif

typedef struct R7uObj_003d0270_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003d0270_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d0270_ptr, f_0) == 0x0, "R7uObj_003d0270_ptr.f_0");
_Static_assert(offsetof(R7uObj_003d0270_ptr, f_4) == 0x4, "R7uObj_003d0270_ptr.f_4");
#endif

typedef struct R7uObj_003d0270_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003d0270_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d0270_ptr2, f_0) == 0x0, "R7uObj_003d0270_ptr2.f_0");
#endif

typedef struct R7uObj_003d0270_tmp7 {
    u8 pad_0[48];
    GT_PTR32(void) f_30;
} R7uObj_003d0270_tmp7;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d0270_tmp7, f_30) == 0x30, "R7uObj_003d0270_tmp7.f_30");
#endif

typedef struct R7uObj_003d0270_ptr3 {
    u32 f_0;
} R7uObj_003d0270_ptr3;

_Static_assert(offsetof(R7uObj_003d0270_ptr3, f_0) == 0x0, "R7uObj_003d0270_ptr3.f_0");

typedef struct R7uObj_003d04c4_value {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
    u8 pad_8[24];
    s32 f_20;
    s8 f_24;
    u8 pad_25[3];
    u32 f_28;
} R7uObj_003d04c4_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d04c4_value, f_4) == 0x4, "R7uObj_003d04c4_value.f_4");
_Static_assert(offsetof(R7uObj_003d04c4_value, f_20) == 0x20, "R7uObj_003d04c4_value.f_20");
_Static_assert(offsetof(R7uObj_003d04c4_value, f_24) == 0x24, "R7uObj_003d04c4_value.f_24");
_Static_assert(offsetof(R7uObj_003d04c4_value, f_28) == 0x28, "R7uObj_003d04c4_value.f_28");
#endif

typedef struct R7uObj_003d04c4_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003d04c4_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d04c4_ptr, f_0) == 0x0, "R7uObj_003d04c4_ptr.f_0");
#endif

typedef struct R7uObj_003d04c4_tmp7 {
    u8 pad_0[48];
    GT_PTR32(void) f_30;
} R7uObj_003d04c4_tmp7;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d04c4_tmp7, f_30) == 0x30, "R7uObj_003d04c4_tmp7.f_30");
#endif

typedef struct R7uObj_003d0654_value3 {
    u8 pad_0[29492];
    GT_PTR32(void) f_7334;
} R7uObj_003d0654_value3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d0654_value3, f_7334) == 0x7334, "R7uObj_003d0654_value3.f_7334");
#endif

typedef struct R7uObj_003d0724_value {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
    u8 pad_8[4];
    s32 f_c;
    s32 f_10;
    s8 f_14;
} R7uObj_003d0724_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d0724_value, f_4) == 0x4, "R7uObj_003d0724_value.f_4");
_Static_assert(offsetof(R7uObj_003d0724_value, f_c) == 0xc, "R7uObj_003d0724_value.f_c");
_Static_assert(offsetof(R7uObj_003d0724_value, f_10) == 0x10, "R7uObj_003d0724_value.f_10");
_Static_assert(offsetof(R7uObj_003d0724_value, f_14) == 0x14, "R7uObj_003d0724_value.f_14");
#endif

typedef struct R7uObj_003d0724_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003d0724_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d0724_ptr, f_0) == 0x0, "R7uObj_003d0724_ptr.f_0");
_Static_assert(offsetof(R7uObj_003d0724_ptr, f_4) == 0x4, "R7uObj_003d0724_ptr.f_4");
#endif

typedef struct R7uObj_003d0724_tmp6 {
    u8 pad_0[16];
    u16 f_10;
    u8 pad_12[30];
    GT_PTR32(void) f_30;
} R7uObj_003d0724_tmp6;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d0724_tmp6, f_10) == 0x10, "R7uObj_003d0724_tmp6.f_10");
_Static_assert(offsetof(R7uObj_003d0724_tmp6, f_30) == 0x30, "R7uObj_003d0724_tmp6.f_30");
#endif

typedef struct R7uObj_003d08fc_value {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
    u8 pad_8[4];
    s32 f_c;
    s32 f_10;
    s8 f_14;
    u8 pad_15[3];
    u32 f_18;
} R7uObj_003d08fc_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d08fc_value, f_4) == 0x4, "R7uObj_003d08fc_value.f_4");
_Static_assert(offsetof(R7uObj_003d08fc_value, f_c) == 0xc, "R7uObj_003d08fc_value.f_c");
_Static_assert(offsetof(R7uObj_003d08fc_value, f_10) == 0x10, "R7uObj_003d08fc_value.f_10");
_Static_assert(offsetof(R7uObj_003d08fc_value, f_14) == 0x14, "R7uObj_003d08fc_value.f_14");
_Static_assert(offsetof(R7uObj_003d08fc_value, f_18) == 0x18, "R7uObj_003d08fc_value.f_18");
#endif

typedef struct R7uObj_003d08fc_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003d08fc_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d08fc_ptr, f_0) == 0x0, "R7uObj_003d08fc_ptr.f_0");
#endif

typedef struct R7uObj_003d08fc_tmp7 {
    u8 pad_0[16];
    u16 f_10;
    u8 pad_12[30];
    GT_PTR32(void) f_30;
} R7uObj_003d08fc_tmp7;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d08fc_tmp7, f_10) == 0x10, "R7uObj_003d08fc_tmp7.f_10");
_Static_assert(offsetof(R7uObj_003d08fc_tmp7, f_30) == 0x30, "R7uObj_003d08fc_tmp7.f_30");
#endif

typedef struct R7uObj_003d1108_object {
    GT_PTR32(void) f_0;
    u8 pad_4[12];
    GT_PTR32(void) f_10;
} R7uObj_003d1108_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d1108_object, f_0) == 0x0, "R7uObj_003d1108_object.f_0");
_Static_assert(offsetof(R7uObj_003d1108_object, f_10) == 0x10, "R7uObj_003d1108_object.f_10");
#endif

typedef struct R7uObj_003d1108_tmp {
    u8 pad_0[44];
    GT_PTR32(void) f_2c;
    s8 f_30;
    u8 pad_31[3];
    GT_PTR32(void) f_34;
    GT_PTR32(void) f_38;
} R7uObj_003d1108_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d1108_tmp, f_2c) == 0x2c, "R7uObj_003d1108_tmp.f_2c");
_Static_assert(offsetof(R7uObj_003d1108_tmp, f_30) == 0x30, "R7uObj_003d1108_tmp.f_30");
_Static_assert(offsetof(R7uObj_003d1108_tmp, f_34) == 0x34, "R7uObj_003d1108_tmp.f_34");
_Static_assert(offsetof(R7uObj_003d1108_tmp, f_38) == 0x38, "R7uObj_003d1108_tmp.f_38");
#endif

typedef struct R7uObj_003d1108_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003d1108_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d1108_ptr2, f_0) == 0x0, "R7uObj_003d1108_ptr2.f_0");
#endif

typedef struct R7uObj_003d1108_ptr3 {
    GT_PTR32(void) f_0;
} R7uObj_003d1108_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d1108_ptr3, f_0) == 0x0, "R7uObj_003d1108_ptr3.f_0");
#endif

typedef struct R7uObj_003d123c_object {
    GT_PTR32(void) f_0;
    u8 pad_4[12];
    GT_PTR32(void) f_10;
} R7uObj_003d123c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d123c_object, f_0) == 0x0, "R7uObj_003d123c_object.f_0");
_Static_assert(offsetof(R7uObj_003d123c_object, f_10) == 0x10, "R7uObj_003d123c_object.f_10");
#endif

typedef struct R7uObj_003d123c_tmp {
    u8 pad_0[44];
    GT_PTR32(void) f_2c;
    s8 f_30;
    u8 pad_31[3];
    GT_PTR32(void) f_34;
    GT_PTR32(void) f_38;
} R7uObj_003d123c_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d123c_tmp, f_2c) == 0x2c, "R7uObj_003d123c_tmp.f_2c");
_Static_assert(offsetof(R7uObj_003d123c_tmp, f_30) == 0x30, "R7uObj_003d123c_tmp.f_30");
_Static_assert(offsetof(R7uObj_003d123c_tmp, f_34) == 0x34, "R7uObj_003d123c_tmp.f_34");
_Static_assert(offsetof(R7uObj_003d123c_tmp, f_38) == 0x38, "R7uObj_003d123c_tmp.f_38");
#endif

typedef struct R7uObj_003d123c_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003d123c_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d123c_ptr2, f_0) == 0x0, "R7uObj_003d123c_ptr2.f_0");
#endif

typedef struct R7uObj_003d123c_ptr3 {
    GT_PTR32(void) f_0;
} R7uObj_003d123c_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d123c_ptr3, f_0) == 0x0, "R7uObj_003d123c_ptr3.f_0");
#endif

typedef struct R7uObj_003d1394_object {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
    u8 pad_c[4];
    GT_PTR32(void) f_10;
    u8 pad_14[4];
    GT_PTR32(void) f_18;
    GT_PTR32(void) f_1c;
    u8 pad_20[40];
    GT_PTR32(void) f_48;
    u8 pad_4c[24];
    GT_PTR32(void) f_64;
    u8 pad_68[24];
    GT_PTR32(void) f_80;
    u8 pad_84[24];
    GT_PTR32(void) f_9c;
    u8 pad_a0[40];
    GT_PTR32(void) f_c8;
    u8 pad_cc[24];
    GT_PTR32(void) f_e4;
    u8 pad_e8[40];
    GT_PTR32(void) f_110;
    u8 pad_114[40];
    u32 f_13c;
    GT_PTR32(void) f_140;
} R7uObj_003d1394_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d1394_object, f_0) == 0x0, "R7uObj_003d1394_object.f_0");
_Static_assert(offsetof(R7uObj_003d1394_object, f_8) == 0x8, "R7uObj_003d1394_object.f_8");
_Static_assert(offsetof(R7uObj_003d1394_object, f_10) == 0x10, "R7uObj_003d1394_object.f_10");
_Static_assert(offsetof(R7uObj_003d1394_object, f_18) == 0x18, "R7uObj_003d1394_object.f_18");
_Static_assert(offsetof(R7uObj_003d1394_object, f_1c) == 0x1c, "R7uObj_003d1394_object.f_1c");
_Static_assert(offsetof(R7uObj_003d1394_object, f_48) == 0x48, "R7uObj_003d1394_object.f_48");
_Static_assert(offsetof(R7uObj_003d1394_object, f_64) == 0x64, "R7uObj_003d1394_object.f_64");
_Static_assert(offsetof(R7uObj_003d1394_object, f_80) == 0x80, "R7uObj_003d1394_object.f_80");
_Static_assert(offsetof(R7uObj_003d1394_object, f_9c) == 0x9c, "R7uObj_003d1394_object.f_9c");
_Static_assert(offsetof(R7uObj_003d1394_object, f_c8) == 0xc8, "R7uObj_003d1394_object.f_c8");
_Static_assert(offsetof(R7uObj_003d1394_object, f_e4) == 0xe4, "R7uObj_003d1394_object.f_e4");
_Static_assert(offsetof(R7uObj_003d1394_object, f_110) == 0x110, "R7uObj_003d1394_object.f_110");
_Static_assert(offsetof(R7uObj_003d1394_object, f_13c) == 0x13c, "R7uObj_003d1394_object.f_13c");
_Static_assert(offsetof(R7uObj_003d1394_object, f_140) == 0x140, "R7uObj_003d1394_object.f_140");
#endif

typedef struct R7uObj_003d1394_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003d1394_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d1394_ptr, f_0) == 0x0, "R7uObj_003d1394_ptr.f_0");
_Static_assert(offsetof(R7uObj_003d1394_ptr, f_4) == 0x4, "R7uObj_003d1394_ptr.f_4");
_Static_assert(offsetof(R7uObj_003d1394_ptr, f_8) == 0x8, "R7uObj_003d1394_ptr.f_8");
#endif

typedef struct R7uObj_003d1600_object {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
    u8 pad_c[4];
    GT_PTR32(void) f_10;
    u8 pad_14[4];
    GT_PTR32(void) f_18;
    GT_PTR32(void) f_1c;
    u8 pad_20[40];
    GT_PTR32(void) f_48;
    u8 pad_4c[24];
    GT_PTR32(void) f_64;
    u8 pad_68[24];
    GT_PTR32(void) f_80;
    u8 pad_84[24];
    GT_PTR32(void) f_9c;
    u8 pad_a0[40];
    GT_PTR32(void) f_c8;
    u8 pad_cc[24];
    GT_PTR32(void) f_e4;
    u8 pad_e8[40];
    GT_PTR32(void) f_110;
    u8 pad_114[40];
    u32 f_13c;
    GT_PTR32(void) f_140;
} R7uObj_003d1600_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d1600_object, f_0) == 0x0, "R7uObj_003d1600_object.f_0");
_Static_assert(offsetof(R7uObj_003d1600_object, f_8) == 0x8, "R7uObj_003d1600_object.f_8");
_Static_assert(offsetof(R7uObj_003d1600_object, f_10) == 0x10, "R7uObj_003d1600_object.f_10");
_Static_assert(offsetof(R7uObj_003d1600_object, f_18) == 0x18, "R7uObj_003d1600_object.f_18");
_Static_assert(offsetof(R7uObj_003d1600_object, f_1c) == 0x1c, "R7uObj_003d1600_object.f_1c");
_Static_assert(offsetof(R7uObj_003d1600_object, f_48) == 0x48, "R7uObj_003d1600_object.f_48");
_Static_assert(offsetof(R7uObj_003d1600_object, f_64) == 0x64, "R7uObj_003d1600_object.f_64");
_Static_assert(offsetof(R7uObj_003d1600_object, f_80) == 0x80, "R7uObj_003d1600_object.f_80");
_Static_assert(offsetof(R7uObj_003d1600_object, f_9c) == 0x9c, "R7uObj_003d1600_object.f_9c");
_Static_assert(offsetof(R7uObj_003d1600_object, f_c8) == 0xc8, "R7uObj_003d1600_object.f_c8");
_Static_assert(offsetof(R7uObj_003d1600_object, f_e4) == 0xe4, "R7uObj_003d1600_object.f_e4");
_Static_assert(offsetof(R7uObj_003d1600_object, f_110) == 0x110, "R7uObj_003d1600_object.f_110");
_Static_assert(offsetof(R7uObj_003d1600_object, f_13c) == 0x13c, "R7uObj_003d1600_object.f_13c");
_Static_assert(offsetof(R7uObj_003d1600_object, f_140) == 0x140, "R7uObj_003d1600_object.f_140");
#endif

typedef struct R7uObj_003d1600_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003d1600_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d1600_ptr, f_0) == 0x0, "R7uObj_003d1600_ptr.f_0");
_Static_assert(offsetof(R7uObj_003d1600_ptr, f_4) == 0x4, "R7uObj_003d1600_ptr.f_4");
_Static_assert(offsetof(R7uObj_003d1600_ptr, f_8) == 0x8, "R7uObj_003d1600_ptr.f_8");
#endif

typedef struct R7uObj_003d1870_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
    GT_PTR32(void) f_18;
    u8 pad_1c[288];
    GT_PTR32(void) f_13c;
    GT_PTR32(void) f_140;
    GT_PTR32(void) f_144;
    GT_PTR32(void) f_148;
    GT_PTR32(void) f_14c;
    GT_PTR32(void) f_150;
    GT_PTR32(void) f_154;
    GT_PTR32(void) f_158;
} R7uObj_003d1870_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d1870_object, f_0) == 0x0, "R7uObj_003d1870_object.f_0");
_Static_assert(offsetof(R7uObj_003d1870_object, f_4) == 0x4, "R7uObj_003d1870_object.f_4");
_Static_assert(offsetof(R7uObj_003d1870_object, f_8) == 0x8, "R7uObj_003d1870_object.f_8");
_Static_assert(offsetof(R7uObj_003d1870_object, f_c) == 0xc, "R7uObj_003d1870_object.f_c");
_Static_assert(offsetof(R7uObj_003d1870_object, f_10) == 0x10, "R7uObj_003d1870_object.f_10");
_Static_assert(offsetof(R7uObj_003d1870_object, f_14) == 0x14, "R7uObj_003d1870_object.f_14");
_Static_assert(offsetof(R7uObj_003d1870_object, f_18) == 0x18, "R7uObj_003d1870_object.f_18");
_Static_assert(offsetof(R7uObj_003d1870_object, f_13c) == 0x13c, "R7uObj_003d1870_object.f_13c");
_Static_assert(offsetof(R7uObj_003d1870_object, f_140) == 0x140, "R7uObj_003d1870_object.f_140");
_Static_assert(offsetof(R7uObj_003d1870_object, f_144) == 0x144, "R7uObj_003d1870_object.f_144");
_Static_assert(offsetof(R7uObj_003d1870_object, f_148) == 0x148, "R7uObj_003d1870_object.f_148");
_Static_assert(offsetof(R7uObj_003d1870_object, f_14c) == 0x14c, "R7uObj_003d1870_object.f_14c");
_Static_assert(offsetof(R7uObj_003d1870_object, f_150) == 0x150, "R7uObj_003d1870_object.f_150");
_Static_assert(offsetof(R7uObj_003d1870_object, f_154) == 0x154, "R7uObj_003d1870_object.f_154");
_Static_assert(offsetof(R7uObj_003d1870_object, f_158) == 0x158, "R7uObj_003d1870_object.f_158");
#endif

typedef struct R7uObj_003d1870_object2 {
    u32 f_0;
    GT_PTR32(void) f_4;
    u32 f_8;
    GT_PTR32(void) f_c;
} R7uObj_003d1870_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d1870_object2, f_0) == 0x0, "R7uObj_003d1870_object2.f_0");
_Static_assert(offsetof(R7uObj_003d1870_object2, f_4) == 0x4, "R7uObj_003d1870_object2.f_4");
_Static_assert(offsetof(R7uObj_003d1870_object2, f_8) == 0x8, "R7uObj_003d1870_object2.f_8");
_Static_assert(offsetof(R7uObj_003d1870_object2, f_c) == 0xc, "R7uObj_003d1870_object2.f_c");
#endif

typedef struct R7uObj_003d1870_tmp {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003d1870_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d1870_tmp, f_4) == 0x4, "R7uObj_003d1870_tmp.f_4");
#endif

typedef struct R7uObj_003d1d0c_value {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    u8 pad_c[8];
    GT_PTR32(void) f_14;
} R7uObj_003d1d0c_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d1d0c_value, f_8) == 0x8, "R7uObj_003d1d0c_value.f_8");
_Static_assert(offsetof(R7uObj_003d1d0c_value, f_14) == 0x14, "R7uObj_003d1d0c_value.f_14");
#endif

typedef struct R7uObj_003d1d0c_tmp {
    u8 pad_0[108];
    GT_PTR32(void) f_6c;
    GT_PTR32(void) f_70;
    u8 pad_74[4];
    GT_PTR32(void) f_78;
} R7uObj_003d1d0c_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d1d0c_tmp, f_6c) == 0x6c, "R7uObj_003d1d0c_tmp.f_6c");
_Static_assert(offsetof(R7uObj_003d1d0c_tmp, f_70) == 0x70, "R7uObj_003d1d0c_tmp.f_70");
_Static_assert(offsetof(R7uObj_003d1d0c_tmp, f_78) == 0x78, "R7uObj_003d1d0c_tmp.f_78");
#endif

typedef struct R7uObj_003d1d54_value {
    u8 pad_0[152];
    GT_PTR32(void) f_98;
} R7uObj_003d1d54_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d1d54_value, f_98) == 0x98, "R7uObj_003d1d54_value.f_98");
#endif

typedef struct R7uObj_003d1d54_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003d1d54_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d1d54_object2, f_0) == 0x0, "R7uObj_003d1d54_object2.f_0");
#endif

typedef struct R7uObj_003d1d54_ptr {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
} R7uObj_003d1d54_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d1d54_ptr, f_0) == 0x0, "R7uObj_003d1d54_ptr.f_0");
_Static_assert(offsetof(R7uObj_003d1d54_ptr, f_8) == 0x8, "R7uObj_003d1d54_ptr.f_8");
#endif

typedef struct R7uObj_003d1d54_ptr2 {
    u32 f_0;
} R7uObj_003d1d54_ptr2;

_Static_assert(offsetof(R7uObj_003d1d54_ptr2, f_0) == 0x0, "R7uObj_003d1d54_ptr2.f_0");

typedef struct R7uObj_003d1e00_value {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
} R7uObj_003d1e00_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d1e00_value, f_8) == 0x8, "R7uObj_003d1e00_value.f_8");
#endif

typedef struct R7uObj_003d1e00_tmp {
    u8 pad_0[108];
    GT_PTR32(void) f_6c;
    GT_PTR32(void) f_70;
    u8 pad_74[4];
    GT_PTR32(void) f_78;
} R7uObj_003d1e00_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d1e00_tmp, f_6c) == 0x6c, "R7uObj_003d1e00_tmp.f_6c");
_Static_assert(offsetof(R7uObj_003d1e00_tmp, f_70) == 0x70, "R7uObj_003d1e00_tmp.f_70");
_Static_assert(offsetof(R7uObj_003d1e00_tmp, f_78) == 0x78, "R7uObj_003d1e00_tmp.f_78");
#endif

typedef struct R7uObj_003d1e54_value {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    u8 pad_c[8];
    GT_PTR32(void) f_14;
} R7uObj_003d1e54_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d1e54_value, f_8) == 0x8, "R7uObj_003d1e54_value.f_8");
_Static_assert(offsetof(R7uObj_003d1e54_value, f_14) == 0x14, "R7uObj_003d1e54_value.f_14");
#endif

typedef struct R7uObj_003d1e54_tmp {
    u8 pad_0[108];
    GT_PTR32(void) f_6c;
    GT_PTR32(void) f_70;
    u8 pad_74[4];
    GT_PTR32(void) f_78;
} R7uObj_003d1e54_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d1e54_tmp, f_6c) == 0x6c, "R7uObj_003d1e54_tmp.f_6c");
_Static_assert(offsetof(R7uObj_003d1e54_tmp, f_70) == 0x70, "R7uObj_003d1e54_tmp.f_70");
_Static_assert(offsetof(R7uObj_003d1e54_tmp, f_78) == 0x78, "R7uObj_003d1e54_tmp.f_78");
#endif

typedef struct R7uObj_003d1e84_value {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
} R7uObj_003d1e84_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d1e84_value, f_8) == 0x8, "R7uObj_003d1e84_value.f_8");
#endif

typedef struct R7uObj_003d1e84_tmp {
    u8 pad_0[108];
    GT_PTR32(void) f_6c;
    GT_PTR32(void) f_70;
    u8 pad_74[4];
    GT_PTR32(void) f_78;
} R7uObj_003d1e84_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d1e84_tmp, f_6c) == 0x6c, "R7uObj_003d1e84_tmp.f_6c");
_Static_assert(offsetof(R7uObj_003d1e84_tmp, f_70) == 0x70, "R7uObj_003d1e84_tmp.f_70");
_Static_assert(offsetof(R7uObj_003d1e84_tmp, f_78) == 0x78, "R7uObj_003d1e84_tmp.f_78");
#endif

typedef struct R7uObj_003d1ed8_value {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
} R7uObj_003d1ed8_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d1ed8_value, f_c) == 0xc, "R7uObj_003d1ed8_value.f_c");
#endif

typedef struct R7uObj_003d1ed8_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003d1ed8_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d1ed8_ptr, f_0) == 0x0, "R7uObj_003d1ed8_ptr.f_0");
#endif

typedef struct R7uObj_003d1efc_value {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
} R7uObj_003d1efc_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d1efc_value, f_c) == 0xc, "R7uObj_003d1efc_value.f_c");
#endif

typedef struct R7uObj_003d1efc_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003d1efc_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d1efc_ptr, f_0) == 0x0, "R7uObj_003d1efc_ptr.f_0");
#endif

typedef struct R7uObj_003d1f20_object3 {
    GT_PTR32(void) f_0;
    u32 f_4;
} R7uObj_003d1f20_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d1f20_object3, f_0) == 0x0, "R7uObj_003d1f20_object3.f_0");
_Static_assert(offsetof(R7uObj_003d1f20_object3, f_4) == 0x4, "R7uObj_003d1f20_object3.f_4");
#endif

typedef struct R7uObj_003d1f20_object {
    GT_PTR32(void) f_0;
} R7uObj_003d1f20_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d1f20_object, f_0) == 0x0, "R7uObj_003d1f20_object.f_0");
#endif

typedef struct R7uObj_003d1f20_tmp {
    u8 pad_0[20];
    s8 f_14;
    u8 pad_15[3];
    GT_PTR32(void) f_18;
    GT_PTR32(void) f_1c;
    GT_PTR32(void) f_20;
} R7uObj_003d1f20_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d1f20_tmp, f_14) == 0x14, "R7uObj_003d1f20_tmp.f_14");
_Static_assert(offsetof(R7uObj_003d1f20_tmp, f_18) == 0x18, "R7uObj_003d1f20_tmp.f_18");
_Static_assert(offsetof(R7uObj_003d1f20_tmp, f_1c) == 0x1c, "R7uObj_003d1f20_tmp.f_1c");
_Static_assert(offsetof(R7uObj_003d1f20_tmp, f_20) == 0x20, "R7uObj_003d1f20_tmp.f_20");
#endif

typedef struct R7uObj_003d1f20_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
} R7uObj_003d1f20_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d1f20_ptr, f_0) == 0x0, "R7uObj_003d1f20_ptr.f_0");
_Static_assert(offsetof(R7uObj_003d1f20_ptr, f_4) == 0x4, "R7uObj_003d1f20_ptr.f_4");
_Static_assert(offsetof(R7uObj_003d1f20_ptr, f_8) == 0x8, "R7uObj_003d1f20_ptr.f_8");
_Static_assert(offsetof(R7uObj_003d1f20_ptr, f_c) == 0xc, "R7uObj_003d1f20_ptr.f_c");
_Static_assert(offsetof(R7uObj_003d1f20_ptr, f_10) == 0x10, "R7uObj_003d1f20_ptr.f_10");
#endif

typedef struct R7uObj_003d1f20_tmp2 {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003d1f20_tmp2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d1f20_tmp2, f_4) == 0x4, "R7uObj_003d1f20_tmp2.f_4");
#endif

typedef struct R7uObj_003d2054_object {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    u32 f_10;
} R7uObj_003d2054_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d2054_object, f_0) == 0x0, "R7uObj_003d2054_object.f_0");
_Static_assert(offsetof(R7uObj_003d2054_object, f_8) == 0x8, "R7uObj_003d2054_object.f_8");
_Static_assert(offsetof(R7uObj_003d2054_object, f_c) == 0xc, "R7uObj_003d2054_object.f_c");
_Static_assert(offsetof(R7uObj_003d2054_object, f_10) == 0x10, "R7uObj_003d2054_object.f_10");
#endif

typedef struct R7uObj_003d20c8_object {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    u32 f_10;
} R7uObj_003d20c8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d20c8_object, f_0) == 0x0, "R7uObj_003d20c8_object.f_0");
_Static_assert(offsetof(R7uObj_003d20c8_object, f_8) == 0x8, "R7uObj_003d20c8_object.f_8");
_Static_assert(offsetof(R7uObj_003d20c8_object, f_c) == 0xc, "R7uObj_003d20c8_object.f_c");
_Static_assert(offsetof(R7uObj_003d20c8_object, f_10) == 0x10, "R7uObj_003d20c8_object.f_10");
#endif

typedef struct R7uObj_003d2140_object {
    GT_PTR32(void) f_0;
    u8 pad_4[12];
    GT_PTR32(void) f_10;
} R7uObj_003d2140_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d2140_object, f_0) == 0x0, "R7uObj_003d2140_object.f_0");
_Static_assert(offsetof(R7uObj_003d2140_object, f_10) == 0x10, "R7uObj_003d2140_object.f_10");
#endif

typedef struct R7uObj_003d2140_tmp {
    u8 pad_0[44];
    GT_PTR32(void) f_2c;
    s8 f_30;
    u8 pad_31[3];
    GT_PTR32(void) f_34;
    GT_PTR32(void) f_38;
} R7uObj_003d2140_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d2140_tmp, f_2c) == 0x2c, "R7uObj_003d2140_tmp.f_2c");
_Static_assert(offsetof(R7uObj_003d2140_tmp, f_30) == 0x30, "R7uObj_003d2140_tmp.f_30");
_Static_assert(offsetof(R7uObj_003d2140_tmp, f_34) == 0x34, "R7uObj_003d2140_tmp.f_34");
_Static_assert(offsetof(R7uObj_003d2140_tmp, f_38) == 0x38, "R7uObj_003d2140_tmp.f_38");
#endif

typedef struct R7uObj_003d2140_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003d2140_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d2140_ptr2, f_0) == 0x0, "R7uObj_003d2140_ptr2.f_0");
#endif

typedef struct R7uObj_003d2140_ptr3 {
    GT_PTR32(void) f_0;
} R7uObj_003d2140_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d2140_ptr3, f_0) == 0x0, "R7uObj_003d2140_ptr3.f_0");
#endif

typedef struct R7uObj_003d2274_object {
    GT_PTR32(void) f_0;
    u8 pad_4[12];
    GT_PTR32(void) f_10;
} R7uObj_003d2274_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d2274_object, f_0) == 0x0, "R7uObj_003d2274_object.f_0");
_Static_assert(offsetof(R7uObj_003d2274_object, f_10) == 0x10, "R7uObj_003d2274_object.f_10");
#endif

typedef struct R7uObj_003d2274_tmp {
    u8 pad_0[44];
    GT_PTR32(void) f_2c;
    s8 f_30;
    u8 pad_31[3];
    GT_PTR32(void) f_34;
    GT_PTR32(void) f_38;
} R7uObj_003d2274_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d2274_tmp, f_2c) == 0x2c, "R7uObj_003d2274_tmp.f_2c");
_Static_assert(offsetof(R7uObj_003d2274_tmp, f_30) == 0x30, "R7uObj_003d2274_tmp.f_30");
_Static_assert(offsetof(R7uObj_003d2274_tmp, f_34) == 0x34, "R7uObj_003d2274_tmp.f_34");
_Static_assert(offsetof(R7uObj_003d2274_tmp, f_38) == 0x38, "R7uObj_003d2274_tmp.f_38");
#endif

typedef struct R7uObj_003d2274_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003d2274_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d2274_ptr2, f_0) == 0x0, "R7uObj_003d2274_ptr2.f_0");
#endif

typedef struct R7uObj_003d2274_ptr3 {
    GT_PTR32(void) f_0;
} R7uObj_003d2274_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d2274_ptr3, f_0) == 0x0, "R7uObj_003d2274_ptr3.f_0");
#endif

typedef struct R7uObj_003d23a0_object {
    GT_PTR32(void) f_0;
    u8 pad_4[12];
    GT_PTR32(void) f_10;
} R7uObj_003d23a0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d23a0_object, f_0) == 0x0, "R7uObj_003d23a0_object.f_0");
_Static_assert(offsetof(R7uObj_003d23a0_object, f_10) == 0x10, "R7uObj_003d23a0_object.f_10");
#endif

typedef struct R7uObj_003d23a0_tmp {
    u8 pad_0[44];
    GT_PTR32(void) f_2c;
    s8 f_30;
    u8 pad_31[3];
    GT_PTR32(void) f_34;
    GT_PTR32(void) f_38;
} R7uObj_003d23a0_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d23a0_tmp, f_2c) == 0x2c, "R7uObj_003d23a0_tmp.f_2c");
_Static_assert(offsetof(R7uObj_003d23a0_tmp, f_30) == 0x30, "R7uObj_003d23a0_tmp.f_30");
_Static_assert(offsetof(R7uObj_003d23a0_tmp, f_34) == 0x34, "R7uObj_003d23a0_tmp.f_34");
_Static_assert(offsetof(R7uObj_003d23a0_tmp, f_38) == 0x38, "R7uObj_003d23a0_tmp.f_38");
#endif

typedef struct R7uObj_003d23a0_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003d23a0_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d23a0_ptr2, f_0) == 0x0, "R7uObj_003d23a0_ptr2.f_0");
#endif

typedef struct R7uObj_003d23a0_ptr3 {
    GT_PTR32(void) f_0;
} R7uObj_003d23a0_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d23a0_ptr3, f_0) == 0x0, "R7uObj_003d23a0_ptr3.f_0");
#endif

typedef struct R7uObj_003d24d4_object {
    GT_PTR32(void) f_0;
    u8 pad_4[12];
    GT_PTR32(void) f_10;
} R7uObj_003d24d4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d24d4_object, f_0) == 0x0, "R7uObj_003d24d4_object.f_0");
_Static_assert(offsetof(R7uObj_003d24d4_object, f_10) == 0x10, "R7uObj_003d24d4_object.f_10");
#endif

typedef struct R7uObj_003d24d4_tmp {
    u8 pad_0[44];
    GT_PTR32(void) f_2c;
    s8 f_30;
    u8 pad_31[3];
    GT_PTR32(void) f_34;
    GT_PTR32(void) f_38;
} R7uObj_003d24d4_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d24d4_tmp, f_2c) == 0x2c, "R7uObj_003d24d4_tmp.f_2c");
_Static_assert(offsetof(R7uObj_003d24d4_tmp, f_30) == 0x30, "R7uObj_003d24d4_tmp.f_30");
_Static_assert(offsetof(R7uObj_003d24d4_tmp, f_34) == 0x34, "R7uObj_003d24d4_tmp.f_34");
_Static_assert(offsetof(R7uObj_003d24d4_tmp, f_38) == 0x38, "R7uObj_003d24d4_tmp.f_38");
#endif

typedef struct R7uObj_003d24d4_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003d24d4_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d24d4_ptr2, f_0) == 0x0, "R7uObj_003d24d4_ptr2.f_0");
#endif

typedef struct R7uObj_003d24d4_ptr3 {
    GT_PTR32(void) f_0;
} R7uObj_003d24d4_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d24d4_ptr3, f_0) == 0x0, "R7uObj_003d24d4_ptr3.f_0");
#endif

typedef struct R7uObj_003d2600_object2 {
    u32 f_0;
} R7uObj_003d2600_object2;

_Static_assert(offsetof(R7uObj_003d2600_object2, f_0) == 0x0, "R7uObj_003d2600_object2.f_0");

typedef struct R7uObj_003d2600_object {
    GT_PTR32(void) f_0;
} R7uObj_003d2600_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d2600_object, f_0) == 0x0, "R7uObj_003d2600_object.f_0");
#endif

typedef struct R7uObj_003d2600_tmp2 {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
} R7uObj_003d2600_tmp2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d2600_tmp2, f_8) == 0x8, "R7uObj_003d2600_tmp2.f_8");
#endif

typedef struct R7uObj_003d2600_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003d2600_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d2600_ptr2, f_0) == 0x0, "R7uObj_003d2600_ptr2.f_0");
#endif

typedef struct R7uObj_003d2600_ptr {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
} R7uObj_003d2600_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d2600_ptr, f_0) == 0x0, "R7uObj_003d2600_ptr.f_0");
_Static_assert(offsetof(R7uObj_003d2600_ptr, f_8) == 0x8, "R7uObj_003d2600_ptr.f_8");
#endif

typedef struct R7uObj_003d268c_object2 {
    u32 f_0;
} R7uObj_003d268c_object2;

_Static_assert(offsetof(R7uObj_003d268c_object2, f_0) == 0x0, "R7uObj_003d268c_object2.f_0");

typedef struct R7uObj_003d268c_object {
    GT_PTR32(void) f_0;
} R7uObj_003d268c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d268c_object, f_0) == 0x0, "R7uObj_003d268c_object.f_0");
#endif

typedef struct R7uObj_003d268c_tmp2 {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
} R7uObj_003d268c_tmp2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d268c_tmp2, f_8) == 0x8, "R7uObj_003d268c_tmp2.f_8");
#endif

typedef struct R7uObj_003d268c_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003d268c_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d268c_ptr2, f_0) == 0x0, "R7uObj_003d268c_ptr2.f_0");
#endif

typedef struct R7uObj_003d268c_ptr {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
} R7uObj_003d268c_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d268c_ptr, f_0) == 0x0, "R7uObj_003d268c_ptr.f_0");
_Static_assert(offsetof(R7uObj_003d268c_ptr, f_8) == 0x8, "R7uObj_003d268c_ptr.f_8");
#endif

typedef struct R7uObj_003d2718_object {
    GT_PTR32(void) f_0;
    u8 pad_4[16];
    GT_PTR32(void) f_14;
} R7uObj_003d2718_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d2718_object, f_0) == 0x0, "R7uObj_003d2718_object.f_0");
_Static_assert(offsetof(R7uObj_003d2718_object, f_14) == 0x14, "R7uObj_003d2718_object.f_14");
#endif

typedef struct R7uObj_003d2718_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003d2718_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d2718_ptr, f_0) == 0x0, "R7uObj_003d2718_ptr.f_0");
_Static_assert(offsetof(R7uObj_003d2718_ptr, f_4) == 0x4, "R7uObj_003d2718_ptr.f_4");
_Static_assert(offsetof(R7uObj_003d2718_ptr, f_8) == 0x8, "R7uObj_003d2718_ptr.f_8");
#endif

typedef struct R7uObj_003d27b8_object {
    GT_PTR32(void) f_0;
    u8 pad_4[16];
    GT_PTR32(void) f_14;
} R7uObj_003d27b8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d27b8_object, f_0) == 0x0, "R7uObj_003d27b8_object.f_0");
_Static_assert(offsetof(R7uObj_003d27b8_object, f_14) == 0x14, "R7uObj_003d27b8_object.f_14");
#endif

typedef struct R7uObj_003d27b8_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003d27b8_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d27b8_ptr, f_0) == 0x0, "R7uObj_003d27b8_ptr.f_0");
_Static_assert(offsetof(R7uObj_003d27b8_ptr, f_4) == 0x4, "R7uObj_003d27b8_ptr.f_4");
_Static_assert(offsetof(R7uObj_003d27b8_ptr, f_8) == 0x8, "R7uObj_003d27b8_ptr.f_8");
#endif

typedef struct R7uObj_003d2bc0_object {
    GT_PTR32(void) f_0;
    u8 pad_4[32];
    GT_PTR32(void) f_24;
    u8 pad_28[4];
    GT_PTR32(void) f_2c;
} R7uObj_003d2bc0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d2bc0_object, f_0) == 0x0, "R7uObj_003d2bc0_object.f_0");
_Static_assert(offsetof(R7uObj_003d2bc0_object, f_24) == 0x24, "R7uObj_003d2bc0_object.f_24");
_Static_assert(offsetof(R7uObj_003d2bc0_object, f_2c) == 0x2c, "R7uObj_003d2bc0_object.f_2c");
#endif

typedef struct R7uObj_003d2bc0_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003d2bc0_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d2bc0_ptr, f_0) == 0x0, "R7uObj_003d2bc0_ptr.f_0");
_Static_assert(offsetof(R7uObj_003d2bc0_ptr, f_4) == 0x4, "R7uObj_003d2bc0_ptr.f_4");
_Static_assert(offsetof(R7uObj_003d2bc0_ptr, f_8) == 0x8, "R7uObj_003d2bc0_ptr.f_8");
#endif

typedef struct R7uObj_003d2ca4_object {
    GT_PTR32(void) f_0;
    u8 pad_4[32];
    GT_PTR32(void) f_24;
    u8 pad_28[4];
    GT_PTR32(void) f_2c;
} R7uObj_003d2ca4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d2ca4_object, f_0) == 0x0, "R7uObj_003d2ca4_object.f_0");
_Static_assert(offsetof(R7uObj_003d2ca4_object, f_24) == 0x24, "R7uObj_003d2ca4_object.f_24");
_Static_assert(offsetof(R7uObj_003d2ca4_object, f_2c) == 0x2c, "R7uObj_003d2ca4_object.f_2c");
#endif

typedef struct R7uObj_003d2ca4_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003d2ca4_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d2ca4_ptr, f_0) == 0x0, "R7uObj_003d2ca4_ptr.f_0");
_Static_assert(offsetof(R7uObj_003d2ca4_ptr, f_4) == 0x4, "R7uObj_003d2ca4_ptr.f_4");
_Static_assert(offsetof(R7uObj_003d2ca4_ptr, f_8) == 0x8, "R7uObj_003d2ca4_ptr.f_8");
#endif

typedef struct R7uObj_003d2d84_object {
    GT_PTR32(void) f_0;
    u8 pad_4[32];
    GT_PTR32(void) f_24;
    u8 pad_28[4];
    GT_PTR32(void) f_2c;
} R7uObj_003d2d84_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d2d84_object, f_0) == 0x0, "R7uObj_003d2d84_object.f_0");
_Static_assert(offsetof(R7uObj_003d2d84_object, f_24) == 0x24, "R7uObj_003d2d84_object.f_24");
_Static_assert(offsetof(R7uObj_003d2d84_object, f_2c) == 0x2c, "R7uObj_003d2d84_object.f_2c");
#endif

typedef struct R7uObj_003d2d84_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003d2d84_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d2d84_ptr, f_0) == 0x0, "R7uObj_003d2d84_ptr.f_0");
_Static_assert(offsetof(R7uObj_003d2d84_ptr, f_4) == 0x4, "R7uObj_003d2d84_ptr.f_4");
_Static_assert(offsetof(R7uObj_003d2d84_ptr, f_8) == 0x8, "R7uObj_003d2d84_ptr.f_8");
#endif

typedef struct R7uObj_003d31c4_object {
    GT_PTR32(void) f_0;
    u8 pad_4[32];
    GT_PTR32(void) f_24;
    u8 pad_28[4];
    GT_PTR32(void) f_2c;
} R7uObj_003d31c4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d31c4_object, f_0) == 0x0, "R7uObj_003d31c4_object.f_0");
_Static_assert(offsetof(R7uObj_003d31c4_object, f_24) == 0x24, "R7uObj_003d31c4_object.f_24");
_Static_assert(offsetof(R7uObj_003d31c4_object, f_2c) == 0x2c, "R7uObj_003d31c4_object.f_2c");
#endif

typedef struct R7uObj_003d31c4_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003d31c4_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d31c4_ptr, f_0) == 0x0, "R7uObj_003d31c4_ptr.f_0");
_Static_assert(offsetof(R7uObj_003d31c4_ptr, f_4) == 0x4, "R7uObj_003d31c4_ptr.f_4");
_Static_assert(offsetof(R7uObj_003d31c4_ptr, f_8) == 0x8, "R7uObj_003d31c4_ptr.f_8");
#endif

typedef struct R7uObj_003d32a8_object {
    GT_PTR32(void) f_0;
    u8 pad_4[32];
    GT_PTR32(void) f_24;
    u8 pad_28[4];
    GT_PTR32(void) f_2c;
} R7uObj_003d32a8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d32a8_object, f_0) == 0x0, "R7uObj_003d32a8_object.f_0");
_Static_assert(offsetof(R7uObj_003d32a8_object, f_24) == 0x24, "R7uObj_003d32a8_object.f_24");
_Static_assert(offsetof(R7uObj_003d32a8_object, f_2c) == 0x2c, "R7uObj_003d32a8_object.f_2c");
#endif

typedef struct R7uObj_003d32a8_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003d32a8_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d32a8_ptr, f_0) == 0x0, "R7uObj_003d32a8_ptr.f_0");
_Static_assert(offsetof(R7uObj_003d32a8_ptr, f_4) == 0x4, "R7uObj_003d32a8_ptr.f_4");
_Static_assert(offsetof(R7uObj_003d32a8_ptr, f_8) == 0x8, "R7uObj_003d32a8_ptr.f_8");
#endif

typedef struct R7uObj_003d3388_object {
    GT_PTR32(void) f_0;
    u8 pad_4[32];
    GT_PTR32(void) f_24;
    u8 pad_28[4];
    GT_PTR32(void) f_2c;
} R7uObj_003d3388_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d3388_object, f_0) == 0x0, "R7uObj_003d3388_object.f_0");
_Static_assert(offsetof(R7uObj_003d3388_object, f_24) == 0x24, "R7uObj_003d3388_object.f_24");
_Static_assert(offsetof(R7uObj_003d3388_object, f_2c) == 0x2c, "R7uObj_003d3388_object.f_2c");
#endif

typedef struct R7uObj_003d3388_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003d3388_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d3388_ptr, f_0) == 0x0, "R7uObj_003d3388_ptr.f_0");
_Static_assert(offsetof(R7uObj_003d3388_ptr, f_4) == 0x4, "R7uObj_003d3388_ptr.f_4");
_Static_assert(offsetof(R7uObj_003d3388_ptr, f_8) == 0x8, "R7uObj_003d3388_ptr.f_8");
#endif

typedef struct R7uObj_003d35b4_object2 {
    s32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003d35b4_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d35b4_object2, f_0) == 0x0, "R7uObj_003d35b4_object2.f_0");
_Static_assert(offsetof(R7uObj_003d35b4_object2, f_4) == 0x4, "R7uObj_003d35b4_object2.f_4");
#endif

typedef struct R7uObj_003d35b4_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003d35b4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d35b4_object, f_0) == 0x0, "R7uObj_003d35b4_object.f_0");
_Static_assert(offsetof(R7uObj_003d35b4_object, f_4) == 0x4, "R7uObj_003d35b4_object.f_4");
#endif

typedef struct R7uObj_003d35b4_ptr4 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003d35b4_ptr4;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d35b4_ptr4, f_0) == 0x0, "R7uObj_003d35b4_ptr4.f_0");
_Static_assert(offsetof(R7uObj_003d35b4_ptr4, f_4) == 0x4, "R7uObj_003d35b4_ptr4.f_4");
_Static_assert(offsetof(R7uObj_003d35b4_ptr4, f_8) == 0x8, "R7uObj_003d35b4_ptr4.f_8");
#endif

typedef struct R7uObj_003d35b4_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_003d35b4_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d35b4_ptr2, f_0) == 0x0, "R7uObj_003d35b4_ptr2.f_0");
#endif

typedef struct R7uObj_003d35b4_ptr {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
} R7uObj_003d35b4_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d35b4_ptr, f_0) == 0x0, "R7uObj_003d35b4_ptr.f_0");
_Static_assert(offsetof(R7uObj_003d35b4_ptr, f_4) == 0x4, "R7uObj_003d35b4_ptr.f_4");
_Static_assert(offsetof(R7uObj_003d35b4_ptr, f_8) == 0x8, "R7uObj_003d35b4_ptr.f_8");
_Static_assert(offsetof(R7uObj_003d35b4_ptr, f_c) == 0xc, "R7uObj_003d35b4_ptr.f_c");
_Static_assert(offsetof(R7uObj_003d35b4_ptr, f_10) == 0x10, "R7uObj_003d35b4_ptr.f_10");
_Static_assert(offsetof(R7uObj_003d35b4_ptr, f_14) == 0x14, "R7uObj_003d35b4_ptr.f_14");
#endif

typedef struct R7uObj_003d35b4_ptr3 {
    GT_PTR32(void) f_0;
} R7uObj_003d35b4_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d35b4_ptr3, f_0) == 0x0, "R7uObj_003d35b4_ptr3.f_0");
#endif

typedef struct R7uObj_003d3974_object {
    GT_PTR32(void) f_0;
    s32 f_4;
    GT_PTR32(void) f_8;
    u8 pad_c[52];
    GT_PTR32(void) f_40;
    u8 pad_44[16];
    s32 f_54;
    u8 pad_58[12];
    s32 f_64;
    GT_PTR32(void) f_68;
    GT_PTR32(void) f_6c;
    GT_PTR32(void) f_70;
    GT_PTR32(void) f_74;
    u8 pad_78[108];
    GT_PTR32(void) f_e4;
    u8 pad_e8[84];
    GT_PTR32(void) f_13c;
    GT_PTR32(void) f_140;
    s32 f_144;
    GT_PTR32(void) f_148;
} R7uObj_003d3974_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d3974_object, f_0) == 0x0, "R7uObj_003d3974_object.f_0");
_Static_assert(offsetof(R7uObj_003d3974_object, f_4) == 0x4, "R7uObj_003d3974_object.f_4");
_Static_assert(offsetof(R7uObj_003d3974_object, f_8) == 0x8, "R7uObj_003d3974_object.f_8");
_Static_assert(offsetof(R7uObj_003d3974_object, f_40) == 0x40, "R7uObj_003d3974_object.f_40");
_Static_assert(offsetof(R7uObj_003d3974_object, f_54) == 0x54, "R7uObj_003d3974_object.f_54");
_Static_assert(offsetof(R7uObj_003d3974_object, f_64) == 0x64, "R7uObj_003d3974_object.f_64");
_Static_assert(offsetof(R7uObj_003d3974_object, f_68) == 0x68, "R7uObj_003d3974_object.f_68");
_Static_assert(offsetof(R7uObj_003d3974_object, f_6c) == 0x6c, "R7uObj_003d3974_object.f_6c");
_Static_assert(offsetof(R7uObj_003d3974_object, f_70) == 0x70, "R7uObj_003d3974_object.f_70");
_Static_assert(offsetof(R7uObj_003d3974_object, f_74) == 0x74, "R7uObj_003d3974_object.f_74");
_Static_assert(offsetof(R7uObj_003d3974_object, f_e4) == 0xe4, "R7uObj_003d3974_object.f_e4");
_Static_assert(offsetof(R7uObj_003d3974_object, f_13c) == 0x13c, "R7uObj_003d3974_object.f_13c");
_Static_assert(offsetof(R7uObj_003d3974_object, f_140) == 0x140, "R7uObj_003d3974_object.f_140");
_Static_assert(offsetof(R7uObj_003d3974_object, f_144) == 0x144, "R7uObj_003d3974_object.f_144");
_Static_assert(offsetof(R7uObj_003d3974_object, f_148) == 0x148, "R7uObj_003d3974_object.f_148");
#endif

typedef struct R7uObj_003d3974_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R7uObj_003d3974_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d3974_ptr, f_0) == 0x0, "R7uObj_003d3974_ptr.f_0");
_Static_assert(offsetof(R7uObj_003d3974_ptr, f_4) == 0x4, "R7uObj_003d3974_ptr.f_4");
_Static_assert(offsetof(R7uObj_003d3974_ptr, f_8) == 0x8, "R7uObj_003d3974_ptr.f_8");
_Static_assert(offsetof(R7uObj_003d3974_ptr, f_c) == 0xc, "R7uObj_003d3974_ptr.f_c");
#endif

typedef struct R7uObj_003d3974_ptr3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003d3974_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d3974_ptr3, f_0) == 0x0, "R7uObj_003d3974_ptr3.f_0");
_Static_assert(offsetof(R7uObj_003d3974_ptr3, f_4) == 0x4, "R7uObj_003d3974_ptr3.f_4");
_Static_assert(offsetof(R7uObj_003d3974_ptr3, f_8) == 0x8, "R7uObj_003d3974_ptr3.f_8");
#endif

typedef struct R7uObj_003d3974_ptr6 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    s32 f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
} R7uObj_003d3974_ptr6;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d3974_ptr6, f_0) == 0x0, "R7uObj_003d3974_ptr6.f_0");
_Static_assert(offsetof(R7uObj_003d3974_ptr6, f_4) == 0x4, "R7uObj_003d3974_ptr6.f_4");
_Static_assert(offsetof(R7uObj_003d3974_ptr6, f_8) == 0x8, "R7uObj_003d3974_ptr6.f_8");
_Static_assert(offsetof(R7uObj_003d3974_ptr6, f_c) == 0xc, "R7uObj_003d3974_ptr6.f_c");
_Static_assert(offsetof(R7uObj_003d3974_ptr6, f_10) == 0x10, "R7uObj_003d3974_ptr6.f_10");
_Static_assert(offsetof(R7uObj_003d3974_ptr6, f_14) == 0x14, "R7uObj_003d3974_ptr6.f_14");
#endif

typedef struct R7uObj_003d3974_ptr4 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003d3974_ptr4;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d3974_ptr4, f_0) == 0x0, "R7uObj_003d3974_ptr4.f_0");
_Static_assert(offsetof(R7uObj_003d3974_ptr4, f_4) == 0x4, "R7uObj_003d3974_ptr4.f_4");
_Static_assert(offsetof(R7uObj_003d3974_ptr4, f_8) == 0x8, "R7uObj_003d3974_ptr4.f_8");
#endif

typedef struct R7uObj_003d3974_ptr5 {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003d3974_ptr5;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d3974_ptr5, f_4) == 0x4, "R7uObj_003d3974_ptr5.f_4");
#endif

typedef struct R7uObj_003d3974_ptr2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    s32 f_8;
    s32 f_c;
} R7uObj_003d3974_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d3974_ptr2, f_0) == 0x0, "R7uObj_003d3974_ptr2.f_0");
_Static_assert(offsetof(R7uObj_003d3974_ptr2, f_4) == 0x4, "R7uObj_003d3974_ptr2.f_4");
_Static_assert(offsetof(R7uObj_003d3974_ptr2, f_8) == 0x8, "R7uObj_003d3974_ptr2.f_8");
_Static_assert(offsetof(R7uObj_003d3974_ptr2, f_c) == 0xc, "R7uObj_003d3974_ptr2.f_c");
#endif

typedef struct R7uObj_003d3974_ptr7 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003d3974_ptr7;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d3974_ptr7, f_0) == 0x0, "R7uObj_003d3974_ptr7.f_0");
_Static_assert(offsetof(R7uObj_003d3974_ptr7, f_4) == 0x4, "R7uObj_003d3974_ptr7.f_4");
_Static_assert(offsetof(R7uObj_003d3974_ptr7, f_8) == 0x8, "R7uObj_003d3974_ptr7.f_8");
#endif

typedef struct R7uObj_003d40d4_value {
    u8 pad_0[40];
    GT_PTR32(void) f_28;
    GT_PTR32(void) f_2c;
} R7uObj_003d40d4_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d40d4_value, f_28) == 0x28, "R7uObj_003d40d4_value.f_28");
_Static_assert(offsetof(R7uObj_003d40d4_value, f_2c) == 0x2c, "R7uObj_003d40d4_value.f_2c");
#endif

typedef struct R7uObj_003d40d4_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003d40d4_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d40d4_ptr, f_0) == 0x0, "R7uObj_003d40d4_ptr.f_0");
_Static_assert(offsetof(R7uObj_003d40d4_ptr, f_4) == 0x4, "R7uObj_003d40d4_ptr.f_4");
_Static_assert(offsetof(R7uObj_003d40d4_ptr, f_8) == 0x8, "R7uObj_003d40d4_ptr.f_8");
#endif

typedef struct R7uObj_003d40d4_object2 {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003d40d4_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d40d4_object2, f_0) == 0x0, "R7uObj_003d40d4_object2.f_0");
_Static_assert(offsetof(R7uObj_003d40d4_object2, f_4) == 0x4, "R7uObj_003d40d4_object2.f_4");
#endif

typedef struct R7uObj_003d40d4_tmp {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003d40d4_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d40d4_tmp, f_4) == 0x4, "R7uObj_003d40d4_tmp.f_4");
#endif

typedef struct R7uObj_003d40d4_ptr2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003d40d4_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d40d4_ptr2, f_0) == 0x0, "R7uObj_003d40d4_ptr2.f_0");
_Static_assert(offsetof(R7uObj_003d40d4_ptr2, f_4) == 0x4, "R7uObj_003d40d4_ptr2.f_4");
_Static_assert(offsetof(R7uObj_003d40d4_ptr2, f_8) == 0x8, "R7uObj_003d40d4_ptr2.f_8");
#endif

typedef struct R7uObj_003d4228_value {
    u8 pad_0[40];
    GT_PTR32(void) f_28;
    GT_PTR32(void) f_2c;
} R7uObj_003d4228_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d4228_value, f_28) == 0x28, "R7uObj_003d4228_value.f_28");
_Static_assert(offsetof(R7uObj_003d4228_value, f_2c) == 0x2c, "R7uObj_003d4228_value.f_2c");
#endif

typedef struct R7uObj_003d4228_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003d4228_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d4228_ptr, f_0) == 0x0, "R7uObj_003d4228_ptr.f_0");
_Static_assert(offsetof(R7uObj_003d4228_ptr, f_4) == 0x4, "R7uObj_003d4228_ptr.f_4");
_Static_assert(offsetof(R7uObj_003d4228_ptr, f_8) == 0x8, "R7uObj_003d4228_ptr.f_8");
#endif

typedef struct R7uObj_003d4228_object2 {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003d4228_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d4228_object2, f_0) == 0x0, "R7uObj_003d4228_object2.f_0");
_Static_assert(offsetof(R7uObj_003d4228_object2, f_4) == 0x4, "R7uObj_003d4228_object2.f_4");
#endif

typedef struct R7uObj_003d4228_tmp {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003d4228_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d4228_tmp, f_4) == 0x4, "R7uObj_003d4228_tmp.f_4");
#endif

typedef struct R7uObj_003d4228_ptr2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003d4228_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d4228_ptr2, f_0) == 0x0, "R7uObj_003d4228_ptr2.f_0");
_Static_assert(offsetof(R7uObj_003d4228_ptr2, f_4) == 0x4, "R7uObj_003d4228_ptr2.f_4");
_Static_assert(offsetof(R7uObj_003d4228_ptr2, f_8) == 0x8, "R7uObj_003d4228_ptr2.f_8");
#endif

typedef struct R7uObj_003d4780_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    u8 pad_c[52];
    GT_PTR32(void) f_40;
    u8 pad_44[16];
    s32 f_54;
    s32 f_58;
    u8 pad_5c[12];
    s32 f_68;
    GT_PTR32(void) f_6c;
    GT_PTR32(void) f_70;
    GT_PTR32(void) f_74;
    GT_PTR32(void) f_78;
    u8 pad_7c[108];
    GT_PTR32(void) f_e8;
    u8 pad_ec[84];
    GT_PTR32(void) f_140;
    GT_PTR32(void) f_144;
    GT_PTR32(void) f_148;
    GT_PTR32(void) f_14c;
    s32 f_150;
    GT_PTR32(void) f_154;
    GT_PTR32(void) f_158;
    GT_PTR32(void) f_15c;
    GT_PTR32(void) f_160;
    GT_PTR32(void) f_164;
    GT_PTR32(void) f_168;
} R7uObj_003d4780_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d4780_object, f_0) == 0x0, "R7uObj_003d4780_object.f_0");
_Static_assert(offsetof(R7uObj_003d4780_object, f_4) == 0x4, "R7uObj_003d4780_object.f_4");
_Static_assert(offsetof(R7uObj_003d4780_object, f_8) == 0x8, "R7uObj_003d4780_object.f_8");
_Static_assert(offsetof(R7uObj_003d4780_object, f_40) == 0x40, "R7uObj_003d4780_object.f_40");
_Static_assert(offsetof(R7uObj_003d4780_object, f_54) == 0x54, "R7uObj_003d4780_object.f_54");
_Static_assert(offsetof(R7uObj_003d4780_object, f_58) == 0x58, "R7uObj_003d4780_object.f_58");
_Static_assert(offsetof(R7uObj_003d4780_object, f_68) == 0x68, "R7uObj_003d4780_object.f_68");
_Static_assert(offsetof(R7uObj_003d4780_object, f_6c) == 0x6c, "R7uObj_003d4780_object.f_6c");
_Static_assert(offsetof(R7uObj_003d4780_object, f_70) == 0x70, "R7uObj_003d4780_object.f_70");
_Static_assert(offsetof(R7uObj_003d4780_object, f_74) == 0x74, "R7uObj_003d4780_object.f_74");
_Static_assert(offsetof(R7uObj_003d4780_object, f_78) == 0x78, "R7uObj_003d4780_object.f_78");
_Static_assert(offsetof(R7uObj_003d4780_object, f_e8) == 0xe8, "R7uObj_003d4780_object.f_e8");
_Static_assert(offsetof(R7uObj_003d4780_object, f_140) == 0x140, "R7uObj_003d4780_object.f_140");
_Static_assert(offsetof(R7uObj_003d4780_object, f_144) == 0x144, "R7uObj_003d4780_object.f_144");
_Static_assert(offsetof(R7uObj_003d4780_object, f_148) == 0x148, "R7uObj_003d4780_object.f_148");
_Static_assert(offsetof(R7uObj_003d4780_object, f_14c) == 0x14c, "R7uObj_003d4780_object.f_14c");
_Static_assert(offsetof(R7uObj_003d4780_object, f_150) == 0x150, "R7uObj_003d4780_object.f_150");
_Static_assert(offsetof(R7uObj_003d4780_object, f_154) == 0x154, "R7uObj_003d4780_object.f_154");
_Static_assert(offsetof(R7uObj_003d4780_object, f_158) == 0x158, "R7uObj_003d4780_object.f_158");
_Static_assert(offsetof(R7uObj_003d4780_object, f_15c) == 0x15c, "R7uObj_003d4780_object.f_15c");
_Static_assert(offsetof(R7uObj_003d4780_object, f_160) == 0x160, "R7uObj_003d4780_object.f_160");
_Static_assert(offsetof(R7uObj_003d4780_object, f_164) == 0x164, "R7uObj_003d4780_object.f_164");
_Static_assert(offsetof(R7uObj_003d4780_object, f_168) == 0x168, "R7uObj_003d4780_object.f_168");
#endif

typedef struct R7uObj_003d4780_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R7uObj_003d4780_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d4780_ptr, f_0) == 0x0, "R7uObj_003d4780_ptr.f_0");
_Static_assert(offsetof(R7uObj_003d4780_ptr, f_4) == 0x4, "R7uObj_003d4780_ptr.f_4");
_Static_assert(offsetof(R7uObj_003d4780_ptr, f_8) == 0x8, "R7uObj_003d4780_ptr.f_8");
_Static_assert(offsetof(R7uObj_003d4780_ptr, f_c) == 0xc, "R7uObj_003d4780_ptr.f_c");
#endif

typedef struct R7uObj_003d4780_ptr3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003d4780_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d4780_ptr3, f_0) == 0x0, "R7uObj_003d4780_ptr3.f_0");
_Static_assert(offsetof(R7uObj_003d4780_ptr3, f_4) == 0x4, "R7uObj_003d4780_ptr3.f_4");
_Static_assert(offsetof(R7uObj_003d4780_ptr3, f_8) == 0x8, "R7uObj_003d4780_ptr3.f_8");
#endif

typedef struct R7uObj_003d4780_ptr7 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    s32 f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
} R7uObj_003d4780_ptr7;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d4780_ptr7, f_0) == 0x0, "R7uObj_003d4780_ptr7.f_0");
_Static_assert(offsetof(R7uObj_003d4780_ptr7, f_4) == 0x4, "R7uObj_003d4780_ptr7.f_4");
_Static_assert(offsetof(R7uObj_003d4780_ptr7, f_8) == 0x8, "R7uObj_003d4780_ptr7.f_8");
_Static_assert(offsetof(R7uObj_003d4780_ptr7, f_c) == 0xc, "R7uObj_003d4780_ptr7.f_c");
_Static_assert(offsetof(R7uObj_003d4780_ptr7, f_10) == 0x10, "R7uObj_003d4780_ptr7.f_10");
_Static_assert(offsetof(R7uObj_003d4780_ptr7, f_14) == 0x14, "R7uObj_003d4780_ptr7.f_14");
#endif

typedef struct R7uObj_003d4780_ptr4 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003d4780_ptr4;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d4780_ptr4, f_0) == 0x0, "R7uObj_003d4780_ptr4.f_0");
_Static_assert(offsetof(R7uObj_003d4780_ptr4, f_4) == 0x4, "R7uObj_003d4780_ptr4.f_4");
_Static_assert(offsetof(R7uObj_003d4780_ptr4, f_8) == 0x8, "R7uObj_003d4780_ptr4.f_8");
#endif

typedef struct R7uObj_003d4780_ptr6 {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003d4780_ptr6;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d4780_ptr6, f_4) == 0x4, "R7uObj_003d4780_ptr6.f_4");
#endif

typedef struct R7uObj_003d4780_ptr2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    s32 f_8;
    s32 f_c;
} R7uObj_003d4780_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d4780_ptr2, f_0) == 0x0, "R7uObj_003d4780_ptr2.f_0");
_Static_assert(offsetof(R7uObj_003d4780_ptr2, f_4) == 0x4, "R7uObj_003d4780_ptr2.f_4");
_Static_assert(offsetof(R7uObj_003d4780_ptr2, f_8) == 0x8, "R7uObj_003d4780_ptr2.f_8");
_Static_assert(offsetof(R7uObj_003d4780_ptr2, f_c) == 0xc, "R7uObj_003d4780_ptr2.f_c");
#endif

typedef struct R7uObj_003d4780_ptr11 {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003d4780_ptr11;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d4780_ptr11, f_4) == 0x4, "R7uObj_003d4780_ptr11.f_4");
#endif

typedef struct R7uObj_003d4780_ptr12 {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003d4780_ptr12;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d4780_ptr12, f_4) == 0x4, "R7uObj_003d4780_ptr12.f_4");
#endif

typedef struct R7uObj_003d4780_ptr9 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003d4780_ptr9;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d4780_ptr9, f_0) == 0x0, "R7uObj_003d4780_ptr9.f_0");
_Static_assert(offsetof(R7uObj_003d4780_ptr9, f_4) == 0x4, "R7uObj_003d4780_ptr9.f_4");
_Static_assert(offsetof(R7uObj_003d4780_ptr9, f_8) == 0x8, "R7uObj_003d4780_ptr9.f_8");
#endif

typedef struct R7uObj_003d4780_ptr8 {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003d4780_ptr8;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d4780_ptr8, f_4) == 0x4, "R7uObj_003d4780_ptr8.f_4");
#endif

typedef struct R7uObj_003d4780_tmp2 {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_003d4780_tmp2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d4780_tmp2, f_4) == 0x4, "R7uObj_003d4780_tmp2.f_4");
#endif

typedef struct R7uObj_003d56e0_value {
    u8 pad_0[12];
    u32 f_c;
    GT_PTR32(void) f_10;
} R7uObj_003d56e0_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d56e0_value, f_c) == 0xc, "R7uObj_003d56e0_value.f_c");
_Static_assert(offsetof(R7uObj_003d56e0_value, f_10) == 0x10, "R7uObj_003d56e0_value.f_10");
#endif

typedef struct R7uObj_003d572c_object {
    GT_PTR32(void) f_0;
    u8 pad_4[56];
    GT_PTR32(void) f_3c;
    u8 pad_40[8];
    GT_PTR32(void) f_48;
    u8 pad_4c[4];
    GT_PTR32(void) f_50;
    u32 f_54;
    u8 pad_58[232];
    GT_PTR32(void) f_140;
    u8 pad_144[4];
    GT_PTR32(void) f_148;
} R7uObj_003d572c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d572c_object, f_0) == 0x0, "R7uObj_003d572c_object.f_0");
_Static_assert(offsetof(R7uObj_003d572c_object, f_3c) == 0x3c, "R7uObj_003d572c_object.f_3c");
_Static_assert(offsetof(R7uObj_003d572c_object, f_48) == 0x48, "R7uObj_003d572c_object.f_48");
_Static_assert(offsetof(R7uObj_003d572c_object, f_50) == 0x50, "R7uObj_003d572c_object.f_50");
_Static_assert(offsetof(R7uObj_003d572c_object, f_54) == 0x54, "R7uObj_003d572c_object.f_54");
_Static_assert(offsetof(R7uObj_003d572c_object, f_140) == 0x140, "R7uObj_003d572c_object.f_140");
_Static_assert(offsetof(R7uObj_003d572c_object, f_148) == 0x148, "R7uObj_003d572c_object.f_148");
#endif

typedef struct R7uObj_003d572c_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003d572c_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d572c_ptr, f_0) == 0x0, "R7uObj_003d572c_ptr.f_0");
_Static_assert(offsetof(R7uObj_003d572c_ptr, f_4) == 0x4, "R7uObj_003d572c_ptr.f_4");
_Static_assert(offsetof(R7uObj_003d572c_ptr, f_8) == 0x8, "R7uObj_003d572c_ptr.f_8");
#endif

typedef struct R7uObj_003d59b4_object {
    GT_PTR32(void) f_0;
    u8 pad_4[56];
    GT_PTR32(void) f_3c;
    u8 pad_40[8];
    GT_PTR32(void) f_48;
    u8 pad_4c[4];
    GT_PTR32(void) f_50;
    u32 f_54;
    u8 pad_58[232];
    GT_PTR32(void) f_140;
    u8 pad_144[4];
    GT_PTR32(void) f_148;
} R7uObj_003d59b4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d59b4_object, f_0) == 0x0, "R7uObj_003d59b4_object.f_0");
_Static_assert(offsetof(R7uObj_003d59b4_object, f_3c) == 0x3c, "R7uObj_003d59b4_object.f_3c");
_Static_assert(offsetof(R7uObj_003d59b4_object, f_48) == 0x48, "R7uObj_003d59b4_object.f_48");
_Static_assert(offsetof(R7uObj_003d59b4_object, f_50) == 0x50, "R7uObj_003d59b4_object.f_50");
_Static_assert(offsetof(R7uObj_003d59b4_object, f_54) == 0x54, "R7uObj_003d59b4_object.f_54");
_Static_assert(offsetof(R7uObj_003d59b4_object, f_140) == 0x140, "R7uObj_003d59b4_object.f_140");
_Static_assert(offsetof(R7uObj_003d59b4_object, f_148) == 0x148, "R7uObj_003d59b4_object.f_148");
#endif

typedef struct R7uObj_003d59b4_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003d59b4_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d59b4_ptr, f_0) == 0x0, "R7uObj_003d59b4_ptr.f_0");
_Static_assert(offsetof(R7uObj_003d59b4_ptr, f_4) == 0x4, "R7uObj_003d59b4_ptr.f_4");
_Static_assert(offsetof(R7uObj_003d59b4_ptr, f_8) == 0x8, "R7uObj_003d59b4_ptr.f_8");
#endif

typedef struct R7uObj_003d5c44_object {
    GT_PTR32(void) f_0;
    u8 pad_4[56];
    GT_PTR32(void) f_3c;
    u8 pad_40[8];
    GT_PTR32(void) f_48;
    u8 pad_4c[4];
    GT_PTR32(void) f_50;
    u32 f_54;
    u8 pad_58[236];
    GT_PTR32(void) f_144;
    u8 pad_148[4];
    GT_PTR32(void) f_14c;
    u8 pad_150[4];
    GT_PTR32(void) f_154;
    u8 pad_158[8];
    GT_PTR32(void) f_160;
    u8 pad_164[4];
    GT_PTR32(void) f_168;
} R7uObj_003d5c44_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d5c44_object, f_0) == 0x0, "R7uObj_003d5c44_object.f_0");
_Static_assert(offsetof(R7uObj_003d5c44_object, f_3c) == 0x3c, "R7uObj_003d5c44_object.f_3c");
_Static_assert(offsetof(R7uObj_003d5c44_object, f_48) == 0x48, "R7uObj_003d5c44_object.f_48");
_Static_assert(offsetof(R7uObj_003d5c44_object, f_50) == 0x50, "R7uObj_003d5c44_object.f_50");
_Static_assert(offsetof(R7uObj_003d5c44_object, f_54) == 0x54, "R7uObj_003d5c44_object.f_54");
_Static_assert(offsetof(R7uObj_003d5c44_object, f_144) == 0x144, "R7uObj_003d5c44_object.f_144");
_Static_assert(offsetof(R7uObj_003d5c44_object, f_14c) == 0x14c, "R7uObj_003d5c44_object.f_14c");
_Static_assert(offsetof(R7uObj_003d5c44_object, f_154) == 0x154, "R7uObj_003d5c44_object.f_154");
_Static_assert(offsetof(R7uObj_003d5c44_object, f_160) == 0x160, "R7uObj_003d5c44_object.f_160");
_Static_assert(offsetof(R7uObj_003d5c44_object, f_168) == 0x168, "R7uObj_003d5c44_object.f_168");
#endif

typedef struct R7uObj_003d5c44_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003d5c44_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d5c44_ptr, f_0) == 0x0, "R7uObj_003d5c44_ptr.f_0");
_Static_assert(offsetof(R7uObj_003d5c44_ptr, f_4) == 0x4, "R7uObj_003d5c44_ptr.f_4");
_Static_assert(offsetof(R7uObj_003d5c44_ptr, f_8) == 0x8, "R7uObj_003d5c44_ptr.f_8");
#endif

typedef struct R7uObj_003d6004_object {
    GT_PTR32(void) f_0;
    u8 pad_4[56];
    GT_PTR32(void) f_3c;
    u8 pad_40[8];
    GT_PTR32(void) f_48;
    u8 pad_4c[4];
    GT_PTR32(void) f_50;
    u32 f_54;
    u8 pad_58[236];
    GT_PTR32(void) f_144;
    u8 pad_148[4];
    GT_PTR32(void) f_14c;
    u8 pad_150[4];
    GT_PTR32(void) f_154;
    u8 pad_158[8];
    GT_PTR32(void) f_160;
    u8 pad_164[4];
    GT_PTR32(void) f_168;
} R7uObj_003d6004_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d6004_object, f_0) == 0x0, "R7uObj_003d6004_object.f_0");
_Static_assert(offsetof(R7uObj_003d6004_object, f_3c) == 0x3c, "R7uObj_003d6004_object.f_3c");
_Static_assert(offsetof(R7uObj_003d6004_object, f_48) == 0x48, "R7uObj_003d6004_object.f_48");
_Static_assert(offsetof(R7uObj_003d6004_object, f_50) == 0x50, "R7uObj_003d6004_object.f_50");
_Static_assert(offsetof(R7uObj_003d6004_object, f_54) == 0x54, "R7uObj_003d6004_object.f_54");
_Static_assert(offsetof(R7uObj_003d6004_object, f_144) == 0x144, "R7uObj_003d6004_object.f_144");
_Static_assert(offsetof(R7uObj_003d6004_object, f_14c) == 0x14c, "R7uObj_003d6004_object.f_14c");
_Static_assert(offsetof(R7uObj_003d6004_object, f_154) == 0x154, "R7uObj_003d6004_object.f_154");
_Static_assert(offsetof(R7uObj_003d6004_object, f_160) == 0x160, "R7uObj_003d6004_object.f_160");
_Static_assert(offsetof(R7uObj_003d6004_object, f_168) == 0x168, "R7uObj_003d6004_object.f_168");
#endif

typedef struct R7uObj_003d6004_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003d6004_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d6004_ptr, f_0) == 0x0, "R7uObj_003d6004_ptr.f_0");
_Static_assert(offsetof(R7uObj_003d6004_ptr, f_4) == 0x4, "R7uObj_003d6004_ptr.f_4");
_Static_assert(offsetof(R7uObj_003d6004_ptr, f_8) == 0x8, "R7uObj_003d6004_ptr.f_8");
#endif

typedef struct R7uObj_003d6464_object3 {
    GT_PTR32(void) f_0;
} R7uObj_003d6464_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d6464_object3, f_0) == 0x0, "R7uObj_003d6464_object3.f_0");
#endif

typedef struct R7uObj_003d64f0_object2 {
    GT_PTR32(void) f_0;
    u32 f_4;
} R7uObj_003d64f0_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d64f0_object2, f_0) == 0x0, "R7uObj_003d64f0_object2.f_0");
_Static_assert(offsetof(R7uObj_003d64f0_object2, f_4) == 0x4, "R7uObj_003d64f0_object2.f_4");
#endif

typedef struct R7uObj_003d64f0_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003d64f0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d64f0_object, f_0) == 0x0, "R7uObj_003d64f0_object.f_0");
_Static_assert(offsetof(R7uObj_003d64f0_object, f_4) == 0x4, "R7uObj_003d64f0_object.f_4");
#endif

typedef struct R7uObj_003d6574_ptr {
    GT_PTR32(void) f_0;
    u32 f_4;
} R7uObj_003d6574_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d6574_ptr, f_0) == 0x0, "R7uObj_003d6574_ptr.f_0");
_Static_assert(offsetof(R7uObj_003d6574_ptr, f_4) == 0x4, "R7uObj_003d6574_ptr.f_4");
#endif

typedef struct R7uObj_003d6574_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003d6574_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d6574_object, f_0) == 0x0, "R7uObj_003d6574_object.f_0");
_Static_assert(offsetof(R7uObj_003d6574_object, f_4) == 0x4, "R7uObj_003d6574_object.f_4");
#endif

typedef struct R7uObj_003d664c_ptr {
    u32 f_0;
    u32 f_4;
} R7uObj_003d664c_ptr;

_Static_assert(offsetof(R7uObj_003d664c_ptr, f_0) == 0x0, "R7uObj_003d664c_ptr.f_0");
_Static_assert(offsetof(R7uObj_003d664c_ptr, f_4) == 0x4, "R7uObj_003d664c_ptr.f_4");

typedef struct R7uObj_003d664c_ptr2 {
    u32 f_0;
} R7uObj_003d664c_ptr2;

_Static_assert(offsetof(R7uObj_003d664c_ptr2, f_0) == 0x0, "R7uObj_003d664c_ptr2.f_0");

typedef struct R7uObj_003d66d8_object3 {
    GT_PTR32(void) f_0;
} R7uObj_003d66d8_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d66d8_object3, f_0) == 0x0, "R7uObj_003d66d8_object3.f_0");
#endif

typedef struct R7uObj_003d66d8_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003d66d8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d66d8_object, f_0) == 0x0, "R7uObj_003d66d8_object.f_0");
_Static_assert(offsetof(R7uObj_003d66d8_object, f_4) == 0x4, "R7uObj_003d66d8_object.f_4");
#endif

typedef struct R7uObj_003d66d8_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003d66d8_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d66d8_object2, f_0) == 0x0, "R7uObj_003d66d8_object2.f_0");
#endif

typedef struct R7uObj_003d6784_object4 {
    GT_PTR32(void) f_0;
    u32 f_4;
} R7uObj_003d6784_object4;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d6784_object4, f_0) == 0x0, "R7uObj_003d6784_object4.f_0");
_Static_assert(offsetof(R7uObj_003d6784_object4, f_4) == 0x4, "R7uObj_003d6784_object4.f_4");
#endif

typedef struct R7uObj_003d6784_ptr2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003d6784_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d6784_ptr2, f_0) == 0x0, "R7uObj_003d6784_ptr2.f_0");
_Static_assert(offsetof(R7uObj_003d6784_ptr2, f_4) == 0x4, "R7uObj_003d6784_ptr2.f_4");
#endif

typedef struct R7uObj_003d6784_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003d6784_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d6784_ptr, f_0) == 0x0, "R7uObj_003d6784_ptr.f_0");
_Static_assert(offsetof(R7uObj_003d6784_ptr, f_4) == 0x4, "R7uObj_003d6784_ptr.f_4");
#endif

typedef struct R7uObj_003d687c_object4 {
    u32 f_0;
    u32 f_4;
} R7uObj_003d687c_object4;

_Static_assert(offsetof(R7uObj_003d687c_object4, f_0) == 0x0, "R7uObj_003d687c_object4.f_0");
_Static_assert(offsetof(R7uObj_003d687c_object4, f_4) == 0x4, "R7uObj_003d687c_object4.f_4");

typedef struct R7uObj_003d687c_ptr2 {
    GT_PTR32(void) f_0;
    u32 f_4;
} R7uObj_003d687c_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d687c_ptr2, f_0) == 0x0, "R7uObj_003d687c_ptr2.f_0");
_Static_assert(offsetof(R7uObj_003d687c_ptr2, f_4) == 0x4, "R7uObj_003d687c_ptr2.f_4");
#endif

typedef struct R7uObj_003d687c_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_003d687c_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003d687c_ptr, f_0) == 0x0, "R7uObj_003d687c_ptr.f_0");
_Static_assert(offsetof(R7uObj_003d687c_ptr, f_4) == 0x4, "R7uObj_003d687c_ptr.f_4");
#endif

extern u32 r7u_callee2_00330888(void *);
extern u32 r7u_callee_002f5e88(s32, void *, void *, s32);
extern u32 r7u_callee_00330b24(void *);
extern u32 r7u_callee_003b8fa0(void *);
extern u32 r7u_callee_003bbe68(void *, void *);
extern u32 r7u_callee_003d1f20(void *, void *, void *, void *);
extern u32 r7u_data_003c3ed8;
extern u32 r7u_data_003ccc84;
extern u32 r7u_data_00571298;
extern u8 r7u_data_005712a4;
extern u8 r7u_data_005734a4;
extern u8 r7u_str_0049cf38[];
extern u8 r7u_str_0049cf40[];
extern void * r7u_callee2_002bc3e0(void *, void *, void *, s8);
extern void * r7u_callee3_002bc3e0(void *, u32, void *, s8);
extern void * r7u_callee_00102304(void *, void *);
extern void * r7u_callee_001023a8(void *, void *, void *);
extern void * r7u_callee_001059a0(void *);
extern void * r7u_callee_001059fc(void *);
extern void * r7u_callee_00105a28(void *);
extern void * r7u_callee_00105a38(void *);
extern void * r7u_callee_00106e00(void *, void *, void *, u32, void *);
extern void * r7u_callee_0012d2dc(u32, u32);
extern void * r7u_callee_0015e4ec(void *);
extern void * r7u_callee_0015e4f4(void *);
extern void * r7u_callee_0015e5e0(s32, u32, u32);
extern void * r7u_callee_002bc3e0(void *, void *, u32, s8);
extern void * r7u_callee_002ee96c(void *);
extern void * r7u_callee_002ee9c4(void *);
extern void * r7u_callee_00328b18(void *, void *, u32);
extern void * r7u_callee_003291a8(void *);
extern void * r7u_callee_00331fd8(u32, void *);
extern void * r7u_callee_00332170(void *, void *, s32);
extern void * r7u_callee_003510e0(s32);
extern void * r7u_callee_0035c804(void *, s32);
extern void * r7u_callee_003ca37c(void *, void *);
extern void * r7u_callee_003cedc4(u32, s32);
extern void * r7u_callee_003ceddc(void *, s32);
extern void * r7u_callee_003cee04(void *, void *, s8);
extern void * r7u_callee_003cee5c(void *, void *, s8);
extern void * r7u_callee_003ceeb4(void *, void *);
extern void * r7u_callee_003cf2a8(void *, void *);
extern void * r7u_callee_003d1d54(void *, void *);
extern GT_PTR32(void) r7u_ptr_004bef90;
extern GT_PTR32(void) r7u_ptr_004befa8;
extern GT_PTR32(void) r7u_ptr_004bf000;
extern GT_PTR32(void) r7u_ptr_004c0310;
extern GT_PTR32(void) r7u_ptr_004c1200;
extern GT_PTR32(void) r7u_ptr_004c1240;
extern GT_PTR32(void) r7u_ptr_004c1258;
extern GT_PTR32(void) r7u_ptr_004c1270;
extern GT_PTR32(void) r7u_ptr_004c12a0;
extern GT_PTR32(void) r7u_ptr_004c12b8;
extern GT_PTR32(void) r7u_ptr_004c12e0;
extern GT_PTR32(void) r7u_ptr_004c13a0;
extern GT_PTR32(void) r7u_ptr_004c13c0;
extern GT_PTR32(void) r7u_ptr_004c13e0;
extern GT_PTR32(void) r7u_ptr_004c13f8;
extern GT_PTR32(void) r7u_ptr_004c1438;
extern GT_PTR32(void) r7u_ptr_004c1454;
extern GT_PTR32(void) r7u_ptr_004c1488;
extern GT_PTR32(void) r7u_ptr_004c14a8;
extern GT_PTR32(void) r7u_ptr_004c14e0;
extern GT_PTR32(void) r7u_ptr_004c1530;
extern GT_PTR32(void) r7u_ptr_004c1550;
extern GT_PTR32(void) r7u_ptr_004c1570;
extern GT_PTR32(void) r7u_ptr_004c1588;
extern GT_PTR32(void) r7u_ptr_004c15a8;
extern GT_PTR32(void) r7u_ptr_004c15c8;
extern GT_PTR32(void) r7u_ptr_004c15e0;
extern GT_PTR32(void) r7u_ptr_004c15f8;
extern GT_PTR32(void) r7u_ptr_004c1608;
extern GT_PTR32(void) r7u_ptr_004c1628;
extern GT_PTR32(void) r7u_ptr_004c1648;
extern void r7u_callee2_002ee0e8(void *);
extern void r7u_callee2_002ee978(void *, void *, void *);
extern void r7u_callee2_00360654(void *);
extern void r7u_callee2_003b90e4(void *, void *, u32);
extern void r7u_callee2_003c1178(void *, void *, u32);
extern void r7u_callee2_003c1a08(void *, void *, u32);
extern void r7u_callee2_003c1e74(void *, void *, u32);
extern void r7u_callee2_003c20e4(void *, void *, u32);
extern void r7u_callee2_003d6574(void *, void *);
extern void r7u_callee_001059f4(void *, s32);
extern void r7u_callee_00105b00(void *);
extern void r7u_callee_00105b30(void *);
extern void r7u_callee_00105d98(void *);
extern void r7u_callee_00105fc8(void *, void *, void *);
extern void r7u_callee_0015d928(void *, u32, void *, s32, void *, s32, void *);
extern void r7u_callee_0015e64c(void *, void *);
extern void r7u_callee_002bc618(void *);
extern void r7u_callee_002bc640(void *);
extern void r7u_callee_002bc764(void *, u32, u32, u8, u32, void *);
extern void r7u_callee_002ed068(void *, void *, void *);
extern void r7u_callee_002ed0c4(void *, void *, void *);
extern void r7u_callee_002ed124(void *);
extern void r7u_callee_002ee13c(void *);
extern void r7u_callee_002ee978(u32, void *, void *);
extern void r7u_callee_002f4434(s32);
extern void r7u_callee_002f4904(void *, s32);
extern void r7u_callee_002f60f0(void *, void *, void *);
extern void r7u_callee_002f6170(void *, s32, void *, void *);
extern void r7u_callee_002f6208(s32, void *, s8, void *, void *);
extern void r7u_callee_002f6364(s32, void *, u8, void *);
extern void r7u_callee_00314a98(void *);
extern void r7u_callee_00328e7c(void *, void *);
extern void r7u_callee_003306b4(void *);
extern void r7u_callee_00330888(s32);
extern void r7u_callee_00330b2c(void *);
extern void r7u_callee_00330c1c(void *);
extern void r7u_callee_00330ca0(void *);
extern void r7u_callee_00331254(void *, void *);
extern void r7u_callee_0033367c(void *, u32, void *, void *);
extern void r7u_callee_00377b6c(void *, void *);
extern void r7u_callee_0038a380(void *, void *, void *);
extern void r7u_callee_0038fcd8(void *, s32, void *);
extern void r7u_callee_0039be44(void *);
extern void r7u_callee_0039c140(void *);
extern void r7u_callee_0039c210(void *);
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
extern void r7u_callee_003aaf88(void *);
extern void r7u_callee_003aaf98(void *, void *);
extern void r7u_callee_003b6094(void *);
extern void r7u_callee_003b61dc(void *);
extern void r7u_callee_003b80a0(void *);
extern void r7u_callee_003b9250(void *, u32);
extern void r7u_callee_003b93b4(void *, void *);
extern void r7u_callee_003b979c(void *, void *, void *);
extern void r7u_callee_003baa18(void *, void *);
extern void r7u_callee_003bd7c8(void *, void *, void *);
extern void r7u_callee_003c12e0(void *);
extern void r7u_callee_003c13b0(void *);
extern void r7u_callee_003c1480(void *);
extern void r7u_callee_003c1550(void *);
extern void r7u_callee_003c1b70(void *);
extern void r7u_callee_003c1c54(void *);
extern void r7u_callee_003c224c(void *);
extern void r7u_callee_003c3744(void *, void *, void *);
extern void r7u_callee_003c755c(void *);
extern void r7u_callee_003c764c(void *);
extern void r7u_callee_003c773c(void *);
extern void r7u_callee_003c782c(void *);
extern void r7u_callee_003c791c(void *);
extern void r7u_callee_003c7a0c(void *);
extern void r7u_callee_003c7afc(void *);
extern void r7u_callee_003c7bec(void *);
extern void r7u_callee_003c7cdc(void *);
extern void r7u_callee_003c7d68(void *);
extern void r7u_callee_003c80cc(void *);
extern void r7u_callee_003c81bc(void *);
extern void r7u_callee_003c82ac(void *);
extern void r7u_callee_003c839c(void *);
extern void r7u_callee_003c848c(void *);
extern void r7u_callee_003c857c(void *);
extern void r7u_callee_003c866c(void *);
extern void r7u_callee_003c875c(void *);
extern void r7u_callee_003c884c(void *);
extern void r7u_callee_003c893c(void *);
extern void r7u_callee_003c89c8(void *);
extern void r7u_callee_003cb958(void *, void *, void *);
extern void r7u_callee_003cef8c(void *, void *, void *, void *);
extern void r7u_callee_003cf088(void *, void *, void *, void *);
extern void r7u_callee_003cf19c(void *, void *, void *);
extern void r7u_callee_003cf1ac(void *, void *);
extern void r7u_callee_003cf1c0(void *, void *);
extern void r7u_callee_003cf210(void *, void *, void *);
extern void r7u_callee_003cf2f8(void *, void *, void *, void *);
extern void r7u_callee_003cf44c(void *, void *, void *, void *);
extern void r7u_callee_003cf650(void *, u32, u8, void *, u32, u32);
extern void r7u_callee_003cff30(void *, u32, u8, void *, void *, u32);
extern void r7u_callee_003d2d84(void *);
extern void r7u_callee_003d3388(void *);
extern void r7u_callee_003d3468(void *, void *);
extern void r7u_callee_003d35b4(void *, void *, void *, u32);
extern void r7u_callee_003d3828(void *, void *);
extern void r7u_callee_003d437c(void *, void *, void *, void *, u32);
extern void r7u_callee_003d64f0(void *, void *, void *);
extern void r7u_callee_003d6574(void);
extern void r7u_callee_003d6784(void *, void *, void *, void *, void *);
extern void r7u_fn_000fafc0(void);
extern void r7u_fn_003cf718(void);
extern void r7u_fn_003cf824(void);
extern void r7u_fn_003cf924(void);
extern void r7u_fn_003cfde4(void);
extern void r7u_fn_003d2860(void);
extern void r7u_fn_003d296c(void);
extern void r7u_fn_003d2a6c(void);
extern void r7u_fn_003d2e64(void);
extern void r7u_fn_003d2f70(void);
extern void r7u_fn_003d3070(void);
extern void r7u_fn_003d34bc(void);
extern void r7u_fn_003d387c(void);
extern void r7u_fn_003d4780(void);

R7uObj_003c0ca8_object *r7u_scene_003c0ca8(R7uObj_003c0ca8_object *object);
R7uObj_003c0e30_object *r7u_scene_003c0e30(R7uObj_003c0e30_object *object);
R7uObj_003c0fb8_object *r7u_scene_003c0fb8(R7uObj_003c0fb8_object *object);
R7uObj_003c15dc_object *r7u_scene_003c15dc(R7uObj_003c15dc_object *object);
R7uObj_003c1ce0_object *r7u_scene_003c1ce0(R7uObj_003c1ce0_object *object);
R7uObj_003c22ec_object *r7u_scene_003c22ec(R7uObj_003c22ec_object *object);
R7uObj_003c328c_object *r7u_scene_003c328c(R7uObj_003c328c_object *object, R7uObj_003c328c_object2 *object2, R7uObj_003c328c_object3 *object3, u8 *value4, u32 value5);
R7uObj_003c3744_object *r7u_scene_003c3744(R7uObj_003c3744_object *object, u32 value2, R7uObj_003c3744_object3 *object3);
R7uObj_003c5a34_object *fn_str_crs_s_rwy_003c5a34(R7uObj_003c5a34_object *object, s32 value2, u32 value3, u32 value4, R7uObj_003c5a34_object5 *object5);
R7uObj_003c7df4_object *r7u_scene_003c7df4(R7uObj_003c7df4_object *object);
R7uObj_003c8a54_object *r7u_scene_003c8a54(R7uObj_003c8a54_object *object);
R7uObj_003ce5e4_object *r7u_scene_003ce5e4(R7uObj_003ce5e4_object *object, s32 value2, void *value3, void *value4, R7uObj_003ce5e4_object5 *object5);
R7uObj_003cef8c_object *r7u_scene_003cef8c(R7uObj_003cef8c_object *object, R7uObj_003cef8c_object2 *object2, u16 *object3, R7uObj_003cef8c_object4 *object4);
R7uObj_003cf088_object *r7u_scene_003cf088(R7uObj_003cf088_object *object, R7uObj_003cf088_object2 *object2, u16 *object3, R7uObj_003cf088_object4 *object4);
R7uObj_003cf2f8_object *r7u_scene_003cf2f8(R7uObj_003cf2f8_object *object, R7uObj_003cf2f8_object2 *object2, u16 *object3, R7uObj_003cf2f8_object4 *object4);
R7uObj_003cf44c_object *r7u_scene_003cf44c(R7uObj_003cf44c_object *object, R7uObj_003cf44c_object2 *object2, u16 *object3, R7uObj_003cf44c_object4 *object4);
R7uObj_003d1d54_ptr *r7u_scene_003d1d54(R7uObj_003d1d54_value *value, R7uObj_003d1d54_object2 *object2);
R7uObj_003d35b4_object *r7u_scene_003d35b4(R7uObj_003d35b4_object *object, R7uObj_003d35b4_object2 *object2, u32 value3, u32 value4);
R7uObj_003d66d8_object *r7u_scene_003d66d8(R7uObj_003d66d8_object *object, R7uObj_003d66d8_object2 *object2, R7uObj_003d66d8_object3 *object3);
u32 *r7u_scene_003cf210(R7uObj_003cf210_value *value, u32 *object2, u32 *object3);
u32 *r7u_scene_003d6464(u32 *object, s32 value2, R7uObj_003d6464_object3 *object3);
u8 *r7u_scene_003cb5d8(R7uObj_003cb5d8_object *object, u32 value2);
u8 *r7u_scene_003cc978(R7uObj_003cc978_object *object, R7uObj_003cc978_object2 *object2, R7uObj_003cc978_object3 *object3, u8 *value4);
u8 *r7u_scene_003d1f20(R7uObj_003d1f20_object *object, void *value2, R7uObj_003d1f20_object3 *object3, u8 *value4);
void *r7u_scene_003cedb8(void);
void *r7u_scene_003d1d3c(void);
void *r7u_scene_003d1d48(void);
void r7u_scene_003c3138(R7uObj_003c3138_object *object);
void r7u_scene_003c31e0(R7uObj_003c31e0_object *object);
void r7u_scene_003c37f4(R7uObj_003c37f4_object *object);
void r7u_scene_003c389c(R7uObj_003c389c_object *object);
void r7u_scene_003c57c8(R7uObj_003c57c8_object *object);
void r7u_scene_003c58fc(R7uObj_003c58fc_object *object);
void r7u_scene_003c8de4(R7uObj_003c8de4_object *object);
void r7u_scene_003c9250(R7uObj_003c9250_object *object);
void r7u_scene_003c96a8(R7uObj_003c96a8_object *object);
void r7u_scene_003c9b14(R7uObj_003c9b14_object *object);
void r7u_scene_003cb8e0(R7uObj_003cb8e0_object *object);
void r7u_scene_003cb958(R7uObj_003cb958_object *object, R7uObj_003cb958_object2 *object2, u32 value3);
void r7u_scene_003cb9e4(u32 value, void *value2, u32 value3, void *value4, u32 value5, R7uObj_003cb9e4_object6 *object6);
void r7u_scene_003cbac0(u32 value, R7uObj_003cbac0_value2 *value2);
void r7u_scene_003cc14c(R7uObj_003cc14c_object *object);
void r7u_scene_003cc230(R7uObj_003cc230_object *object);
void r7u_scene_003cc45c(R7uObj_003cc45c_object *object);
void r7u_scene_003cc6e8(R7uObj_003cc6e8_object *object);
void r7u_scene_003ccb30(R7uObj_003ccb30_value *value, R7uObj_003ccb30_object2 *object2);
void r7u_scene_003ce378(R7uObj_003ce378_object *object);
void r7u_scene_003ce4ac(R7uObj_003ce4ac_object *object);
void r7u_scene_003cea58(R7uObj_003cea58_object *object, R7uObj_003cea58_object2 *object2);
void r7u_scene_003cea80(R7uObj_003cea80_object *object, R7uObj_003cea80_object2 *object2);
void r7u_scene_003ceacc(R7uObj_003ceacc_object *object);
void r7u_scene_003cead4(R7uObj_003cead4_object *object);
void r7u_scene_003ceb88(R7uObj_003ceb88_object *object);
void r7u_scene_003ced88(R7uObj_003ced88_value *value);
void r7u_scene_003ceeb4(u32 value, R7uObj_003ceeb4_object2 *object2);
void r7u_scene_003cf008(R7uObj_003cf008_value *value, u32 value2, u32 value3);
void r7u_scene_003cf11c(R7uObj_003cf11c_value *value, u32 value2, u32 value3);
void r7u_scene_003cf1d4(u32 value, R7uObj_003cf1d4_value2 *value2);
void r7u_scene_003cf2a8(u32 value, R7uObj_003cf2a8_object2 *object2);
void r7u_scene_003cf400(u32 value, R7uObj_003cf400_value2 *value2);
void r7u_scene_003cf554(u8 *value, u32 value2, R7uObj_003cf554_value3 *value3);
void r7u_scene_003cf5b4(R7uObj_003cf5b4_value *value, s8 value2);
void r7u_scene_003cf608(R7uObj_003cf608_value *value, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10);
void r7u_scene_003cf62c(R7uObj_003cf62c_value *value, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10);
void r7u_scene_003cf650(u32 *object, u32 value2, u8 value3, u32 value4, u32 value5, u32 value6);
void r7u_scene_003cf68c(R7uObj_003cf68c_object *object, R7uObj_003cf68c_object2 *object2, u32 value3);
void r7u_scene_003cfa78(R7uObj_003cfa78_object *object);
void r7u_scene_003cfb5c(R7uObj_003cfb5c_object *object);
void r7u_scene_003cfc90(R7uObj_003cfc90_value *value, R7uObj_003cfc90_object2 *object2);
void r7u_scene_003cff30(u32 *object, u32 value2, u8 value3, u32 value4, R7uObj_003cff30_object5 *object5, u32 value6);
void r7u_scene_003cffc4(R7uObj_003cffc4_object *object);
void r7u_scene_003d0118(R7uObj_003d0118_object *object);
void r7u_scene_003d0270(R7uObj_003d0270_value *value, void *value2);
void r7u_scene_003d04c4(R7uObj_003d04c4_value *value, void *value2);
void r7u_scene_003d0654(u8 *value, u32 value2, R7uObj_003d0654_value3 *value3);
void r7u_scene_003d0724(R7uObj_003d0724_value *value, void *value2);
void r7u_scene_003d08fc(R7uObj_003d08fc_value *value, void *value2);
void r7u_scene_003d1108(R7uObj_003d1108_object *object);
void r7u_scene_003d123c(R7uObj_003d123c_object *object);
void r7u_scene_003d1394(R7uObj_003d1394_object *object);
void r7u_scene_003d1600(R7uObj_003d1600_object *object);
void r7u_scene_003d1870(R7uObj_003d1870_object *object, R7uObj_003d1870_object2 *object2);
void r7u_scene_003d1d0c(R7uObj_003d1d0c_value *value);
void r7u_scene_003d1e00(R7uObj_003d1e00_value *value, s8 value2);
void r7u_scene_003d1e54(R7uObj_003d1e54_value *value);
void r7u_scene_003d1e84(R7uObj_003d1e84_value *value, s8 value2);
void r7u_scene_003d1ed8(R7uObj_003d1ed8_value *value, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10);
void r7u_scene_003d1efc(R7uObj_003d1efc_value *value, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10);
void r7u_scene_003d2054(R7uObj_003d2054_object *object);
void r7u_scene_003d20c8(R7uObj_003d20c8_object *object);
void r7u_scene_003d2140(R7uObj_003d2140_object *object);
void r7u_scene_003d2274(R7uObj_003d2274_object *object);
void r7u_scene_003d23a0(R7uObj_003d23a0_object *object);
void r7u_scene_003d24d4(R7uObj_003d24d4_object *object);
void r7u_scene_003d2600(R7uObj_003d2600_object *object, R7uObj_003d2600_object2 *object2, u32 value3);
void r7u_scene_003d268c(R7uObj_003d268c_object *object, R7uObj_003d268c_object2 *object2, u32 value3);
void r7u_scene_003d2718(R7uObj_003d2718_object *object);
void r7u_scene_003d27b8(R7uObj_003d27b8_object *object);
void r7u_scene_003d2bc0(R7uObj_003d2bc0_object *object);
void r7u_scene_003d2ca4(R7uObj_003d2ca4_object *object);
void r7u_scene_003d2d84(R7uObj_003d2d84_object *object);
void r7u_scene_003d31c4(R7uObj_003d31c4_object *object);
void r7u_scene_003d32a8(R7uObj_003d32a8_object *object);
void r7u_scene_003d3388(R7uObj_003d3388_object *object);
void r7u_scene_003d3974(R7uObj_003d3974_object *object);
void r7u_scene_003d40d4(R7uObj_003d40d4_value *value, R7uObj_003d40d4_object2 *object2);
void r7u_scene_003d4228(R7uObj_003d4228_value *value, R7uObj_003d4228_object2 *object2);
void r7u_scene_003d4780(R7uObj_003d4780_object *object);
void r7u_scene_003d56e0(R7uObj_003d56e0_value *value);
void r7u_scene_003d572c(R7uObj_003d572c_object *object);
void r7u_scene_003d59b4(R7uObj_003d59b4_object *object);
void r7u_scene_003d5c44(R7uObj_003d5c44_object *object);
void r7u_scene_003d6004(R7uObj_003d6004_object *object);
void r7u_scene_003d64f0(R7uObj_003d64f0_object *object, R7uObj_003d64f0_object2 *object2);
void r7u_scene_003d6574(R7uObj_003d6574_object *object, u32 *object2, u8 value3);
void r7u_scene_003d664c(u8 *value, u32 *object2);
void r7u_scene_003d6784(u8 *value, s32 value2, s32 value3, R7uObj_003d6784_object4 *object4);
void r7u_scene_003d687c(u8 *value, u8 *value2, u8 *value3, R7uObj_003d687c_object4 *object4, u8 value5);
#endif
