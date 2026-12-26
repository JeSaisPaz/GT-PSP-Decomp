/* GT PSP EBOOT (EU UCES01245 v2.00) - Range 7u std helpers. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef GT_R7U_STD_H
#define GT_R7U_STD_H
#include "../include/gt_types.h"

typedef void (*R7uCode)(void);

typedef struct R7uObj_00389368_object {
    GT_PTR32(void) f_0;
} R7uObj_00389368_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00389368_object, f_0) == 0x0, "R7uObj_00389368_object.f_0");
#endif

typedef struct R7uObj_00389378_object {
    GT_PTR32(void) f_0;
} R7uObj_00389378_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00389378_object, f_0) == 0x0, "R7uObj_00389378_object.f_0");
#endif

typedef struct R7uObj_00389558_object {
    GT_PTR32(void) f_0;
} R7uObj_00389558_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00389558_object, f_0) == 0x0, "R7uObj_00389558_object.f_0");
#endif

typedef struct R7uObj_00389568_object {
    GT_PTR32(void) f_0;
} R7uObj_00389568_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00389568_object, f_0) == 0x0, "R7uObj_00389568_object.f_0");
#endif

typedef struct R7uObj_00389578_object {
    GT_PTR32(void) f_0;
} R7uObj_00389578_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00389578_object, f_0) == 0x0, "R7uObj_00389578_object.f_0");
#endif

typedef struct R7uObj_003899cc_object {
    GT_PTR32(void) f_0;
} R7uObj_003899cc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003899cc_object, f_0) == 0x0, "R7uObj_003899cc_object.f_0");
#endif

typedef struct R7uObj_003899dc_object {
    GT_PTR32(void) f_0;
} R7uObj_003899dc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003899dc_object, f_0) == 0x0, "R7uObj_003899dc_object.f_0");
#endif

typedef struct R7uObj_00389ac0_object {
    GT_PTR32(void) f_0;
} R7uObj_00389ac0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00389ac0_object, f_0) == 0x0, "R7uObj_00389ac0_object.f_0");
#endif

typedef struct R7uObj_00389ad0_object {
    GT_PTR32(void) f_0;
} R7uObj_00389ad0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00389ad0_object, f_0) == 0x0, "R7uObj_00389ad0_object.f_0");
#endif

typedef struct R7uObj_00389ae0_object {
    GT_PTR32(void) f_0;
} R7uObj_00389ae0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00389ae0_object, f_0) == 0x0, "R7uObj_00389ae0_object.f_0");
#endif

typedef struct R7uObj_00389af0_object {
    GT_PTR32(void) f_0;
} R7uObj_00389af0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00389af0_object, f_0) == 0x0, "R7uObj_00389af0_object.f_0");
#endif

typedef struct R7uObj_00389bbc_object {
    GT_PTR32(void) f_0;
} R7uObj_00389bbc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00389bbc_object, f_0) == 0x0, "R7uObj_00389bbc_object.f_0");
#endif

typedef struct R7uObj_00389bcc_object {
    GT_PTR32(void) f_0;
} R7uObj_00389bcc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00389bcc_object, f_0) == 0x0, "R7uObj_00389bcc_object.f_0");
#endif

typedef struct R7uObj_00389bdc_object {
    GT_PTR32(void) f_0;
} R7uObj_00389bdc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00389bdc_object, f_0) == 0x0, "R7uObj_00389bdc_object.f_0");
#endif

typedef struct R7uObj_00389bec_object {
    GT_PTR32(void) f_0;
} R7uObj_00389bec_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00389bec_object, f_0) == 0x0, "R7uObj_00389bec_object.f_0");
#endif

typedef struct R7uObj_00389cb8_object {
    GT_PTR32(void) f_0;
} R7uObj_00389cb8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00389cb8_object, f_0) == 0x0, "R7uObj_00389cb8_object.f_0");
#endif

typedef struct R7uObj_00389cc8_object {
    GT_PTR32(void) f_0;
} R7uObj_00389cc8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00389cc8_object, f_0) == 0x0, "R7uObj_00389cc8_object.f_0");
#endif

typedef struct R7uObj_00389cd8_object {
    GT_PTR32(void) f_0;
} R7uObj_00389cd8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00389cd8_object, f_0) == 0x0, "R7uObj_00389cd8_object.f_0");
#endif

typedef struct R7uObj_00389ce8_object {
    GT_PTR32(void) f_0;
} R7uObj_00389ce8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00389ce8_object, f_0) == 0x0, "R7uObj_00389ce8_object.f_0");
#endif

typedef struct R7uObj_00389db4_object {
    GT_PTR32(void) f_0;
} R7uObj_00389db4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00389db4_object, f_0) == 0x0, "R7uObj_00389db4_object.f_0");
#endif

typedef struct R7uObj_00389dc4_object {
    GT_PTR32(void) f_0;
} R7uObj_00389dc4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00389dc4_object, f_0) == 0x0, "R7uObj_00389dc4_object.f_0");
#endif

typedef struct R7uObj_00389dd4_object {
    GT_PTR32(void) f_0;
} R7uObj_00389dd4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00389dd4_object, f_0) == 0x0, "R7uObj_00389dd4_object.f_0");
#endif

typedef struct R7uObj_00389de4_object {
    GT_PTR32(void) f_0;
} R7uObj_00389de4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00389de4_object, f_0) == 0x0, "R7uObj_00389de4_object.f_0");
#endif

typedef struct R7uObj_00389eb0_object {
    GT_PTR32(void) f_0;
} R7uObj_00389eb0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00389eb0_object, f_0) == 0x0, "R7uObj_00389eb0_object.f_0");
#endif

typedef struct R7uObj_00389ec0_object {
    GT_PTR32(void) f_0;
} R7uObj_00389ec0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00389ec0_object, f_0) == 0x0, "R7uObj_00389ec0_object.f_0");
#endif

typedef struct R7uObj_00389ed0_object {
    GT_PTR32(void) f_0;
} R7uObj_00389ed0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00389ed0_object, f_0) == 0x0, "R7uObj_00389ed0_object.f_0");
#endif

typedef struct R7uObj_00389ee0_object {
    GT_PTR32(void) f_0;
} R7uObj_00389ee0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00389ee0_object, f_0) == 0x0, "R7uObj_00389ee0_object.f_0");
#endif

typedef struct R7uObj_00389fac_object {
    GT_PTR32(void) f_0;
} R7uObj_00389fac_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00389fac_object, f_0) == 0x0, "R7uObj_00389fac_object.f_0");
#endif

typedef struct R7uObj_00389fbc_object {
    GT_PTR32(void) f_0;
} R7uObj_00389fbc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00389fbc_object, f_0) == 0x0, "R7uObj_00389fbc_object.f_0");
#endif

typedef struct R7uObj_00389ff4_value {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_00389ff4_value;

_Static_assert(offsetof(R7uObj_00389ff4_value, f_c) == 0xc, "R7uObj_00389ff4_value.f_c");

typedef struct R7uObj_0038a034_value {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_0038a034_value;

_Static_assert(offsetof(R7uObj_0038a034_value, f_c) == 0xc, "R7uObj_0038a034_value.f_c");

typedef struct R7uObj_0038a064_value {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_0038a064_value;

_Static_assert(offsetof(R7uObj_0038a064_value, f_c) == 0xc, "R7uObj_0038a064_value.f_c");

typedef struct R7uObj_0038a140_object {
    GT_PTR32(void) f_0;
} R7uObj_0038a140_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038a140_object, f_0) == 0x0, "R7uObj_0038a140_object.f_0");
#endif

typedef struct R7uObj_0038a150_object {
    GT_PTR32(void) f_0;
} R7uObj_0038a150_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038a150_object, f_0) == 0x0, "R7uObj_0038a150_object.f_0");
#endif

typedef struct R7uObj_0038a21c_object {
    GT_PTR32(void) f_0;
} R7uObj_0038a21c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038a21c_object, f_0) == 0x0, "R7uObj_0038a21c_object.f_0");
#endif

typedef struct R7uObj_0038a22c_object {
    GT_PTR32(void) f_0;
} R7uObj_0038a22c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038a22c_object, f_0) == 0x0, "R7uObj_0038a22c_object.f_0");
#endif

typedef struct R7uObj_0038a23c_object {
    GT_PTR32(void) f_0;
} R7uObj_0038a23c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038a23c_object, f_0) == 0x0, "R7uObj_0038a23c_object.f_0");
#endif

typedef struct R7uObj_0038a24c_object {
    GT_PTR32(void) f_0;
} R7uObj_0038a24c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038a24c_object, f_0) == 0x0, "R7uObj_0038a24c_object.f_0");
#endif

typedef struct R7uObj_0038a318_object {
    GT_PTR32(void) f_0;
} R7uObj_0038a318_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038a318_object, f_0) == 0x0, "R7uObj_0038a318_object.f_0");
#endif

typedef struct R7uObj_0038a328_object {
    GT_PTR32(void) f_0;
} R7uObj_0038a328_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038a328_object, f_0) == 0x0, "R7uObj_0038a328_object.f_0");
#endif

typedef struct R7uObj_0038a338_object {
    GT_PTR32(void) f_0;
} R7uObj_0038a338_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038a338_object, f_0) == 0x0, "R7uObj_0038a338_object.f_0");
#endif

typedef struct R7uObj_0038a348_object {
    GT_PTR32(void) f_0;
} R7uObj_0038a348_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038a348_object, f_0) == 0x0, "R7uObj_0038a348_object.f_0");
#endif

typedef struct R7uObj_0038a3a8_object {
    GT_PTR32(void) f_0;
} R7uObj_0038a3a8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038a3a8_object, f_0) == 0x0, "R7uObj_0038a3a8_object.f_0");
#endif

typedef struct R7uObj_0038a3b8_object {
    GT_PTR32(void) f_0;
} R7uObj_0038a3b8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038a3b8_object, f_0) == 0x0, "R7uObj_0038a3b8_object.f_0");
#endif

typedef struct R7uObj_0038a3c8_object {
    GT_PTR32(void) f_0;
} R7uObj_0038a3c8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038a3c8_object, f_0) == 0x0, "R7uObj_0038a3c8_object.f_0");
#endif

typedef struct R7uObj_0038a3d8_object {
    GT_PTR32(void) f_0;
} R7uObj_0038a3d8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038a3d8_object, f_0) == 0x0, "R7uObj_0038a3d8_object.f_0");
#endif

typedef struct R7uObj_0038a3e8_object {
    GT_PTR32(void) f_0;
} R7uObj_0038a3e8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038a3e8_object, f_0) == 0x0, "R7uObj_0038a3e8_object.f_0");
#endif

typedef struct R7uObj_0038a3f8_object {
    GT_PTR32(void) f_0;
} R7uObj_0038a3f8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038a3f8_object, f_0) == 0x0, "R7uObj_0038a3f8_object.f_0");
#endif

typedef struct R7uObj_0038a408_object {
    GT_PTR32(void) f_0;
} R7uObj_0038a408_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038a408_object, f_0) == 0x0, "R7uObj_0038a408_object.f_0");
#endif

typedef struct R7uObj_0038a418_object {
    GT_PTR32(void) f_0;
} R7uObj_0038a418_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038a418_object, f_0) == 0x0, "R7uObj_0038a418_object.f_0");
#endif

typedef struct R7uObj_0038a428_object {
    GT_PTR32(void) f_0;
} R7uObj_0038a428_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038a428_object, f_0) == 0x0, "R7uObj_0038a428_object.f_0");
#endif

typedef struct R7uObj_0038a438_object {
    GT_PTR32(void) f_0;
} R7uObj_0038a438_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038a438_object, f_0) == 0x0, "R7uObj_0038a438_object.f_0");
#endif

typedef struct R7uObj_0038a448_object {
    GT_PTR32(void) f_0;
} R7uObj_0038a448_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038a448_object, f_0) == 0x0, "R7uObj_0038a448_object.f_0");
#endif

typedef struct R7uObj_0038a458_object {
    GT_PTR32(void) f_0;
} R7uObj_0038a458_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038a458_object, f_0) == 0x0, "R7uObj_0038a458_object.f_0");
#endif

typedef struct R7uObj_0038a468_object {
    GT_PTR32(void) f_0;
} R7uObj_0038a468_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038a468_object, f_0) == 0x0, "R7uObj_0038a468_object.f_0");
#endif

typedef struct R7uObj_0038a478_object {
    GT_PTR32(void) f_0;
} R7uObj_0038a478_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038a478_object, f_0) == 0x0, "R7uObj_0038a478_object.f_0");
#endif

typedef struct R7uObj_0038a488_object {
    GT_PTR32(void) f_0;
} R7uObj_0038a488_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038a488_object, f_0) == 0x0, "R7uObj_0038a488_object.f_0");
#endif

typedef struct R7uObj_0038a498_object {
    GT_PTR32(void) f_0;
} R7uObj_0038a498_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038a498_object, f_0) == 0x0, "R7uObj_0038a498_object.f_0");
#endif

typedef struct R7uObj_0038a4b0_object {
    GT_PTR32(void) f_0;
} R7uObj_0038a4b0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038a4b0_object, f_0) == 0x0, "R7uObj_0038a4b0_object.f_0");
#endif

typedef struct R7uObj_0038a4c0_object {
    GT_PTR32(void) f_0;
} R7uObj_0038a4c0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038a4c0_object, f_0) == 0x0, "R7uObj_0038a4c0_object.f_0");
#endif

typedef struct R7uObj_0038a61c_object {
    GT_PTR32(void) f_0;
} R7uObj_0038a61c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038a61c_object, f_0) == 0x0, "R7uObj_0038a61c_object.f_0");
#endif

typedef struct R7uObj_0038a62c_object {
    GT_PTR32(void) f_0;
} R7uObj_0038a62c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038a62c_object, f_0) == 0x0, "R7uObj_0038a62c_object.f_0");
#endif

typedef struct R7uObj_0038a63c_object {
    GT_PTR32(void) f_0;
} R7uObj_0038a63c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038a63c_object, f_0) == 0x0, "R7uObj_0038a63c_object.f_0");
#endif

typedef struct R7uObj_0038a64c_object {
    GT_PTR32(void) f_0;
} R7uObj_0038a64c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038a64c_object, f_0) == 0x0, "R7uObj_0038a64c_object.f_0");
#endif

typedef struct R7uObj_0038aba4_object {
    GT_PTR32(void) f_0;
} R7uObj_0038aba4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038aba4_object, f_0) == 0x0, "R7uObj_0038aba4_object.f_0");
#endif

typedef struct R7uObj_0038abb4_object {
    GT_PTR32(void) f_0;
} R7uObj_0038abb4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038abb4_object, f_0) == 0x0, "R7uObj_0038abb4_object.f_0");
#endif

typedef struct R7uObj_0038abc4_object {
    GT_PTR32(void) f_0;
} R7uObj_0038abc4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038abc4_object, f_0) == 0x0, "R7uObj_0038abc4_object.f_0");
#endif

typedef struct R7uObj_0038abd4_object {
    GT_PTR32(void) f_0;
} R7uObj_0038abd4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038abd4_object, f_0) == 0x0, "R7uObj_0038abd4_object.f_0");
#endif

typedef struct R7uObj_0038abe4_object {
    GT_PTR32(void) f_0;
} R7uObj_0038abe4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038abe4_object, f_0) == 0x0, "R7uObj_0038abe4_object.f_0");
#endif

typedef struct R7uObj_0038abf4_object {
    GT_PTR32(void) f_0;
} R7uObj_0038abf4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038abf4_object, f_0) == 0x0, "R7uObj_0038abf4_object.f_0");
#endif

typedef struct R7uObj_0038ac04_object {
    GT_PTR32(void) f_0;
} R7uObj_0038ac04_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038ac04_object, f_0) == 0x0, "R7uObj_0038ac04_object.f_0");
#endif

typedef struct R7uObj_0038ac14_object {
    GT_PTR32(void) f_0;
} R7uObj_0038ac14_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038ac14_object, f_0) == 0x0, "R7uObj_0038ac14_object.f_0");
#endif

typedef struct R7uObj_0038ac24_object {
    GT_PTR32(void) f_0;
} R7uObj_0038ac24_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038ac24_object, f_0) == 0x0, "R7uObj_0038ac24_object.f_0");
#endif

typedef struct R7uObj_0038ac34_object {
    GT_PTR32(void) f_0;
} R7uObj_0038ac34_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038ac34_object, f_0) == 0x0, "R7uObj_0038ac34_object.f_0");
#endif

typedef struct R7uObj_0038ac44_object {
    GT_PTR32(void) f_0;
} R7uObj_0038ac44_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038ac44_object, f_0) == 0x0, "R7uObj_0038ac44_object.f_0");
#endif

typedef struct R7uObj_0038ac54_object {
    GT_PTR32(void) f_0;
} R7uObj_0038ac54_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038ac54_object, f_0) == 0x0, "R7uObj_0038ac54_object.f_0");
#endif

typedef struct R7uObj_0038ac64_object {
    GT_PTR32(void) f_0;
} R7uObj_0038ac64_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038ac64_object, f_0) == 0x0, "R7uObj_0038ac64_object.f_0");
#endif

typedef struct R7uObj_0038ac74_object {
    GT_PTR32(void) f_0;
} R7uObj_0038ac74_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038ac74_object, f_0) == 0x0, "R7uObj_0038ac74_object.f_0");
#endif

typedef struct R7uObj_0038ad64_object {
    u32 f_0;
    u32 f_4;
} R7uObj_0038ad64_object;

_Static_assert(offsetof(R7uObj_0038ad64_object, f_0) == 0x0, "R7uObj_0038ad64_object.f_0");
_Static_assert(offsetof(R7uObj_0038ad64_object, f_4) == 0x4, "R7uObj_0038ad64_object.f_4");

typedef struct R7uObj_0038ad74_object {
    u32 f_0;
    u32 f_4;
} R7uObj_0038ad74_object;

_Static_assert(offsetof(R7uObj_0038ad74_object, f_0) == 0x0, "R7uObj_0038ad74_object.f_0");
_Static_assert(offsetof(R7uObj_0038ad74_object, f_4) == 0x4, "R7uObj_0038ad74_object.f_4");

typedef struct R7uObj_0038ae9c_object {
    GT_PTR32(void) f_0;
} R7uObj_0038ae9c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038ae9c_object, f_0) == 0x0, "R7uObj_0038ae9c_object.f_0");
#endif

typedef struct R7uObj_0038aeac_object {
    GT_PTR32(void) f_0;
} R7uObj_0038aeac_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038aeac_object, f_0) == 0x0, "R7uObj_0038aeac_object.f_0");
#endif

typedef struct R7uObj_0038f888_object {
    GT_PTR32(void) f_0;
} R7uObj_0038f888_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038f888_object, f_0) == 0x0, "R7uObj_0038f888_object.f_0");
#endif

typedef struct R7uObj_0038f898_object {
    GT_PTR32(void) f_0;
} R7uObj_0038f898_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038f898_object, f_0) == 0x0, "R7uObj_0038f898_object.f_0");
#endif

typedef struct R7uObj_0038f8a8_object {
    GT_PTR32(void) f_0;
} R7uObj_0038f8a8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038f8a8_object, f_0) == 0x0, "R7uObj_0038f8a8_object.f_0");
#endif

typedef struct R7uObj_0038f8e0_object {
    GT_PTR32(void) f_0;
} R7uObj_0038f8e0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038f8e0_object, f_0) == 0x0, "R7uObj_0038f8e0_object.f_0");
#endif

typedef struct R7uObj_0038f8f0_object {
    GT_PTR32(void) f_0;
} R7uObj_0038f8f0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038f8f0_object, f_0) == 0x0, "R7uObj_0038f8f0_object.f_0");
#endif

typedef struct R7uObj_0038f978_object {
    GT_PTR32(void) f_0;
} R7uObj_0038f978_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038f978_object, f_0) == 0x0, "R7uObj_0038f978_object.f_0");
#endif

typedef struct R7uObj_0038f988_object {
    GT_PTR32(void) f_0;
} R7uObj_0038f988_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038f988_object, f_0) == 0x0, "R7uObj_0038f988_object.f_0");
#endif

typedef struct R7uObj_0038f998_object {
    GT_PTR32(void) f_0;
} R7uObj_0038f998_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038f998_object, f_0) == 0x0, "R7uObj_0038f998_object.f_0");
#endif

typedef struct R7uObj_0038fa2c_object {
    GT_PTR32(void) f_0;
} R7uObj_0038fa2c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038fa2c_object, f_0) == 0x0, "R7uObj_0038fa2c_object.f_0");
#endif

typedef struct R7uObj_0038fcd8_object {
    u32 f_0;
} R7uObj_0038fcd8_object;

_Static_assert(offsetof(R7uObj_0038fcd8_object, f_0) == 0x0, "R7uObj_0038fcd8_object.f_0");

typedef struct R7uObj_0038fd3c_value2 {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R7uObj_0038fd3c_value2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038fd3c_value2, f_8) == 0x8, "R7uObj_0038fd3c_value2.f_8");
_Static_assert(offsetof(R7uObj_0038fd3c_value2, f_c) == 0xc, "R7uObj_0038fd3c_value2.f_c");
#endif

typedef struct R7uObj_00391520_object {
    GT_PTR32(void) f_0;
} R7uObj_00391520_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00391520_object, f_0) == 0x0, "R7uObj_00391520_object.f_0");
#endif

typedef struct R7uObj_00391530_object {
    GT_PTR32(void) f_0;
} R7uObj_00391530_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00391530_object, f_0) == 0x0, "R7uObj_00391530_object.f_0");
#endif

typedef struct R7uObj_0039160c_object {
    GT_PTR32(void) f_0;
} R7uObj_0039160c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039160c_object, f_0) == 0x0, "R7uObj_0039160c_object.f_0");
#endif

typedef struct R7uObj_0039161c_object {
    GT_PTR32(void) f_0;
} R7uObj_0039161c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039161c_object, f_0) == 0x0, "R7uObj_0039161c_object.f_0");
#endif

typedef struct R7uObj_00391640_object {
    GT_PTR32(void) f_0;
} R7uObj_00391640_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00391640_object, f_0) == 0x0, "R7uObj_00391640_object.f_0");
#endif

typedef struct R7uObj_00391650_object {
    GT_PTR32(void) f_0;
} R7uObj_00391650_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00391650_object, f_0) == 0x0, "R7uObj_00391650_object.f_0");
#endif

typedef struct R7uObj_00391784_object {
    u32 f_0;
} R7uObj_00391784_object;

_Static_assert(offsetof(R7uObj_00391784_object, f_0) == 0x0, "R7uObj_00391784_object.f_0");

typedef struct R7uObj_003917b8_object {
    GT_PTR32(void) f_0;
} R7uObj_003917b8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003917b8_object, f_0) == 0x0, "R7uObj_003917b8_object.f_0");
#endif

typedef struct R7uObj_003917c8_object {
    GT_PTR32(void) f_0;
} R7uObj_003917c8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003917c8_object, f_0) == 0x0, "R7uObj_003917c8_object.f_0");
#endif

typedef struct R7uObj_00391a40_object {
    GT_PTR32(void) f_0;
} R7uObj_00391a40_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00391a40_object, f_0) == 0x0, "R7uObj_00391a40_object.f_0");
#endif

typedef struct R7uObj_00391a50_object {
    GT_PTR32(void) f_0;
} R7uObj_00391a50_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00391a50_object, f_0) == 0x0, "R7uObj_00391a50_object.f_0");
#endif

typedef struct R7uObj_003924cc_object {
    GT_PTR32(void) f_0;
} R7uObj_003924cc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003924cc_object, f_0) == 0x0, "R7uObj_003924cc_object.f_0");
#endif

typedef struct R7uObj_003924dc_object {
    GT_PTR32(void) f_0;
} R7uObj_003924dc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003924dc_object, f_0) == 0x0, "R7uObj_003924dc_object.f_0");
#endif

typedef struct R7uObj_00392564_object {
    GT_PTR32(void) f_0;
} R7uObj_00392564_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00392564_object, f_0) == 0x0, "R7uObj_00392564_object.f_0");
#endif

typedef struct R7uObj_00392574_object {
    GT_PTR32(void) f_0;
} R7uObj_00392574_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00392574_object, f_0) == 0x0, "R7uObj_00392574_object.f_0");
#endif

typedef struct R7uObj_0039277c_object {
    GT_PTR32(void) f_0;
} R7uObj_0039277c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039277c_object, f_0) == 0x0, "R7uObj_0039277c_object.f_0");
#endif

typedef struct R7uObj_0039278c_object {
    GT_PTR32(void) f_0;
} R7uObj_0039278c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039278c_object, f_0) == 0x0, "R7uObj_0039278c_object.f_0");
#endif

typedef struct R7uObj_0039286c_object {
    GT_PTR32(void) f_0;
} R7uObj_0039286c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039286c_object, f_0) == 0x0, "R7uObj_0039286c_object.f_0");
#endif

typedef struct R7uObj_0039287c_object {
    GT_PTR32(void) f_0;
} R7uObj_0039287c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039287c_object, f_0) == 0x0, "R7uObj_0039287c_object.f_0");
#endif

typedef struct R7uObj_00392e64_object {
    GT_PTR32(void) f_0;
} R7uObj_00392e64_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00392e64_object, f_0) == 0x0, "R7uObj_00392e64_object.f_0");
#endif

typedef struct R7uObj_00392e74_object {
    GT_PTR32(void) f_0;
} R7uObj_00392e74_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00392e74_object, f_0) == 0x0, "R7uObj_00392e74_object.f_0");
#endif

typedef struct R7uObj_00392f70_object {
    GT_PTR32(void) f_0;
} R7uObj_00392f70_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00392f70_object, f_0) == 0x0, "R7uObj_00392f70_object.f_0");
#endif

typedef struct R7uObj_00392f80_object {
    GT_PTR32(void) f_0;
} R7uObj_00392f80_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00392f80_object, f_0) == 0x0, "R7uObj_00392f80_object.f_0");
#endif

typedef struct R7uObj_00393344_object {
    GT_PTR32(void) f_0;
} R7uObj_00393344_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00393344_object, f_0) == 0x0, "R7uObj_00393344_object.f_0");
#endif

typedef struct R7uObj_00393354_object {
    GT_PTR32(void) f_0;
} R7uObj_00393354_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00393354_object, f_0) == 0x0, "R7uObj_00393354_object.f_0");
#endif

typedef struct R7uObj_00393458_object {
    GT_PTR32(void) f_0;
} R7uObj_00393458_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00393458_object, f_0) == 0x0, "R7uObj_00393458_object.f_0");
#endif

typedef struct R7uObj_00393468_object {
    GT_PTR32(void) f_0;
} R7uObj_00393468_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00393468_object, f_0) == 0x0, "R7uObj_00393468_object.f_0");
#endif

typedef struct R7uObj_00393478_value {
    u8 pad_0[8];
    u32 f_8;
} R7uObj_00393478_value;

_Static_assert(offsetof(R7uObj_00393478_value, f_8) == 0x8, "R7uObj_00393478_value.f_8");

typedef struct R7uObj_00393480_value {
    u8 pad_0[36];
    u8 f_24;
} R7uObj_00393480_value;

_Static_assert(offsetof(R7uObj_00393480_value, f_24) == 0x24, "R7uObj_00393480_value.f_24");

typedef struct R7uObj_00393498_value {
    u8 pad_0[4];
    u32 f_4;
} R7uObj_00393498_value;

_Static_assert(offsetof(R7uObj_00393498_value, f_4) == 0x4, "R7uObj_00393498_value.f_4");

typedef struct R7uObj_003934cc_value {
    u8 pad_0[8];
    u32 f_8;
} R7uObj_003934cc_value;

_Static_assert(offsetof(R7uObj_003934cc_value, f_8) == 0x8, "R7uObj_003934cc_value.f_8");

typedef struct R7uObj_003934d4_value {
    u8 pad_0[36];
    u8 f_24;
} R7uObj_003934d4_value;

_Static_assert(offsetof(R7uObj_003934d4_value, f_24) == 0x24, "R7uObj_003934d4_value.f_24");

typedef struct R7uObj_003934ec_value {
    u8 pad_0[4];
    u32 f_4;
} R7uObj_003934ec_value;

_Static_assert(offsetof(R7uObj_003934ec_value, f_4) == 0x4, "R7uObj_003934ec_value.f_4");

typedef struct R7uObj_003935b8_value {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    u8 pad_c[4];
    u32 f_10;
} R7uObj_003935b8_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003935b8_value, f_8) == 0x8, "R7uObj_003935b8_value.f_8");
_Static_assert(offsetof(R7uObj_003935b8_value, f_10) == 0x10, "R7uObj_003935b8_value.f_10");
#endif

typedef struct R7uObj_00393800_object {
    GT_PTR32(void) f_0;
} R7uObj_00393800_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00393800_object, f_0) == 0x0, "R7uObj_00393800_object.f_0");
#endif

typedef struct R7uObj_00393810_object {
    GT_PTR32(void) f_0;
} R7uObj_00393810_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00393810_object, f_0) == 0x0, "R7uObj_00393810_object.f_0");
#endif

typedef struct R7uObj_00394f98_object {
    GT_PTR32(void) f_0;
} R7uObj_00394f98_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00394f98_object, f_0) == 0x0, "R7uObj_00394f98_object.f_0");
#endif

typedef struct R7uObj_00394fa8_object {
    GT_PTR32(void) f_0;
} R7uObj_00394fa8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00394fa8_object, f_0) == 0x0, "R7uObj_00394fa8_object.f_0");
#endif

typedef struct R7uObj_00395208_object {
    GT_PTR32(void) f_0;
} R7uObj_00395208_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00395208_object, f_0) == 0x0, "R7uObj_00395208_object.f_0");
#endif

typedef struct R7uObj_00395218_object {
    GT_PTR32(void) f_0;
} R7uObj_00395218_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00395218_object, f_0) == 0x0, "R7uObj_00395218_object.f_0");
#endif

typedef struct R7uObj_00395228_object {
    GT_PTR32(void) f_0;
} R7uObj_00395228_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00395228_object, f_0) == 0x0, "R7uObj_00395228_object.f_0");
#endif

typedef struct R7uObj_00395238_object {
    GT_PTR32(void) f_0;
} R7uObj_00395238_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00395238_object, f_0) == 0x0, "R7uObj_00395238_object.f_0");
#endif

typedef struct R7uObj_00395248_object {
    GT_PTR32(void) f_0;
} R7uObj_00395248_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00395248_object, f_0) == 0x0, "R7uObj_00395248_object.f_0");
#endif

typedef struct R7uObj_00395258_object {
    GT_PTR32(void) f_0;
} R7uObj_00395258_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00395258_object, f_0) == 0x0, "R7uObj_00395258_object.f_0");
#endif

typedef struct R7uObj_003954b4_object {
    GT_PTR32(void) f_0;
} R7uObj_003954b4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003954b4_object, f_0) == 0x0, "R7uObj_003954b4_object.f_0");
#endif

typedef struct R7uObj_003954c4_object {
    GT_PTR32(void) f_0;
} R7uObj_003954c4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003954c4_object, f_0) == 0x0, "R7uObj_003954c4_object.f_0");
#endif

typedef struct R7uObj_003954d4_value {
    u8 pad_0[8];
    u32 f_8;
} R7uObj_003954d4_value;

_Static_assert(offsetof(R7uObj_003954d4_value, f_8) == 0x8, "R7uObj_003954d4_value.f_8");

typedef struct R7uObj_003954dc_value {
    u8 pad_0[36];
    u8 f_24;
} R7uObj_003954dc_value;

_Static_assert(offsetof(R7uObj_003954dc_value, f_24) == 0x24, "R7uObj_003954dc_value.f_24");

typedef struct R7uObj_00395534_value {
    u8 pad_0[4];
    u32 f_4;
} R7uObj_00395534_value;

_Static_assert(offsetof(R7uObj_00395534_value, f_4) == 0x4, "R7uObj_00395534_value.f_4");

typedef struct R7uObj_00396238_object {
    GT_PTR32(void) f_0;
} R7uObj_00396238_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00396238_object, f_0) == 0x0, "R7uObj_00396238_object.f_0");
#endif

typedef struct R7uObj_00396248_object {
    GT_PTR32(void) f_0;
} R7uObj_00396248_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00396248_object, f_0) == 0x0, "R7uObj_00396248_object.f_0");
#endif

typedef struct R7uObj_003964a4_object {
    GT_PTR32(void) f_0;
} R7uObj_003964a4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003964a4_object, f_0) == 0x0, "R7uObj_003964a4_object.f_0");
#endif

typedef struct R7uObj_003964b4_object {
    GT_PTR32(void) f_0;
} R7uObj_003964b4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003964b4_object, f_0) == 0x0, "R7uObj_003964b4_object.f_0");
#endif

typedef struct R7uObj_00396880_object {
    GT_PTR32(void) f_0;
} R7uObj_00396880_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00396880_object, f_0) == 0x0, "R7uObj_00396880_object.f_0");
#endif

typedef struct R7uObj_00396890_object {
    GT_PTR32(void) f_0;
} R7uObj_00396890_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00396890_object, f_0) == 0x0, "R7uObj_00396890_object.f_0");
#endif

typedef struct R7uObj_003968a0_object {
    GT_PTR32(void) f_0;
} R7uObj_003968a0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003968a0_object, f_0) == 0x0, "R7uObj_003968a0_object.f_0");
#endif

typedef struct R7uObj_003968b0_object {
    GT_PTR32(void) f_0;
} R7uObj_003968b0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003968b0_object, f_0) == 0x0, "R7uObj_003968b0_object.f_0");
#endif

typedef struct R7uObj_00396938_object {
    GT_PTR32(void) f_0;
} R7uObj_00396938_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00396938_object, f_0) == 0x0, "R7uObj_00396938_object.f_0");
#endif

typedef struct R7uObj_00396948_object {
    GT_PTR32(void) f_0;
} R7uObj_00396948_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00396948_object, f_0) == 0x0, "R7uObj_00396948_object.f_0");
#endif

typedef struct R7uObj_00396bb0_object {
    GT_PTR32(void) f_0;
} R7uObj_00396bb0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00396bb0_object, f_0) == 0x0, "R7uObj_00396bb0_object.f_0");
#endif

typedef struct R7uObj_00396bc0_object {
    GT_PTR32(void) f_0;
} R7uObj_00396bc0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00396bc0_object, f_0) == 0x0, "R7uObj_00396bc0_object.f_0");
#endif

typedef struct R7uObj_00396bd0_object {
    GT_PTR32(void) f_0;
} R7uObj_00396bd0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00396bd0_object, f_0) == 0x0, "R7uObj_00396bd0_object.f_0");
#endif

typedef struct R7uObj_00396be0_object {
    GT_PTR32(void) f_0;
} R7uObj_00396be0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00396be0_object, f_0) == 0x0, "R7uObj_00396be0_object.f_0");
#endif

typedef struct R7uObj_00396d28_object {
    GT_PTR32(void) f_0;
} R7uObj_00396d28_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00396d28_object, f_0) == 0x0, "R7uObj_00396d28_object.f_0");
#endif

typedef struct R7uObj_00396d38_object {
    GT_PTR32(void) f_0;
} R7uObj_00396d38_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00396d38_object, f_0) == 0x0, "R7uObj_00396d38_object.f_0");
#endif

typedef struct R7uObj_00396d48_object {
    GT_PTR32(void) f_0;
} R7uObj_00396d48_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00396d48_object, f_0) == 0x0, "R7uObj_00396d48_object.f_0");
#endif

typedef struct R7uObj_00396d58_object {
    GT_PTR32(void) f_0;
} R7uObj_00396d58_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00396d58_object, f_0) == 0x0, "R7uObj_00396d58_object.f_0");
#endif

typedef struct R7uObj_00396d68_object {
    GT_PTR32(void) f_0;
} R7uObj_00396d68_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00396d68_object, f_0) == 0x0, "R7uObj_00396d68_object.f_0");
#endif

typedef struct R7uObj_00396d78_object {
    GT_PTR32(void) f_0;
} R7uObj_00396d78_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00396d78_object, f_0) == 0x0, "R7uObj_00396d78_object.f_0");
#endif

typedef struct R7uObj_00396d88_object {
    GT_PTR32(void) f_0;
} R7uObj_00396d88_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00396d88_object, f_0) == 0x0, "R7uObj_00396d88_object.f_0");
#endif

typedef struct R7uObj_00396d98_object {
    GT_PTR32(void) f_0;
} R7uObj_00396d98_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00396d98_object, f_0) == 0x0, "R7uObj_00396d98_object.f_0");
#endif

typedef struct R7uObj_00396f3c_value {
    u8 pad_0[16];
    u32 f_10;
} R7uObj_00396f3c_value;

_Static_assert(offsetof(R7uObj_00396f3c_value, f_10) == 0x10, "R7uObj_00396f3c_value.f_10");

typedef struct R7uObj_00396f44_value {
    u8 pad_0[16];
    u32 f_10;
} R7uObj_00396f44_value;

_Static_assert(offsetof(R7uObj_00396f44_value, f_10) == 0x10, "R7uObj_00396f44_value.f_10");

typedef struct R7uObj_00396f54_value {
    u8 pad_0[16];
    u32 f_10;
} R7uObj_00396f54_value;

_Static_assert(offsetof(R7uObj_00396f54_value, f_10) == 0x10, "R7uObj_00396f54_value.f_10");

typedef struct R7uObj_00396f5c_value {
    u8 pad_0[16];
    u32 f_10;
} R7uObj_00396f5c_value;

_Static_assert(offsetof(R7uObj_00396f5c_value, f_10) == 0x10, "R7uObj_00396f5c_value.f_10");

typedef struct R7uObj_00396f6c_value {
    u8 pad_0[16];
    u32 f_10;
} R7uObj_00396f6c_value;

_Static_assert(offsetof(R7uObj_00396f6c_value, f_10) == 0x10, "R7uObj_00396f6c_value.f_10");

typedef struct R7uObj_00396f74_value {
    u8 pad_0[16];
    u32 f_10;
} R7uObj_00396f74_value;

_Static_assert(offsetof(R7uObj_00396f74_value, f_10) == 0x10, "R7uObj_00396f74_value.f_10");

typedef struct R7uObj_00396f84_value {
    u8 pad_0[16];
    u32 f_10;
} R7uObj_00396f84_value;

_Static_assert(offsetof(R7uObj_00396f84_value, f_10) == 0x10, "R7uObj_00396f84_value.f_10");

typedef struct R7uObj_00396f8c_value {
    u8 pad_0[16];
    u32 f_10;
} R7uObj_00396f8c_value;

_Static_assert(offsetof(R7uObj_00396f8c_value, f_10) == 0x10, "R7uObj_00396f8c_value.f_10");

typedef struct R7uObj_00396f9c_value {
    u8 pad_0[16];
    u32 f_10;
} R7uObj_00396f9c_value;

_Static_assert(offsetof(R7uObj_00396f9c_value, f_10) == 0x10, "R7uObj_00396f9c_value.f_10");

typedef struct R7uObj_00396fa4_value {
    u8 pad_0[16];
    u32 f_10;
} R7uObj_00396fa4_value;

_Static_assert(offsetof(R7uObj_00396fa4_value, f_10) == 0x10, "R7uObj_00396fa4_value.f_10");

typedef struct R7uObj_00396fb4_value {
    u8 pad_0[16];
    u32 f_10;
} R7uObj_00396fb4_value;

_Static_assert(offsetof(R7uObj_00396fb4_value, f_10) == 0x10, "R7uObj_00396fb4_value.f_10");

typedef struct R7uObj_00396fbc_value {
    u8 pad_0[16];
    u32 f_10;
} R7uObj_00396fbc_value;

_Static_assert(offsetof(R7uObj_00396fbc_value, f_10) == 0x10, "R7uObj_00396fbc_value.f_10");

typedef struct R7uObj_00396fcc_value {
    u8 pad_0[16];
    u32 f_10;
} R7uObj_00396fcc_value;

_Static_assert(offsetof(R7uObj_00396fcc_value, f_10) == 0x10, "R7uObj_00396fcc_value.f_10");

typedef struct R7uObj_00396fd4_value {
    u8 pad_0[16];
    u32 f_10;
} R7uObj_00396fd4_value;

_Static_assert(offsetof(R7uObj_00396fd4_value, f_10) == 0x10, "R7uObj_00396fd4_value.f_10");

typedef struct R7uObj_0039702c_value2 {
    u8 pad_0[1020];
    s32 f_3fc;
} R7uObj_0039702c_value2;

_Static_assert(offsetof(R7uObj_0039702c_value2, f_3fc) == 0x3fc, "R7uObj_0039702c_value2.f_3fc");

typedef struct R7uObj_0039703c_value2 {
    u8 pad_0[1020];
    s32 f_3fc;
} R7uObj_0039703c_value2;

_Static_assert(offsetof(R7uObj_0039703c_value2, f_3fc) == 0x3fc, "R7uObj_0039703c_value2.f_3fc");

typedef struct R7uObj_003971d4_value {
    u8 pad_0[16];
    u32 f_10;
} R7uObj_003971d4_value;

_Static_assert(offsetof(R7uObj_003971d4_value, f_10) == 0x10, "R7uObj_003971d4_value.f_10");

typedef struct R7uObj_003971dc_value {
    u8 pad_0[16];
    u32 f_10;
} R7uObj_003971dc_value;

_Static_assert(offsetof(R7uObj_003971dc_value, f_10) == 0x10, "R7uObj_003971dc_value.f_10");

typedef struct R7uObj_003971ec_value2 {
    u8 pad_0[16];
    s32 f_10;
} R7uObj_003971ec_value2;

_Static_assert(offsetof(R7uObj_003971ec_value2, f_10) == 0x10, "R7uObj_003971ec_value2.f_10");

typedef struct R7uObj_003971fc_value2 {
    u8 pad_0[16];
    s32 f_10;
} R7uObj_003971fc_value2;

_Static_assert(offsetof(R7uObj_003971fc_value2, f_10) == 0x10, "R7uObj_003971fc_value2.f_10");

typedef struct R7uObj_00397224_object3 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u8 f_c;
} R7uObj_00397224_object3;

_Static_assert(offsetof(R7uObj_00397224_object3, f_0) == 0x0, "R7uObj_00397224_object3.f_0");
_Static_assert(offsetof(R7uObj_00397224_object3, f_4) == 0x4, "R7uObj_00397224_object3.f_4");
_Static_assert(offsetof(R7uObj_00397224_object3, f_8) == 0x8, "R7uObj_00397224_object3.f_8");
_Static_assert(offsetof(R7uObj_00397224_object3, f_c) == 0xc, "R7uObj_00397224_object3.f_c");

typedef struct R7uObj_00397224_object2 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u8 f_c;
} R7uObj_00397224_object2;

_Static_assert(offsetof(R7uObj_00397224_object2, f_0) == 0x0, "R7uObj_00397224_object2.f_0");
_Static_assert(offsetof(R7uObj_00397224_object2, f_4) == 0x4, "R7uObj_00397224_object2.f_4");
_Static_assert(offsetof(R7uObj_00397224_object2, f_8) == 0x8, "R7uObj_00397224_object2.f_8");
_Static_assert(offsetof(R7uObj_00397224_object2, f_c) == 0xc, "R7uObj_00397224_object2.f_c");

typedef struct R7uObj_00397260_value2 {
    u8 pad_0[1004];
    s32 f_3ec;
} R7uObj_00397260_value2;

_Static_assert(offsetof(R7uObj_00397260_value2, f_3ec) == 0x3ec, "R7uObj_00397260_value2.f_3ec");

typedef struct R7uObj_00397270_value2 {
    u8 pad_0[1004];
    s32 f_3ec;
} R7uObj_00397270_value2;

_Static_assert(offsetof(R7uObj_00397270_value2, f_3ec) == 0x3ec, "R7uObj_00397270_value2.f_3ec");

typedef struct R7uObj_003972e8_value2 {
    u8 pad_0[16];
    s32 f_10;
} R7uObj_003972e8_value2;

_Static_assert(offsetof(R7uObj_003972e8_value2, f_10) == 0x10, "R7uObj_003972e8_value2.f_10");

typedef struct R7uObj_003972f8_value2 {
    u8 pad_0[16];
    s32 f_10;
} R7uObj_003972f8_value2;

_Static_assert(offsetof(R7uObj_003972f8_value2, f_10) == 0x10, "R7uObj_003972f8_value2.f_10");

typedef struct R7uObj_00397320_object3 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_00397320_object3;

_Static_assert(offsetof(R7uObj_00397320_object3, f_0) == 0x0, "R7uObj_00397320_object3.f_0");
_Static_assert(offsetof(R7uObj_00397320_object3, f_4) == 0x4, "R7uObj_00397320_object3.f_4");
_Static_assert(offsetof(R7uObj_00397320_object3, f_8) == 0x8, "R7uObj_00397320_object3.f_8");
_Static_assert(offsetof(R7uObj_00397320_object3, f_c) == 0xc, "R7uObj_00397320_object3.f_c");

typedef struct R7uObj_00397320_object2 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_00397320_object2;

_Static_assert(offsetof(R7uObj_00397320_object2, f_0) == 0x0, "R7uObj_00397320_object2.f_0");
_Static_assert(offsetof(R7uObj_00397320_object2, f_4) == 0x4, "R7uObj_00397320_object2.f_4");
_Static_assert(offsetof(R7uObj_00397320_object2, f_8) == 0x8, "R7uObj_00397320_object2.f_8");
_Static_assert(offsetof(R7uObj_00397320_object2, f_c) == 0xc, "R7uObj_00397320_object2.f_c");

typedef struct R7uObj_00397344_value2 {
    u8 pad_0[116];
    s32 f_74;
} R7uObj_00397344_value2;

_Static_assert(offsetof(R7uObj_00397344_value2, f_74) == 0x74, "R7uObj_00397344_value2.f_74");

typedef struct R7uObj_00397354_value2 {
    u8 pad_0[116];
    s32 f_74;
} R7uObj_00397354_value2;

_Static_assert(offsetof(R7uObj_00397354_value2, f_74) == 0x74, "R7uObj_00397354_value2.f_74");

typedef struct R7uObj_003973bc_value {
    u8 pad_0[16];
    u32 f_10;
} R7uObj_003973bc_value;

_Static_assert(offsetof(R7uObj_003973bc_value, f_10) == 0x10, "R7uObj_003973bc_value.f_10");

typedef struct R7uObj_003973c4_value {
    u8 pad_0[16];
    u32 f_10;
} R7uObj_003973c4_value;

_Static_assert(offsetof(R7uObj_003973c4_value, f_10) == 0x10, "R7uObj_003973c4_value.f_10");

typedef struct R7uObj_003973d4_value2 {
    u8 pad_0[28];
    s32 f_1c;
} R7uObj_003973d4_value2;

_Static_assert(offsetof(R7uObj_003973d4_value2, f_1c) == 0x1c, "R7uObj_003973d4_value2.f_1c");

typedef struct R7uObj_003973e4_value2 {
    u8 pad_0[28];
    s32 f_1c;
} R7uObj_003973e4_value2;

_Static_assert(offsetof(R7uObj_003973e4_value2, f_1c) == 0x1c, "R7uObj_003973e4_value2.f_1c");

typedef struct R7uObj_0039740c_object3 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
} R7uObj_0039740c_object3;

_Static_assert(offsetof(R7uObj_0039740c_object3, f_0) == 0x0, "R7uObj_0039740c_object3.f_0");
_Static_assert(offsetof(R7uObj_0039740c_object3, f_4) == 0x4, "R7uObj_0039740c_object3.f_4");
_Static_assert(offsetof(R7uObj_0039740c_object3, f_8) == 0x8, "R7uObj_0039740c_object3.f_8");
_Static_assert(offsetof(R7uObj_0039740c_object3, f_c) == 0xc, "R7uObj_0039740c_object3.f_c");
_Static_assert(offsetof(R7uObj_0039740c_object3, f_10) == 0x10, "R7uObj_0039740c_object3.f_10");
_Static_assert(offsetof(R7uObj_0039740c_object3, f_14) == 0x14, "R7uObj_0039740c_object3.f_14");
_Static_assert(offsetof(R7uObj_0039740c_object3, f_18) == 0x18, "R7uObj_0039740c_object3.f_18");

typedef struct R7uObj_0039740c_object2 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
} R7uObj_0039740c_object2;

_Static_assert(offsetof(R7uObj_0039740c_object2, f_0) == 0x0, "R7uObj_0039740c_object2.f_0");
_Static_assert(offsetof(R7uObj_0039740c_object2, f_4) == 0x4, "R7uObj_0039740c_object2.f_4");
_Static_assert(offsetof(R7uObj_0039740c_object2, f_8) == 0x8, "R7uObj_0039740c_object2.f_8");
_Static_assert(offsetof(R7uObj_0039740c_object2, f_c) == 0xc, "R7uObj_0039740c_object2.f_c");
_Static_assert(offsetof(R7uObj_0039740c_object2, f_10) == 0x10, "R7uObj_0039740c_object2.f_10");
_Static_assert(offsetof(R7uObj_0039740c_object2, f_14) == 0x14, "R7uObj_0039740c_object2.f_14");
_Static_assert(offsetof(R7uObj_0039740c_object2, f_18) == 0x18, "R7uObj_0039740c_object2.f_18");

typedef struct R7uObj_00397448_value2 {
    u8 pad_0[28];
    s32 f_1c;
} R7uObj_00397448_value2;

_Static_assert(offsetof(R7uObj_00397448_value2, f_1c) == 0x1c, "R7uObj_00397448_value2.f_1c");

typedef struct R7uObj_00397458_value2 {
    u8 pad_0[28];
    s32 f_1c;
} R7uObj_00397458_value2;

_Static_assert(offsetof(R7uObj_00397458_value2, f_1c) == 0x1c, "R7uObj_00397458_value2.f_1c");

typedef struct R7uObj_00397480_object3 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
} R7uObj_00397480_object3;

_Static_assert(offsetof(R7uObj_00397480_object3, f_0) == 0x0, "R7uObj_00397480_object3.f_0");
_Static_assert(offsetof(R7uObj_00397480_object3, f_4) == 0x4, "R7uObj_00397480_object3.f_4");
_Static_assert(offsetof(R7uObj_00397480_object3, f_8) == 0x8, "R7uObj_00397480_object3.f_8");
_Static_assert(offsetof(R7uObj_00397480_object3, f_c) == 0xc, "R7uObj_00397480_object3.f_c");
_Static_assert(offsetof(R7uObj_00397480_object3, f_10) == 0x10, "R7uObj_00397480_object3.f_10");
_Static_assert(offsetof(R7uObj_00397480_object3, f_14) == 0x14, "R7uObj_00397480_object3.f_14");
_Static_assert(offsetof(R7uObj_00397480_object3, f_18) == 0x18, "R7uObj_00397480_object3.f_18");

typedef struct R7uObj_00397480_object2 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
} R7uObj_00397480_object2;

_Static_assert(offsetof(R7uObj_00397480_object2, f_0) == 0x0, "R7uObj_00397480_object2.f_0");
_Static_assert(offsetof(R7uObj_00397480_object2, f_4) == 0x4, "R7uObj_00397480_object2.f_4");
_Static_assert(offsetof(R7uObj_00397480_object2, f_8) == 0x8, "R7uObj_00397480_object2.f_8");
_Static_assert(offsetof(R7uObj_00397480_object2, f_c) == 0xc, "R7uObj_00397480_object2.f_c");
_Static_assert(offsetof(R7uObj_00397480_object2, f_10) == 0x10, "R7uObj_00397480_object2.f_10");
_Static_assert(offsetof(R7uObj_00397480_object2, f_14) == 0x14, "R7uObj_00397480_object2.f_14");
_Static_assert(offsetof(R7uObj_00397480_object2, f_18) == 0x18, "R7uObj_00397480_object2.f_18");

typedef struct R7uObj_003974bc_value2 {
    u8 pad_0[4];
    s32 f_4;
} R7uObj_003974bc_value2;

_Static_assert(offsetof(R7uObj_003974bc_value2, f_4) == 0x4, "R7uObj_003974bc_value2.f_4");

typedef struct R7uObj_003974cc_value2 {
    u8 pad_0[4];
    s32 f_4;
} R7uObj_003974cc_value2;

_Static_assert(offsetof(R7uObj_003974cc_value2, f_4) == 0x4, "R7uObj_003974cc_value2.f_4");

typedef struct R7uObj_003974f4_object2 {
    u32 f_0;
} R7uObj_003974f4_object2;

_Static_assert(offsetof(R7uObj_003974f4_object2, f_0) == 0x0, "R7uObj_003974f4_object2.f_0");

typedef struct R7uObj_003974f4_object3 {
    u32 f_0;
} R7uObj_003974f4_object3;

_Static_assert(offsetof(R7uObj_003974f4_object3, f_0) == 0x0, "R7uObj_003974f4_object3.f_0");

typedef struct R7uObj_00397500_value2 {
    u8 pad_0[4];
    s32 f_4;
} R7uObj_00397500_value2;

_Static_assert(offsetof(R7uObj_00397500_value2, f_4) == 0x4, "R7uObj_00397500_value2.f_4");

typedef struct R7uObj_00397510_value2 {
    u8 pad_0[4];
    s32 f_4;
} R7uObj_00397510_value2;

_Static_assert(offsetof(R7uObj_00397510_value2, f_4) == 0x4, "R7uObj_00397510_value2.f_4");

typedef struct R7uObj_00397538_object2 {
    u32 f_0;
} R7uObj_00397538_object2;

_Static_assert(offsetof(R7uObj_00397538_object2, f_0) == 0x0, "R7uObj_00397538_object2.f_0");

typedef struct R7uObj_00397538_object3 {
    u32 f_0;
} R7uObj_00397538_object3;

_Static_assert(offsetof(R7uObj_00397538_object3, f_0) == 0x0, "R7uObj_00397538_object3.f_0");

typedef struct R7uObj_00397544_value {
    u8 pad_0[16];
    u32 f_10;
} R7uObj_00397544_value;

_Static_assert(offsetof(R7uObj_00397544_value, f_10) == 0x10, "R7uObj_00397544_value.f_10");

typedef struct R7uObj_0039754c_value {
    u8 pad_0[16];
    u32 f_10;
} R7uObj_0039754c_value;

_Static_assert(offsetof(R7uObj_0039754c_value, f_10) == 0x10, "R7uObj_0039754c_value.f_10");

typedef struct R7uObj_0039755c_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_0039755c_value2;

_Static_assert(offsetof(R7uObj_0039755c_value2, f_c) == 0xc, "R7uObj_0039755c_value2.f_c");

typedef struct R7uObj_0039756c_value2 {
    u8 pad_0[12];
    s32 f_c;
} R7uObj_0039756c_value2;

_Static_assert(offsetof(R7uObj_0039756c_value2, f_c) == 0xc, "R7uObj_0039756c_value2.f_c");

typedef struct R7uObj_00397594_object3 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
} R7uObj_00397594_object3;

_Static_assert(offsetof(R7uObj_00397594_object3, f_0) == 0x0, "R7uObj_00397594_object3.f_0");
_Static_assert(offsetof(R7uObj_00397594_object3, f_4) == 0x4, "R7uObj_00397594_object3.f_4");
_Static_assert(offsetof(R7uObj_00397594_object3, f_8) == 0x8, "R7uObj_00397594_object3.f_8");

typedef struct R7uObj_00397594_object2 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
} R7uObj_00397594_object2;

_Static_assert(offsetof(R7uObj_00397594_object2, f_0) == 0x0, "R7uObj_00397594_object2.f_0");
_Static_assert(offsetof(R7uObj_00397594_object2, f_4) == 0x4, "R7uObj_00397594_object2.f_4");
_Static_assert(offsetof(R7uObj_00397594_object2, f_8) == 0x8, "R7uObj_00397594_object2.f_8");

typedef struct R7uObj_00397614_value2 {
    u8 pad_0[4];
    s32 f_4;
} R7uObj_00397614_value2;

_Static_assert(offsetof(R7uObj_00397614_value2, f_4) == 0x4, "R7uObj_00397614_value2.f_4");

typedef struct R7uObj_00397624_value2 {
    u8 pad_0[4];
    s32 f_4;
} R7uObj_00397624_value2;

_Static_assert(offsetof(R7uObj_00397624_value2, f_4) == 0x4, "R7uObj_00397624_value2.f_4");

typedef struct R7uObj_0039764c_object2 {
    u8 f_0;
} R7uObj_0039764c_object2;

_Static_assert(offsetof(R7uObj_0039764c_object2, f_0) == 0x0, "R7uObj_0039764c_object2.f_0");

typedef struct R7uObj_0039764c_object3 {
    u8 f_0;
} R7uObj_0039764c_object3;

_Static_assert(offsetof(R7uObj_0039764c_object3, f_0) == 0x0, "R7uObj_0039764c_object3.f_0");

typedef struct R7uObj_00397658_value2 {
    u8 pad_0[4];
    s32 f_4;
} R7uObj_00397658_value2;

_Static_assert(offsetof(R7uObj_00397658_value2, f_4) == 0x4, "R7uObj_00397658_value2.f_4");

typedef struct R7uObj_00397668_value2 {
    u8 pad_0[4];
    s32 f_4;
} R7uObj_00397668_value2;

_Static_assert(offsetof(R7uObj_00397668_value2, f_4) == 0x4, "R7uObj_00397668_value2.f_4");

typedef struct R7uObj_00397690_object2 {
    u32 f_0;
} R7uObj_00397690_object2;

_Static_assert(offsetof(R7uObj_00397690_object2, f_0) == 0x0, "R7uObj_00397690_object2.f_0");

typedef struct R7uObj_00397690_object3 {
    u32 f_0;
} R7uObj_00397690_object3;

_Static_assert(offsetof(R7uObj_00397690_object3, f_0) == 0x0, "R7uObj_00397690_object3.f_0");

typedef struct R7uObj_0039769c_value2 {
    u8 pad_0[4];
    s32 f_4;
} R7uObj_0039769c_value2;

_Static_assert(offsetof(R7uObj_0039769c_value2, f_4) == 0x4, "R7uObj_0039769c_value2.f_4");

typedef struct R7uObj_003976ac_value2 {
    u8 pad_0[4];
    s32 f_4;
} R7uObj_003976ac_value2;

_Static_assert(offsetof(R7uObj_003976ac_value2, f_4) == 0x4, "R7uObj_003976ac_value2.f_4");

typedef struct R7uObj_003976d4_object2 {
    u32 f_0;
} R7uObj_003976d4_object2;

_Static_assert(offsetof(R7uObj_003976d4_object2, f_0) == 0x0, "R7uObj_003976d4_object2.f_0");

typedef struct R7uObj_003976d4_object3 {
    u32 f_0;
} R7uObj_003976d4_object3;

_Static_assert(offsetof(R7uObj_003976d4_object3, f_0) == 0x0, "R7uObj_003976d4_object3.f_0");

typedef struct R7uObj_00397d70_object {
    u32 f_0;
    u32 f_4;
    u8 f_8;
} R7uObj_00397d70_object;

_Static_assert(offsetof(R7uObj_00397d70_object, f_0) == 0x0, "R7uObj_00397d70_object.f_0");
_Static_assert(offsetof(R7uObj_00397d70_object, f_4) == 0x4, "R7uObj_00397d70_object.f_4");
_Static_assert(offsetof(R7uObj_00397d70_object, f_8) == 0x8, "R7uObj_00397d70_object.f_8");

extern s32 r7u_callee_00331f60(u32, u32);
extern u32 r7u_callee_0006e484(u32, s32);
extern u32 r7u_callee_001e99e4(void);
extern u32 r7u_callee_002548cc(void);
extern u32 r7u_callee_00282d80(void);
extern u32 r7u_callee_0036041c(void *);
extern u32 r7u_callee_0038fc20(u32, u32, u32, u32);
extern u32 r7u_callee_003916d8(u32, u32, u32);
extern u32 r7u_callee_00397cb8(void);
extern u32 r7u_data_00571240;
extern u32 r7u_data_00571244;
extern u32 r7u_data_00571248;
extern u32 r7u_data_0057124c;
extern u32 r7u_data_00571264;
extern u32 r7u_data_0057127c;
extern u32 r7u_data_005712a8;
extern u32 r7u_data_005712b8;
extern u32 r7u_data_005712fc;
extern u32 r7u_data_00571310;
extern u32 r7u_data_00571324;
extern u32 r7u_data_00571338;
extern u32 r7u_data_00571380;
extern u32 r7u_data_005713a0;
extern u32 r7u_data_005713a4;
extern u32 r7u_data_005713a8;
extern u32 r7u_data_005713b0;
extern u32 r7u_data_005713d4;
extern u32 r7u_data_005717d0;
extern u32 r7u_data_005717d8;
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
extern u32 r7u_data_00571878;
extern u32 r7u_data_0057187c;
extern u32 r7u_data_00571880;
extern u32 r7u_data_005718b8;
extern u32 r7u_data_005718c0;
extern u32 r7u_data_005718c4;
extern u32 r7u_data_005718cc;
extern u32 r7u_data_005718d0;
extern u32 r7u_data_005718d8;
extern u32 r7u_data_005718dc;
extern u32 r7u_data_005718e4;
extern u32 r7u_data_005718e8;
extern u32 r7u_data_005718f0;
extern u8 r7u_callee_002f2d14(void *);
extern u8 r7u_data_004841fc;
extern u8 r7u_data_004845e4;
extern u8 r7u_data_00485848;
extern u8 r7u_data_004bb5c0;
extern u8 r7u_data_004bb5c8;
extern u8 r7u_data_004bb670;
extern u8 r7u_data_004bb928;
extern u8 r7u_data_004bb92c;
extern u8 r7u_data_004bb930;
extern u8 r7u_data_004bb934;
extern u8 r7u_data_004bb9f0;
extern u8 r7u_data_004bba88;
extern u8 r7u_data_004bbcd0;
extern u8 r7u_data_00570ff0;
extern u8 r7u_data_00571008;
extern u8 r7u_data_00571020;
extern u8 r7u_data_00571028;
extern u8 r7u_data_00571060;
extern u8 r7u_data_00571068;
extern u8 r7u_data_00571070;
extern u8 r7u_data_00571078;
extern u8 r7u_data_00571080;
extern u8 r7u_data_00571088;
extern u8 r7u_data_00571090;
extern u8 r7u_data_00571098;
extern u8 r7u_data_005710a0;
extern u8 r7u_data_005710a8;
extern u8 r7u_data_005710b0;
extern u8 r7u_data_005710b8;
extern u8 r7u_data_005710c0;
extern u8 r7u_data_005710c8;
extern u8 r7u_data_005710f0;
extern u8 r7u_data_00571138;
extern u8 r7u_data_00571140;
extern u8 r7u_data_00571148;
extern u8 r7u_data_00571150;
extern u8 r7u_data_00571158;
extern u8 r7u_data_00571170;
extern u8 r7u_data_00571190;
extern u8 r7u_data_005711a0;
extern u8 r7u_data_005711b0;
extern u8 r7u_data_005711c0;
extern u8 r7u_data_005711d0;
extern u8 r7u_data_005711e0;
extern u8 r7u_data_005711f0;
extern u8 r7u_data_00571220;
extern u8 r7u_data_00571228;
extern u8 r7u_data_00571258;
extern u8 r7u_data_00571290;
extern u8 r7u_data_005712b4;
extern u8 r7u_data_005712e0;
extern u8 r7u_data_00571370;
extern u8 r7u_data_00571398;
extern u8 r7u_data_005713c8;
extern u8 r7u_data_005714c0;
extern u8 r7u_data_005714c8;
extern u8 r7u_data_00571558;
extern u8 r7u_data_00571628;
extern u8 r7u_data_00571630;
extern u8 r7u_data_00571638;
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
extern GT_PTR32(void) r7u_ptr_0049b784;
extern GT_PTR32(void) r7u_ptr_0049b78c;
extern GT_PTR32(void) r7u_ptr_004bab68;
extern GT_PTR32(void) r7u_ptr_004baba8;
extern GT_PTR32(void) r7u_ptr_004babc0;
extern GT_PTR32(void) r7u_ptr_004babf0;
extern GT_PTR32(void) r7u_ptr_004bac08;
extern GT_PTR32(void) r7u_ptr_004bac20;
extern GT_PTR32(void) r7u_ptr_004bac38;
extern GT_PTR32(void) r7u_ptr_004bac50;
extern GT_PTR32(void) r7u_ptr_004bad68;
extern GT_PTR32(void) r7u_ptr_004bad80;
extern GT_PTR32(void) r7u_ptr_004bad98;
extern GT_PTR32(void) r7u_ptr_004badb0;
extern GT_PTR32(void) r7u_ptr_004badc8;
extern GT_PTR32(void) r7u_ptr_004bade0;
extern GT_PTR32(void) r7u_ptr_004bb2d8;
extern GT_PTR32(void) r7u_ptr_004bb2f0;
extern GT_PTR32(void) r7u_ptr_004bb308;
extern GT_PTR32(void) r7u_ptr_004bb320;
extern GT_PTR32(void) r7u_ptr_004bb338;
extern GT_PTR32(void) r7u_ptr_004bb350;
extern GT_PTR32(void) r7u_ptr_004bb368;
extern GT_PTR32(void) r7u_ptr_004bb428;
extern GT_PTR32(void) r7u_ptr_004bb488;
extern GT_PTR32(void) r7u_ptr_004bb4a0;
extern GT_PTR32(void) r7u_ptr_004bb4d0;
extern GT_PTR32(void) r7u_ptr_004bb500;
extern GT_PTR32(void) r7u_ptr_004bb518;
extern GT_PTR32(void) r7u_ptr_004bb548;
extern GT_PTR32(void) r7u_ptr_004bb560;
extern GT_PTR32(void) r7u_ptr_004bb578;
extern GT_PTR32(void) r7u_ptr_004bb598;
extern GT_PTR32(void) r7u_ptr_004bb5b0;
extern GT_PTR32(void) r7u_ptr_004bb6a8;
extern GT_PTR32(void) r7u_ptr_004bb6e8;
extern GT_PTR32(void) r7u_ptr_004bb758;
extern GT_PTR32(void) r7u_ptr_004bb7a8;
extern GT_PTR32(void) r7u_ptr_004bb7c0;
extern GT_PTR32(void) r7u_ptr_004bb828;
extern GT_PTR32(void) r7u_ptr_004bb988;
extern GT_PTR32(void) r7u_ptr_004bb9c8;
extern GT_PTR32(void) r7u_ptr_004bb9e0;
extern GT_PTR32(void) r7u_ptr_004bba60;
extern GT_PTR32(void) r7u_ptr_004bba78;
extern GT_PTR32(void) r7u_ptr_004bbac0;
extern GT_PTR32(void) r7u_ptr_004bbad8;
extern GT_PTR32(void) r7u_ptr_004bbb70;
extern GT_PTR32(void) r7u_ptr_004bbde8;
extern GT_PTR32(void) r7u_ptr_004bbe40;
extern GT_PTR32(void) r7u_ptr_004bbeb0;
extern GT_PTR32(void) r7u_ptr_004bbef0;
extern GT_PTR32(void) r7u_ptr_004bbf70;
extern GT_PTR32(void) r7u_ptr_004bbf88;
extern GT_PTR32(void) r7u_ptr_004bc0c0;
extern GT_PTR32(void) r7u_ptr_004db7c4;
extern GT_PTR32(void) r7u_ptr_00571178;
extern GT_PTR32(void) r7u_ptr_00571198;
extern GT_PTR32(void) r7u_ptr_005711a8;
extern GT_PTR32(void) r7u_ptr_005711b8;
extern GT_PTR32(void) r7u_ptr_005711c8;
extern GT_PTR32(void) r7u_ptr_005711d8;
extern GT_PTR32(void) r7u_ptr_005711e8;
extern GT_PTR32(void) r7u_ptr_005711f8;
extern GT_PTR32(void) r7u_ptr_00571250;
extern GT_PTR32(void) r7u_ptr_00571254;
extern GT_PTR32(void) r7u_ptr_0057125c;
extern GT_PTR32(void) r7u_ptr_00571260;
extern GT_PTR32(void) r7u_ptr_00571268;
extern GT_PTR32(void) r7u_ptr_0057126c;
extern GT_PTR32(void) r7u_ptr_00571270;
extern GT_PTR32(void) r7u_ptr_00571274;
extern GT_PTR32(void) r7u_ptr_00571280;
extern GT_PTR32(void) r7u_ptr_00571284;
extern GT_PTR32(void) r7u_ptr_00571288;
extern GT_PTR32(void) r7u_ptr_005712ac;
extern GT_PTR32(void) r7u_ptr_005712b0;
extern GT_PTR32(void) r7u_ptr_005712bc;
extern GT_PTR32(void) r7u_ptr_005712c0;
extern GT_PTR32(void) r7u_ptr_005712c4;
extern GT_PTR32(void) r7u_ptr_005712e8;
extern GT_PTR32(void) r7u_ptr_00571300;
extern GT_PTR32(void) r7u_ptr_00571304;
extern GT_PTR32(void) r7u_ptr_00571308;
extern GT_PTR32(void) r7u_ptr_00571314;
extern GT_PTR32(void) r7u_ptr_00571318;
extern GT_PTR32(void) r7u_ptr_0057131c;
extern GT_PTR32(void) r7u_ptr_00571328;
extern GT_PTR32(void) r7u_ptr_0057132c;
extern GT_PTR32(void) r7u_ptr_00571330;
extern GT_PTR32(void) r7u_ptr_0057133c;
extern GT_PTR32(void) r7u_ptr_00571340;
extern GT_PTR32(void) r7u_ptr_00571344;
extern GT_PTR32(void) r7u_ptr_0057137c;
extern GT_PTR32(void) r7u_ptr_00571384;
extern GT_PTR32(void) r7u_ptr_00571388;
extern GT_PTR32(void) r7u_ptr_0057138c;
extern GT_PTR32(void) r7u_ptr_005713ac;
extern GT_PTR32(void) r7u_ptr_005713b4;
extern GT_PTR32(void) r7u_ptr_005713b8;
extern GT_PTR32(void) r7u_ptr_005713bc;
extern GT_PTR32(void) r7u_ptr_005713c0;
extern GT_PTR32(void) r7u_ptr_005713d0;
extern GT_PTR32(void) r7u_ptr_005713d8;
extern GT_PTR32(void) r7u_ptr_005713dc;
extern GT_PTR32(void) r7u_ptr_005713e0;
extern GT_PTR32(void) r7u_ptr_005717d4;
extern GT_PTR32(void) r7u_ptr_005718bc;
extern GT_PTR32(void) r7u_ptr_005718c8;
extern GT_PTR32(void) r7u_ptr_005718d4;
extern GT_PTR32(void) r7u_ptr_005718e0;
extern GT_PTR32(void) r7u_ptr_005718ec;
extern void r7u_callee2_00360654(void *);
extern void r7u_callee3_00360654(s32);
extern void r7u_callee_00066804(s32);
extern void r7u_callee_0006bca4(void *, u32, u32, float);
extern void r7u_callee_0006d72c(void *, u32, u32, float);
extern void r7u_callee_0006e150(u32, u32, u32);
extern void *r7u_callee_0006e940(void *, s32);
extern void r7u_callee_0006f3f4(u32, u32, u32, float);
extern void r7u_callee_0006fea0(s32);
extern void r7u_callee_000702c8(void *);
extern void r7u_callee_000772ec(s32);
extern void r7u_callee_000835cc(void *);
extern void r7u_callee_0008479c(void *);
extern void r7u_callee_0008fcc0(void *);
extern void r7u_callee_00090028(void *);
extern void r7u_callee_000938b4(void *);
extern void r7u_callee_000a1160(void *);
extern void r7u_callee_000a3548(void *);
extern void r7u_callee_000d035c(s32);
extern void r7u_callee_000d1cf0(void *);
extern void r7u_callee_00106fc0(void *);
extern void r7u_callee_0012dc38(void *);
extern u32 r7u_callee_002942d4(void *);
extern void r7u_callee_002be6b4(u32);
extern void r7u_callee_002f371c(void *, s32);
extern void r7u_callee_002f3b0c(void *, u32);
extern void r7u_callee_00314e40(void *);
extern void *r7u_callee_0031bd74(void *);
extern void r7u_callee_00331254(void *);
extern void r7u_callee_00360494(void *);
extern void r7u_callee_00360654(s32);
extern void r7u_callee_0039032c(void *, void *);
extern void *r7u_callee_00391e40(void);
extern void *r7u_callee_00391fb4(void);
extern void *r7u_callee_00392658(void);
extern void *r7u_callee_00392d3c(void);
extern void *r7u_callee_003941c8(void);

R7uObj_0038ad64_object *r7u_std_0038ad64(R7uObj_0038ad64_object *object);
R7uObj_0038ad74_object *r7u_std_0038ad74(R7uObj_0038ad74_object *object);
s32 r7u_std_003933d8(s32 value);
u32 *r7u_std_0038a7a4(void);
u32 *r7u_std_0038a808(void);
u32 *r7u_std_0038b4b0(void);
u32 *r7u_std_0038f4e0(void);
u32 *r7u_std_0038f63c(void);
u32 *r7u_std_00391b58(void);
u32 *r7u_std_00391c50(void);
u32 *r7u_std_00391d48(void);
u32 *r7u_std_00391e40(void);
u32 *r7u_std_00391fb4(void);
u32 *r7u_std_00392658(void);
u32 *r7u_std_00392c44(void);
u32 *r7u_std_00392d3c(void);
u32 *r7u_std_003930a4(void);
u32 *r7u_std_003940d0(void);
u32 *r7u_std_003941c8(void);
u32 *r7u_std_00396da8(void);
u32 *r7u_std_003975b0(void);
u32 *r7u_std_003977a4(void);
u32 *r7u_std_00397808(void);
u32 *r7u_std_0039786c(void);
u32 *r7u_std_003978d0(void);
u32 *r7u_std_00397934(void);
u32 *r7u_std_00397998(void);
u32 *r7u_std_003979fc(void);
u32 *r7u_std_00397a60(void);
u32 *r7u_std_00397ac4(void);
u32 *r7u_std_00397b28(void);
u32 *r7u_std_00397b8c(void);
u32 *r7u_std_00397bf0(void);
u32 *r7u_std_00397c54(void);
u32 *r7u_std_00397de0(void);
u32 *r7u_std_00397e58(void);
u32 *r7u_std_00397ed0(void);
u32 *r7u_std_00397f48(void);
u32 *r7u_std_00397fc0(void);
u32 r7u_std_00389394(void);
u32 r7u_std_00389fd8(void);
u32 r7u_std_00389fe0(void);
u32 r7u_std_0038a01c(void);
u32 r7u_std_0038a024(void);
u32 r7u_std_0038a02c(void);
u32 r7u_std_0038a05c(void);
u32 r7u_std_0038a4a8(u32 value);
u32 r7u_std_0038f9fc(void);
u32 r7u_std_0038fa1c(void);
u32 r7u_std_003919d0(u32 value);
u32 r7u_std_003919d8(void);
u32 r7u_std_003919f0(u32 value);
u32 r7u_std_003919f8(void);
u32 r7u_std_00391a00(u32 value);
u32 r7u_std_00391a08(void);
u32 r7u_std_00391a10(u32 value);
u32 r7u_std_00391a18(void);
u32 r7u_std_00391a20(u32 value);
u32 r7u_std_00391a28(void);
u32 r7u_std_00391a30(u32 value);
u32 r7u_std_00391a38(void);
u32 r7u_std_003924b4(u32 value);
u32 r7u_std_003924bc(void);
u32 r7u_std_00392758(u32 value);
u32 r7u_std_00392760(void);
u32 r7u_std_00392e3c(u32 value);
u32 r7u_std_00392e44(void);
u32 r7u_std_00393364(u32 value);
u32 r7u_std_0039336c(void);
u32 r7u_std_00393374(void);
u32 r7u_std_003933d0(void);
u32 r7u_std_00393478(R7uObj_00393478_value *value);
u32 r7u_std_00393498(R7uObj_00393498_value *value);
u32 r7u_std_003934a0(void);
u32 r7u_std_003934a8(void);
u32 r7u_std_003934c4(void);
u32 r7u_std_003934cc(R7uObj_003934cc_value *value);
u32 r7u_std_003934dc(void);
u32 r7u_std_003934e4(void);
u32 r7u_std_003934ec(R7uObj_003934ec_value *value);
u32 r7u_std_00393508(void);
u32 r7u_std_003954d4(R7uObj_003954d4_value *value);
u32 r7u_std_0039551c(void);
u32 r7u_std_00395524(void);
u32 r7u_std_0039552c(void);
u32 r7u_std_00395534(R7uObj_00395534_value *value);
u32 r7u_std_00396e64(void);
u32 r7u_std_00396e6c(void);
u32 r7u_std_00396e7c(void);
u32 r7u_std_00396e84(void);
u32 r7u_std_00396e94(void);
u32 r7u_std_00396e9c(void);
u32 r7u_std_00396eac(void);
u32 r7u_std_00396eb4(void);
u32 r7u_std_00396ec4(void);
u32 r7u_std_00396ecc(void);
u32 r7u_std_00396edc(void);
u32 r7u_std_00396ee4(void);
u32 r7u_std_00396ef4(void);
u32 r7u_std_00396efc(void);
u32 r7u_std_00396f0c(void);
u32 r7u_std_00396f14(void);
u32 r7u_std_00396f24(void);
u32 r7u_std_00396f2c(void);
u32 r7u_std_00396f3c(R7uObj_00396f3c_value *value);
u32 r7u_std_00396f44(R7uObj_00396f44_value *value);
u32 r7u_std_00396f54(R7uObj_00396f54_value *value);
u32 r7u_std_00396f5c(R7uObj_00396f5c_value *value);
u32 r7u_std_00396f6c(R7uObj_00396f6c_value *value);
u32 r7u_std_00396f74(R7uObj_00396f74_value *value);
u32 r7u_std_00396f84(R7uObj_00396f84_value *value);
u32 r7u_std_00396f8c(R7uObj_00396f8c_value *value);
u32 r7u_std_00396f9c(R7uObj_00396f9c_value *value);
u32 r7u_std_00396fa4(R7uObj_00396fa4_value *value);
u32 r7u_std_00396fb4(R7uObj_00396fb4_value *value);
u32 r7u_std_00396fbc(R7uObj_00396fbc_value *value);
u32 r7u_std_00396fcc(R7uObj_00396fcc_value *value);
u32 r7u_std_00396fd4(R7uObj_00396fd4_value *value);
u32 r7u_std_00396fe4(void);
u32 r7u_std_00396fec(void);
u32 r7u_std_00396ffc(void);
u32 r7u_std_00397004(void);
u32 r7u_std_00397014(void);
u32 r7u_std_0039701c(void);
u32 r7u_std_003970b4(void);
u32 r7u_std_003970bc(void);
u32 r7u_std_003970cc(void);
u32 r7u_std_003970d4(void);
u32 r7u_std_003970e4(void);
u32 r7u_std_003970ec(void);
u32 r7u_std_003970fc(void);
u32 r7u_std_00397104(void);
u32 r7u_std_00397114(void);
u32 r7u_std_0039711c(void);
u32 r7u_std_0039712c(void);
u32 r7u_std_00397134(void);
u32 r7u_std_00397144(void);
u32 r7u_std_0039714c(void);
u32 r7u_std_0039715c(void);
u32 r7u_std_00397164(void);
u32 r7u_std_00397174(void);
u32 r7u_std_0039717c(void);
u32 r7u_std_0039718c(void);
u32 r7u_std_00397194(void);
u32 r7u_std_003971a4(void);
u32 r7u_std_003971ac(void);
u32 r7u_std_003971bc(void);
u32 r7u_std_003971c4(void);
u32 r7u_std_003971d4(R7uObj_003971d4_value *value);
u32 r7u_std_003971dc(R7uObj_003971dc_value *value);
u32 r7u_std_003973bc(R7uObj_003973bc_value *value);
u32 r7u_std_003973c4(R7uObj_003973c4_value *value);
u32 r7u_std_00397544(R7uObj_00397544_value *value);
u32 r7u_std_0039754c(R7uObj_0039754c_value *value);
u8 *r7u_std_00389388(void);
u8 *r7u_std_00389fcc(void);
u8 *r7u_std_0038a010(void);
u8 *r7u_std_0038a050(void);
u32 r7u_std_00393480(R7uObj_00393480_value *value);
u32 r7u_std_003934d4(R7uObj_003934d4_value *value);
u32 r7u_std_003954dc(R7uObj_003954dc_value *value);
GT_PTR32(void) *r7u_std_003893f8(void);
GT_PTR32(void) *r7u_std_00389b44(void);
GT_PTR32(void) *r7u_std_00389c40(void);
GT_PTR32(void) *r7u_std_00389d3c(void);
GT_PTR32(void) *r7u_std_00389e38(void);
GT_PTR32(void) *r7u_std_00389f34(void);
GT_PTR32(void) *r7u_std_0038a1a4(void);
GT_PTR32(void) *r7u_std_0038a2a0(void);
GT_PTR32(void) *r7u_std_0038a8a8(void);
GT_PTR32(void) *r7u_std_0038a920(void);
GT_PTR32(void) *r7u_std_00391514(void);
GT_PTR32(void) *r7u_std_00391594(void);
GT_PTR32(void) *r7u_std_0039162c(void);
GT_PTR32(void) *r7u_std_003927f4(void);
GT_PTR32(void) *r7u_std_00392ef0(void);
GT_PTR32(void) *r7u_std_003936c4(void);
void *r7u_std_00389fe8(void);
void *r7u_std_00392910(void *value, void *value2, void *value3);
void r7u_std_00389368(R7uObj_00389368_object *object);
void r7u_std_00389378(R7uObj_00389378_object *object);
void r7u_std_003893b4(u32 value, void *value2);
void r7u_std_00389558(R7uObj_00389558_object *object);
void r7u_std_00389568(R7uObj_00389568_object *object);
u32 r7u_std_00389578(R7uObj_00389578_object *object);
void r7u_std_003899cc(R7uObj_003899cc_object *object);
void r7u_std_003899dc(R7uObj_003899dc_object *object);
void r7u_std_00389ac0(R7uObj_00389ac0_object *object);
void r7u_std_00389ad0(R7uObj_00389ad0_object *object);
void r7u_std_00389ae0(R7uObj_00389ae0_object *object);
void r7u_std_00389af0(R7uObj_00389af0_object *object);
void r7u_std_00389b00(u32 value, s32 value2);
void r7u_std_00389bbc(R7uObj_00389bbc_object *object);
void r7u_std_00389bcc(R7uObj_00389bcc_object *object);
void r7u_std_00389bdc(R7uObj_00389bdc_object *object);
void r7u_std_00389bec(R7uObj_00389bec_object *object);
void r7u_std_00389bfc(u32 value, void *value2);
void r7u_std_00389cb8(R7uObj_00389cb8_object *object);
void r7u_std_00389cc8(R7uObj_00389cc8_object *object);
void r7u_std_00389cd8(R7uObj_00389cd8_object *object);
void r7u_std_00389ce8(R7uObj_00389ce8_object *object);
void r7u_std_00389cf8(u32 value, void *value2);
void r7u_std_00389db4(R7uObj_00389db4_object *object);
void r7u_std_00389dc4(R7uObj_00389dc4_object *object);
void r7u_std_00389dd4(R7uObj_00389dd4_object *object);
void r7u_std_00389de4(R7uObj_00389de4_object *object);
void r7u_std_00389df4(u32 value, void *value2);
void r7u_std_00389eb0(R7uObj_00389eb0_object *object);
void r7u_std_00389ec0(R7uObj_00389ec0_object *object);
void r7u_std_00389ed0(R7uObj_00389ed0_object *object);
void r7u_std_00389ee0(R7uObj_00389ee0_object *object);
void r7u_std_00389ef0(u32 value, void *value2);
void r7u_std_00389fac(R7uObj_00389fac_object *object);
void r7u_std_00389fbc(R7uObj_00389fbc_object *object);
u32 r7u_std_00389ff4(R7uObj_00389ff4_value *value);
u32 r7u_std_0038a034(R7uObj_0038a034_value *value);
u32 r7u_std_0038a064(R7uObj_0038a064_value *value);
void r7u_std_0038a140(R7uObj_0038a140_object *object);
void r7u_std_0038a150(R7uObj_0038a150_object *object);
void r7u_std_0038a160(u32 value, void *value2);
void r7u_std_0038a21c(R7uObj_0038a21c_object *object);
void r7u_std_0038a22c(R7uObj_0038a22c_object *object);
void r7u_std_0038a23c(R7uObj_0038a23c_object *object);
void r7u_std_0038a24c(R7uObj_0038a24c_object *object);
void r7u_std_0038a25c(u32 value, void *value2);
void r7u_std_0038a318(R7uObj_0038a318_object *object);
void r7u_std_0038a328(R7uObj_0038a328_object *object);
void r7u_std_0038a338(R7uObj_0038a338_object *object);
void r7u_std_0038a348(R7uObj_0038a348_object *object);
void r7u_std_0038a358(void);
void r7u_std_0038a3a8(R7uObj_0038a3a8_object *object);
void r7u_std_0038a3b8(R7uObj_0038a3b8_object *object);
void r7u_std_0038a3c8(R7uObj_0038a3c8_object *object);
void r7u_std_0038a3d8(R7uObj_0038a3d8_object *object);
void r7u_std_0038a3e8(R7uObj_0038a3e8_object *object);
void r7u_std_0038a3f8(R7uObj_0038a3f8_object *object);
void r7u_std_0038a408(R7uObj_0038a408_object *object);
void r7u_std_0038a418(R7uObj_0038a418_object *object);
void r7u_std_0038a428(R7uObj_0038a428_object *object);
void r7u_std_0038a438(R7uObj_0038a438_object *object);
void r7u_std_0038a448(R7uObj_0038a448_object *object);
void r7u_std_0038a458(R7uObj_0038a458_object *object);
void r7u_std_0038a468(R7uObj_0038a468_object *object);
void r7u_std_0038a478(R7uObj_0038a478_object *object);
void r7u_std_0038a488(R7uObj_0038a488_object *object);
void r7u_std_0038a498(R7uObj_0038a498_object *object);
void r7u_std_0038a4b0(R7uObj_0038a4b0_object *object);
void r7u_std_0038a4c0(R7uObj_0038a4c0_object *object);
void r7u_std_0038a594(void *value, void *value2);
void r7u_std_0038a5d8(void *value, void *value2);
void r7u_std_0038a61c(R7uObj_0038a61c_object *object);
void r7u_std_0038a62c(R7uObj_0038a62c_object *object);
void r7u_std_0038a63c(R7uObj_0038a63c_object *object);
void r7u_std_0038a64c(R7uObj_0038a64c_object *object);
void r7u_std_0038a67c(u32 value, void *value2);
void r7u_std_0038aba4(R7uObj_0038aba4_object *object);
void r7u_std_0038abb4(R7uObj_0038abb4_object *object);
void r7u_std_0038abc4(R7uObj_0038abc4_object *object);
void r7u_std_0038abd4(R7uObj_0038abd4_object *object);
void r7u_std_0038abe4(R7uObj_0038abe4_object *object);
void r7u_std_0038abf4(R7uObj_0038abf4_object *object);
void r7u_std_0038ac04(R7uObj_0038ac04_object *object);
void r7u_std_0038ac14(R7uObj_0038ac14_object *object);
void r7u_std_0038ac24(R7uObj_0038ac24_object *object);
void r7u_std_0038ac34(R7uObj_0038ac34_object *object);
void r7u_std_0038ac44(R7uObj_0038ac44_object *object);
void r7u_std_0038ac54(R7uObj_0038ac54_object *object);
void r7u_std_0038ac64(R7uObj_0038ac64_object *object);
void r7u_std_0038ac74(R7uObj_0038ac74_object *object);
void r7u_std_0038ae9c(R7uObj_0038ae9c_object *object);
void r7u_std_0038aeac(R7uObj_0038aeac_object *object);
void r7u_std_0038f888(R7uObj_0038f888_object *object);
void r7u_std_0038f898(R7uObj_0038f898_object *object);
void r7u_std_0038f8a8(R7uObj_0038f8a8_object *object);
void r7u_std_0038f8b8(void);
void r7u_std_0038f8c0(void);
void r7u_std_0038f8c8(void);
void r7u_std_0038f8d0(void);
void r7u_std_0038f8d8(void);
void r7u_std_0038f8e0(R7uObj_0038f8e0_object *object);
void r7u_std_0038f8f0(R7uObj_0038f8f0_object *object);
void r7u_std_0038f978(R7uObj_0038f978_object *object);
void r7u_std_0038f988(R7uObj_0038f988_object *object);
void r7u_std_0038f998(R7uObj_0038f998_object *object);
void r7u_std_0038f9a8(u32 value, s32 value2);
void r7u_std_0038f9ec(void);
void r7u_std_0038f9f4(void);
void r7u_std_0038fa04(void);
void r7u_std_0038fa0c(void);
void r7u_std_0038fa14(void);
void *r7u_std_0038fa2c(R7uObj_0038fa2c_object *object);
void *r7u_std_0038fcd8(R7uObj_0038fcd8_object *object, s32 value2, u32 value3);
void r7u_std_0038fd3c(u32 value, R7uObj_0038fd3c_value2 *value2);
void r7u_std_00391520(R7uObj_00391520_object *object);
void r7u_std_00391530(R7uObj_00391530_object *object);
void r7u_std_00391540(u32 value, void *value2);
void r7u_std_0039160c(R7uObj_0039160c_object *object);
void r7u_std_0039161c(R7uObj_0039161c_object *object);
void r7u_std_00391640(R7uObj_00391640_object *object);
void r7u_std_00391650(R7uObj_00391650_object *object);
void *r7u_std_00391784(R7uObj_00391784_object *object, u32 value2, u32 value3, u32 value4);
void r7u_std_003917b8(R7uObj_003917b8_object *object);
void r7u_std_003917c8(R7uObj_003917c8_object *object);
void r7u_std_003919e0(void);
void r7u_std_003919e8(void);
void r7u_std_00391a40(R7uObj_00391a40_object *object);
void r7u_std_00391a50(R7uObj_00391a50_object *object);
void *r7u_std_00391eb4(void);
void *r7u_std_003920ac(void);
void r7u_std_003924cc(R7uObj_003924cc_object *object);
void r7u_std_003924dc(R7uObj_003924dc_object *object);
void r7u_std_00392564(R7uObj_00392564_object *object);
void r7u_std_00392574(R7uObj_00392574_object *object);
void *r7u_std_00392750(void);
void r7u_std_0039277c(R7uObj_0039277c_object *object);
void r7u_std_0039278c(R7uObj_0039278c_object *object);
void r7u_std_0039286c(R7uObj_0039286c_object *object);
void r7u_std_0039287c(R7uObj_0039287c_object *object);
void *r7u_std_00392e34(void);
void r7u_std_00392e4c(s32 value, u32 value2, u32 value3);
void r7u_std_00392e64(R7uObj_00392e64_object *object);
void r7u_std_00392e74(R7uObj_00392e74_object *object);
void *r7u_std_00392e84(u32 value, s32 value2);
void *r7u_std_00392f68(void *value, s32 value2);
void r7u_std_00392f70(R7uObj_00392f70_object *object);
void r7u_std_00392f80(R7uObj_00392f80_object *object);
void r7u_std_003931ec(s32 value, u32 value2, u32 value3, float fvalue4);
void r7u_std_00393344(R7uObj_00393344_object *object);
void r7u_std_00393354(R7uObj_00393354_object *object);
void r7u_std_00393458(R7uObj_00393458_object *object);
void r7u_std_00393468(R7uObj_00393468_object *object);
void r7u_std_003935b8(R7uObj_003935b8_value *value);
void r7u_std_00393800(R7uObj_00393800_object *object);
void r7u_std_00393810(R7uObj_00393810_object *object);
void r7u_std_003938ac(u32 value, s32 value2);
void *r7u_std_003942c0(void);
void r7u_std_00394f98(R7uObj_00394f98_object *object);
void r7u_std_00394fa8(R7uObj_00394fa8_object *object);
void r7u_std_00395208(R7uObj_00395208_object *object);
void r7u_std_00395218(R7uObj_00395218_object *object);
void r7u_std_00395228(R7uObj_00395228_object *object);
void r7u_std_00395238(R7uObj_00395238_object *object);
void r7u_std_00395248(R7uObj_00395248_object *object);
void r7u_std_00395258(R7uObj_00395258_object *object);
void r7u_std_003954b4(R7uObj_003954b4_object *object);
void r7u_std_003954c4(R7uObj_003954c4_object *object);
void r7u_std_00396238(R7uObj_00396238_object *object);
void r7u_std_00396248(R7uObj_00396248_object *object);
void r7u_std_003964a4(R7uObj_003964a4_object *object);
void r7u_std_003964b4(R7uObj_003964b4_object *object);
void r7u_std_00396880(R7uObj_00396880_object *object);
void r7u_std_00396890(R7uObj_00396890_object *object);
void r7u_std_003968a0(R7uObj_003968a0_object *object);
void r7u_std_003968b0(R7uObj_003968b0_object *object);
void r7u_std_00396938(R7uObj_00396938_object *object);
void r7u_std_00396948(R7uObj_00396948_object *object);
void r7u_std_00396b6c(u32 value, s32 value2);
void r7u_std_00396bb0(R7uObj_00396bb0_object *object);
void r7u_std_00396bc0(R7uObj_00396bc0_object *object);
void r7u_std_00396bd0(R7uObj_00396bd0_object *object);
void r7u_std_00396be0(R7uObj_00396be0_object *object);
void r7u_std_00396c68(u32 value, s32 value2);
void r7u_std_00396d28(R7uObj_00396d28_object *object);
void r7u_std_00396d38(R7uObj_00396d38_object *object);
void r7u_std_00396d48(R7uObj_00396d48_object *object);
void r7u_std_00396d58(R7uObj_00396d58_object *object);
void r7u_std_00396d68(R7uObj_00396d68_object *object);
void r7u_std_00396d78(R7uObj_00396d78_object *object);
void r7u_std_00396d88(R7uObj_00396d88_object *object);
void r7u_std_00396d98(R7uObj_00396d98_object *object);
void r7u_std_00396e74(void);
void r7u_std_00396e8c(void);
void r7u_std_00396ea4(void);
void r7u_std_00396ebc(void);
void r7u_std_00396ed4(void);
void r7u_std_00396eec(void);
void r7u_std_00396f04(void);
void r7u_std_00396f1c(void);
void r7u_std_00396f34(void);
void r7u_std_00396f4c(void);
void r7u_std_00396f64(void);
void r7u_std_00396f7c(void);
void r7u_std_00396f94(void);
void r7u_std_00396fac(void);
void r7u_std_00396fc4(void);
void r7u_std_00396fdc(void);
void r7u_std_00396ff4(void);
void r7u_std_0039700c(void);
void r7u_std_00397024(void);
void r7u_std_0039702c(u32 value, R7uObj_0039702c_value2 *value2);
void r7u_std_0039703c(u32 value, R7uObj_0039703c_value2 *value2);
void r7u_std_003970c4(void);
void r7u_std_003970dc(void);
void r7u_std_003970f4(void);
void r7u_std_0039710c(void);
void r7u_std_00397124(void);
void r7u_std_0039713c(void);
void r7u_std_00397154(void);
void r7u_std_0039716c(void);
void r7u_std_00397184(void);
void r7u_std_0039719c(void);
void r7u_std_003971b4(void);
void r7u_std_003971cc(void);
void r7u_std_003971e4(void);
void r7u_std_003971ec(u32 value, R7uObj_003971ec_value2 *value2);
void r7u_std_003971fc(u32 value, R7uObj_003971fc_value2 *value2);
void r7u_std_00397224(u32 value, R7uObj_00397224_object2 *object2, R7uObj_00397224_object3 *object3);
void r7u_std_00397260(u32 value, R7uObj_00397260_value2 *value2);
void r7u_std_00397270(u32 value, R7uObj_00397270_value2 *value2);
void r7u_std_003972e8(u32 value, R7uObj_003972e8_value2 *value2);
void r7u_std_003972f8(u32 value, R7uObj_003972f8_value2 *value2);
void r7u_std_00397320(u32 value, R7uObj_00397320_object2 *object2, R7uObj_00397320_object3 *object3);
void r7u_std_00397344(u32 value, R7uObj_00397344_value2 *value2);
void r7u_std_00397354(u32 value, R7uObj_00397354_value2 *value2);
void r7u_std_003973cc(void);
void r7u_std_003973d4(u32 value, R7uObj_003973d4_value2 *value2);
void r7u_std_003973e4(u32 value, R7uObj_003973e4_value2 *value2);
void r7u_std_0039740c(u32 value, R7uObj_0039740c_object2 *object2, R7uObj_0039740c_object3 *object3);
void r7u_std_00397448(u32 value, R7uObj_00397448_value2 *value2);
void r7u_std_00397458(u32 value, R7uObj_00397458_value2 *value2);
void r7u_std_00397480(u32 value, R7uObj_00397480_object2 *object2, R7uObj_00397480_object3 *object3);
void r7u_std_003974bc(u32 value, R7uObj_003974bc_value2 *value2);
void r7u_std_003974cc(u32 value, R7uObj_003974cc_value2 *value2);
void r7u_std_003974f4(u32 value, R7uObj_003974f4_object2 *object2, R7uObj_003974f4_object3 *object3);
void r7u_std_00397500(u32 value, R7uObj_00397500_value2 *value2);
void r7u_std_00397510(u32 value, R7uObj_00397510_value2 *value2);
void r7u_std_00397538(u32 value, R7uObj_00397538_object2 *object2, R7uObj_00397538_object3 *object3);
void r7u_std_00397554(void);
void r7u_std_0039755c(u32 value, R7uObj_0039755c_value2 *value2);
void r7u_std_0039756c(u32 value, R7uObj_0039756c_value2 *value2);
void r7u_std_00397594(u32 value, R7uObj_00397594_object2 *object2, R7uObj_00397594_object3 *object3);
void r7u_std_00397614(u32 value, R7uObj_00397614_value2 *value2);
void r7u_std_00397624(u32 value, R7uObj_00397624_value2 *value2);
void r7u_std_0039764c(u32 value, R7uObj_0039764c_object2 *object2, R7uObj_0039764c_object3 *object3);
void r7u_std_00397658(u32 value, R7uObj_00397658_value2 *value2);
void r7u_std_00397668(u32 value, R7uObj_00397668_value2 *value2);
void r7u_std_00397690(u32 value, R7uObj_00397690_object2 *object2, R7uObj_00397690_object3 *object3);
void r7u_std_0039769c(u32 value, R7uObj_0039769c_value2 *value2);
void r7u_std_003976ac(u32 value, R7uObj_003976ac_value2 *value2);
void r7u_std_003976d4(u32 value, R7uObj_003976d4_object2 *object2, R7uObj_003976d4_object3 *object3);
void *r7u_std_00397d70(R7uObj_00397d70_object *object, u32 value2);

typedef void * (*R7uFn_vp_vp_vp)(void *, void *);
typedef void (*R7uFn_void_vp_vp)(void *, void *, void *, float);
typedef void (*R7uFn_void_vp)(void *, void *, void *, void *, void *, void *, float, float, float, float);
typedef void (*R7uFn_void_void)(void *, void *, void *, void *, u32, float, float, void *, float, float);
typedef void * (*R7uFn_vp_void)(void *, void *, void *, void *, void *, void *, float, float);
typedef void * (*R7uFn_vp_vp)(void *);

typedef struct R7uObj_00389470_ptr {
    GT_PTR32(void) f_0;
    u8 pad_4[16];
    u32 f_14;
} R7uObj_00389470_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00389470_ptr, f_0) == 0x0, "R7uObj_00389470_ptr.f_0");
_Static_assert(offsetof(R7uObj_00389470_ptr, f_14) == 0x14, "R7uObj_00389470_ptr.f_14");
#endif

typedef struct R7uObj_00389750_object {
    s32 f_0;
} R7uObj_00389750_object;

_Static_assert(offsetof(R7uObj_00389750_object, f_0) == 0x0, "R7uObj_00389750_object.f_0");

typedef struct R7uObj_00389a64_object2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_00389a64_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00389a64_object2, f_0) == 0x0, "R7uObj_00389a64_object2.f_0");
_Static_assert(offsetof(R7uObj_00389a64_object2, f_4) == 0x4, "R7uObj_00389a64_object2.f_4");
#endif

typedef struct R7uObj_00389a64_ptr {
    GT_PTR32(void) f_0;
} R7uObj_00389a64_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00389a64_ptr, f_0) == 0x0, "R7uObj_00389a64_ptr.f_0");
#endif

typedef struct R7uObj_0038a080_object {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
} R7uObj_0038a080_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038a080_object, f_0) == 0x0, "R7uObj_0038a080_object.f_0");
_Static_assert(offsetof(R7uObj_0038a080_object, f_38) == 0x38, "R7uObj_0038a080_object.f_38");
#endif

typedef struct R7uObj_0038a080_ptr {
    GT_PTR32(void) f_0;
} R7uObj_0038a080_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038a080_ptr, f_0) == 0x0, "R7uObj_0038a080_ptr.f_0");
#endif

typedef struct R7uObj_0038a0d8_object {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
} R7uObj_0038a0d8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038a0d8_object, f_0) == 0x0, "R7uObj_0038a0d8_object.f_0");
_Static_assert(offsetof(R7uObj_0038a0d8_object, f_38) == 0x38, "R7uObj_0038a0d8_object.f_38");
#endif

typedef struct R7uObj_0038a0d8_ptr {
    GT_PTR32(void) f_0;
} R7uObj_0038a0d8_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038a0d8_ptr, f_0) == 0x0, "R7uObj_0038a0d8_ptr.f_0");
#endif

typedef struct R7uObj_0038a360_object {
    GT_PTR32(void) f_0;
} R7uObj_0038a360_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038a360_object, f_0) == 0x0, "R7uObj_0038a360_object.f_0");
#endif

typedef struct R7uObj_0038a65c_object2 {
    GT_PTR32(void) f_0;
} R7uObj_0038a65c_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038a65c_object2, f_0) == 0x0, "R7uObj_0038a65c_object2.f_0");
#endif

typedef struct R7uObj_0038a6c0_object {
    GT_PTR32(void) f_0;
} R7uObj_0038a6c0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038a6c0_object, f_0) == 0x0, "R7uObj_0038a6c0_object.f_0");
#endif

typedef struct R7uObj_0038a6c0_value2 {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_0038a6c0_value2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038a6c0_value2, f_4) == 0x4, "R7uObj_0038a6c0_value2.f_4");
_Static_assert(offsetof(R7uObj_0038a6c0_value2, f_8) == 0x8, "R7uObj_0038a6c0_value2.f_8");
#endif

typedef struct R7uObj_0038a6c0_ptr {
    GT_PTR32(void) f_0;
} R7uObj_0038a6c0_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038a6c0_ptr, f_0) == 0x0, "R7uObj_0038a6c0_ptr.f_0");
#endif

typedef struct R7uObj_0038a6c0_ptr2 {
    s32 f_0;
} R7uObj_0038a6c0_ptr2;

_Static_assert(offsetof(R7uObj_0038a6c0_ptr2, f_0) == 0x0, "R7uObj_0038a6c0_ptr2.f_0");

typedef struct R7uObj_0038ab80_value {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
} R7uObj_0038ab80_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038ab80_value, f_c) == 0xc, "R7uObj_0038ab80_value.f_c");
#endif

typedef struct R7uObj_0038ab80_ptr {
    GT_PTR32(void) f_0;
} R7uObj_0038ab80_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038ab80_ptr, f_0) == 0x0, "R7uObj_0038ab80_ptr.f_0");
#endif

typedef struct R7uObj_0038acac_value {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
    u8 pad_8[4];
    GT_PTR32(void) f_c;
} R7uObj_0038acac_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038acac_value, f_4) == 0x4, "R7uObj_0038acac_value.f_4");
_Static_assert(offsetof(R7uObj_0038acac_value, f_c) == 0xc, "R7uObj_0038acac_value.f_c");
#endif

typedef struct R7uObj_0038acac_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_0038acac_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038acac_ptr, f_0) == 0x0, "R7uObj_0038acac_ptr.f_0");
_Static_assert(offsetof(R7uObj_0038acac_ptr, f_4) == 0x4, "R7uObj_0038acac_ptr.f_4");
_Static_assert(offsetof(R7uObj_0038acac_ptr, f_8) == 0x8, "R7uObj_0038acac_ptr.f_8");
#endif

typedef struct R7uObj_0038ad98_value {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
    u8 pad_8[4];
    GT_PTR32(void) f_c;
} R7uObj_0038ad98_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038ad98_value, f_4) == 0x4, "R7uObj_0038ad98_value.f_4");
_Static_assert(offsetof(R7uObj_0038ad98_value, f_c) == 0xc, "R7uObj_0038ad98_value.f_c");
#endif

typedef struct R7uObj_0038ad98_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_0038ad98_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038ad98_ptr, f_0) == 0x0, "R7uObj_0038ad98_ptr.f_0");
_Static_assert(offsetof(R7uObj_0038ad98_ptr, f_4) == 0x4, "R7uObj_0038ad98_ptr.f_4");
_Static_assert(offsetof(R7uObj_0038ad98_ptr, f_8) == 0x8, "R7uObj_0038ad98_ptr.f_8");
#endif

typedef struct R7uObj_0038b080_object {
    GT_PTR32(void) f_0;
} R7uObj_0038b080_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038b080_object, f_0) == 0x0, "R7uObj_0038b080_object.f_0");
#endif

typedef struct R7uObj_0038b2b4_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_0038b2b4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038b2b4_object, f_0) == 0x0, "R7uObj_0038b2b4_object.f_0");
_Static_assert(offsetof(R7uObj_0038b2b4_object, f_4) == 0x4, "R7uObj_0038b2b4_object.f_4");
#endif

typedef struct R7uObj_0038b2b4_ptr3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    s32 f_8;
    GT_PTR32(void) f_c;
} R7uObj_0038b2b4_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038b2b4_ptr3, f_0) == 0x0, "R7uObj_0038b2b4_ptr3.f_0");
_Static_assert(offsetof(R7uObj_0038b2b4_ptr3, f_4) == 0x4, "R7uObj_0038b2b4_ptr3.f_4");
_Static_assert(offsetof(R7uObj_0038b2b4_ptr3, f_8) == 0x8, "R7uObj_0038b2b4_ptr3.f_8");
_Static_assert(offsetof(R7uObj_0038b2b4_ptr3, f_c) == 0xc, "R7uObj_0038b2b4_ptr3.f_c");
#endif

typedef struct R7uObj_0038b2b4_ptr2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_0038b2b4_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038b2b4_ptr2, f_0) == 0x0, "R7uObj_0038b2b4_ptr2.f_0");
_Static_assert(offsetof(R7uObj_0038b2b4_ptr2, f_4) == 0x4, "R7uObj_0038b2b4_ptr2.f_4");
#endif

typedef struct R7uObj_0038b2b4_ptr {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
} R7uObj_0038b2b4_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038b2b4_ptr, f_0) == 0x0, "R7uObj_0038b2b4_ptr.f_0");
_Static_assert(offsetof(R7uObj_0038b2b4_ptr, f_8) == 0x8, "R7uObj_0038b2b4_ptr.f_8");
#endif

typedef struct R7uObj_0038b680_value {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
    u8 pad_8[4];
    GT_PTR32(void) f_c;
    u8 pad_10[12];
    GT_PTR32(void) f_1c;
} R7uObj_0038b680_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038b680_value, f_4) == 0x4, "R7uObj_0038b680_value.f_4");
_Static_assert(offsetof(R7uObj_0038b680_value, f_c) == 0xc, "R7uObj_0038b680_value.f_c");
_Static_assert(offsetof(R7uObj_0038b680_value, f_1c) == 0x1c, "R7uObj_0038b680_value.f_1c");
#endif

typedef struct R7uObj_0038b680_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_0038b680_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038b680_ptr, f_0) == 0x0, "R7uObj_0038b680_ptr.f_0");
_Static_assert(offsetof(R7uObj_0038b680_ptr, f_4) == 0x4, "R7uObj_0038b680_ptr.f_4");
_Static_assert(offsetof(R7uObj_0038b680_ptr, f_8) == 0x8, "R7uObj_0038b680_ptr.f_8");
#endif

typedef struct R7uObj_0038be44_value {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
    u8 pad_8[4];
    GT_PTR32(void) f_c;
    u8 pad_10[12];
    GT_PTR32(void) f_1c;
} R7uObj_0038be44_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038be44_value, f_4) == 0x4, "R7uObj_0038be44_value.f_4");
_Static_assert(offsetof(R7uObj_0038be44_value, f_c) == 0xc, "R7uObj_0038be44_value.f_c");
_Static_assert(offsetof(R7uObj_0038be44_value, f_1c) == 0x1c, "R7uObj_0038be44_value.f_1c");
#endif

typedef struct R7uObj_0038be44_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_0038be44_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038be44_ptr, f_0) == 0x0, "R7uObj_0038be44_ptr.f_0");
_Static_assert(offsetof(R7uObj_0038be44_ptr, f_4) == 0x4, "R7uObj_0038be44_ptr.f_4");
_Static_assert(offsetof(R7uObj_0038be44_ptr, f_8) == 0x8, "R7uObj_0038be44_ptr.f_8");
#endif

typedef struct R7uObj_0038bf64_object {
    s32 f_0;
    s32 f_4;
} R7uObj_0038bf64_object;

_Static_assert(offsetof(R7uObj_0038bf64_object, f_0) == 0x0, "R7uObj_0038bf64_object.f_0");
_Static_assert(offsetof(R7uObj_0038bf64_object, f_4) == 0x4, "R7uObj_0038bf64_object.f_4");

typedef struct R7uObj_0038c5cc_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_0038c5cc_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038c5cc_ptr, f_0) == 0x0, "R7uObj_0038c5cc_ptr.f_0");
_Static_assert(offsetof(R7uObj_0038c5cc_ptr, f_4) == 0x4, "R7uObj_0038c5cc_ptr.f_4");
_Static_assert(offsetof(R7uObj_0038c5cc_ptr, f_8) == 0x8, "R7uObj_0038c5cc_ptr.f_8");
#endif

typedef struct R7uObj_0038c7f8_object {
    GT_PTR32(void) f_0;
    u8 pad_4[96];
    GT_PTR32(void) f_64;
    u32 f_68;
    u32 f_6c;
    u32 f_70;
    u32 f_74;
    u32 f_78;
    GT_PTR32(void) f_7c;
    GT_PTR32(void) f_80;
    GT_PTR32(void) f_84;
    GT_PTR32(void) f_88;
    u32 f_8c;
    GT_PTR32(void) f_90;
    GT_PTR32(void) f_94;
    GT_PTR32(void) f_98;
    GT_PTR32(void) f_9c;
    u8 pad_a0[1280];
    GT_PTR32(void) f_5a0;
    GT_PTR32(void) f_5a4;
    GT_PTR32(void) f_5a8;
    GT_PTR32(void) f_5ac;
    GT_PTR32(void) f_5b0;
    u8 pad_5b4[4];
    GT_PTR32(void) f_5b8;
    u8 pad_5bc[52];
    GT_PTR32(void) f_5f0;
    GT_PTR32(void) f_5f4;
    GT_PTR32(void) f_5f8;
    GT_PTR32(void) f_5fc;
    u8 pad_600[14456];
    GT_PTR32(void) f_3e78;
    u8 pad_3e7c[212];
    GT_PTR32(void) f_3f50;
    GT_PTR32(void) f_3f54;
    u8 pad_3f58[64];
    GT_PTR32(void) f_3f98;
    GT_PTR32(void) f_3f9c;
    GT_PTR32(void) f_3fa0;
    GT_PTR32(void) f_3fa4;
    GT_PTR32(void) f_3fa8;
    u32 f_3fac;
    u32 f_3fb0;
    GT_PTR32(void) f_3fb4;
    GT_PTR32(void) f_3fb8;
    u32 f_3fbc;
    u32 f_3fc0;
    u32 f_3fc4;
    u32 f_3fc8;
    GT_PTR32(void) f_3fcc;
    GT_PTR32(void) f_3fd0;
    u8 pad_3fd4[4];
    GT_PTR32(void) f_3fd8;
    u8 pad_3fdc[48];
    GT_PTR32(void) f_400c;
    GT_PTR32(void) f_4010;
    u8 pad_4014[4];
    GT_PTR32(void) f_4018;
    u8 pad_401c[596];
    GT_PTR32(void) f_4270;
    GT_PTR32(void) f_4274;
    GT_PTR32(void) f_4278;
    GT_PTR32(void) f_427c;
    GT_PTR32(void) f_4280;
    GT_PTR32(void) f_4284;
    u8 pad_4288[536];
    GT_PTR32(void) f_44a0;
    GT_PTR32(void) f_44a4;
    GT_PTR32(void) f_44a8;
    u8 pad_44ac[120];
    GT_PTR32(void) f_4524;
    GT_PTR32(void) f_4528;
    GT_PTR32(void) f_452c;
    GT_PTR32(void) f_4530;
    u32 f_4534;
    u8 pad_4538[28];
    u32 f_4554;
    u32 f_4558;
    u8 pad_455c[48];
    GT_PTR32(void) f_458c;
    GT_PTR32(void) f_4590;
    GT_PTR32(void) f_4594;
    GT_PTR32(void) f_4598;
    GT_PTR32(void) f_459c;
    GT_PTR32(void) f_45a0;
    u8 pad_45a4[48];
    GT_PTR32(void) f_45d4;
    GT_PTR32(void) f_45d8;
    u8 pad_45dc[28];
    GT_PTR32(void) f_45f8;
    u8 pad_45fc[16];
    GT_PTR32(void) f_460c;
    GT_PTR32(void) f_4610;
    GT_PTR32(void) f_4614;
    GT_PTR32(void) f_4618;
    GT_PTR32(void) f_461c;
    u8 f_4620;
    u8 pad_4621[3];
    u32 f_4624;
    GT_PTR32(void) f_4628;
    u32 f_462c;
    GT_PTR32(void) f_4630;
    GT_PTR32(void) f_4634;
    GT_PTR32(void) f_4638;
    GT_PTR32(void) f_463c;
    GT_PTR32(void) f_4640;
    GT_PTR32(void) f_4644;
    GT_PTR32(void) f_4648;
    GT_PTR32(void) f_464c;
    GT_PTR32(void) f_4650;
    GT_PTR32(void) f_4654;
    GT_PTR32(void) f_4658;
    GT_PTR32(void) f_465c;
    GT_PTR32(void) f_4660;
    GT_PTR32(void) f_4664;
    GT_PTR32(void) f_4668;
    u8 pad_466c[44];
    GT_PTR32(void) f_4698;
    GT_PTR32(void) f_469c;
    u8 pad_46a0[4];
    GT_PTR32(void) f_46a4;
} R7uObj_0038c7f8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_0) == 0x0, "R7uObj_0038c7f8_object.f_0");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_64) == 0x64, "R7uObj_0038c7f8_object.f_64");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_68) == 0x68, "R7uObj_0038c7f8_object.f_68");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_6c) == 0x6c, "R7uObj_0038c7f8_object.f_6c");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_70) == 0x70, "R7uObj_0038c7f8_object.f_70");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_74) == 0x74, "R7uObj_0038c7f8_object.f_74");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_78) == 0x78, "R7uObj_0038c7f8_object.f_78");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_7c) == 0x7c, "R7uObj_0038c7f8_object.f_7c");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_80) == 0x80, "R7uObj_0038c7f8_object.f_80");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_84) == 0x84, "R7uObj_0038c7f8_object.f_84");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_88) == 0x88, "R7uObj_0038c7f8_object.f_88");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_8c) == 0x8c, "R7uObj_0038c7f8_object.f_8c");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_90) == 0x90, "R7uObj_0038c7f8_object.f_90");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_94) == 0x94, "R7uObj_0038c7f8_object.f_94");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_98) == 0x98, "R7uObj_0038c7f8_object.f_98");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_9c) == 0x9c, "R7uObj_0038c7f8_object.f_9c");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_5a0) == 0x5a0, "R7uObj_0038c7f8_object.f_5a0");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_5a4) == 0x5a4, "R7uObj_0038c7f8_object.f_5a4");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_5a8) == 0x5a8, "R7uObj_0038c7f8_object.f_5a8");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_5ac) == 0x5ac, "R7uObj_0038c7f8_object.f_5ac");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_5b0) == 0x5b0, "R7uObj_0038c7f8_object.f_5b0");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_5b8) == 0x5b8, "R7uObj_0038c7f8_object.f_5b8");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_5f0) == 0x5f0, "R7uObj_0038c7f8_object.f_5f0");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_5f4) == 0x5f4, "R7uObj_0038c7f8_object.f_5f4");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_5f8) == 0x5f8, "R7uObj_0038c7f8_object.f_5f8");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_5fc) == 0x5fc, "R7uObj_0038c7f8_object.f_5fc");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_3e78) == 0x3e78, "R7uObj_0038c7f8_object.f_3e78");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_3f50) == 0x3f50, "R7uObj_0038c7f8_object.f_3f50");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_3f54) == 0x3f54, "R7uObj_0038c7f8_object.f_3f54");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_3f98) == 0x3f98, "R7uObj_0038c7f8_object.f_3f98");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_3f9c) == 0x3f9c, "R7uObj_0038c7f8_object.f_3f9c");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_3fa0) == 0x3fa0, "R7uObj_0038c7f8_object.f_3fa0");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_3fa4) == 0x3fa4, "R7uObj_0038c7f8_object.f_3fa4");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_3fa8) == 0x3fa8, "R7uObj_0038c7f8_object.f_3fa8");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_3fac) == 0x3fac, "R7uObj_0038c7f8_object.f_3fac");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_3fb0) == 0x3fb0, "R7uObj_0038c7f8_object.f_3fb0");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_3fb4) == 0x3fb4, "R7uObj_0038c7f8_object.f_3fb4");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_3fb8) == 0x3fb8, "R7uObj_0038c7f8_object.f_3fb8");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_3fbc) == 0x3fbc, "R7uObj_0038c7f8_object.f_3fbc");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_3fc0) == 0x3fc0, "R7uObj_0038c7f8_object.f_3fc0");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_3fc4) == 0x3fc4, "R7uObj_0038c7f8_object.f_3fc4");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_3fc8) == 0x3fc8, "R7uObj_0038c7f8_object.f_3fc8");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_3fcc) == 0x3fcc, "R7uObj_0038c7f8_object.f_3fcc");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_3fd0) == 0x3fd0, "R7uObj_0038c7f8_object.f_3fd0");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_3fd8) == 0x3fd8, "R7uObj_0038c7f8_object.f_3fd8");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_400c) == 0x400c, "R7uObj_0038c7f8_object.f_400c");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_4010) == 0x4010, "R7uObj_0038c7f8_object.f_4010");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_4018) == 0x4018, "R7uObj_0038c7f8_object.f_4018");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_4270) == 0x4270, "R7uObj_0038c7f8_object.f_4270");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_4274) == 0x4274, "R7uObj_0038c7f8_object.f_4274");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_4278) == 0x4278, "R7uObj_0038c7f8_object.f_4278");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_427c) == 0x427c, "R7uObj_0038c7f8_object.f_427c");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_4280) == 0x4280, "R7uObj_0038c7f8_object.f_4280");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_4284) == 0x4284, "R7uObj_0038c7f8_object.f_4284");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_44a0) == 0x44a0, "R7uObj_0038c7f8_object.f_44a0");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_44a4) == 0x44a4, "R7uObj_0038c7f8_object.f_44a4");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_44a8) == 0x44a8, "R7uObj_0038c7f8_object.f_44a8");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_4524) == 0x4524, "R7uObj_0038c7f8_object.f_4524");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_4528) == 0x4528, "R7uObj_0038c7f8_object.f_4528");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_452c) == 0x452c, "R7uObj_0038c7f8_object.f_452c");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_4530) == 0x4530, "R7uObj_0038c7f8_object.f_4530");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_4534) == 0x4534, "R7uObj_0038c7f8_object.f_4534");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_4554) == 0x4554, "R7uObj_0038c7f8_object.f_4554");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_4558) == 0x4558, "R7uObj_0038c7f8_object.f_4558");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_458c) == 0x458c, "R7uObj_0038c7f8_object.f_458c");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_4590) == 0x4590, "R7uObj_0038c7f8_object.f_4590");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_4594) == 0x4594, "R7uObj_0038c7f8_object.f_4594");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_4598) == 0x4598, "R7uObj_0038c7f8_object.f_4598");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_459c) == 0x459c, "R7uObj_0038c7f8_object.f_459c");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_45a0) == 0x45a0, "R7uObj_0038c7f8_object.f_45a0");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_45d4) == 0x45d4, "R7uObj_0038c7f8_object.f_45d4");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_45d8) == 0x45d8, "R7uObj_0038c7f8_object.f_45d8");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_45f8) == 0x45f8, "R7uObj_0038c7f8_object.f_45f8");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_460c) == 0x460c, "R7uObj_0038c7f8_object.f_460c");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_4610) == 0x4610, "R7uObj_0038c7f8_object.f_4610");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_4614) == 0x4614, "R7uObj_0038c7f8_object.f_4614");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_4618) == 0x4618, "R7uObj_0038c7f8_object.f_4618");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_461c) == 0x461c, "R7uObj_0038c7f8_object.f_461c");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_4620) == 0x4620, "R7uObj_0038c7f8_object.f_4620");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_4624) == 0x4624, "R7uObj_0038c7f8_object.f_4624");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_4628) == 0x4628, "R7uObj_0038c7f8_object.f_4628");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_462c) == 0x462c, "R7uObj_0038c7f8_object.f_462c");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_4630) == 0x4630, "R7uObj_0038c7f8_object.f_4630");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_4634) == 0x4634, "R7uObj_0038c7f8_object.f_4634");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_4638) == 0x4638, "R7uObj_0038c7f8_object.f_4638");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_463c) == 0x463c, "R7uObj_0038c7f8_object.f_463c");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_4640) == 0x4640, "R7uObj_0038c7f8_object.f_4640");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_4644) == 0x4644, "R7uObj_0038c7f8_object.f_4644");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_4648) == 0x4648, "R7uObj_0038c7f8_object.f_4648");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_464c) == 0x464c, "R7uObj_0038c7f8_object.f_464c");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_4650) == 0x4650, "R7uObj_0038c7f8_object.f_4650");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_4654) == 0x4654, "R7uObj_0038c7f8_object.f_4654");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_4658) == 0x4658, "R7uObj_0038c7f8_object.f_4658");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_465c) == 0x465c, "R7uObj_0038c7f8_object.f_465c");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_4660) == 0x4660, "R7uObj_0038c7f8_object.f_4660");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_4664) == 0x4664, "R7uObj_0038c7f8_object.f_4664");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_4668) == 0x4668, "R7uObj_0038c7f8_object.f_4668");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_4698) == 0x4698, "R7uObj_0038c7f8_object.f_4698");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_469c) == 0x469c, "R7uObj_0038c7f8_object.f_469c");
_Static_assert(offsetof(R7uObj_0038c7f8_object, f_46a4) == 0x46a4, "R7uObj_0038c7f8_object.f_46a4");
#endif

typedef struct R7uObj_0038c7f8_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    u8 pad_8[15988];
    GT_PTR32(void) f_3e7c;
    u8 pad_3e80[4];
    u16 f_3e84;
} R7uObj_0038c7f8_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038c7f8_ptr, f_0) == 0x0, "R7uObj_0038c7f8_ptr.f_0");
_Static_assert(offsetof(R7uObj_0038c7f8_ptr, f_4) == 0x4, "R7uObj_0038c7f8_ptr.f_4");
_Static_assert(offsetof(R7uObj_0038c7f8_ptr, f_3e7c) == 0x3e7c, "R7uObj_0038c7f8_ptr.f_3e7c");
_Static_assert(offsetof(R7uObj_0038c7f8_ptr, f_3e84) == 0x3e84, "R7uObj_0038c7f8_ptr.f_3e84");
#endif

typedef struct R7uObj_0038c7f8_ptr3 {
    GT_PTR32(void) f_0;
} R7uObj_0038c7f8_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038c7f8_ptr3, f_0) == 0x0, "R7uObj_0038c7f8_ptr3.f_0");
#endif

typedef struct R7uObj_0038c7f8_ptr2 {
    u8 pad_0[16012];
    GT_PTR32(void) f_3e8c;
} R7uObj_0038c7f8_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038c7f8_ptr2, f_3e8c) == 0x3e8c, "R7uObj_0038c7f8_ptr2.f_3e8c");
#endif

typedef struct R7uObj_0038cdb0_value {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_0038cdb0_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038cdb0_value, f_4) == 0x4, "R7uObj_0038cdb0_value.f_4");
#endif

typedef struct R7uObj_0038cdb0_ptr2 {
    u32 f_0;
    u32 f_4;
} R7uObj_0038cdb0_ptr2;

_Static_assert(offsetof(R7uObj_0038cdb0_ptr2, f_0) == 0x0, "R7uObj_0038cdb0_ptr2.f_0");
_Static_assert(offsetof(R7uObj_0038cdb0_ptr2, f_4) == 0x4, "R7uObj_0038cdb0_ptr2.f_4");

typedef struct R7uObj_0038cdb0_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_0038cdb0_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038cdb0_ptr, f_0) == 0x0, "R7uObj_0038cdb0_ptr.f_0");
_Static_assert(offsetof(R7uObj_0038cdb0_ptr, f_4) == 0x4, "R7uObj_0038cdb0_ptr.f_4");
#endif

typedef struct R7uObj_0038e850_object4 {
    u32 f_0;
    u32 f_4;
} R7uObj_0038e850_object4;

_Static_assert(offsetof(R7uObj_0038e850_object4, f_0) == 0x0, "R7uObj_0038e850_object4.f_0");
_Static_assert(offsetof(R7uObj_0038e850_object4, f_4) == 0x4, "R7uObj_0038e850_object4.f_4");

typedef struct R7uObj_0038e850_fval2 {
    float f_0;
    float f_4;
} R7uObj_0038e850_fval2;

_Static_assert(offsetof(R7uObj_0038e850_fval2, f_0) == 0x0, "R7uObj_0038e850_fval2.f_0");
_Static_assert(offsetof(R7uObj_0038e850_fval2, f_4) == 0x4, "R7uObj_0038e850_fval2.f_4");

typedef struct R7uObj_0038e850_fval {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_0038e850_fval;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038e850_fval, f_0) == 0x0, "R7uObj_0038e850_fval.f_0");
_Static_assert(offsetof(R7uObj_0038e850_fval, f_4) == 0x4, "R7uObj_0038e850_fval.f_4");
#endif

typedef struct R7uObj_0038e850_ptr {
    u32 f_0;
    u32 f_4;
} R7uObj_0038e850_ptr;

_Static_assert(offsetof(R7uObj_0038e850_ptr, f_0) == 0x0, "R7uObj_0038e850_ptr.f_0");
_Static_assert(offsetof(R7uObj_0038e850_ptr, f_4) == 0x4, "R7uObj_0038e850_ptr.f_4");

typedef struct R7uObj_0038e850_ptr2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_0038e850_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038e850_ptr2, f_0) == 0x0, "R7uObj_0038e850_ptr2.f_0");
_Static_assert(offsetof(R7uObj_0038e850_ptr2, f_4) == 0x4, "R7uObj_0038e850_ptr2.f_4");
#endif

typedef struct R7uObj_0038e9a0_ptr {
    u32 f_0;
    u32 f_4;
} R7uObj_0038e9a0_ptr;

_Static_assert(offsetof(R7uObj_0038e9a0_ptr, f_0) == 0x0, "R7uObj_0038e9a0_ptr.f_0");
_Static_assert(offsetof(R7uObj_0038e9a0_ptr, f_4) == 0x4, "R7uObj_0038e9a0_ptr.f_4");

typedef struct R7uObj_0038ea3c_object2 {
    float f_0;
    float f_4;
} R7uObj_0038ea3c_object2;

_Static_assert(offsetof(R7uObj_0038ea3c_object2, f_0) == 0x0, "R7uObj_0038ea3c_object2.f_0");
_Static_assert(offsetof(R7uObj_0038ea3c_object2, f_4) == 0x4, "R7uObj_0038ea3c_object2.f_4");

typedef struct R7uObj_0038ea3c_fval2 {
    float f_0;
} R7uObj_0038ea3c_fval2;

_Static_assert(offsetof(R7uObj_0038ea3c_fval2, f_0) == 0x0, "R7uObj_0038ea3c_fval2.f_0");

typedef struct R7uObj_0038ea3c_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_0038ea3c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038ea3c_object, f_0) == 0x0, "R7uObj_0038ea3c_object.f_0");
_Static_assert(offsetof(R7uObj_0038ea3c_object, f_4) == 0x4, "R7uObj_0038ea3c_object.f_4");
#endif

typedef struct R7uObj_0038eaa4_object3 {
    float f_0;
    float f_4;
} R7uObj_0038eaa4_object3;

_Static_assert(offsetof(R7uObj_0038eaa4_object3, f_0) == 0x0, "R7uObj_0038eaa4_object3.f_0");
_Static_assert(offsetof(R7uObj_0038eaa4_object3, f_4) == 0x4, "R7uObj_0038eaa4_object3.f_4");

typedef struct R7uObj_0038eaa4_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_0038eaa4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038eaa4_object, f_0) == 0x0, "R7uObj_0038eaa4_object.f_0");
_Static_assert(offsetof(R7uObj_0038eaa4_object, f_4) == 0x4, "R7uObj_0038eaa4_object.f_4");
#endif

typedef struct R7uObj_0038eaa4_object2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_0038eaa4_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038eaa4_object2, f_0) == 0x0, "R7uObj_0038eaa4_object2.f_0");
_Static_assert(offsetof(R7uObj_0038eaa4_object2, f_4) == 0x4, "R7uObj_0038eaa4_object2.f_4");
#endif

typedef struct R7uObj_0038ec28_fval4 {
    float f_0;
    float f_4;
} R7uObj_0038ec28_fval4;

_Static_assert(offsetof(R7uObj_0038ec28_fval4, f_0) == 0x0, "R7uObj_0038ec28_fval4.f_0");
_Static_assert(offsetof(R7uObj_0038ec28_fval4, f_4) == 0x4, "R7uObj_0038ec28_fval4.f_4");

typedef struct R7uObj_0038ec28_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_0038ec28_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038ec28_object, f_0) == 0x0, "R7uObj_0038ec28_object.f_0");
_Static_assert(offsetof(R7uObj_0038ec28_object, f_4) == 0x4, "R7uObj_0038ec28_object.f_4");
#endif

typedef struct R7uObj_0038ed1c_ptr {
    u32 f_0;
    u32 f_4;
} R7uObj_0038ed1c_ptr;

_Static_assert(offsetof(R7uObj_0038ed1c_ptr, f_0) == 0x0, "R7uObj_0038ed1c_ptr.f_0");
_Static_assert(offsetof(R7uObj_0038ed1c_ptr, f_4) == 0x4, "R7uObj_0038ed1c_ptr.f_4");

typedef struct R7uObj_0038edb0_ptr {
    u32 f_0;
} R7uObj_0038edb0_ptr;

_Static_assert(offsetof(R7uObj_0038edb0_ptr, f_0) == 0x0, "R7uObj_0038edb0_ptr.f_0");

typedef struct R7uObj_0038edb0_object {
    u32 f_0;
    u32 f_4;
} R7uObj_0038edb0_object;

_Static_assert(offsetof(R7uObj_0038edb0_object, f_0) == 0x0, "R7uObj_0038edb0_object.f_0");
_Static_assert(offsetof(R7uObj_0038edb0_object, f_4) == 0x4, "R7uObj_0038edb0_object.f_4");

typedef struct R7uObj_0038ee58_fval2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_0038ee58_fval2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038ee58_fval2, f_0) == 0x0, "R7uObj_0038ee58_fval2.f_0");
_Static_assert(offsetof(R7uObj_0038ee58_fval2, f_4) == 0x4, "R7uObj_0038ee58_fval2.f_4");
#endif

typedef struct R7uObj_0038ee58_object {
    float f_0;
    float f_4;
} R7uObj_0038ee58_object;

_Static_assert(offsetof(R7uObj_0038ee58_object, f_0) == 0x0, "R7uObj_0038ee58_object.f_0");
_Static_assert(offsetof(R7uObj_0038ee58_object, f_4) == 0x4, "R7uObj_0038ee58_object.f_4");

typedef struct R7uObj_0038ef48_object {
    float f_0;
    float f_4;
} R7uObj_0038ef48_object;

_Static_assert(offsetof(R7uObj_0038ef48_object, f_0) == 0x0, "R7uObj_0038ef48_object.f_0");
_Static_assert(offsetof(R7uObj_0038ef48_object, f_4) == 0x4, "R7uObj_0038ef48_object.f_4");

typedef struct R7uObj_0038ef48_fval2 {
    float f_0;
    float f_4;
} R7uObj_0038ef48_fval2;

_Static_assert(offsetof(R7uObj_0038ef48_fval2, f_0) == 0x0, "R7uObj_0038ef48_fval2.f_0");
_Static_assert(offsetof(R7uObj_0038ef48_fval2, f_4) == 0x4, "R7uObj_0038ef48_fval2.f_4");

typedef struct R7uObj_0038ef48_fval3 {
    float f_0;
} R7uObj_0038ef48_fval3;

_Static_assert(offsetof(R7uObj_0038ef48_fval3, f_0) == 0x0, "R7uObj_0038ef48_fval3.f_0");

typedef struct R7uObj_0038ef48_fval {
    float f_0;
    float f_4;
} R7uObj_0038ef48_fval;

_Static_assert(offsetof(R7uObj_0038ef48_fval, f_0) == 0x0, "R7uObj_0038ef48_fval.f_0");
_Static_assert(offsetof(R7uObj_0038ef48_fval, f_4) == 0x4, "R7uObj_0038ef48_fval.f_4");

typedef struct R7uObj_0038f430_object {
    GT_PTR32(void) f_0;
} R7uObj_0038f430_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038f430_object, f_0) == 0x0, "R7uObj_0038f430_object.f_0");
#endif

typedef struct R7uObj_0038f430_value2 {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_0038f430_value2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038f430_value2, f_4) == 0x4, "R7uObj_0038f430_value2.f_4");
_Static_assert(offsetof(R7uObj_0038f430_value2, f_8) == 0x8, "R7uObj_0038f430_value2.f_8");
#endif

typedef struct R7uObj_0038f430_ptr {
    GT_PTR32(void) f_0;
} R7uObj_0038f430_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038f430_ptr, f_0) == 0x0, "R7uObj_0038f430_ptr.f_0");
#endif

typedef struct R7uObj_0038f430_ptr2 {
    s32 f_0;
} R7uObj_0038f430_ptr2;

_Static_assert(offsetof(R7uObj_0038f430_ptr2, f_0) == 0x0, "R7uObj_0038f430_ptr2.f_0");

typedef struct R7uObj_0038f55c_value2 {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    s32 f_10;
    u8 pad_14[4];
    GT_PTR32(void) f_18;
} R7uObj_0038f55c_value2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038f55c_value2, f_8) == 0x8, "R7uObj_0038f55c_value2.f_8");
_Static_assert(offsetof(R7uObj_0038f55c_value2, f_c) == 0xc, "R7uObj_0038f55c_value2.f_c");
_Static_assert(offsetof(R7uObj_0038f55c_value2, f_10) == 0x10, "R7uObj_0038f55c_value2.f_10");
_Static_assert(offsetof(R7uObj_0038f55c_value2, f_18) == 0x18, "R7uObj_0038f55c_value2.f_18");
#endif

typedef struct R7uObj_0038f55c_ptr {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
} R7uObj_0038f55c_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038f55c_ptr, f_0) == 0x0, "R7uObj_0038f55c_ptr.f_0");
_Static_assert(offsetof(R7uObj_0038f55c_ptr, f_8) == 0x8, "R7uObj_0038f55c_ptr.f_8");
#endif

typedef struct R7uObj_0038f734_object {
    GT_PTR32(void) f_0;
} R7uObj_0038f734_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038f734_object, f_0) == 0x0, "R7uObj_0038f734_object.f_0");
#endif

typedef struct R7uObj_0038fab0_value {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
} R7uObj_0038fab0_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038fab0_value, f_8) == 0x8, "R7uObj_0038fab0_value.f_8");
#endif

typedef struct R7uObj_0038fab0_tmp2 {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    s32 f_10;
} R7uObj_0038fab0_tmp2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038fab0_tmp2, f_8) == 0x8, "R7uObj_0038fab0_tmp2.f_8");
_Static_assert(offsetof(R7uObj_0038fab0_tmp2, f_c) == 0xc, "R7uObj_0038fab0_tmp2.f_c");
_Static_assert(offsetof(R7uObj_0038fab0_tmp2, f_10) == 0x10, "R7uObj_0038fab0_tmp2.f_10");
#endif

typedef struct R7uObj_0038fab0_object2 {
    s32 f_0;
} R7uObj_0038fab0_object2;

_Static_assert(offsetof(R7uObj_0038fab0_object2, f_0) == 0x0, "R7uObj_0038fab0_object2.f_0");

typedef struct R7uObj_0038fae8_value {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
} R7uObj_0038fae8_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038fae8_value, f_8) == 0x8, "R7uObj_0038fae8_value.f_8");
#endif

typedef struct R7uObj_0038fae8_tmp2 {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    s32 f_10;
} R7uObj_0038fae8_tmp2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038fae8_tmp2, f_8) == 0x8, "R7uObj_0038fae8_tmp2.f_8");
_Static_assert(offsetof(R7uObj_0038fae8_tmp2, f_c) == 0xc, "R7uObj_0038fae8_tmp2.f_c");
_Static_assert(offsetof(R7uObj_0038fae8_tmp2, f_10) == 0x10, "R7uObj_0038fae8_tmp2.f_10");
#endif

typedef struct R7uObj_0038fae8_object2 {
    s32 f_0;
} R7uObj_0038fae8_object2;

_Static_assert(offsetof(R7uObj_0038fae8_object2, f_0) == 0x0, "R7uObj_0038fae8_object2.f_0");

typedef struct R7uObj_0038fbcc_object {
    s32 f_0;
} R7uObj_0038fbcc_object;

_Static_assert(offsetof(R7uObj_0038fbcc_object, f_0) == 0x0, "R7uObj_0038fbcc_object.f_0");

typedef struct R7uObj_0038fd94_value {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
} R7uObj_0038fd94_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038fd94_value, f_8) == 0x8, "R7uObj_0038fd94_value.f_8");
#endif

typedef struct R7uObj_0038fd94_object2 {
    GT_PTR32(void) f_0;
} R7uObj_0038fd94_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038fd94_object2, f_0) == 0x0, "R7uObj_0038fd94_object2.f_0");
#endif

typedef struct R7uObj_0038fd94_tmp4 {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
} R7uObj_0038fd94_tmp4;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038fd94_tmp4, f_8) == 0x8, "R7uObj_0038fd94_tmp4.f_8");
_Static_assert(offsetof(R7uObj_0038fd94_tmp4, f_c) == 0xc, "R7uObj_0038fd94_tmp4.f_c");
_Static_assert(offsetof(R7uObj_0038fd94_tmp4, f_10) == 0x10, "R7uObj_0038fd94_tmp4.f_10");
#endif

typedef struct R7uObj_0038fd94_ptr {
    u32 f_0;
} R7uObj_0038fd94_ptr;

_Static_assert(offsetof(R7uObj_0038fd94_ptr, f_0) == 0x0, "R7uObj_0038fd94_ptr.f_0");

typedef struct R7uObj_0038fd94_tmp7 {
    u8 pad_0[16];
    GT_PTR32(void) f_10;
} R7uObj_0038fd94_tmp7;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038fd94_tmp7, f_10) == 0x10, "R7uObj_0038fd94_tmp7.f_10");
#endif

typedef struct R7uObj_0038fe98_value {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
} R7uObj_0038fe98_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038fe98_value, f_8) == 0x8, "R7uObj_0038fe98_value.f_8");
#endif

typedef struct R7uObj_0038fe98_object2 {
    GT_PTR32(void) f_0;
} R7uObj_0038fe98_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038fe98_object2, f_0) == 0x0, "R7uObj_0038fe98_object2.f_0");
#endif

typedef struct R7uObj_0038fe98_tmp5 {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
} R7uObj_0038fe98_tmp5;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038fe98_tmp5, f_8) == 0x8, "R7uObj_0038fe98_tmp5.f_8");
_Static_assert(offsetof(R7uObj_0038fe98_tmp5, f_c) == 0xc, "R7uObj_0038fe98_tmp5.f_c");
_Static_assert(offsetof(R7uObj_0038fe98_tmp5, f_10) == 0x10, "R7uObj_0038fe98_tmp5.f_10");
#endif

typedef struct R7uObj_0038fe98_ptr {
    u32 f_0;
} R7uObj_0038fe98_ptr;

_Static_assert(offsetof(R7uObj_0038fe98_ptr, f_0) == 0x0, "R7uObj_0038fe98_ptr.f_0");

typedef struct R7uObj_0038ff38_object4 {
    s32 f_0;
    s32 f_4;
} R7uObj_0038ff38_object4;

_Static_assert(offsetof(R7uObj_0038ff38_object4, f_0) == 0x0, "R7uObj_0038ff38_object4.f_0");
_Static_assert(offsetof(R7uObj_0038ff38_object4, f_4) == 0x4, "R7uObj_0038ff38_object4.f_4");

typedef struct R7uObj_0038ff38_value3 {
    u8 pad_0[16];
    s32 f_10;
} R7uObj_0038ff38_value3;

_Static_assert(offsetof(R7uObj_0038ff38_value3, f_10) == 0x10, "R7uObj_0038ff38_value3.f_10");

typedef struct R7uObj_0038ff38_tmp2 {
    u8 pad_0[16];
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
} R7uObj_0038ff38_tmp2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038ff38_tmp2, f_10) == 0x10, "R7uObj_0038ff38_tmp2.f_10");
_Static_assert(offsetof(R7uObj_0038ff38_tmp2, f_14) == 0x14, "R7uObj_0038ff38_tmp2.f_14");
#endif

typedef struct R7uObj_0038ff38_value {
    u8 pad_0[20];
    GT_PTR32(void) f_14;
} R7uObj_0038ff38_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0038ff38_value, f_14) == 0x14, "R7uObj_0038ff38_value.f_14");
#endif

typedef struct R7uObj_00390000_value {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R7uObj_00390000_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00390000_value, f_8) == 0x8, "R7uObj_00390000_value.f_8");
_Static_assert(offsetof(R7uObj_00390000_value, f_c) == 0xc, "R7uObj_00390000_value.f_c");
#endif

typedef struct R7uObj_00390000_object2 {
    s32 f_0;
} R7uObj_00390000_object2;

_Static_assert(offsetof(R7uObj_00390000_object2, f_0) == 0x0, "R7uObj_00390000_object2.f_0");

typedef struct R7uObj_00390000_tmp2 {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    s32 f_10;
} R7uObj_00390000_tmp2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00390000_tmp2, f_8) == 0x8, "R7uObj_00390000_tmp2.f_8");
_Static_assert(offsetof(R7uObj_00390000_tmp2, f_c) == 0xc, "R7uObj_00390000_tmp2.f_c");
_Static_assert(offsetof(R7uObj_00390000_tmp2, f_10) == 0x10, "R7uObj_00390000_tmp2.f_10");
#endif

typedef struct R7uObj_003900d8_value {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    s32 f_14;
} R7uObj_003900d8_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003900d8_value, f_c) == 0xc, "R7uObj_003900d8_value.f_c");
_Static_assert(offsetof(R7uObj_003900d8_value, f_10) == 0x10, "R7uObj_003900d8_value.f_10");
_Static_assert(offsetof(R7uObj_003900d8_value, f_14) == 0x14, "R7uObj_003900d8_value.f_14");
#endif

typedef struct R7uObj_003900d8_object3 {
    s32 f_0;
} R7uObj_003900d8_object3;

_Static_assert(offsetof(R7uObj_003900d8_object3, f_0) == 0x0, "R7uObj_003900d8_object3.f_0");

typedef struct R7uObj_003900d8_value2 {
    u8 pad_0[12];
    s32 f_c;
    s32 f_10;
} R7uObj_003900d8_value2;

_Static_assert(offsetof(R7uObj_003900d8_value2, f_c) == 0xc, "R7uObj_003900d8_value2.f_c");
_Static_assert(offsetof(R7uObj_003900d8_value2, f_10) == 0x10, "R7uObj_003900d8_value2.f_10");

typedef struct R7uObj_003900d8_tmp2 {
    u8 pad_0[12];
    s32 f_c;
    s32 f_10;
} R7uObj_003900d8_tmp2;

_Static_assert(offsetof(R7uObj_003900d8_tmp2, f_c) == 0xc, "R7uObj_003900d8_tmp2.f_c");
_Static_assert(offsetof(R7uObj_003900d8_tmp2, f_10) == 0x10, "R7uObj_003900d8_tmp2.f_10");

typedef struct R7uObj_003900d8_tmp {
    u8 pad_0[16];
    s32 f_10;
} R7uObj_003900d8_tmp;

_Static_assert(offsetof(R7uObj_003900d8_tmp, f_10) == 0x10, "R7uObj_003900d8_tmp.f_10");

typedef struct R7uObj_0039032c_object2 {
    s32 f_0;
} R7uObj_0039032c_object2;

_Static_assert(offsetof(R7uObj_0039032c_object2, f_0) == 0x0, "R7uObj_0039032c_object2.f_0");

typedef struct R7uObj_0039032c_object {
    GT_PTR32(void) f_0;
} R7uObj_0039032c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039032c_object, f_0) == 0x0, "R7uObj_0039032c_object.f_0");
#endif

typedef struct R7uObj_00390540_object {
    GT_PTR32(void) f_0;
} R7uObj_00390540_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00390540_object, f_0) == 0x0, "R7uObj_00390540_object.f_0");
#endif

typedef struct R7uObj_00390540_object4 {
    u8 f_0;
} R7uObj_00390540_object4;

_Static_assert(offsetof(R7uObj_00390540_object4, f_0) == 0x0, "R7uObj_00390540_object4.f_0");

typedef struct R7uObj_003907fc_object4 {
    GT_PTR32(void) f_0;
} R7uObj_003907fc_object4;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003907fc_object4, f_0) == 0x0, "R7uObj_003907fc_object4.f_0");
#endif

typedef struct R7uObj_003907fc_value3 {
    u8 pad_0[16];
    GT_PTR32(void) f_10;
} R7uObj_003907fc_value3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003907fc_value3, f_10) == 0x10, "R7uObj_003907fc_value3.f_10");
#endif

typedef struct R7uObj_003907fc_ptr {
    u32 f_0;
} R7uObj_003907fc_ptr;

_Static_assert(offsetof(R7uObj_003907fc_ptr, f_0) == 0x0, "R7uObj_003907fc_ptr.f_0");

typedef struct R7uObj_003907fc_value {
    u8 pad_0[20];
    GT_PTR32(void) f_14;
} R7uObj_003907fc_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003907fc_value, f_14) == 0x14, "R7uObj_003907fc_value.f_14");
#endif

typedef struct R7uObj_003908fc_value {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R7uObj_003908fc_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003908fc_value, f_8) == 0x8, "R7uObj_003908fc_value.f_8");
_Static_assert(offsetof(R7uObj_003908fc_value, f_c) == 0xc, "R7uObj_003908fc_value.f_c");
#endif

typedef struct R7uObj_003908fc_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003908fc_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003908fc_object2, f_0) == 0x0, "R7uObj_003908fc_object2.f_0");
#endif

typedef struct R7uObj_003908fc_tmp2 {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
} R7uObj_003908fc_tmp2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003908fc_tmp2, f_8) == 0x8, "R7uObj_003908fc_tmp2.f_8");
_Static_assert(offsetof(R7uObj_003908fc_tmp2, f_c) == 0xc, "R7uObj_003908fc_tmp2.f_c");
_Static_assert(offsetof(R7uObj_003908fc_tmp2, f_10) == 0x10, "R7uObj_003908fc_tmp2.f_10");
#endif

typedef struct R7uObj_003908fc_ptr {
    u32 f_0;
} R7uObj_003908fc_ptr;

_Static_assert(offsetof(R7uObj_003908fc_ptr, f_0) == 0x0, "R7uObj_003908fc_ptr.f_0");

typedef struct R7uObj_00390a58_value {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    s32 f_14;
} R7uObj_00390a58_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00390a58_value, f_c) == 0xc, "R7uObj_00390a58_value.f_c");
_Static_assert(offsetof(R7uObj_00390a58_value, f_10) == 0x10, "R7uObj_00390a58_value.f_10");
_Static_assert(offsetof(R7uObj_00390a58_value, f_14) == 0x14, "R7uObj_00390a58_value.f_14");
#endif

typedef struct R7uObj_00390a58_tmp2 {
    u8 pad_0[12];
    s32 f_c;
    GT_PTR32(void) f_10;
} R7uObj_00390a58_tmp2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00390a58_tmp2, f_c) == 0xc, "R7uObj_00390a58_tmp2.f_c");
_Static_assert(offsetof(R7uObj_00390a58_tmp2, f_10) == 0x10, "R7uObj_00390a58_tmp2.f_10");
#endif

typedef struct R7uObj_00390a58_object3 {
    GT_PTR32(void) f_0;
} R7uObj_00390a58_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00390a58_object3, f_0) == 0x0, "R7uObj_00390a58_object3.f_0");
#endif

typedef struct R7uObj_00390a58_ptr {
    u32 f_0;
} R7uObj_00390a58_ptr;

_Static_assert(offsetof(R7uObj_00390a58_ptr, f_0) == 0x0, "R7uObj_00390a58_ptr.f_0");

typedef struct R7uObj_00390a58_value2 {
    u8 pad_0[12];
    s32 f_c;
    GT_PTR32(void) f_10;
} R7uObj_00390a58_value2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00390a58_value2, f_c) == 0xc, "R7uObj_00390a58_value2.f_c");
_Static_assert(offsetof(R7uObj_00390a58_value2, f_10) == 0x10, "R7uObj_00390a58_value2.f_10");
#endif

typedef struct R7uObj_00390a58_tmp3 {
    u8 pad_0[16];
    GT_PTR32(void) f_10;
} R7uObj_00390a58_tmp3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00390a58_tmp3, f_10) == 0x10, "R7uObj_00390a58_tmp3.f_10");
#endif

typedef struct R7uObj_00390d30_object4 {
    s32 f_0;
} R7uObj_00390d30_object4;

_Static_assert(offsetof(R7uObj_00390d30_object4, f_0) == 0x0, "R7uObj_00390d30_object4.f_0");

typedef struct R7uObj_00390d30_value3 {
    u8 pad_0[16];
    s32 f_10;
} R7uObj_00390d30_value3;

_Static_assert(offsetof(R7uObj_00390d30_value3, f_10) == 0x10, "R7uObj_00390d30_value3.f_10");

typedef struct R7uObj_00390d30_tmp {
    u8 pad_0[16];
    GT_PTR32(void) f_10;
} R7uObj_00390d30_tmp;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00390d30_tmp, f_10) == 0x10, "R7uObj_00390d30_tmp.f_10");
#endif

typedef struct R7uObj_00390d30_value {
    u8 pad_0[20];
    GT_PTR32(void) f_14;
} R7uObj_00390d30_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00390d30_value, f_14) == 0x14, "R7uObj_00390d30_value.f_14");
#endif

typedef struct R7uObj_00390df8_value {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R7uObj_00390df8_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00390df8_value, f_8) == 0x8, "R7uObj_00390df8_value.f_8");
_Static_assert(offsetof(R7uObj_00390df8_value, f_c) == 0xc, "R7uObj_00390df8_value.f_c");
#endif

typedef struct R7uObj_00390df8_object2 {
    s32 f_0;
} R7uObj_00390df8_object2;

_Static_assert(offsetof(R7uObj_00390df8_object2, f_0) == 0x0, "R7uObj_00390df8_object2.f_0");

typedef struct R7uObj_00390df8_tmp2 {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    s32 f_10;
} R7uObj_00390df8_tmp2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00390df8_tmp2, f_8) == 0x8, "R7uObj_00390df8_tmp2.f_8");
_Static_assert(offsetof(R7uObj_00390df8_tmp2, f_c) == 0xc, "R7uObj_00390df8_tmp2.f_c");
_Static_assert(offsetof(R7uObj_00390df8_tmp2, f_10) == 0x10, "R7uObj_00390df8_tmp2.f_10");
#endif

typedef struct R7uObj_00390ed0_value {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    s32 f_14;
} R7uObj_00390ed0_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00390ed0_value, f_c) == 0xc, "R7uObj_00390ed0_value.f_c");
_Static_assert(offsetof(R7uObj_00390ed0_value, f_10) == 0x10, "R7uObj_00390ed0_value.f_10");
_Static_assert(offsetof(R7uObj_00390ed0_value, f_14) == 0x14, "R7uObj_00390ed0_value.f_14");
#endif

typedef struct R7uObj_00390ed0_object3 {
    s32 f_0;
} R7uObj_00390ed0_object3;

_Static_assert(offsetof(R7uObj_00390ed0_object3, f_0) == 0x0, "R7uObj_00390ed0_object3.f_0");

typedef struct R7uObj_00390ed0_value2 {
    u8 pad_0[12];
    s32 f_c;
    s32 f_10;
} R7uObj_00390ed0_value2;

_Static_assert(offsetof(R7uObj_00390ed0_value2, f_c) == 0xc, "R7uObj_00390ed0_value2.f_c");
_Static_assert(offsetof(R7uObj_00390ed0_value2, f_10) == 0x10, "R7uObj_00390ed0_value2.f_10");

typedef struct R7uObj_00390ed0_tmp2 {
    u8 pad_0[12];
    s32 f_c;
    s32 f_10;
} R7uObj_00390ed0_tmp2;

_Static_assert(offsetof(R7uObj_00390ed0_tmp2, f_c) == 0xc, "R7uObj_00390ed0_tmp2.f_c");
_Static_assert(offsetof(R7uObj_00390ed0_tmp2, f_10) == 0x10, "R7uObj_00390ed0_tmp2.f_10");

typedef struct R7uObj_00390ed0_tmp {
    u8 pad_0[16];
    s32 f_10;
} R7uObj_00390ed0_tmp;

_Static_assert(offsetof(R7uObj_00390ed0_tmp, f_10) == 0x10, "R7uObj_00390ed0_tmp.f_10");

typedef struct R7uObj_00391080_value2 {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    u8 pad_10[4];
    GT_PTR32(void) f_14;
} R7uObj_00391080_value2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00391080_value2, f_8) == 0x8, "R7uObj_00391080_value2.f_8");
_Static_assert(offsetof(R7uObj_00391080_value2, f_c) == 0xc, "R7uObj_00391080_value2.f_c");
_Static_assert(offsetof(R7uObj_00391080_value2, f_14) == 0x14, "R7uObj_00391080_value2.f_14");
#endif

typedef struct R7uObj_00391120_value2 {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
} R7uObj_00391120_value2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00391120_value2, f_8) == 0x8, "R7uObj_00391120_value2.f_8");
_Static_assert(offsetof(R7uObj_00391120_value2, f_c) == 0xc, "R7uObj_00391120_value2.f_c");
_Static_assert(offsetof(R7uObj_00391120_value2, f_10) == 0x10, "R7uObj_00391120_value2.f_10");
_Static_assert(offsetof(R7uObj_00391120_value2, f_14) == 0x14, "R7uObj_00391120_value2.f_14");
#endif

typedef struct R7uObj_003911fc_object {
    GT_PTR32(void) f_0;
} R7uObj_003911fc_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003911fc_object, f_0) == 0x0, "R7uObj_003911fc_object.f_0");
#endif

typedef struct R7uObj_00391484_object {
    GT_PTR32(void) f_0;
} R7uObj_00391484_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00391484_object, f_0) == 0x0, "R7uObj_00391484_object.f_0");
#endif

typedef struct R7uObj_00391484_object3 {
    GT_PTR32(void) f_0;
} R7uObj_00391484_object3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00391484_object3, f_0) == 0x0, "R7uObj_00391484_object3.f_0");
#endif

typedef struct R7uObj_003917d8_object {
    GT_PTR32(void) f_0;
} R7uObj_003917d8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003917d8_object, f_0) == 0x0, "R7uObj_003917d8_object.f_0");
#endif

typedef struct R7uObj_003917d8_object2 {
    s32 f_0;
} R7uObj_003917d8_object2;

_Static_assert(offsetof(R7uObj_003917d8_object2, f_0) == 0x0, "R7uObj_003917d8_object2.f_0");

typedef struct R7uObj_003918a8_object {
    GT_PTR32(void) f_0;
} R7uObj_003918a8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003918a8_object, f_0) == 0x0, "R7uObj_003918a8_object.f_0");
#endif

typedef struct R7uObj_003918a8_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003918a8_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003918a8_object2, f_0) == 0x0, "R7uObj_003918a8_object2.f_0");
#endif

typedef struct R7uObj_00392584_tmp2 {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
} R7uObj_00392584_tmp2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00392584_tmp2, f_8) == 0x8, "R7uObj_00392584_tmp2.f_8");
#endif

typedef struct R7uObj_00392584_value2 {
    u8 pad_0[136];
    GT_PTR32(void) f_88;
} R7uObj_00392584_value2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00392584_value2, f_88) == 0x88, "R7uObj_00392584_value2.f_88");
#endif

typedef struct R7uObj_0039279c_object2 {
    GT_PTR32(void) f_0;
} R7uObj_0039279c_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039279c_object2, f_0) == 0x0, "R7uObj_0039279c_object2.f_0");
#endif

typedef struct R7uObj_0039279c_ptr {
    GT_PTR32(void) f_0;
} R7uObj_0039279c_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039279c_ptr, f_0) == 0x0, "R7uObj_0039279c_ptr.f_0");
#endif

typedef struct R7uObj_0039288c_object {
    GT_PTR32(void) f_0;
} R7uObj_0039288c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039288c_object, f_0) == 0x0, "R7uObj_0039288c_object.f_0");
#endif

typedef struct R7uObj_00392b54_value {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_00392b54_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00392b54_value, f_4) == 0x4, "R7uObj_00392b54_value.f_4");
_Static_assert(offsetof(R7uObj_00392b54_value, f_8) == 0x8, "R7uObj_00392b54_value.f_8");
#endif

typedef struct R7uObj_0039337c_object {
    GT_PTR32(void) f_0;
} R7uObj_0039337c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039337c_object, f_0) == 0x0, "R7uObj_0039337c_object.f_0");
#endif

typedef struct R7uObj_003933e0_object {
    GT_PTR32(void) f_0;
    u8 pad_4[68];
    s32 f_48;
} R7uObj_003933e0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003933e0_object, f_0) == 0x0, "R7uObj_003933e0_object.f_0");
_Static_assert(offsetof(R7uObj_003933e0_object, f_48) == 0x48, "R7uObj_003933e0_object.f_48");
#endif

typedef struct R7uObj_00393408_object {
    GT_PTR32(void) f_0;
    u8 pad_4[68];
    s32 f_48;
} R7uObj_00393408_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00393408_object, f_0) == 0x0, "R7uObj_00393408_object.f_0");
_Static_assert(offsetof(R7uObj_00393408_object, f_48) == 0x48, "R7uObj_00393408_object.f_48");
#endif

typedef struct R7uObj_00393510_value {
    u8 pad_0[37];
    u8 f_25;
} R7uObj_00393510_value;

_Static_assert(offsetof(R7uObj_00393510_value, f_25) == 0x25, "R7uObj_00393510_value.f_25");

typedef struct R7uObj_00393510_tmp {
    u8 pad_0[4];
    u32 f_4;
} R7uObj_00393510_tmp;

_Static_assert(offsetof(R7uObj_00393510_tmp, f_4) == 0x4, "R7uObj_00393510_tmp.f_4");

typedef struct R7uObj_00393538_value {
    u8 pad_0[37];
    u8 f_25;
} R7uObj_00393538_value;

_Static_assert(offsetof(R7uObj_00393538_value, f_25) == 0x25, "R7uObj_00393538_value.f_25");

typedef struct R7uObj_00393538_tmp {
    u8 pad_0[4];
    u32 f_4;
} R7uObj_00393538_tmp;

_Static_assert(offsetof(R7uObj_00393538_tmp, f_4) == 0x4, "R7uObj_00393538_tmp.f_4");

typedef struct R7uObj_00393564_value {
    u8 pad_0[37];
    u8 f_25;
} R7uObj_00393564_value;

_Static_assert(offsetof(R7uObj_00393564_value, f_25) == 0x25, "R7uObj_00393564_value.f_25");

typedef struct R7uObj_00393564_tmp {
    u8 pad_0[4];
    u32 f_4;
} R7uObj_00393564_tmp;

_Static_assert(offsetof(R7uObj_00393564_tmp, f_4) == 0x4, "R7uObj_00393564_tmp.f_4");

typedef struct R7uObj_0039358c_value {
    u8 pad_0[37];
    u8 f_25;
} R7uObj_0039358c_value;

_Static_assert(offsetof(R7uObj_0039358c_value, f_25) == 0x25, "R7uObj_0039358c_value.f_25");

typedef struct R7uObj_0039358c_tmp {
    u8 pad_0[4];
    u32 f_4;
} R7uObj_0039358c_tmp;

_Static_assert(offsetof(R7uObj_0039358c_tmp, f_4) == 0x4, "R7uObj_0039358c_tmp.f_4");

typedef struct R7uObj_00393610_value {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    u8 pad_c[4];
    GT_PTR32(void) f_10;
    u8 pad_14[24];
    u8 f_2c;
} R7uObj_00393610_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00393610_value, f_8) == 0x8, "R7uObj_00393610_value.f_8");
_Static_assert(offsetof(R7uObj_00393610_value, f_10) == 0x10, "R7uObj_00393610_value.f_10");
_Static_assert(offsetof(R7uObj_00393610_value, f_2c) == 0x2c, "R7uObj_00393610_value.f_2c");
#endif

typedef struct R7uObj_00393610_ptr {
    s8 f_0;
    u8 pad_1[11];
    s32 f_c;
    s32 f_10;
    u8 pad_14[64];
    s8 f_54;
    s8 f_55;
    s8 f_56;
    s8 f_57;
} R7uObj_00393610_ptr;

_Static_assert(offsetof(R7uObj_00393610_ptr, f_0) == 0x0, "R7uObj_00393610_ptr.f_0");
_Static_assert(offsetof(R7uObj_00393610_ptr, f_c) == 0xc, "R7uObj_00393610_ptr.f_c");
_Static_assert(offsetof(R7uObj_00393610_ptr, f_10) == 0x10, "R7uObj_00393610_ptr.f_10");
_Static_assert(offsetof(R7uObj_00393610_ptr, f_54) == 0x54, "R7uObj_00393610_ptr.f_54");
_Static_assert(offsetof(R7uObj_00393610_ptr, f_55) == 0x55, "R7uObj_00393610_ptr.f_55");
_Static_assert(offsetof(R7uObj_00393610_ptr, f_56) == 0x56, "R7uObj_00393610_ptr.f_56");
_Static_assert(offsetof(R7uObj_00393610_ptr, f_57) == 0x57, "R7uObj_00393610_ptr.f_57");

typedef struct R7uObj_00393610_ptr2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_00393610_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00393610_ptr2, f_0) == 0x0, "R7uObj_00393610_ptr2.f_0");
_Static_assert(offsetof(R7uObj_00393610_ptr2, f_4) == 0x4, "R7uObj_00393610_ptr2.f_4");
#endif

typedef struct R7uObj_0039374c_value {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
} R7uObj_0039374c_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039374c_value, f_c) == 0xc, "R7uObj_0039374c_value.f_c");
#endif

typedef struct R7uObj_0039374c_ptr {
    GT_PTR32(void) f_0;
} R7uObj_0039374c_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039374c_ptr, f_0) == 0x0, "R7uObj_0039374c_ptr.f_0");
#endif

typedef struct R7uObj_00393770_value {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
} R7uObj_00393770_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00393770_value, f_c) == 0xc, "R7uObj_00393770_value.f_c");
#endif

typedef struct R7uObj_00393770_ptr {
    GT_PTR32(void) f_0;
} R7uObj_00393770_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00393770_ptr, f_0) == 0x0, "R7uObj_00393770_ptr.f_0");
#endif

typedef struct R7uObj_00393794_value {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
} R7uObj_00393794_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00393794_value, f_c) == 0xc, "R7uObj_00393794_value.f_c");
#endif

typedef struct R7uObj_00393794_ptr {
    GT_PTR32(void) f_0;
} R7uObj_00393794_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00393794_ptr, f_0) == 0x0, "R7uObj_00393794_ptr.f_0");
#endif

typedef struct R7uObj_003937b8_value {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
} R7uObj_003937b8_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003937b8_value, f_c) == 0xc, "R7uObj_003937b8_value.f_c");
#endif

typedef struct R7uObj_003937b8_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003937b8_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003937b8_ptr, f_0) == 0x0, "R7uObj_003937b8_ptr.f_0");
#endif

typedef struct R7uObj_003937dc_value {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
} R7uObj_003937dc_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003937dc_value, f_c) == 0xc, "R7uObj_003937dc_value.f_c");
#endif

typedef struct R7uObj_003937dc_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003937dc_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003937dc_ptr, f_0) == 0x0, "R7uObj_003937dc_ptr.f_0");
#endif

typedef struct R7uObj_00393820_object2 {
    u32 f_0;
} R7uObj_00393820_object2;

_Static_assert(offsetof(R7uObj_00393820_object2, f_0) == 0x0, "R7uObj_00393820_object2.f_0");

typedef struct R7uObj_00393820_object {
    GT_PTR32(void) f_0;
} R7uObj_00393820_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00393820_object, f_0) == 0x0, "R7uObj_00393820_object.f_0");
#endif

typedef struct R7uObj_00393820_tmp2 {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
} R7uObj_00393820_tmp2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00393820_tmp2, f_8) == 0x8, "R7uObj_00393820_tmp2.f_8");
#endif

typedef struct R7uObj_00393820_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_00393820_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00393820_ptr2, f_0) == 0x0, "R7uObj_00393820_ptr2.f_0");
#endif

typedef struct R7uObj_00393820_ptr {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
} R7uObj_00393820_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00393820_ptr, f_0) == 0x0, "R7uObj_00393820_ptr.f_0");
_Static_assert(offsetof(R7uObj_00393820_ptr, f_8) == 0x8, "R7uObj_00393820_ptr.f_8");
#endif

typedef struct R7uObj_00393de0_object2 {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_00393de0_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00393de0_object2, f_0) == 0x0, "R7uObj_00393de0_object2.f_0");
_Static_assert(offsetof(R7uObj_00393de0_object2, f_4) == 0x4, "R7uObj_00393de0_object2.f_4");
#endif

typedef struct R7uObj_00393de0_value {
    u8 pad_0[20];
    GT_PTR32(void) f_14;
    GT_PTR32(void) f_18;
    u8 pad_1c[9];
    u8 f_25;
} R7uObj_00393de0_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00393de0_value, f_14) == 0x14, "R7uObj_00393de0_value.f_14");
_Static_assert(offsetof(R7uObj_00393de0_value, f_18) == 0x18, "R7uObj_00393de0_value.f_18");
_Static_assert(offsetof(R7uObj_00393de0_value, f_25) == 0x25, "R7uObj_00393de0_value.f_25");
#endif

typedef struct R7uObj_00393de0_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_00393de0_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00393de0_ptr, f_0) == 0x0, "R7uObj_00393de0_ptr.f_0");
_Static_assert(offsetof(R7uObj_00393de0_ptr, f_4) == 0x4, "R7uObj_00393de0_ptr.f_4");
_Static_assert(offsetof(R7uObj_00393de0_ptr, f_8) == 0x8, "R7uObj_00393de0_ptr.f_8");
#endif

typedef struct R7uObj_00393de0_ptr3 {
    GT_PTR32(void) f_0;
} R7uObj_00393de0_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00393de0_ptr3, f_0) == 0x0, "R7uObj_00393de0_ptr3.f_0");
#endif

typedef struct R7uObj_00393de0_ptr2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_00393de0_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00393de0_ptr2, f_0) == 0x0, "R7uObj_00393de0_ptr2.f_0");
_Static_assert(offsetof(R7uObj_00393de0_ptr2, f_4) == 0x4, "R7uObj_00393de0_ptr2.f_4");
_Static_assert(offsetof(R7uObj_00393de0_ptr2, f_8) == 0x8, "R7uObj_00393de0_ptr2.f_8");
#endif

typedef struct R7uObj_00393f58_object2 {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_00393f58_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00393f58_object2, f_0) == 0x0, "R7uObj_00393f58_object2.f_0");
_Static_assert(offsetof(R7uObj_00393f58_object2, f_4) == 0x4, "R7uObj_00393f58_object2.f_4");
#endif

typedef struct R7uObj_00393f58_value {
    u8 pad_0[20];
    GT_PTR32(void) f_14;
    GT_PTR32(void) f_18;
    u8 pad_1c[9];
    u8 f_25;
} R7uObj_00393f58_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00393f58_value, f_14) == 0x14, "R7uObj_00393f58_value.f_14");
_Static_assert(offsetof(R7uObj_00393f58_value, f_18) == 0x18, "R7uObj_00393f58_value.f_18");
_Static_assert(offsetof(R7uObj_00393f58_value, f_25) == 0x25, "R7uObj_00393f58_value.f_25");
#endif

typedef struct R7uObj_00393f58_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_00393f58_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00393f58_ptr, f_0) == 0x0, "R7uObj_00393f58_ptr.f_0");
_Static_assert(offsetof(R7uObj_00393f58_ptr, f_4) == 0x4, "R7uObj_00393f58_ptr.f_4");
_Static_assert(offsetof(R7uObj_00393f58_ptr, f_8) == 0x8, "R7uObj_00393f58_ptr.f_8");
#endif

typedef struct R7uObj_00393f58_ptr3 {
    GT_PTR32(void) f_0;
} R7uObj_00393f58_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00393f58_ptr3, f_0) == 0x0, "R7uObj_00393f58_ptr3.f_0");
#endif

typedef struct R7uObj_00393f58_ptr2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_00393f58_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00393f58_ptr2, f_0) == 0x0, "R7uObj_00393f58_ptr2.f_0");
_Static_assert(offsetof(R7uObj_00393f58_ptr2, f_4) == 0x4, "R7uObj_00393f58_ptr2.f_4");
_Static_assert(offsetof(R7uObj_00393f58_ptr2, f_8) == 0x8, "R7uObj_00393f58_ptr2.f_8");
#endif

typedef struct R7uObj_003947b8_object {
    GT_PTR32(void) f_0;
    u8 pad_4[8];
    GT_PTR32(void) f_c;
    u8 pad_10[4];
    GT_PTR32(void) f_14;
    u8 pad_18[8];
    GT_PTR32(void) f_20;
    u8 pad_24[4];
    GT_PTR32(void) f_28;
} R7uObj_003947b8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003947b8_object, f_0) == 0x0, "R7uObj_003947b8_object.f_0");
_Static_assert(offsetof(R7uObj_003947b8_object, f_c) == 0xc, "R7uObj_003947b8_object.f_c");
_Static_assert(offsetof(R7uObj_003947b8_object, f_14) == 0x14, "R7uObj_003947b8_object.f_14");
_Static_assert(offsetof(R7uObj_003947b8_object, f_20) == 0x20, "R7uObj_003947b8_object.f_20");
_Static_assert(offsetof(R7uObj_003947b8_object, f_28) == 0x28, "R7uObj_003947b8_object.f_28");
#endif

typedef struct R7uObj_003947b8_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003947b8_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003947b8_ptr, f_0) == 0x0, "R7uObj_003947b8_ptr.f_0");
_Static_assert(offsetof(R7uObj_003947b8_ptr, f_4) == 0x4, "R7uObj_003947b8_ptr.f_4");
_Static_assert(offsetof(R7uObj_003947b8_ptr, f_8) == 0x8, "R7uObj_003947b8_ptr.f_8");
#endif

typedef struct R7uObj_003949a8_object {
    GT_PTR32(void) f_0;
    u8 pad_4[8];
    GT_PTR32(void) f_c;
    u8 pad_10[4];
    GT_PTR32(void) f_14;
    u8 pad_18[8];
    GT_PTR32(void) f_20;
    u8 pad_24[4];
    GT_PTR32(void) f_28;
} R7uObj_003949a8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003949a8_object, f_0) == 0x0, "R7uObj_003949a8_object.f_0");
_Static_assert(offsetof(R7uObj_003949a8_object, f_c) == 0xc, "R7uObj_003949a8_object.f_c");
_Static_assert(offsetof(R7uObj_003949a8_object, f_14) == 0x14, "R7uObj_003949a8_object.f_14");
_Static_assert(offsetof(R7uObj_003949a8_object, f_20) == 0x20, "R7uObj_003949a8_object.f_20");
_Static_assert(offsetof(R7uObj_003949a8_object, f_28) == 0x28, "R7uObj_003949a8_object.f_28");
#endif

typedef struct R7uObj_003949a8_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003949a8_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003949a8_ptr, f_0) == 0x0, "R7uObj_003949a8_ptr.f_0");
_Static_assert(offsetof(R7uObj_003949a8_ptr, f_4) == 0x4, "R7uObj_003949a8_ptr.f_4");
_Static_assert(offsetof(R7uObj_003949a8_ptr, f_8) == 0x8, "R7uObj_003949a8_ptr.f_8");
#endif

typedef struct R7uObj_00394b8c_object {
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
} R7uObj_00394b8c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00394b8c_object, f_0) == 0x0, "R7uObj_00394b8c_object.f_0");
_Static_assert(offsetof(R7uObj_00394b8c_object, f_8) == 0x8, "R7uObj_00394b8c_object.f_8");
_Static_assert(offsetof(R7uObj_00394b8c_object, f_c) == 0xc, "R7uObj_00394b8c_object.f_c");
_Static_assert(offsetof(R7uObj_00394b8c_object, f_14) == 0x14, "R7uObj_00394b8c_object.f_14");
_Static_assert(offsetof(R7uObj_00394b8c_object, f_20) == 0x20, "R7uObj_00394b8c_object.f_20");
_Static_assert(offsetof(R7uObj_00394b8c_object, f_28) == 0x28, "R7uObj_00394b8c_object.f_28");
#endif

typedef struct R7uObj_00394b8c_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_00394b8c_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00394b8c_ptr, f_0) == 0x0, "R7uObj_00394b8c_ptr.f_0");
_Static_assert(offsetof(R7uObj_00394b8c_ptr, f_4) == 0x4, "R7uObj_00394b8c_ptr.f_4");
_Static_assert(offsetof(R7uObj_00394b8c_ptr, f_8) == 0x8, "R7uObj_00394b8c_ptr.f_8");
#endif

typedef struct R7uObj_00394d98_object {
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
} R7uObj_00394d98_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00394d98_object, f_0) == 0x0, "R7uObj_00394d98_object.f_0");
_Static_assert(offsetof(R7uObj_00394d98_object, f_8) == 0x8, "R7uObj_00394d98_object.f_8");
_Static_assert(offsetof(R7uObj_00394d98_object, f_c) == 0xc, "R7uObj_00394d98_object.f_c");
_Static_assert(offsetof(R7uObj_00394d98_object, f_14) == 0x14, "R7uObj_00394d98_object.f_14");
_Static_assert(offsetof(R7uObj_00394d98_object, f_20) == 0x20, "R7uObj_00394d98_object.f_20");
_Static_assert(offsetof(R7uObj_00394d98_object, f_28) == 0x28, "R7uObj_00394d98_object.f_28");
#endif

typedef struct R7uObj_00394d98_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_00394d98_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00394d98_ptr, f_0) == 0x0, "R7uObj_00394d98_ptr.f_0");
_Static_assert(offsetof(R7uObj_00394d98_ptr, f_4) == 0x4, "R7uObj_00394d98_ptr.f_4");
_Static_assert(offsetof(R7uObj_00394d98_ptr, f_8) == 0x8, "R7uObj_00394d98_ptr.f_8");
#endif

typedef struct R7uObj_00394fb8_ptr2 {
    GT_PTR32(void) f_0;
    u8 pad_4[40];
    GT_PTR32(void) f_2c;
} R7uObj_00394fb8_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00394fb8_ptr2, f_0) == 0x0, "R7uObj_00394fb8_ptr2.f_0");
_Static_assert(offsetof(R7uObj_00394fb8_ptr2, f_2c) == 0x2c, "R7uObj_00394fb8_ptr2.f_2c");
#endif

typedef struct R7uObj_00394fb8_ptr5 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    s32 f_8;
    GT_PTR32(void) f_c;
} R7uObj_00394fb8_ptr5;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00394fb8_ptr5, f_0) == 0x0, "R7uObj_00394fb8_ptr5.f_0");
_Static_assert(offsetof(R7uObj_00394fb8_ptr5, f_4) == 0x4, "R7uObj_00394fb8_ptr5.f_4");
_Static_assert(offsetof(R7uObj_00394fb8_ptr5, f_8) == 0x8, "R7uObj_00394fb8_ptr5.f_8");
_Static_assert(offsetof(R7uObj_00394fb8_ptr5, f_c) == 0xc, "R7uObj_00394fb8_ptr5.f_c");
#endif

typedef struct R7uObj_00394fb8_object {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_00394fb8_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00394fb8_object, f_0) == 0x0, "R7uObj_00394fb8_object.f_0");
_Static_assert(offsetof(R7uObj_00394fb8_object, f_4) == 0x4, "R7uObj_00394fb8_object.f_4");
#endif

typedef struct R7uObj_00394fb8_ptr6 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_00394fb8_ptr6;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00394fb8_ptr6, f_0) == 0x0, "R7uObj_00394fb8_ptr6.f_0");
_Static_assert(offsetof(R7uObj_00394fb8_ptr6, f_4) == 0x4, "R7uObj_00394fb8_ptr6.f_4");
#endif

typedef struct R7uObj_00394fb8_ptr3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    s32 f_8;
    GT_PTR32(void) f_c;
} R7uObj_00394fb8_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00394fb8_ptr3, f_0) == 0x0, "R7uObj_00394fb8_ptr3.f_0");
_Static_assert(offsetof(R7uObj_00394fb8_ptr3, f_4) == 0x4, "R7uObj_00394fb8_ptr3.f_4");
_Static_assert(offsetof(R7uObj_00394fb8_ptr3, f_8) == 0x8, "R7uObj_00394fb8_ptr3.f_8");
_Static_assert(offsetof(R7uObj_00394fb8_ptr3, f_c) == 0xc, "R7uObj_00394fb8_ptr3.f_c");
#endif

typedef struct R7uObj_00394fb8_ptr {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
} R7uObj_00394fb8_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00394fb8_ptr, f_0) == 0x0, "R7uObj_00394fb8_ptr.f_0");
_Static_assert(offsetof(R7uObj_00394fb8_ptr, f_8) == 0x8, "R7uObj_00394fb8_ptr.f_8");
#endif

typedef struct R7uObj_00395268_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_00395268_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00395268_ptr2, f_0) == 0x0, "R7uObj_00395268_ptr2.f_0");
#endif

typedef struct R7uObj_00395268_ptr5 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    s32 f_8;
    GT_PTR32(void) f_c;
} R7uObj_00395268_ptr5;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00395268_ptr5, f_0) == 0x0, "R7uObj_00395268_ptr5.f_0");
_Static_assert(offsetof(R7uObj_00395268_ptr5, f_4) == 0x4, "R7uObj_00395268_ptr5.f_4");
_Static_assert(offsetof(R7uObj_00395268_ptr5, f_8) == 0x8, "R7uObj_00395268_ptr5.f_8");
_Static_assert(offsetof(R7uObj_00395268_ptr5, f_c) == 0xc, "R7uObj_00395268_ptr5.f_c");
#endif

typedef struct R7uObj_00395268_object {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_00395268_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00395268_object, f_0) == 0x0, "R7uObj_00395268_object.f_0");
_Static_assert(offsetof(R7uObj_00395268_object, f_4) == 0x4, "R7uObj_00395268_object.f_4");
#endif

typedef struct R7uObj_00395268_ptr6 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_00395268_ptr6;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00395268_ptr6, f_0) == 0x0, "R7uObj_00395268_ptr6.f_0");
_Static_assert(offsetof(R7uObj_00395268_ptr6, f_4) == 0x4, "R7uObj_00395268_ptr6.f_4");
#endif

typedef struct R7uObj_00395268_ptr3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    s32 f_8;
    GT_PTR32(void) f_c;
} R7uObj_00395268_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00395268_ptr3, f_0) == 0x0, "R7uObj_00395268_ptr3.f_0");
_Static_assert(offsetof(R7uObj_00395268_ptr3, f_4) == 0x4, "R7uObj_00395268_ptr3.f_4");
_Static_assert(offsetof(R7uObj_00395268_ptr3, f_8) == 0x8, "R7uObj_00395268_ptr3.f_8");
_Static_assert(offsetof(R7uObj_00395268_ptr3, f_c) == 0xc, "R7uObj_00395268_ptr3.f_c");
#endif

typedef struct R7uObj_00395268_ptr {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
} R7uObj_00395268_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00395268_ptr, f_0) == 0x0, "R7uObj_00395268_ptr.f_0");
_Static_assert(offsetof(R7uObj_00395268_ptr, f_8) == 0x8, "R7uObj_00395268_ptr.f_8");
#endif

typedef struct R7uObj_003954f4_value {
    u8 pad_0[37];
    u8 f_25;
} R7uObj_003954f4_value;

_Static_assert(offsetof(R7uObj_003954f4_value, f_25) == 0x25, "R7uObj_003954f4_value.f_25");

typedef struct R7uObj_003954f4_tmp {
    u8 pad_0[4];
    u32 f_4;
} R7uObj_003954f4_tmp;

_Static_assert(offsetof(R7uObj_003954f4_tmp, f_4) == 0x4, "R7uObj_003954f4_tmp.f_4");

typedef struct R7uObj_003955a4_value {
    u8 pad_0[37];
    u8 f_25;
} R7uObj_003955a4_value;

_Static_assert(offsetof(R7uObj_003955a4_value, f_25) == 0x25, "R7uObj_003955a4_value.f_25");

typedef struct R7uObj_003955a4_tmp {
    u8 pad_0[4];
    u32 f_4;
} R7uObj_003955a4_tmp;

_Static_assert(offsetof(R7uObj_003955a4_tmp, f_4) == 0x4, "R7uObj_003955a4_tmp.f_4");

typedef struct R7uObj_003955d0_value {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
} R7uObj_003955d0_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003955d0_value, f_c) == 0xc, "R7uObj_003955d0_value.f_c");
#endif

typedef struct R7uObj_003955d0_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003955d0_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003955d0_ptr, f_0) == 0x0, "R7uObj_003955d0_ptr.f_0");
#endif

typedef struct R7uObj_003955f4_value {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
} R7uObj_003955f4_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003955f4_value, f_c) == 0xc, "R7uObj_003955f4_value.f_c");
#endif

typedef struct R7uObj_003955f4_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003955f4_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003955f4_ptr, f_0) == 0x0, "R7uObj_003955f4_ptr.f_0");
#endif

typedef struct R7uObj_00395618_object {
    GT_PTR32(void) f_0;
    u8 pad_4[8];
    GT_PTR32(void) f_c;
    u8 pad_10[4];
    GT_PTR32(void) f_14;
    u8 pad_18[8];
    GT_PTR32(void) f_20;
    u8 pad_24[4];
    GT_PTR32(void) f_28;
} R7uObj_00395618_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00395618_object, f_0) == 0x0, "R7uObj_00395618_object.f_0");
_Static_assert(offsetof(R7uObj_00395618_object, f_c) == 0xc, "R7uObj_00395618_object.f_c");
_Static_assert(offsetof(R7uObj_00395618_object, f_14) == 0x14, "R7uObj_00395618_object.f_14");
_Static_assert(offsetof(R7uObj_00395618_object, f_20) == 0x20, "R7uObj_00395618_object.f_20");
_Static_assert(offsetof(R7uObj_00395618_object, f_28) == 0x28, "R7uObj_00395618_object.f_28");
#endif

typedef struct R7uObj_00395618_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_00395618_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00395618_ptr, f_0) == 0x0, "R7uObj_00395618_ptr.f_0");
_Static_assert(offsetof(R7uObj_00395618_ptr, f_4) == 0x4, "R7uObj_00395618_ptr.f_4");
_Static_assert(offsetof(R7uObj_00395618_ptr, f_8) == 0x8, "R7uObj_00395618_ptr.f_8");
#endif

typedef struct R7uObj_003957fc_object2 {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_003957fc_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003957fc_object2, f_0) == 0x0, "R7uObj_003957fc_object2.f_0");
_Static_assert(offsetof(R7uObj_003957fc_object2, f_4) == 0x4, "R7uObj_003957fc_object2.f_4");
#endif

typedef struct R7uObj_003957fc_value {
    u8 pad_0[20];
    GT_PTR32(void) f_14;
    GT_PTR32(void) f_18;
    u8 pad_1c[9];
    u8 f_25;
} R7uObj_003957fc_value;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003957fc_value, f_14) == 0x14, "R7uObj_003957fc_value.f_14");
_Static_assert(offsetof(R7uObj_003957fc_value, f_18) == 0x18, "R7uObj_003957fc_value.f_18");
_Static_assert(offsetof(R7uObj_003957fc_value, f_25) == 0x25, "R7uObj_003957fc_value.f_25");
#endif

typedef struct R7uObj_003957fc_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003957fc_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003957fc_ptr, f_0) == 0x0, "R7uObj_003957fc_ptr.f_0");
_Static_assert(offsetof(R7uObj_003957fc_ptr, f_4) == 0x4, "R7uObj_003957fc_ptr.f_4");
_Static_assert(offsetof(R7uObj_003957fc_ptr, f_8) == 0x8, "R7uObj_003957fc_ptr.f_8");
#endif

typedef struct R7uObj_003957fc_ptr3 {
    GT_PTR32(void) f_0;
} R7uObj_003957fc_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003957fc_ptr3, f_0) == 0x0, "R7uObj_003957fc_ptr3.f_0");
#endif

typedef struct R7uObj_003957fc_ptr2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003957fc_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003957fc_ptr2, f_0) == 0x0, "R7uObj_003957fc_ptr2.f_0");
_Static_assert(offsetof(R7uObj_003957fc_ptr2, f_4) == 0x4, "R7uObj_003957fc_ptr2.f_4");
_Static_assert(offsetof(R7uObj_003957fc_ptr2, f_8) == 0x8, "R7uObj_003957fc_ptr2.f_8");
#endif

typedef struct R7uObj_00395e48_object {
    GT_PTR32(void) f_0;
} R7uObj_00395e48_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00395e48_object, f_0) == 0x0, "R7uObj_00395e48_object.f_0");
#endif

typedef struct R7uObj_00395ed0_object {
    GT_PTR32(void) f_0;
    u8 pad_4[8];
    GT_PTR32(void) f_c;
    u8 pad_10[4];
    GT_PTR32(void) f_14;
    u8 pad_18[8];
    GT_PTR32(void) f_20;
    u8 pad_24[4];
    GT_PTR32(void) f_28;
} R7uObj_00395ed0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00395ed0_object, f_0) == 0x0, "R7uObj_00395ed0_object.f_0");
_Static_assert(offsetof(R7uObj_00395ed0_object, f_c) == 0xc, "R7uObj_00395ed0_object.f_c");
_Static_assert(offsetof(R7uObj_00395ed0_object, f_14) == 0x14, "R7uObj_00395ed0_object.f_14");
_Static_assert(offsetof(R7uObj_00395ed0_object, f_20) == 0x20, "R7uObj_00395ed0_object.f_20");
_Static_assert(offsetof(R7uObj_00395ed0_object, f_28) == 0x28, "R7uObj_00395ed0_object.f_28");
#endif

typedef struct R7uObj_00395ed0_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_00395ed0_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00395ed0_ptr, f_0) == 0x0, "R7uObj_00395ed0_ptr.f_0");
_Static_assert(offsetof(R7uObj_00395ed0_ptr, f_4) == 0x4, "R7uObj_00395ed0_ptr.f_4");
_Static_assert(offsetof(R7uObj_00395ed0_ptr, f_8) == 0x8, "R7uObj_00395ed0_ptr.f_8");
#endif

typedef struct R7uObj_00396258_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_00396258_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00396258_ptr2, f_0) == 0x0, "R7uObj_00396258_ptr2.f_0");
#endif

typedef struct R7uObj_00396258_ptr5 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    s32 f_8;
    GT_PTR32(void) f_c;
} R7uObj_00396258_ptr5;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00396258_ptr5, f_0) == 0x0, "R7uObj_00396258_ptr5.f_0");
_Static_assert(offsetof(R7uObj_00396258_ptr5, f_4) == 0x4, "R7uObj_00396258_ptr5.f_4");
_Static_assert(offsetof(R7uObj_00396258_ptr5, f_8) == 0x8, "R7uObj_00396258_ptr5.f_8");
_Static_assert(offsetof(R7uObj_00396258_ptr5, f_c) == 0xc, "R7uObj_00396258_ptr5.f_c");
#endif

typedef struct R7uObj_00396258_object {
    u32 f_0;
    GT_PTR32(void) f_4;
} R7uObj_00396258_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00396258_object, f_0) == 0x0, "R7uObj_00396258_object.f_0");
_Static_assert(offsetof(R7uObj_00396258_object, f_4) == 0x4, "R7uObj_00396258_object.f_4");
#endif

typedef struct R7uObj_00396258_ptr6 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} R7uObj_00396258_ptr6;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00396258_ptr6, f_0) == 0x0, "R7uObj_00396258_ptr6.f_0");
_Static_assert(offsetof(R7uObj_00396258_ptr6, f_4) == 0x4, "R7uObj_00396258_ptr6.f_4");
#endif

typedef struct R7uObj_00396258_ptr3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    s32 f_8;
    GT_PTR32(void) f_c;
} R7uObj_00396258_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00396258_ptr3, f_0) == 0x0, "R7uObj_00396258_ptr3.f_0");
_Static_assert(offsetof(R7uObj_00396258_ptr3, f_4) == 0x4, "R7uObj_00396258_ptr3.f_4");
_Static_assert(offsetof(R7uObj_00396258_ptr3, f_8) == 0x8, "R7uObj_00396258_ptr3.f_8");
_Static_assert(offsetof(R7uObj_00396258_ptr3, f_c) == 0xc, "R7uObj_00396258_ptr3.f_c");
#endif

typedef struct R7uObj_00396258_ptr {
    GT_PTR32(void) f_0;
    u8 pad_4[4];
    GT_PTR32(void) f_8;
} R7uObj_00396258_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00396258_ptr, f_0) == 0x0, "R7uObj_00396258_ptr.f_0");
_Static_assert(offsetof(R7uObj_00396258_ptr, f_8) == 0x8, "R7uObj_00396258_ptr.f_8");
#endif

typedef struct R7uObj_003964c4_object {
    GT_PTR32(void) f_0;
} R7uObj_003964c4_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003964c4_object, f_0) == 0x0, "R7uObj_003964c4_object.f_0");
#endif

typedef struct R7uObj_003964c4_value2 {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003964c4_value2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003964c4_value2, f_4) == 0x4, "R7uObj_003964c4_value2.f_4");
_Static_assert(offsetof(R7uObj_003964c4_value2, f_8) == 0x8, "R7uObj_003964c4_value2.f_8");
#endif

typedef struct R7uObj_003964c4_ptr {
    GT_PTR32(void) f_0;
} R7uObj_003964c4_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003964c4_ptr, f_0) == 0x0, "R7uObj_003964c4_ptr.f_0");
#endif

typedef struct R7uObj_003964c4_ptr2 {
    s32 f_0;
} R7uObj_003964c4_ptr2;

_Static_assert(offsetof(R7uObj_003964c4_ptr2, f_0) == 0x0, "R7uObj_003964c4_ptr2.f_0");

typedef struct R7uObj_0039672c_object {
    GT_PTR32(void) f_0;
} R7uObj_0039672c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039672c_object, f_0) == 0x0, "R7uObj_0039672c_object.f_0");
#endif

typedef struct R7uObj_00396958_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
    GT_PTR32(void) f_18;
} R7uObj_00396958_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00396958_object, f_0) == 0x0, "R7uObj_00396958_object.f_0");
_Static_assert(offsetof(R7uObj_00396958_object, f_4) == 0x4, "R7uObj_00396958_object.f_4");
_Static_assert(offsetof(R7uObj_00396958_object, f_8) == 0x8, "R7uObj_00396958_object.f_8");
_Static_assert(offsetof(R7uObj_00396958_object, f_c) == 0xc, "R7uObj_00396958_object.f_c");
_Static_assert(offsetof(R7uObj_00396958_object, f_10) == 0x10, "R7uObj_00396958_object.f_10");
_Static_assert(offsetof(R7uObj_00396958_object, f_14) == 0x14, "R7uObj_00396958_object.f_14");
_Static_assert(offsetof(R7uObj_00396958_object, f_18) == 0x18, "R7uObj_00396958_object.f_18");
#endif

typedef struct R7uObj_00396958_object2 {
    u8 pad_0[12];
    s32 f_c;
    GT_PTR32(void) f_10;
    s32 f_14;
    GT_PTR32(void) f_18;
} R7uObj_00396958_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00396958_object2, f_c) == 0xc, "R7uObj_00396958_object2.f_c");
_Static_assert(offsetof(R7uObj_00396958_object2, f_10) == 0x10, "R7uObj_00396958_object2.f_10");
_Static_assert(offsetof(R7uObj_00396958_object2, f_14) == 0x14, "R7uObj_00396958_object2.f_14");
_Static_assert(offsetof(R7uObj_00396958_object2, f_18) == 0x18, "R7uObj_00396958_object2.f_18");
#endif

typedef struct R7uObj_00396958_tmp2 {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
} R7uObj_00396958_tmp2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00396958_tmp2, f_4) == 0x4, "R7uObj_00396958_tmp2.f_4");
#endif

typedef struct R7uObj_00396958_ptr2 {
    GT_PTR32(void) f_0;
} R7uObj_00396958_ptr2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00396958_ptr2, f_0) == 0x0, "R7uObj_00396958_ptr2.f_0");
#endif

typedef struct R7uObj_00396958_ptr {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_00396958_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00396958_ptr, f_0) == 0x0, "R7uObj_00396958_ptr.f_0");
_Static_assert(offsetof(R7uObj_00396958_ptr, f_4) == 0x4, "R7uObj_00396958_ptr.f_4");
_Static_assert(offsetof(R7uObj_00396958_ptr, f_8) == 0x8, "R7uObj_00396958_ptr.f_8");
#endif

typedef struct R7uObj_00396e20_object {
    GT_PTR32(void) f_0;
} R7uObj_00396e20_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00396e20_object, f_0) == 0x0, "R7uObj_00396e20_object.f_0");
#endif

typedef struct R7uObj_00397064_ptr {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u8 pad_10[4];
    u32 f_14;
    u32 f_18;
} R7uObj_00397064_ptr;

_Static_assert(offsetof(R7uObj_00397064_ptr, f_0) == 0x0, "R7uObj_00397064_ptr.f_0");
_Static_assert(offsetof(R7uObj_00397064_ptr, f_4) == 0x4, "R7uObj_00397064_ptr.f_4");
_Static_assert(offsetof(R7uObj_00397064_ptr, f_8) == 0x8, "R7uObj_00397064_ptr.f_8");
_Static_assert(offsetof(R7uObj_00397064_ptr, f_c) == 0xc, "R7uObj_00397064_ptr.f_c");
_Static_assert(offsetof(R7uObj_00397064_ptr, f_14) == 0x14, "R7uObj_00397064_ptr.f_14");
_Static_assert(offsetof(R7uObj_00397064_ptr, f_18) == 0x18, "R7uObj_00397064_ptr.f_18");

typedef struct R7uObj_00397064_ptr3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
    GT_PTR32(void) f_18;
} R7uObj_00397064_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00397064_ptr3, f_0) == 0x0, "R7uObj_00397064_ptr3.f_0");
_Static_assert(offsetof(R7uObj_00397064_ptr3, f_4) == 0x4, "R7uObj_00397064_ptr3.f_4");
_Static_assert(offsetof(R7uObj_00397064_ptr3, f_8) == 0x8, "R7uObj_00397064_ptr3.f_8");
_Static_assert(offsetof(R7uObj_00397064_ptr3, f_c) == 0xc, "R7uObj_00397064_ptr3.f_c");
_Static_assert(offsetof(R7uObj_00397064_ptr3, f_10) == 0x10, "R7uObj_00397064_ptr3.f_10");
_Static_assert(offsetof(R7uObj_00397064_ptr3, f_14) == 0x14, "R7uObj_00397064_ptr3.f_14");
_Static_assert(offsetof(R7uObj_00397064_ptr3, f_18) == 0x18, "R7uObj_00397064_ptr3.f_18");
#endif

typedef struct R7uObj_00397064_ptr2 {
    u32 f_0;
} R7uObj_00397064_ptr2;

_Static_assert(offsetof(R7uObj_00397064_ptr2, f_0) == 0x0, "R7uObj_00397064_ptr2.f_0");

typedef struct R7uObj_00397298_ptr {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u8 pad_10[4];
    u32 f_14;
    u32 f_18;
} R7uObj_00397298_ptr;

_Static_assert(offsetof(R7uObj_00397298_ptr, f_0) == 0x0, "R7uObj_00397298_ptr.f_0");
_Static_assert(offsetof(R7uObj_00397298_ptr, f_4) == 0x4, "R7uObj_00397298_ptr.f_4");
_Static_assert(offsetof(R7uObj_00397298_ptr, f_8) == 0x8, "R7uObj_00397298_ptr.f_8");
_Static_assert(offsetof(R7uObj_00397298_ptr, f_c) == 0xc, "R7uObj_00397298_ptr.f_c");
_Static_assert(offsetof(R7uObj_00397298_ptr, f_14) == 0x14, "R7uObj_00397298_ptr.f_14");
_Static_assert(offsetof(R7uObj_00397298_ptr, f_18) == 0x18, "R7uObj_00397298_ptr.f_18");

typedef struct R7uObj_00397298_ptr3 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
    GT_PTR32(void) f_18;
} R7uObj_00397298_ptr3;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00397298_ptr3, f_0) == 0x0, "R7uObj_00397298_ptr3.f_0");
_Static_assert(offsetof(R7uObj_00397298_ptr3, f_4) == 0x4, "R7uObj_00397298_ptr3.f_4");
_Static_assert(offsetof(R7uObj_00397298_ptr3, f_8) == 0x8, "R7uObj_00397298_ptr3.f_8");
_Static_assert(offsetof(R7uObj_00397298_ptr3, f_c) == 0xc, "R7uObj_00397298_ptr3.f_c");
_Static_assert(offsetof(R7uObj_00397298_ptr3, f_10) == 0x10, "R7uObj_00397298_ptr3.f_10");
_Static_assert(offsetof(R7uObj_00397298_ptr3, f_14) == 0x14, "R7uObj_00397298_ptr3.f_14");
_Static_assert(offsetof(R7uObj_00397298_ptr3, f_18) == 0x18, "R7uObj_00397298_ptr3.f_18");
#endif

typedef struct R7uObj_00397298_ptr2 {
    u32 f_0;
} R7uObj_00397298_ptr2;

_Static_assert(offsetof(R7uObj_00397298_ptr2, f_0) == 0x0, "R7uObj_00397298_ptr2.f_0");

typedef struct R7uObj_0039737c_object3 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
} R7uObj_0039737c_object3;

_Static_assert(offsetof(R7uObj_0039737c_object3, f_0) == 0x0, "R7uObj_0039737c_object3.f_0");
_Static_assert(offsetof(R7uObj_0039737c_object3, f_4) == 0x4, "R7uObj_0039737c_object3.f_4");
_Static_assert(offsetof(R7uObj_0039737c_object3, f_8) == 0x8, "R7uObj_0039737c_object3.f_8");
_Static_assert(offsetof(R7uObj_0039737c_object3, f_c) == 0xc, "R7uObj_0039737c_object3.f_c");

typedef struct R7uObj_0039737c_object2 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R7uObj_0039737c_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039737c_object2, f_0) == 0x0, "R7uObj_0039737c_object2.f_0");
_Static_assert(offsetof(R7uObj_0039737c_object2, f_4) == 0x4, "R7uObj_0039737c_object2.f_4");
_Static_assert(offsetof(R7uObj_0039737c_object2, f_8) == 0x8, "R7uObj_0039737c_object2.f_8");
_Static_assert(offsetof(R7uObj_0039737c_object2, f_c) == 0xc, "R7uObj_0039737c_object2.f_c");
#endif

typedef struct R7uObj_0039737c_ptr {
    GT_PTR32(void) f_0;
} R7uObj_0039737c_ptr;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039737c_ptr, f_0) == 0x0, "R7uObj_0039737c_ptr.f_0");
#endif

typedef struct R7uObj_003976e0_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} R7uObj_003976e0_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003976e0_object, f_0) == 0x0, "R7uObj_003976e0_object.f_0");
_Static_assert(offsetof(R7uObj_003976e0_object, f_4) == 0x4, "R7uObj_003976e0_object.f_4");
_Static_assert(offsetof(R7uObj_003976e0_object, f_8) == 0x8, "R7uObj_003976e0_object.f_8");
#endif

typedef struct R7uObj_003976e0_object2 {
    GT_PTR32(void) f_0;
} R7uObj_003976e0_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_003976e0_object2, f_0) == 0x0, "R7uObj_003976e0_object2.f_0");
#endif

typedef struct R7uObj_00397708_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R7uObj_00397708_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00397708_object, f_0) == 0x0, "R7uObj_00397708_object.f_0");
_Static_assert(offsetof(R7uObj_00397708_object, f_4) == 0x4, "R7uObj_00397708_object.f_4");
_Static_assert(offsetof(R7uObj_00397708_object, f_8) == 0x8, "R7uObj_00397708_object.f_8");
_Static_assert(offsetof(R7uObj_00397708_object, f_c) == 0xc, "R7uObj_00397708_object.f_c");
#endif

typedef struct R7uObj_00397708_object2 {
    GT_PTR32(void) f_0;
} R7uObj_00397708_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00397708_object2, f_0) == 0x0, "R7uObj_00397708_object2.f_0");
#endif

typedef struct R7uObj_0039773c_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R7uObj_0039773c_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039773c_object, f_0) == 0x0, "R7uObj_0039773c_object.f_0");
_Static_assert(offsetof(R7uObj_0039773c_object, f_4) == 0x4, "R7uObj_0039773c_object.f_4");
_Static_assert(offsetof(R7uObj_0039773c_object, f_8) == 0x8, "R7uObj_0039773c_object.f_8");
_Static_assert(offsetof(R7uObj_0039773c_object, f_c) == 0xc, "R7uObj_0039773c_object.f_c");
#endif

typedef struct R7uObj_0039773c_object2 {
    GT_PTR32(void) f_0;
} R7uObj_0039773c_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_0039773c_object2, f_0) == 0x0, "R7uObj_0039773c_object2.f_0");
#endif

typedef struct R7uObj_00397770_object {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} R7uObj_00397770_object;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00397770_object, f_0) == 0x0, "R7uObj_00397770_object.f_0");
_Static_assert(offsetof(R7uObj_00397770_object, f_4) == 0x4, "R7uObj_00397770_object.f_4");
_Static_assert(offsetof(R7uObj_00397770_object, f_8) == 0x8, "R7uObj_00397770_object.f_8");
_Static_assert(offsetof(R7uObj_00397770_object, f_c) == 0xc, "R7uObj_00397770_object.f_c");
#endif

typedef struct R7uObj_00397770_object2 {
    GT_PTR32(void) f_0;
} R7uObj_00397770_object2;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7uObj_00397770_object2, f_0) == 0x0, "R7uObj_00397770_object2.f_0");
#endif

extern s32 r7u_callee_0035c804(void *, s32);
extern u32 r7u_callee_003333ec(void *, u32, void *);
extern u32 r7u_callee_003897d0(void *, void *);
extern u32 r7u_data_003895c4;
extern u32 r7u_data_00571298;
extern u8 r7u_data_005712a4;
extern u8 r7u_str_0049bfe4[];
extern u8 r7u_str_0049bffc[];
extern void * r7u_callee2_00331f60(void *);
extern void * r7u_callee2_0035c804(void *, s32);
extern void * r7u_callee2_0036041c(void *);
extern void * r7u_callee2_0038ff38(void *, void *, void *, void *);
extern void * r7u_callee2_003907fc(void *, void *, void *, void *);
extern void * r7u_callee2_00390d30(void *, void *, void *, void *);
extern void * r7u_callee3_0038ff38(void *, s32, void *, void *);
extern void * r7u_callee3_00390d30(void *, s32, void *, void *);
extern void * r7u_callee_000c3f64(void);
extern void * r7u_callee_000c6548(void);
extern void * r7u_callee_000c7fd4(void);
extern void * r7u_callee_00112474(void);
extern void * r7u_callee_00257c20(u32, u32);
extern void * r7u_callee_00331da0(u32);
extern void * r7u_callee_00332170(void *, void *, s32);
extern void * r7u_callee_0035b100(void *);
extern void * r7u_callee_0035b174(void *);
extern void * r7u_callee_0035e344(s32);
extern void * r7u_callee_00375998(void *, u32, void *);
extern void * r7u_callee_003895d8(void *, void *, s32, void *, void *);
extern void * r7u_callee_0038a6c0(void *, void *, void *, s32);
extern void * r7u_callee_0038b080(void *);
extern void * r7u_callee_0038eaa4(void *, void *, void *);
extern void * r7u_callee_0038f430(void *, void *, void *, s32);
extern void * r7u_callee_0038ff38(void *, s32, void *, void *);
extern void * r7u_callee_00390000(void *, void *);
extern void * r7u_callee_00390288(void *, void *, s32);
extern void * r7u_callee_003907fc(void *, s32, void *, void *);
extern void * r7u_callee_003908fc(void *, void *);
extern void * r7u_callee_00390d30(void *, s32, void *, void *);
extern void * r7u_callee_00390df8(void *, void *);
extern void * r7u_callee_003964c4(void *, void *, void *, s32);
extern GT_PTR32(void) r7u_ptr_004b3440;
extern GT_PTR32(void) r7u_ptr_004badf8;
extern GT_PTR32(void) r7u_ptr_004bb458;
extern GT_PTR32(void) r7u_ptr_004bb5e8;
extern GT_PTR32(void) r7u_ptr_004bb654;
extern GT_PTR32(void) r7u_ptr_004bbbc8;
extern GT_PTR32(void) r7u_ptr_004bbbe0;
extern GT_PTR32(void) r7u_ptr_004bbbf8;
extern GT_PTR32(void) r7u_ptr_004bbca8;
extern GT_PTR32(void) r7u_ptr_004bbcc0;
extern GT_PTR32(void) r7u_ptr_004bbce0;
extern GT_PTR32(void) r7u_ptr_004bbd90;
extern GT_PTR32(void) r7u_ptr_004bbf08;
extern GT_PTR32(void) r7u_ptr_004bef78;
extern GT_PTR32(void) r7u_ptr_004bf660;
extern GT_PTR32(void) r7u_ptr_004c0200;
extern GT_PTR32(void) r7u_ptr_004c0250;
extern GT_PTR32(void) r7u_ptr_004c0264;
extern GT_PTR32(void) r7u_ptr_004c2838;
extern GT_PTR32(void) r7u_ptr_004c2850;
extern GT_PTR32(void) r7u_ptr_004d30f8;
extern GT_PTR32(void) r7u_ptr_004d3118;
extern void r7u_callee2_00257a78(void *, void *);
extern void r7u_callee2_00331254(s32);
extern void r7u_callee_00059d70(void *);
extern void r7u_callee_00061e94(void *);
extern void r7u_callee_00062388(void *);
extern void r7u_callee_000788e8(void *);
extern void r7u_callee_00084370(void *, void *, void *, void *);
extern void r7u_callee_00085a14(void *, void *);
extern void r7u_callee_00085bb4(void *, void *);
extern void r7u_callee_00085d4c(void *, void *);
extern void r7u_callee_00086600(void *);
extern void r7u_callee_00086c24(void *);
extern void r7u_callee_0008ea7c(void *);
extern void r7u_callee_0008fa2c(void *);
extern void r7u_callee_0008ff7c(void *);
extern void r7u_callee_00090444(void *);
extern void r7u_callee_00092cb0(void *);
extern void r7u_callee_0009a258(void *, void *);
extern void r7u_callee_0009b1dc(void *, void *, void *, void *, u32, u32);
extern void r7u_callee_000ac418(void *, void *, void *);
extern void r7u_callee_000acc18(void *);
extern void r7u_callee_000ad1d4(void *);
extern void r7u_callee_000ee728(void *);
extern void r7u_callee_000eeaf8(void *);
extern void r7u_callee_000f5970(void *, void *);
extern void r7u_callee_000f6158(void *, void *);
extern void r7u_callee_0010b1b0(void *);
extern void r7u_callee_001130e0(void *, s32);
extern void r7u_callee_001147bc(void *);
extern void r7u_callee_00127e4c(void *);
extern void r7u_callee_002579ec(void *);
extern void r7u_callee_00257a78(void *, void *);
extern void r7u_callee_00257ab8(void *, void *);
extern void r7u_callee_00265b3c(void *);
extern void r7u_callee_00265d68(void *);
extern void r7u_callee_002704f0(void *, void *, void *);
extern void r7u_callee_002785c8(void *, void *);
extern u32 r7u_callee_002794e4(void *);
extern void r7u_callee_00294220(void *, void *);
extern void r7u_callee_002cc23c(void);
extern void r7u_callee_002f35a0(void);
extern void r7u_callee_00300d98(void *, s32, s32, s32);
extern void r7u_callee_0031e5c8(void *);
extern void r7u_callee_0031ea74(void *);
extern void r7u_callee_003304b0(void *);
extern void r7u_callee_00332018(void *, u32, u32);
extern void r7u_callee_00356ddc(void *);
extern void r7u_callee_00356edc(void *);
extern void r7u_callee_0035b2b8(void *, void *, void *, void *);
extern void r7u_callee_00375a88(void *, void *, void *);
extern void r7u_callee_0038a380(void *, void *, void *);
extern void r7u_callee_0038a4e0(void *, void *, void *);
extern void r7u_callee_0038a998(void *, u32);
extern void r7u_callee_0038aa8c(void *, u32);
extern void r7u_callee_0038ad84(void *);
extern void r7u_callee_0038be44(u32, u32, void *);
extern void r7u_callee_0038c024(void *, void *);
extern void r7u_callee_0038c7c4(void *);
extern void r7u_callee_0038cda0(void *, void *, void *);
extern void r7u_callee_0038e790(void *, s32, s32, void *);
extern void r7u_callee_0038e850(void *, s32, s32, void *);
extern void r7u_callee_0038e9a0(void);
extern void r7u_callee_0038ea3c(void *, void *);
extern void r7u_callee_0038ec28(void *, void *);
extern void r7u_callee_0038edb0(void *, void *);
extern void r7u_callee_0038ee58(void *, void *, void *);
extern void r7u_callee_0038fcd8(void *, void *, void *);
extern void r7u_callee_003903a0(void);
extern void r7u_callee_003911fc(void *, void *);
extern void r7u_callee_003912a8(void *, void *, void *);
extern void r7u_callee_003913b4(void *, void *);
extern void r7u_callee_00392974(void *, void *, void *);
extern void r7u_callee_00393820(void *, void *, void *);
extern void r7u_callee_00395d6c(void);

R7uObj_0038b2b4_object *r7u_std_0038b2b4(R7uObj_0038b2b4_object *object, u32 value2, void *value3, void *value4, void *value5);
R7uObj_0038eaa4_object *r7u_std_0038eaa4(R7uObj_0038eaa4_object *object, R7uObj_0038eaa4_object2 *object2, R7uObj_0038eaa4_object3 *object3);
R7uObj_0038ff38_tmp2 *r7u_std_0038ff38(R7uObj_0038ff38_value *value, u8 *value2, R7uObj_0038ff38_value3 *value3, R7uObj_0038ff38_object4 *object4);
R7uObj_003900d8_tmp *r7u_std_003900d8(R7uObj_003900d8_value *value, R7uObj_003900d8_value2 *value2, R7uObj_003900d8_object3 *object3);
R7uObj_00390540_object *r7u_std_00390540(R7uObj_00390540_object *object, s32 value2, u32 value3, R7uObj_00390540_object4 *object4, u8 *value5);
R7uObj_00390a58_tmp2 *r7u_std_00390a58(R7uObj_00390a58_value *value, R7uObj_00390a58_value2 *value2, R7uObj_00390a58_object3 *object3);
R7uObj_00390d30_tmp *r7u_std_00390d30(R7uObj_00390d30_value *value, u8 *value2, R7uObj_00390d30_value3 *value3, R7uObj_00390d30_object4 *object4);
R7uObj_00390ed0_tmp *r7u_std_00390ed0(R7uObj_00390ed0_value *value, R7uObj_00390ed0_value2 *value2, R7uObj_00390ed0_object3 *object3);
R7uObj_00391484_object *r7u_std_00391484(R7uObj_00391484_object *object, void *value2, R7uObj_00391484_object3 *object3);
R7uObj_003917d8_object *r7u_std_003917d8(R7uObj_003917d8_object *object, R7uObj_003917d8_object2 *object2);
R7uObj_00396958_object *r7u_std_00396958(R7uObj_00396958_object *object, R7uObj_00396958_object2 *object2);
s32 r7u_std_00389750(R7uObj_00389750_object *object, s32 value2, s32 value3, u8 *value4);
s32 r7u_std_0038fbcc(R7uObj_0038fbcc_object *object, s8 value2, u32 value3);
u32 *r7u_std_0038cdb0(R7uObj_0038cdb0_value *value, u32 *object2, u32 *object3);
u32 r7u_std_0038b080(R7uObj_0038b080_object *object);
u32 r7u_std_0038f734(R7uObj_0038f734_object *object);
u32 r7u_std_00393488(u8 *value, s32 value2);
u32 r7u_std_0039373c(u8 *value, s32 value2);
u32 r7u_std_003954e4(u8 *value, s32 value2);
u32 r7u_std_0039672c(R7uObj_0039672c_object *object);
u64 r7u_std_00390000(R7uObj_00390000_value *value, R7uObj_00390000_object2 *object2);
u64 r7u_std_003908fc(R7uObj_003908fc_value *value, R7uObj_003908fc_object2 *object2);
u64 r7u_std_00390df8(R7uObj_00390df8_value *value, R7uObj_00390df8_object2 *object2);
u8 *r7u_std_003895d8(u8 *value, u8 *value2, u8 *value3, u8 *value4, R7uCode object5);
u8 *r7u_std_0039337c(R7uObj_0039337c_object *object);
u8 *r7u_std_00393408(R7uObj_00393408_object *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8);
u8 *r7u_std_00393538(R7uObj_00393538_value *value);
u8 *r7u_std_0039358c(R7uObj_0039358c_value *value);
u8 *r7u_std_003955a4(R7uObj_003955a4_value *value);
void *r7u_std_003897d0(void *value, void *object2);
void *r7u_std_0038a6c0(R7uObj_0038a6c0_object *object, R7uObj_0038a6c0_value2 *value2, void *value3, s32 value4);
void *r7u_std_0038f430(R7uObj_0038f430_object *object, R7uObj_0038f430_value2 *value2, void *value3, s32 value4);
void *r7u_std_0038fab0(R7uObj_0038fab0_value *value, R7uObj_0038fab0_object2 *object2);
void *r7u_std_0038fae8(R7uObj_0038fae8_value *value, R7uObj_0038fae8_object2 *object2);
void *r7u_std_0038fd94(R7uObj_0038fd94_value *value, R7uObj_0038fd94_object2 *object2);
void *r7u_std_0038fe98(R7uObj_0038fe98_value *value, R7uObj_0038fe98_object2 *object2);
void *r7u_std_003907fc(R7uObj_003907fc_value *value, u8 *value2, R7uObj_003907fc_value3 *value3, R7uObj_003907fc_object4 *object4);
void *r7u_std_003964c4(R7uObj_003964c4_object *object, R7uObj_003964c4_value2 *value2, void *value3, s32 value4);
void fn_str_basic_string_erase_00395e48(R7uObj_00395e48_object *object, u32 value2);
void r7u_std_00389470(void *value, u32 value2, u32 value3, u32 value4);
void r7u_std_00389810(void *value, u32 value2, void *value3);
void r7u_std_00389a64(u32 value, R7uObj_00389a64_object2 *object2, u32 value3, float fvalue4);
u32 r7u_std_0038a080(R7uObj_0038a080_object *object, u32 value2, u32 value3, float fvalue4);
void r7u_std_0038a0d8(R7uObj_0038a0d8_object *object);
void r7u_std_0038a360(R7uObj_0038a360_object *object, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10);
void r7u_std_0038a65c(u32 value, R7uObj_0038a65c_object2 *object2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10);
void r7u_std_0038ab80(R7uObj_0038ab80_value *value, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10);
void r7u_std_0038acac(R7uObj_0038acac_value *value, void *value2);
void r7u_std_0038ad98(R7uObj_0038ad98_value *value);
void r7u_std_0038b680(R7uObj_0038b680_value *value, void *value2);
void r7u_std_0038be44(R7uObj_0038be44_value *value, void *value2);
void r7u_std_0038bf64(R7uObj_0038bf64_object *object);
void r7u_std_0038c5cc(u8 *value);
void r7u_std_0038c7f8(R7uObj_0038c7f8_object *object);
void r7u_std_0038e850(u8 *value, s32 value2, s32 value3, R7uObj_0038e850_object4 *object4);
void r7u_std_0038e9a0(u8 *value, s32 value2);
void r7u_std_0038ea3c(R7uObj_0038ea3c_object *object, R7uObj_0038ea3c_object2 *object2);
void r7u_std_0038ec28(R7uObj_0038ec28_object *object, float *object2);
void r7u_std_0038ed1c(void *value, u32 *object2);
void r7u_std_0038edb0(R7uObj_0038edb0_object *object, u32 *object2);
void r7u_std_0038ee58(R7uObj_0038ee58_object *object, float *object2, float *object3);
void r7u_std_0038ef48(R7uObj_0038ef48_object *object, void *value2, u8 *value3);
void r7u_std_0038f55c(u32 value, R7uObj_0038f55c_value2 *value2);
void r7u_std_0039032c(R7uObj_0039032c_object *object, R7uObj_0039032c_object2 *object2);
void r7u_std_00391080(u32 value, R7uObj_00391080_value2 *value2);
void r7u_std_00391120(u32 value, R7uObj_00391120_value2 *value2);
void r7u_std_003911fc(R7uObj_003911fc_object *object, u8 *value2);
void r7u_std_003918a8(R7uObj_003918a8_object *object, R7uObj_003918a8_object2 *object2);
void r7u_std_00392584(u32 value, R7uObj_00392584_value2 *value2);
void r7u_std_0039279c(u32 value, R7uObj_0039279c_object2 *object2, u32 value3, float fvalue4);
void r7u_std_0039288c(R7uObj_0039288c_object *object, s32 *object2);
void r7u_std_00392b54(R7uObj_00392b54_value *value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, u32 value7, u32 value8);
void r7u_std_003933e0(R7uObj_003933e0_object *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10);
void r7u_std_00393510(R7uObj_00393510_value *value, u32 value2);
void r7u_std_00393564(R7uObj_00393564_value *value, u32 value2);
void r7u_std_00393610(R7uObj_00393610_value *value);
void r7u_std_0039374c(R7uObj_0039374c_value *value, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10);
void r7u_std_00393770(R7uObj_00393770_value *value, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10);
void r7u_std_00393794(R7uObj_00393794_value *value, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10);
void r7u_std_003937b8(R7uObj_003937b8_value *value, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10);
void r7u_std_003937dc(R7uObj_003937dc_value *value, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10);
void r7u_std_00393820(R7uObj_00393820_object *object, R7uObj_00393820_object2 *object2, u32 value3);
void r7u_std_00393de0(R7uObj_00393de0_value *value, R7uObj_00393de0_object2 *object2);
void r7u_std_00393f58(R7uObj_00393f58_value *value, R7uObj_00393f58_object2 *object2);
void r7u_std_003947b8(R7uObj_003947b8_object *object);
void r7u_std_003949a8(R7uObj_003949a8_object *object);
void r7u_std_00394b8c(R7uObj_00394b8c_object *object);
void r7u_std_00394d98(R7uObj_00394d98_object *object);
void r7u_std_00394fb8(R7uObj_00394fb8_object *object);
void r7u_std_00395268(R7uObj_00395268_object *object);
void r7u_std_003954f4(R7uObj_003954f4_value *value, u32 value2);
void r7u_std_003955d0(R7uObj_003955d0_value *value, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10);
void r7u_std_003955f4(R7uObj_003955f4_value *value, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10);
void r7u_std_00395618(R7uObj_00395618_object *object);
void r7u_std_003957fc(R7uObj_003957fc_value *value, R7uObj_003957fc_object2 *object2);
void r7u_std_00395ed0(R7uObj_00395ed0_object *object);
void r7u_std_00396258(R7uObj_00396258_object *object);
void r7u_std_00396e20(R7uObj_00396e20_object *object);
void r7u_std_00397064(u32 value, u32 *object2, u32 *object3);
void r7u_std_00397298(u32 value, u32 *object2, u32 *object3);
void r7u_std_0039737c(u32 value, R7uObj_0039737c_object2 *object2, R7uObj_0039737c_object3 *object3);
void r7u_std_003976e0(R7uObj_003976e0_object *object, R7uObj_003976e0_object2 *object2);
void r7u_std_00397708(R7uObj_00397708_object *object, R7uObj_00397708_object2 *object2);
void r7u_std_0039773c(R7uObj_0039773c_object *object, R7uObj_0039773c_object2 *object2);
void r7u_std_00397770(R7uObj_00397770_object *object, R7uObj_00397770_object2 *object2);
#endif
