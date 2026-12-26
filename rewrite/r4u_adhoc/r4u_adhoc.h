/* GT PSP EBOOT (EU UCES01245 v2.00) - Range 4u adhoc helpers. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef GT_R4U_ADHOC_H
#define GT_R4U_ADHOC_H
#include "../include/gt_types.h"

typedef void (*R4uCode)(void);

typedef struct R4uObj_002402dc_object R4uObj_002402dc_object;
typedef struct R4uObj_00240460_object R4uObj_00240460_object;
typedef struct R4uObj_0024049c_object R4uObj_0024049c_object;
typedef struct R4uObj_002404fc_object R4uObj_002404fc_object;
typedef struct R4uObj_0024055c_value R4uObj_0024055c_value;
typedef struct R4uObj_00240598_value R4uObj_00240598_value;
typedef struct R4uObj_002405f4_value R4uObj_002405f4_value;
typedef struct R4uObj_00240614_value R4uObj_00240614_value;
typedef struct R4uObj_00240710_value R4uObj_00240710_value;
typedef struct R4uObj_0024084c_object2 R4uObj_0024084c_object2;
typedef struct R4uObj_0024084c_value R4uObj_0024084c_value;
typedef struct R4uObj_0024084c_ptr R4uObj_0024084c_ptr;
typedef struct R4uObj_002409f8_obj1 R4uObj_002409f8_obj1;
typedef struct R4uObj_002409f8_object4 R4uObj_002409f8_object4;
typedef struct R4uObj_002409f8_ptr R4uObj_002409f8_ptr;
typedef struct R4uObjNest_00240adc_1 R4uObjNest_00240adc_1;
typedef struct R4uObj_00240b64_object4 R4uObj_00240b64_object4;
typedef struct R4uObj_00240b64_ptr R4uObj_00240b64_ptr;
typedef struct R4uObj_00240c28_value2 R4uObj_00240c28_value2;
typedef struct R4uObj_00240c28_object R4uObj_00240c28_object;
typedef struct R4uObj_00240e1c_object4 R4uObj_00240e1c_object4;
typedef struct R4uObj_00240e1c_object R4uObj_00240e1c_object;
typedef struct R4uObj_00240e1c_ptr R4uObj_00240e1c_ptr;
typedef struct R4uObj_00240f5c_object4 R4uObj_00240f5c_object4;
typedef struct R4uObj_00240f5c_object R4uObj_00240f5c_object;
typedef struct R4uObj_00240f5c_ptr R4uObj_00240f5c_ptr;
typedef struct R4uObj_00241144_object R4uObj_00241144_object;
typedef struct R4uObj_00241188_object R4uObj_00241188_object;
typedef struct R4uObj_00241330_object4 R4uObj_00241330_object4;
typedef struct R4uObj_00241330_ptr R4uObj_00241330_ptr;
typedef struct R4uObj_00242f64_object3 R4uObj_00242f64_object3;
typedef struct R4uObj_00242f64_ptr R4uObj_00242f64_ptr;
typedef struct R4uObj_002430a8_object3 R4uObj_002430a8_object3;
typedef struct R4uObj_002430a8_ptr R4uObj_002430a8_ptr;
typedef struct R4uObj_002431a0_object3 R4uObj_002431a0_object3;
typedef struct R4uObj_002431a0_ptr R4uObj_002431a0_ptr;
typedef struct R4uObj_00243294_object3 R4uObj_00243294_object3;
typedef struct R4uObj_00243294_ptr R4uObj_00243294_ptr;
typedef struct R4uObj_002433d0_object2 R4uObj_002433d0_object2;
typedef struct R4uObj_00243638_obj1 R4uObj_00243638_obj1;
typedef struct R4uObj_00243638_obj12 R4uObj_00243638_obj12;
typedef struct R4uObj_00243638_object3 R4uObj_00243638_object3;
typedef struct R4uObj_00243638_ptr2 R4uObj_00243638_ptr2;
typedef struct R4uObjNest_00243638_1 R4uObjNest_00243638_1;
typedef struct R4uFrame_002402dc R4uFrame_002402dc;
typedef struct R4uVt_002402dc_object R4uVt_002402dc_object;
typedef struct R4uVt_0024084c_ptr R4uVt_0024084c_ptr;
typedef struct R4uFrame_002409f8 R4uFrame_002409f8;
typedef struct R4uVt_002409f8_obj1 R4uVt_002409f8_obj1;
typedef struct R4uVt_002409f8_ptr R4uVt_002409f8_ptr;
typedef struct R4uFrame_00240adc R4uFrame_00240adc;
typedef struct R4uFrame_00240b64 R4uFrame_00240b64;
typedef struct R4uVt_00240b64_ptr R4uVt_00240b64_ptr;
typedef struct R4uFrame_00240c28 R4uFrame_00240c28;
typedef struct R4uFrame_00240c7c R4uFrame_00240c7c;
typedef struct R4uFrame_00240ccc R4uFrame_00240ccc;
typedef struct R4uFrame_00240d1c R4uFrame_00240d1c;
typedef struct R4uFrame_00240d9c R4uFrame_00240d9c;
typedef struct R4uFrame_00240e1c R4uFrame_00240e1c;
typedef struct R4uVt_00240e1c_object R4uVt_00240e1c_object;
typedef struct R4uVt_00240e1c_ptr R4uVt_00240e1c_ptr;
typedef struct R4uFrame_00240f5c R4uFrame_00240f5c;
typedef struct R4uVt_00240f5c_object R4uVt_00240f5c_object;
typedef struct R4uVt_00240f5c_ptr R4uVt_00240f5c_ptr;
typedef struct R4uFrame_00241188 R4uFrame_00241188;
typedef struct R4uVt_00241188_object R4uVt_00241188_object;
typedef struct R4uFrame_00241330 R4uFrame_00241330;
typedef struct R4uVt_00241330_ptr R4uVt_00241330_ptr;
typedef struct R4uFrame_00241404 R4uFrame_00241404;
typedef struct R4uFrame_00241530 R4uFrame_00241530;
typedef struct R4uFrame_0024165c R4uFrame_0024165c;
typedef struct R4uFrame_00241788 R4uFrame_00241788;
typedef struct R4uFrame_002418b4 R4uFrame_002418b4;
typedef struct R4uFrame_002419e0 R4uFrame_002419e0;
typedef struct R4uFrame_00241b0c R4uFrame_00241b0c;
typedef struct R4uFrame_00241c38 R4uFrame_00241c38;
typedef struct R4uFrame_00241d64 R4uFrame_00241d64;
typedef struct R4uFrame_00241e90 R4uFrame_00241e90;
typedef struct R4uFrame_00241fbc R4uFrame_00241fbc;
typedef struct R4uFrame_002420e8 R4uFrame_002420e8;
typedef struct R4uFrame_00242214 R4uFrame_00242214;
typedef struct R4uFrame_00242340 R4uFrame_00242340;
typedef struct R4uFrame_0024246c R4uFrame_0024246c;
typedef struct R4uFrame_00242598 R4uFrame_00242598;
typedef struct R4uFrame_002426c4 R4uFrame_002426c4;
typedef struct R4uFrame_002427f0 R4uFrame_002427f0;
typedef struct R4uFrame_0024291c R4uFrame_0024291c;
typedef struct R4uFrame_00242a48 R4uFrame_00242a48;
typedef struct R4uFrame_00242b74 R4uFrame_00242b74;
typedef struct R4uFrame_00242ca0 R4uFrame_00242ca0;
typedef struct R4uFrame_00242dcc R4uFrame_00242dcc;
typedef struct R4uFrame_00242f64 R4uFrame_00242f64;
typedef struct R4uVt_00242f64_ptr R4uVt_00242f64_ptr;
typedef struct R4uFrame_002430a8 R4uFrame_002430a8;
typedef struct R4uVt_002430a8_ptr R4uVt_002430a8_ptr;
typedef struct R4uFrame_002431a0 R4uFrame_002431a0;
typedef struct R4uVt_002431a0_ptr R4uVt_002431a0_ptr;
typedef struct R4uFrame_00243294 R4uFrame_00243294;
typedef struct R4uVt_00243294_ptr R4uVt_00243294_ptr;
typedef struct R4uFrame_002433d0 R4uFrame_002433d0;
typedef struct R4uFrame_00243638 R4uFrame_00243638;
typedef struct R4uVt_00243638_tmp6 R4uVt_00243638_tmp6;
typedef struct R4uVt_00243638_tmp2 R4uVt_00243638_tmp2;
typedef struct R4uVt_00243638_ptr2 R4uVt_00243638_ptr2;

struct R4uFrame_002402dc {
    u8 f_20;
    u8 f_1f[3];
    GT_PTR32(u8) f_1c[3];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_002402dc, f_20) == 0x0, "R4uFrame_002402dc.f_20");
_Static_assert(offsetof(R4uFrame_002402dc, f_1f) == 0x1, "R4uFrame_002402dc.f_1f");
_Static_assert(offsetof(R4uFrame_002402dc, f_1c) == 0x4, "R4uFrame_002402dc.f_1c");
#endif

typedef void (*R4uFp_002402dc_ptr)(void *, void *);

struct R4uVt_002402dc_object {
    u8 pad_0[264];
    GT_FNPTR32(R4uFp_002402dc_ptr) f_108;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_002402dc_object, f_108) == 0x108, "R4uVt_002402dc_object.f_108");
#endif

typedef s32 (*R4uVfn_0024084c_1)(void *);

typedef void * (*R4uVfn_0024084c_2)(void *, u32);

struct R4uVt_0024084c_ptr {
    u8 pad_0[216];
    GT_FNPTR32(R4uVfn_0024084c_1) f_d8;
    GT_FNPTR32(R4uVfn_0024084c_2) f_dc;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0024084c_ptr, f_d8) == 0xd8, "R4uVt_0024084c_ptr.f_d8");
_Static_assert(offsetof(R4uVt_0024084c_ptr, f_dc) == 0xdc, "R4uVt_0024084c_ptr.f_dc");
#endif

struct R4uFrame_002409f8 {
    GT_PTR32(R4uObj_002409f8_obj1) f_30[4];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_002409f8, f_30) == 0x0, "R4uFrame_002409f8.f_30");
#endif

typedef void (*R4uFp_002409f8_ptr2)(void *, u32, u32, u32);

typedef u32 (*R4uVfn_002409f8_1)(void *, u32);

typedef u32 (*R4uVfn_002409f8_2)(void *);

struct R4uVt_002409f8_obj1 {
    u8 pad_0[224];
    GT_FNPTR32(R4uFp_002409f8_ptr2) f_e0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_002409f8_obj1, f_e0) == 0xe0, "R4uVt_002409f8_obj1.f_e0");
#endif

struct R4uVt_002409f8_ptr {
    u8 pad_0[216];
    GT_FNPTR32(R4uVfn_002409f8_2) f_d8;
    GT_FNPTR32(R4uVfn_002409f8_1) f_dc;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_002409f8_ptr, f_d8) == 0xd8, "R4uVt_002409f8_ptr.f_d8");
_Static_assert(offsetof(R4uVt_002409f8_ptr, f_dc) == 0xdc, "R4uVt_002409f8_ptr.f_dc");
#endif

struct R4uFrame_00240adc {
    GT_PTR32(R4uObjNest_00240adc_1) f_20;
    u32 f_1c[3];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00240adc, f_20) == 0x0, "R4uFrame_00240adc.f_20");
_Static_assert(offsetof(R4uFrame_00240adc, f_1c) == 0x4, "R4uFrame_00240adc.f_1c");
#endif

struct R4uFrame_00240b64 {
    s32 f_30[4];
};
_Static_assert(offsetof(R4uFrame_00240b64, f_30) == 0x0, "R4uFrame_00240b64.f_30");

typedef u32 (*R4uVfn_00240b64_1)(void *);

struct R4uVt_00240b64_ptr {
    u8 pad_0[60];
    GT_FNPTR32(R4uVfn_00240b64_1) f_3c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00240b64_ptr, f_3c) == 0x3c, "R4uVt_00240b64_ptr.f_3c");
#endif

struct R4uFrame_00240c28 {
    u8 f_20[16];
};
_Static_assert(offsetof(R4uFrame_00240c28, f_20) == 0x0, "R4uFrame_00240c28.f_20");

struct R4uFrame_00240c7c {
    GT_PTR32(void) f_20[4];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00240c7c, f_20) == 0x0, "R4uFrame_00240c7c.f_20");
#endif

struct R4uFrame_00240ccc {
    GT_PTR32(void) f_20[4];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00240ccc, f_20) == 0x0, "R4uFrame_00240ccc.f_20");
#endif

struct R4uFrame_00240d1c {
    GT_PTR32(void) f_30[4];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00240d1c, f_30) == 0x0, "R4uFrame_00240d1c.f_30");
#endif

struct R4uFrame_00240d9c {
    GT_PTR32(void) f_30[4];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00240d9c, f_30) == 0x0, "R4uFrame_00240d9c.f_30");
#endif

struct R4uFrame_00240e1c {
    u32 f_30;
    u32 f_2c[3];
};
_Static_assert(offsetof(R4uFrame_00240e1c, f_30) == 0x0, "R4uFrame_00240e1c.f_30");
_Static_assert(offsetof(R4uFrame_00240e1c, f_2c) == 0x4, "R4uFrame_00240e1c.f_2c");

typedef u32 (*R4uVfn_00240e1c_1)(void *);

typedef void * (*R4uVfn_00240e1c_2)(void *, u32);

typedef s32 (*R4uVfn_00240e1c_3)(void *);

struct R4uVt_00240e1c_object {
    u8 pad_0[216];
    GT_FNPTR32(R4uVfn_00240e1c_1) f_d8;
    GT_FNPTR32(R4uVfn_00240e1c_2) f_dc;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00240e1c_object, f_d8) == 0xd8, "R4uVt_00240e1c_object.f_d8");
_Static_assert(offsetof(R4uVt_00240e1c_object, f_dc) == 0xdc, "R4uVt_00240e1c_object.f_dc");
#endif

struct R4uVt_00240e1c_ptr {
    u8 pad_0[216];
    GT_FNPTR32(R4uVfn_00240e1c_3) f_d8;
    GT_FNPTR32(R4uVfn_00240e1c_2) f_dc;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00240e1c_ptr, f_d8) == 0xd8, "R4uVt_00240e1c_ptr.f_d8");
_Static_assert(offsetof(R4uVt_00240e1c_ptr, f_dc) == 0xdc, "R4uVt_00240e1c_ptr.f_dc");
#endif

struct R4uFrame_00240f5c {
    u32 f_30;
    u32 f_2c[3];
};
_Static_assert(offsetof(R4uFrame_00240f5c, f_30) == 0x0, "R4uFrame_00240f5c.f_30");
_Static_assert(offsetof(R4uFrame_00240f5c, f_2c) == 0x4, "R4uFrame_00240f5c.f_2c");

typedef u32 (*R4uVfn_00240f5c_1)(void *);

typedef void * (*R4uVfn_00240f5c_2)(void *, u32);

typedef s32 (*R4uVfn_00240f5c_3)(void *);

struct R4uVt_00240f5c_object {
    u8 pad_0[216];
    GT_FNPTR32(R4uVfn_00240f5c_1) f_d8;
    GT_FNPTR32(R4uVfn_00240f5c_2) f_dc;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00240f5c_object, f_d8) == 0xd8, "R4uVt_00240f5c_object.f_d8");
_Static_assert(offsetof(R4uVt_00240f5c_object, f_dc) == 0xdc, "R4uVt_00240f5c_object.f_dc");
#endif

struct R4uVt_00240f5c_ptr {
    u8 pad_0[216];
    GT_FNPTR32(R4uVfn_00240f5c_3) f_d8;
    GT_FNPTR32(R4uVfn_00240f5c_2) f_dc;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00240f5c_ptr, f_d8) == 0xd8, "R4uVt_00240f5c_ptr.f_d8");
_Static_assert(offsetof(R4uVt_00240f5c_ptr, f_dc) == 0xdc, "R4uVt_00240f5c_ptr.f_dc");
#endif

struct R4uFrame_00241188 {
    u8 f_30;
    u8 f_2f[3];
    GT_PTR32(u8) f_2c;
    GT_PTR32(void) f_28;
    u32 f_24;
    GT_PTR32(void) f_20;
    u32 f_1c;
    u8 pad_end[8];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00241188, f_30) == 0x0, "R4uFrame_00241188.f_30");
_Static_assert(offsetof(R4uFrame_00241188, f_2f) == 0x1, "R4uFrame_00241188.f_2f");
_Static_assert(offsetof(R4uFrame_00241188, f_2c) == 0x4, "R4uFrame_00241188.f_2c");
_Static_assert(offsetof(R4uFrame_00241188, f_28) == 0x8, "R4uFrame_00241188.f_28");
_Static_assert(offsetof(R4uFrame_00241188, f_24) == 0xc, "R4uFrame_00241188.f_24");
_Static_assert(offsetof(R4uFrame_00241188, f_20) == 0x10, "R4uFrame_00241188.f_20");
_Static_assert(offsetof(R4uFrame_00241188, f_1c) == 0x14, "R4uFrame_00241188.f_1c");
#endif

typedef void (*R4uFp_00241188_ptr)(void *, void *);

struct R4uVt_00241188_object {
    u8 pad_0[264];
    GT_FNPTR32(R4uFp_00241188_ptr) f_108;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00241188_object, f_108) == 0x108, "R4uVt_00241188_object.f_108");
#endif

struct R4uFrame_00241330 {
    u8 f_20[4];
    s32 f_1c;
    GT_PTR32(u8) f_18[2];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00241330, f_20) == 0x0, "R4uFrame_00241330.f_20");
_Static_assert(offsetof(R4uFrame_00241330, f_1c) == 0x4, "R4uFrame_00241330.f_1c");
_Static_assert(offsetof(R4uFrame_00241330, f_18) == 0x8, "R4uFrame_00241330.f_18");
#endif

typedef void (*R4uVfn_00241330_1)(void *, void *);

struct R4uVt_00241330_ptr {
    u8 pad_0[12];
    GT_FNPTR32(R4uVfn_00241330_1) f_c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00241330_ptr, f_c) == 0xc, "R4uVt_00241330_ptr.f_c");
#endif

struct R4uFrame_00241404 {
    u8 f_40[4];
    GT_PTR32(void) f_3c;
    u8 f_38[4];
    s32 f_34;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00241404, f_40) == 0x0, "R4uFrame_00241404.f_40");
_Static_assert(offsetof(R4uFrame_00241404, f_3c) == 0x4, "R4uFrame_00241404.f_3c");
_Static_assert(offsetof(R4uFrame_00241404, f_38) == 0x8, "R4uFrame_00241404.f_38");
_Static_assert(offsetof(R4uFrame_00241404, f_34) == 0xc, "R4uFrame_00241404.f_34");
#endif

struct R4uFrame_00241530 {
    u8 f_40[4];
    GT_PTR32(void) f_3c;
    u8 f_38[4];
    s32 f_34;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00241530, f_40) == 0x0, "R4uFrame_00241530.f_40");
_Static_assert(offsetof(R4uFrame_00241530, f_3c) == 0x4, "R4uFrame_00241530.f_3c");
_Static_assert(offsetof(R4uFrame_00241530, f_38) == 0x8, "R4uFrame_00241530.f_38");
_Static_assert(offsetof(R4uFrame_00241530, f_34) == 0xc, "R4uFrame_00241530.f_34");
#endif

struct R4uFrame_0024165c {
    u8 f_40[4];
    GT_PTR32(void) f_3c;
    u8 f_38[4];
    s32 f_34;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0024165c, f_40) == 0x0, "R4uFrame_0024165c.f_40");
_Static_assert(offsetof(R4uFrame_0024165c, f_3c) == 0x4, "R4uFrame_0024165c.f_3c");
_Static_assert(offsetof(R4uFrame_0024165c, f_38) == 0x8, "R4uFrame_0024165c.f_38");
_Static_assert(offsetof(R4uFrame_0024165c, f_34) == 0xc, "R4uFrame_0024165c.f_34");
#endif

struct R4uFrame_00241788 {
    u8 f_40[4];
    GT_PTR32(void) f_3c;
    u8 f_38[4];
    s32 f_34;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00241788, f_40) == 0x0, "R4uFrame_00241788.f_40");
_Static_assert(offsetof(R4uFrame_00241788, f_3c) == 0x4, "R4uFrame_00241788.f_3c");
_Static_assert(offsetof(R4uFrame_00241788, f_38) == 0x8, "R4uFrame_00241788.f_38");
_Static_assert(offsetof(R4uFrame_00241788, f_34) == 0xc, "R4uFrame_00241788.f_34");
#endif

struct R4uFrame_002418b4 {
    u8 f_40[4];
    GT_PTR32(void) f_3c;
    u8 f_38[4];
    s32 f_34;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_002418b4, f_40) == 0x0, "R4uFrame_002418b4.f_40");
_Static_assert(offsetof(R4uFrame_002418b4, f_3c) == 0x4, "R4uFrame_002418b4.f_3c");
_Static_assert(offsetof(R4uFrame_002418b4, f_38) == 0x8, "R4uFrame_002418b4.f_38");
_Static_assert(offsetof(R4uFrame_002418b4, f_34) == 0xc, "R4uFrame_002418b4.f_34");
#endif

struct R4uFrame_002419e0 {
    u8 f_40[4];
    GT_PTR32(void) f_3c;
    u8 f_38[4];
    s32 f_34;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_002419e0, f_40) == 0x0, "R4uFrame_002419e0.f_40");
_Static_assert(offsetof(R4uFrame_002419e0, f_3c) == 0x4, "R4uFrame_002419e0.f_3c");
_Static_assert(offsetof(R4uFrame_002419e0, f_38) == 0x8, "R4uFrame_002419e0.f_38");
_Static_assert(offsetof(R4uFrame_002419e0, f_34) == 0xc, "R4uFrame_002419e0.f_34");
#endif

struct R4uFrame_00241b0c {
    u8 f_40[4];
    GT_PTR32(void) f_3c;
    u8 f_38[4];
    s32 f_34;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00241b0c, f_40) == 0x0, "R4uFrame_00241b0c.f_40");
_Static_assert(offsetof(R4uFrame_00241b0c, f_3c) == 0x4, "R4uFrame_00241b0c.f_3c");
_Static_assert(offsetof(R4uFrame_00241b0c, f_38) == 0x8, "R4uFrame_00241b0c.f_38");
_Static_assert(offsetof(R4uFrame_00241b0c, f_34) == 0xc, "R4uFrame_00241b0c.f_34");
#endif

struct R4uFrame_00241c38 {
    u8 f_40[4];
    GT_PTR32(void) f_3c;
    u8 f_38[4];
    s32 f_34;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00241c38, f_40) == 0x0, "R4uFrame_00241c38.f_40");
_Static_assert(offsetof(R4uFrame_00241c38, f_3c) == 0x4, "R4uFrame_00241c38.f_3c");
_Static_assert(offsetof(R4uFrame_00241c38, f_38) == 0x8, "R4uFrame_00241c38.f_38");
_Static_assert(offsetof(R4uFrame_00241c38, f_34) == 0xc, "R4uFrame_00241c38.f_34");
#endif

struct R4uFrame_00241d64 {
    u8 f_40[4];
    GT_PTR32(void) f_3c;
    u8 f_38[4];
    s32 f_34;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00241d64, f_40) == 0x0, "R4uFrame_00241d64.f_40");
_Static_assert(offsetof(R4uFrame_00241d64, f_3c) == 0x4, "R4uFrame_00241d64.f_3c");
_Static_assert(offsetof(R4uFrame_00241d64, f_38) == 0x8, "R4uFrame_00241d64.f_38");
_Static_assert(offsetof(R4uFrame_00241d64, f_34) == 0xc, "R4uFrame_00241d64.f_34");
#endif

struct R4uFrame_00241e90 {
    u8 f_40[4];
    GT_PTR32(void) f_3c;
    u8 f_38[4];
    s32 f_34;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00241e90, f_40) == 0x0, "R4uFrame_00241e90.f_40");
_Static_assert(offsetof(R4uFrame_00241e90, f_3c) == 0x4, "R4uFrame_00241e90.f_3c");
_Static_assert(offsetof(R4uFrame_00241e90, f_38) == 0x8, "R4uFrame_00241e90.f_38");
_Static_assert(offsetof(R4uFrame_00241e90, f_34) == 0xc, "R4uFrame_00241e90.f_34");
#endif

struct R4uFrame_00241fbc {
    u8 f_40[4];
    GT_PTR32(void) f_3c;
    u8 f_38[4];
    s32 f_34;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00241fbc, f_40) == 0x0, "R4uFrame_00241fbc.f_40");
_Static_assert(offsetof(R4uFrame_00241fbc, f_3c) == 0x4, "R4uFrame_00241fbc.f_3c");
_Static_assert(offsetof(R4uFrame_00241fbc, f_38) == 0x8, "R4uFrame_00241fbc.f_38");
_Static_assert(offsetof(R4uFrame_00241fbc, f_34) == 0xc, "R4uFrame_00241fbc.f_34");
#endif

struct R4uFrame_002420e8 {
    u8 f_40[4];
    GT_PTR32(void) f_3c;
    u8 f_38[4];
    s32 f_34;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_002420e8, f_40) == 0x0, "R4uFrame_002420e8.f_40");
_Static_assert(offsetof(R4uFrame_002420e8, f_3c) == 0x4, "R4uFrame_002420e8.f_3c");
_Static_assert(offsetof(R4uFrame_002420e8, f_38) == 0x8, "R4uFrame_002420e8.f_38");
_Static_assert(offsetof(R4uFrame_002420e8, f_34) == 0xc, "R4uFrame_002420e8.f_34");
#endif

struct R4uFrame_00242214 {
    u8 f_40[4];
    GT_PTR32(void) f_3c;
    u8 f_38[4];
    s32 f_34;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00242214, f_40) == 0x0, "R4uFrame_00242214.f_40");
_Static_assert(offsetof(R4uFrame_00242214, f_3c) == 0x4, "R4uFrame_00242214.f_3c");
_Static_assert(offsetof(R4uFrame_00242214, f_38) == 0x8, "R4uFrame_00242214.f_38");
_Static_assert(offsetof(R4uFrame_00242214, f_34) == 0xc, "R4uFrame_00242214.f_34");
#endif

struct R4uFrame_00242340 {
    u8 f_40[4];
    GT_PTR32(void) f_3c;
    u8 f_38[4];
    s32 f_34;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00242340, f_40) == 0x0, "R4uFrame_00242340.f_40");
_Static_assert(offsetof(R4uFrame_00242340, f_3c) == 0x4, "R4uFrame_00242340.f_3c");
_Static_assert(offsetof(R4uFrame_00242340, f_38) == 0x8, "R4uFrame_00242340.f_38");
_Static_assert(offsetof(R4uFrame_00242340, f_34) == 0xc, "R4uFrame_00242340.f_34");
#endif

struct R4uFrame_0024246c {
    u8 f_40[4];
    GT_PTR32(void) f_3c;
    u8 f_38[4];
    s32 f_34;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0024246c, f_40) == 0x0, "R4uFrame_0024246c.f_40");
_Static_assert(offsetof(R4uFrame_0024246c, f_3c) == 0x4, "R4uFrame_0024246c.f_3c");
_Static_assert(offsetof(R4uFrame_0024246c, f_38) == 0x8, "R4uFrame_0024246c.f_38");
_Static_assert(offsetof(R4uFrame_0024246c, f_34) == 0xc, "R4uFrame_0024246c.f_34");
#endif

struct R4uFrame_00242598 {
    u8 f_40[4];
    GT_PTR32(void) f_3c;
    u8 f_38[4];
    s32 f_34;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00242598, f_40) == 0x0, "R4uFrame_00242598.f_40");
_Static_assert(offsetof(R4uFrame_00242598, f_3c) == 0x4, "R4uFrame_00242598.f_3c");
_Static_assert(offsetof(R4uFrame_00242598, f_38) == 0x8, "R4uFrame_00242598.f_38");
_Static_assert(offsetof(R4uFrame_00242598, f_34) == 0xc, "R4uFrame_00242598.f_34");
#endif

struct R4uFrame_002426c4 {
    u8 f_40[4];
    GT_PTR32(void) f_3c;
    u8 f_38[4];
    s32 f_34;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_002426c4, f_40) == 0x0, "R4uFrame_002426c4.f_40");
_Static_assert(offsetof(R4uFrame_002426c4, f_3c) == 0x4, "R4uFrame_002426c4.f_3c");
_Static_assert(offsetof(R4uFrame_002426c4, f_38) == 0x8, "R4uFrame_002426c4.f_38");
_Static_assert(offsetof(R4uFrame_002426c4, f_34) == 0xc, "R4uFrame_002426c4.f_34");
#endif

struct R4uFrame_002427f0 {
    u8 f_40[4];
    GT_PTR32(void) f_3c;
    u8 f_38[4];
    s32 f_34;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_002427f0, f_40) == 0x0, "R4uFrame_002427f0.f_40");
_Static_assert(offsetof(R4uFrame_002427f0, f_3c) == 0x4, "R4uFrame_002427f0.f_3c");
_Static_assert(offsetof(R4uFrame_002427f0, f_38) == 0x8, "R4uFrame_002427f0.f_38");
_Static_assert(offsetof(R4uFrame_002427f0, f_34) == 0xc, "R4uFrame_002427f0.f_34");
#endif

struct R4uFrame_0024291c {
    u8 f_40[4];
    GT_PTR32(void) f_3c;
    u8 f_38[4];
    s32 f_34;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0024291c, f_40) == 0x0, "R4uFrame_0024291c.f_40");
_Static_assert(offsetof(R4uFrame_0024291c, f_3c) == 0x4, "R4uFrame_0024291c.f_3c");
_Static_assert(offsetof(R4uFrame_0024291c, f_38) == 0x8, "R4uFrame_0024291c.f_38");
_Static_assert(offsetof(R4uFrame_0024291c, f_34) == 0xc, "R4uFrame_0024291c.f_34");
#endif

struct R4uFrame_00242a48 {
    u8 f_40[4];
    GT_PTR32(void) f_3c;
    u8 f_38[4];
    s32 f_34;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00242a48, f_40) == 0x0, "R4uFrame_00242a48.f_40");
_Static_assert(offsetof(R4uFrame_00242a48, f_3c) == 0x4, "R4uFrame_00242a48.f_3c");
_Static_assert(offsetof(R4uFrame_00242a48, f_38) == 0x8, "R4uFrame_00242a48.f_38");
_Static_assert(offsetof(R4uFrame_00242a48, f_34) == 0xc, "R4uFrame_00242a48.f_34");
#endif

struct R4uFrame_00242b74 {
    u8 f_40[4];
    GT_PTR32(void) f_3c;
    u8 f_38[4];
    s32 f_34;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00242b74, f_40) == 0x0, "R4uFrame_00242b74.f_40");
_Static_assert(offsetof(R4uFrame_00242b74, f_3c) == 0x4, "R4uFrame_00242b74.f_3c");
_Static_assert(offsetof(R4uFrame_00242b74, f_38) == 0x8, "R4uFrame_00242b74.f_38");
_Static_assert(offsetof(R4uFrame_00242b74, f_34) == 0xc, "R4uFrame_00242b74.f_34");
#endif

struct R4uFrame_00242ca0 {
    u8 f_40[4];
    GT_PTR32(void) f_3c;
    u8 f_38[4];
    s32 f_34;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00242ca0, f_40) == 0x0, "R4uFrame_00242ca0.f_40");
_Static_assert(offsetof(R4uFrame_00242ca0, f_3c) == 0x4, "R4uFrame_00242ca0.f_3c");
_Static_assert(offsetof(R4uFrame_00242ca0, f_38) == 0x8, "R4uFrame_00242ca0.f_38");
_Static_assert(offsetof(R4uFrame_00242ca0, f_34) == 0xc, "R4uFrame_00242ca0.f_34");
#endif

struct R4uFrame_00242dcc {
    u8 f_30[4];
    GT_PTR32(void) f_2c;
    s32 f_28[2];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00242dcc, f_30) == 0x0, "R4uFrame_00242dcc.f_30");
_Static_assert(offsetof(R4uFrame_00242dcc, f_2c) == 0x4, "R4uFrame_00242dcc.f_2c");
_Static_assert(offsetof(R4uFrame_00242dcc, f_28) == 0x8, "R4uFrame_00242dcc.f_28");
#endif

struct R4uFrame_00242f64 {
    u8 f_30;
    u8 f_2f;
    u8 f_2e[2];
    u32 f_2c;
    GT_PTR32(u8) f_28;
    u32 f_24;
    GT_PTR32(u8) f_20[4];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00242f64, f_30) == 0x0, "R4uFrame_00242f64.f_30");
_Static_assert(offsetof(R4uFrame_00242f64, f_2f) == 0x1, "R4uFrame_00242f64.f_2f");
_Static_assert(offsetof(R4uFrame_00242f64, f_2e) == 0x2, "R4uFrame_00242f64.f_2e");
_Static_assert(offsetof(R4uFrame_00242f64, f_2c) == 0x4, "R4uFrame_00242f64.f_2c");
_Static_assert(offsetof(R4uFrame_00242f64, f_28) == 0x8, "R4uFrame_00242f64.f_28");
_Static_assert(offsetof(R4uFrame_00242f64, f_24) == 0xc, "R4uFrame_00242f64.f_24");
_Static_assert(offsetof(R4uFrame_00242f64, f_20) == 0x10, "R4uFrame_00242f64.f_20");
#endif

typedef void (*R4uVfn_00242f64_1)(void *, void *);

struct R4uVt_00242f64_ptr {
    u8 pad_0[12];
    GT_FNPTR32(R4uVfn_00242f64_1) f_c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00242f64_ptr, f_c) == 0xc, "R4uVt_00242f64_ptr.f_c");
#endif

struct R4uFrame_002430a8 {
    u8 f_20[4];
    u32 f_1c;
    u32 f_18;
    GT_PTR32(u8) f_14;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_002430a8, f_20) == 0x0, "R4uFrame_002430a8.f_20");
_Static_assert(offsetof(R4uFrame_002430a8, f_1c) == 0x4, "R4uFrame_002430a8.f_1c");
_Static_assert(offsetof(R4uFrame_002430a8, f_18) == 0x8, "R4uFrame_002430a8.f_18");
_Static_assert(offsetof(R4uFrame_002430a8, f_14) == 0xc, "R4uFrame_002430a8.f_14");
#endif

typedef void (*R4uVfn_002430a8_1)(void *, void *);

struct R4uVt_002430a8_ptr {
    u8 pad_0[12];
    GT_FNPTR32(R4uVfn_002430a8_1) f_c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_002430a8_ptr, f_c) == 0xc, "R4uVt_002430a8_ptr.f_c");
#endif

struct R4uFrame_002431a0 {
    u8 f_20[4];
    u32 f_1c;
    u32 f_18;
    GT_PTR32(u8) f_14;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_002431a0, f_20) == 0x0, "R4uFrame_002431a0.f_20");
_Static_assert(offsetof(R4uFrame_002431a0, f_1c) == 0x4, "R4uFrame_002431a0.f_1c");
_Static_assert(offsetof(R4uFrame_002431a0, f_18) == 0x8, "R4uFrame_002431a0.f_18");
_Static_assert(offsetof(R4uFrame_002431a0, f_14) == 0xc, "R4uFrame_002431a0.f_14");
#endif

typedef void (*R4uVfn_002431a0_1)(void *, void *);

struct R4uVt_002431a0_ptr {
    u8 pad_0[12];
    GT_FNPTR32(R4uVfn_002431a0_1) f_c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_002431a0_ptr, f_c) == 0xc, "R4uVt_002431a0_ptr.f_c");
#endif

struct R4uFrame_00243294 {
    u8 f_20[4];
    u32 f_1c;
    u32 f_18;
    GT_PTR32(u8) f_14;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00243294, f_20) == 0x0, "R4uFrame_00243294.f_20");
_Static_assert(offsetof(R4uFrame_00243294, f_1c) == 0x4, "R4uFrame_00243294.f_1c");
_Static_assert(offsetof(R4uFrame_00243294, f_18) == 0x8, "R4uFrame_00243294.f_18");
_Static_assert(offsetof(R4uFrame_00243294, f_14) == 0xc, "R4uFrame_00243294.f_14");
#endif

typedef void (*R4uVfn_00243294_1)(void *, void *);

struct R4uVt_00243294_ptr {
    u8 pad_0[12];
    GT_FNPTR32(R4uVfn_00243294_1) f_c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00243294_ptr, f_c) == 0xc, "R4uVt_00243294_ptr.f_c");
#endif

struct R4uFrame_002433d0 {
    u8 f_50;
    u8 f_4f;
    u8 f_4e;
    u8 f_4d;
    u8 f_4c[4];
    GT_PTR32(u8) f_48;
    GT_PTR32(void) f_44;
    GT_PTR32(void) f_40[4];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_002433d0, f_50) == 0x0, "R4uFrame_002433d0.f_50");
_Static_assert(offsetof(R4uFrame_002433d0, f_4f) == 0x1, "R4uFrame_002433d0.f_4f");
_Static_assert(offsetof(R4uFrame_002433d0, f_4e) == 0x2, "R4uFrame_002433d0.f_4e");
_Static_assert(offsetof(R4uFrame_002433d0, f_4d) == 0x3, "R4uFrame_002433d0.f_4d");
_Static_assert(offsetof(R4uFrame_002433d0, f_4c) == 0x4, "R4uFrame_002433d0.f_4c");
_Static_assert(offsetof(R4uFrame_002433d0, f_48) == 0x8, "R4uFrame_002433d0.f_48");
_Static_assert(offsetof(R4uFrame_002433d0, f_44) == 0xc, "R4uFrame_002433d0.f_44");
_Static_assert(offsetof(R4uFrame_002433d0, f_40) == 0x10, "R4uFrame_002433d0.f_40");
#endif

struct R4uFrame_00243638 {
    u8 f_2e0;
    u8 f_2df;
    u8 f_2de;
    u8 f_2dd;
    u8 f_2dc;
    u8 f_2db;
    u8 f_2da;
    u8 f_2d9;
    u8 f_2d8;
    u8 f_2d7;
    u8 f_2d6;
    u8 f_2d5;
    u8 f_2d4;
    u8 f_2d3;
    u8 f_2d2;
    u8 f_2d1;
    u8 f_2d0;
    u8 f_2cf;
    u8 f_2ce;
    u8 f_2cd;
    u8 f_2cc;
    u8 f_2cb;
    u8 f_2ca;
    u8 f_2c9;
    u8 f_2c8;
    u8 f_2c7;
    u8 f_2c6;
    u8 f_2c5;
    u8 f_2c4;
    u8 f_2c3;
    u8 f_2c2;
    u8 f_2c1;
    u8 f_2c0;
    u8 f_2bf;
    u8 f_2be;
    u8 f_2bd;
    u8 f_2bc;
    u8 f_2bb;
    u8 f_2ba;
    u8 f_2b9;
    u8 f_2b8;
    u8 f_2b7;
    u8 f_2b6;
    u8 f_2b5;
    u8 f_2b4;
    u8 f_2b3;
    u8 f_2b2;
    u8 f_2b1;
    u8 f_2b0;
    u8 f_2af;
    u8 f_2ae;
    u8 f_2ad;
    u8 f_2ac;
    u8 f_2ab;
    u8 f_2aa;
    u8 f_2a9;
    u8 f_2a8;
    u8 f_2a7;
    u8 f_2a6;
    u8 f_2a5;
    u8 f_2a4;
    u8 f_2a3;
    u8 f_2a2;
    u8 f_2a1;
    u8 f_2a0;
    u8 f_29f;
    u8 f_29e;
    u8 f_29d;
    u8 f_29c;
    u8 f_29b;
    u8 f_29a;
    u8 f_299;
    u8 f_298;
    u8 f_297;
    u8 f_296;
    u8 f_295;
    u8 f_294;
    u8 f_293;
    u8 f_292;
    u8 f_291;
    u8 f_290;
    u8 f_28f;
    u8 f_28e;
    u8 f_28d;
    u8 f_28c;
    u8 f_28b;
    u8 f_28a;
    u8 f_289;
    u8 f_288;
    u8 f_287;
    u8 f_286;
    u8 f_285;
    u8 f_284;
    u8 f_283;
    u8 f_282;
    u8 f_281;
    u8 f_280;
    u8 f_27f;
    u8 f_27e;
    u8 f_27d;
    u8 f_27c;
    u8 f_27b;
    u8 f_27a;
    u8 f_279;
    u8 f_278;
    u8 f_277;
    u8 f_276;
    u8 f_275[2];
    u8 f_273[2];
    u8 f_271[2];
    u8 f_26f[2];
    u8 f_26d[2];
    u8 f_26b;
    u8 f_26a;
    u8 f_269;
    u8 f_268;
    u8 f_267;
    u8 f_266;
    u8 f_265;
    u8 f_264;
    u8 f_263;
    u8 f_262;
    u8 f_261;
    u8 f_260;
    u8 f_25f;
    u8 f_25e[2];
    s32 f_25c;
    s32 f_258;
    s32 f_254;
    s32 f_250;
    s32 f_24c;
    s32 f_248;
    s32 f_244;
    s32 f_240;
    s32 f_23c;
    s32 f_238;
    s32 f_234;
    s32 f_230;
    s32 f_22c;
    s32 f_228;
    s32 f_224;
    s32 f_220;
    GT_PTR32(R4uObj_00243638_ptr2) f_21c;
    s32 f_218;
    s32 f_214;
    s32 f_210;
    s32 f_20c;
    s32 f_208;
    s32 f_204;
    GT_PTR32(R4uObj_00243638_ptr2) f_200;
    s32 f_1fc;
    s32 f_1f8;
    s32 f_1f4;
    s32 f_1f0;
    GT_PTR32(R4uObj_00243638_ptr2) f_1ec;
    s32 f_1e8;
    s32 f_1e4;
    s32 f_1e0;
    s32 f_1dc;
    s32 f_1d8;
    s32 f_1d4;
    s32 f_1d0;
    GT_PTR32(R4uObj_00243638_ptr2) f_1cc;
    s32 f_1c8;
    s32 f_1c4;
    s32 f_1c0;
    GT_PTR32(R4uObj_00243638_ptr2) f_1bc;
    s32 f_1b8;
    s32 f_1b4;
    s32 f_1b0;
    s32 f_1ac;
    s32 f_1a8;
    s32 f_1a4;
    s32 f_1a0;
    s32 f_19c;
    GT_PTR32(R4uObj_00243638_ptr2) f_198;
    s32 f_194;
    s32 f_190;
    s32 f_18c;
    s32 f_188;
    GT_PTR32(R4uObj_00243638_ptr2) f_184;
    s32 f_180;
    s32 f_17c;
    s32 f_178;
    s32 f_174;
    GT_PTR32(R4uObj_00243638_ptr2) f_170;
    s32 f_16c;
    s32 f_168;
    s32 f_164;
    s32 f_160;
    GT_PTR32(R4uObj_00243638_ptr2) f_15c;
    s32 f_158;
    s32 f_154;
    s32 f_150;
    s32 f_14c;
    GT_PTR32(R4uObj_00243638_ptr2) f_148;
    s32 f_144;
    s32 f_140;
    s32 f_13c;
    s32 f_138;
    GT_PTR32(R4uObj_00243638_ptr2) f_134;
    s32 f_130;
    s32 f_12c;
    s32 f_128;
    s32 f_124;
    s32 f_120;
    s32 f_11c;
    s32 f_118;
    GT_PTR32(R4uObj_00243638_ptr2) f_114;
    s32 f_110;
    s32 f_10c;
    s32 f_108;
    s32 f_104;
    GT_PTR32(R4uObj_00243638_ptr2) f_100;
    s32 f_fc;
    s32 f_f8;
    s32 f_f4;
    GT_PTR32(u8) f_f0;
    GT_PTR32(R4uObj_00243638_ptr2) f_ec;
    s32 f_e8;
    s32 f_e4;
    s32 f_e0;
    GT_PTR32(u8) f_dc;
    GT_PTR32(u8) f_d8;
    GT_PTR32(u8) f_d4;
    GT_PTR32(R4uObj_00243638_ptr2) f_d0;
    GT_PTR32(u8) f_cc;
    u32 f_c8;
    s32 f_c4;
    GT_PTR32(u8) f_c0;
    GT_PTR32(u8) f_bc;
    GT_PTR32(u8) f_b8;
    GT_PTR32(u8) f_b4;
    GT_PTR32(void) f_b0;
    GT_PTR32(R4uObjNest_00243638_1) f_ac;
    GT_PTR32(void) f_a8;
    GT_PTR32(void) f_a4;
    s32 f_a0;
    GT_PTR32(void) f_9c;
    u8 f_98[72];
    s32 f_50;
    GT_PTR32(void) f_4c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00243638, f_2e0) == 0x0, "R4uFrame_00243638.f_2e0");
_Static_assert(offsetof(R4uFrame_00243638, f_2df) == 0x1, "R4uFrame_00243638.f_2df");
_Static_assert(offsetof(R4uFrame_00243638, f_2de) == 0x2, "R4uFrame_00243638.f_2de");
_Static_assert(offsetof(R4uFrame_00243638, f_2dd) == 0x3, "R4uFrame_00243638.f_2dd");
_Static_assert(offsetof(R4uFrame_00243638, f_2dc) == 0x4, "R4uFrame_00243638.f_2dc");
_Static_assert(offsetof(R4uFrame_00243638, f_2db) == 0x5, "R4uFrame_00243638.f_2db");
_Static_assert(offsetof(R4uFrame_00243638, f_2da) == 0x6, "R4uFrame_00243638.f_2da");
_Static_assert(offsetof(R4uFrame_00243638, f_2d9) == 0x7, "R4uFrame_00243638.f_2d9");
_Static_assert(offsetof(R4uFrame_00243638, f_2d8) == 0x8, "R4uFrame_00243638.f_2d8");
_Static_assert(offsetof(R4uFrame_00243638, f_2d7) == 0x9, "R4uFrame_00243638.f_2d7");
_Static_assert(offsetof(R4uFrame_00243638, f_2d6) == 0xa, "R4uFrame_00243638.f_2d6");
_Static_assert(offsetof(R4uFrame_00243638, f_2d5) == 0xb, "R4uFrame_00243638.f_2d5");
_Static_assert(offsetof(R4uFrame_00243638, f_2d4) == 0xc, "R4uFrame_00243638.f_2d4");
_Static_assert(offsetof(R4uFrame_00243638, f_2d3) == 0xd, "R4uFrame_00243638.f_2d3");
_Static_assert(offsetof(R4uFrame_00243638, f_2d2) == 0xe, "R4uFrame_00243638.f_2d2");
_Static_assert(offsetof(R4uFrame_00243638, f_2d1) == 0xf, "R4uFrame_00243638.f_2d1");
_Static_assert(offsetof(R4uFrame_00243638, f_2d0) == 0x10, "R4uFrame_00243638.f_2d0");
_Static_assert(offsetof(R4uFrame_00243638, f_2cf) == 0x11, "R4uFrame_00243638.f_2cf");
_Static_assert(offsetof(R4uFrame_00243638, f_2ce) == 0x12, "R4uFrame_00243638.f_2ce");
_Static_assert(offsetof(R4uFrame_00243638, f_2cd) == 0x13, "R4uFrame_00243638.f_2cd");
_Static_assert(offsetof(R4uFrame_00243638, f_2cc) == 0x14, "R4uFrame_00243638.f_2cc");
_Static_assert(offsetof(R4uFrame_00243638, f_2cb) == 0x15, "R4uFrame_00243638.f_2cb");
_Static_assert(offsetof(R4uFrame_00243638, f_2ca) == 0x16, "R4uFrame_00243638.f_2ca");
_Static_assert(offsetof(R4uFrame_00243638, f_2c9) == 0x17, "R4uFrame_00243638.f_2c9");
_Static_assert(offsetof(R4uFrame_00243638, f_2c8) == 0x18, "R4uFrame_00243638.f_2c8");
_Static_assert(offsetof(R4uFrame_00243638, f_2c7) == 0x19, "R4uFrame_00243638.f_2c7");
_Static_assert(offsetof(R4uFrame_00243638, f_2c6) == 0x1a, "R4uFrame_00243638.f_2c6");
_Static_assert(offsetof(R4uFrame_00243638, f_2c5) == 0x1b, "R4uFrame_00243638.f_2c5");
_Static_assert(offsetof(R4uFrame_00243638, f_2c4) == 0x1c, "R4uFrame_00243638.f_2c4");
_Static_assert(offsetof(R4uFrame_00243638, f_2c3) == 0x1d, "R4uFrame_00243638.f_2c3");
_Static_assert(offsetof(R4uFrame_00243638, f_2c2) == 0x1e, "R4uFrame_00243638.f_2c2");
_Static_assert(offsetof(R4uFrame_00243638, f_2c1) == 0x1f, "R4uFrame_00243638.f_2c1");
_Static_assert(offsetof(R4uFrame_00243638, f_2c0) == 0x20, "R4uFrame_00243638.f_2c0");
_Static_assert(offsetof(R4uFrame_00243638, f_2bf) == 0x21, "R4uFrame_00243638.f_2bf");
_Static_assert(offsetof(R4uFrame_00243638, f_2be) == 0x22, "R4uFrame_00243638.f_2be");
_Static_assert(offsetof(R4uFrame_00243638, f_2bd) == 0x23, "R4uFrame_00243638.f_2bd");
_Static_assert(offsetof(R4uFrame_00243638, f_2bc) == 0x24, "R4uFrame_00243638.f_2bc");
_Static_assert(offsetof(R4uFrame_00243638, f_2bb) == 0x25, "R4uFrame_00243638.f_2bb");
_Static_assert(offsetof(R4uFrame_00243638, f_2ba) == 0x26, "R4uFrame_00243638.f_2ba");
_Static_assert(offsetof(R4uFrame_00243638, f_2b9) == 0x27, "R4uFrame_00243638.f_2b9");
_Static_assert(offsetof(R4uFrame_00243638, f_2b8) == 0x28, "R4uFrame_00243638.f_2b8");
_Static_assert(offsetof(R4uFrame_00243638, f_2b7) == 0x29, "R4uFrame_00243638.f_2b7");
_Static_assert(offsetof(R4uFrame_00243638, f_2b6) == 0x2a, "R4uFrame_00243638.f_2b6");
_Static_assert(offsetof(R4uFrame_00243638, f_2b5) == 0x2b, "R4uFrame_00243638.f_2b5");
_Static_assert(offsetof(R4uFrame_00243638, f_2b4) == 0x2c, "R4uFrame_00243638.f_2b4");
_Static_assert(offsetof(R4uFrame_00243638, f_2b3) == 0x2d, "R4uFrame_00243638.f_2b3");
_Static_assert(offsetof(R4uFrame_00243638, f_2b2) == 0x2e, "R4uFrame_00243638.f_2b2");
_Static_assert(offsetof(R4uFrame_00243638, f_2b1) == 0x2f, "R4uFrame_00243638.f_2b1");
_Static_assert(offsetof(R4uFrame_00243638, f_2b0) == 0x30, "R4uFrame_00243638.f_2b0");
_Static_assert(offsetof(R4uFrame_00243638, f_2af) == 0x31, "R4uFrame_00243638.f_2af");
_Static_assert(offsetof(R4uFrame_00243638, f_2ae) == 0x32, "R4uFrame_00243638.f_2ae");
_Static_assert(offsetof(R4uFrame_00243638, f_2ad) == 0x33, "R4uFrame_00243638.f_2ad");
_Static_assert(offsetof(R4uFrame_00243638, f_2ac) == 0x34, "R4uFrame_00243638.f_2ac");
_Static_assert(offsetof(R4uFrame_00243638, f_2ab) == 0x35, "R4uFrame_00243638.f_2ab");
_Static_assert(offsetof(R4uFrame_00243638, f_2aa) == 0x36, "R4uFrame_00243638.f_2aa");
_Static_assert(offsetof(R4uFrame_00243638, f_2a9) == 0x37, "R4uFrame_00243638.f_2a9");
_Static_assert(offsetof(R4uFrame_00243638, f_2a8) == 0x38, "R4uFrame_00243638.f_2a8");
_Static_assert(offsetof(R4uFrame_00243638, f_2a7) == 0x39, "R4uFrame_00243638.f_2a7");
_Static_assert(offsetof(R4uFrame_00243638, f_2a6) == 0x3a, "R4uFrame_00243638.f_2a6");
_Static_assert(offsetof(R4uFrame_00243638, f_2a5) == 0x3b, "R4uFrame_00243638.f_2a5");
_Static_assert(offsetof(R4uFrame_00243638, f_2a4) == 0x3c, "R4uFrame_00243638.f_2a4");
_Static_assert(offsetof(R4uFrame_00243638, f_2a3) == 0x3d, "R4uFrame_00243638.f_2a3");
_Static_assert(offsetof(R4uFrame_00243638, f_2a2) == 0x3e, "R4uFrame_00243638.f_2a2");
_Static_assert(offsetof(R4uFrame_00243638, f_2a1) == 0x3f, "R4uFrame_00243638.f_2a1");
_Static_assert(offsetof(R4uFrame_00243638, f_2a0) == 0x40, "R4uFrame_00243638.f_2a0");
_Static_assert(offsetof(R4uFrame_00243638, f_29f) == 0x41, "R4uFrame_00243638.f_29f");
_Static_assert(offsetof(R4uFrame_00243638, f_29e) == 0x42, "R4uFrame_00243638.f_29e");
_Static_assert(offsetof(R4uFrame_00243638, f_29d) == 0x43, "R4uFrame_00243638.f_29d");
_Static_assert(offsetof(R4uFrame_00243638, f_29c) == 0x44, "R4uFrame_00243638.f_29c");
_Static_assert(offsetof(R4uFrame_00243638, f_29b) == 0x45, "R4uFrame_00243638.f_29b");
_Static_assert(offsetof(R4uFrame_00243638, f_29a) == 0x46, "R4uFrame_00243638.f_29a");
_Static_assert(offsetof(R4uFrame_00243638, f_299) == 0x47, "R4uFrame_00243638.f_299");
_Static_assert(offsetof(R4uFrame_00243638, f_298) == 0x48, "R4uFrame_00243638.f_298");
_Static_assert(offsetof(R4uFrame_00243638, f_297) == 0x49, "R4uFrame_00243638.f_297");
_Static_assert(offsetof(R4uFrame_00243638, f_296) == 0x4a, "R4uFrame_00243638.f_296");
_Static_assert(offsetof(R4uFrame_00243638, f_295) == 0x4b, "R4uFrame_00243638.f_295");
_Static_assert(offsetof(R4uFrame_00243638, f_294) == 0x4c, "R4uFrame_00243638.f_294");
_Static_assert(offsetof(R4uFrame_00243638, f_293) == 0x4d, "R4uFrame_00243638.f_293");
_Static_assert(offsetof(R4uFrame_00243638, f_292) == 0x4e, "R4uFrame_00243638.f_292");
_Static_assert(offsetof(R4uFrame_00243638, f_291) == 0x4f, "R4uFrame_00243638.f_291");
_Static_assert(offsetof(R4uFrame_00243638, f_290) == 0x50, "R4uFrame_00243638.f_290");
_Static_assert(offsetof(R4uFrame_00243638, f_28f) == 0x51, "R4uFrame_00243638.f_28f");
_Static_assert(offsetof(R4uFrame_00243638, f_28e) == 0x52, "R4uFrame_00243638.f_28e");
_Static_assert(offsetof(R4uFrame_00243638, f_28d) == 0x53, "R4uFrame_00243638.f_28d");
_Static_assert(offsetof(R4uFrame_00243638, f_28c) == 0x54, "R4uFrame_00243638.f_28c");
_Static_assert(offsetof(R4uFrame_00243638, f_28b) == 0x55, "R4uFrame_00243638.f_28b");
_Static_assert(offsetof(R4uFrame_00243638, f_28a) == 0x56, "R4uFrame_00243638.f_28a");
_Static_assert(offsetof(R4uFrame_00243638, f_289) == 0x57, "R4uFrame_00243638.f_289");
_Static_assert(offsetof(R4uFrame_00243638, f_288) == 0x58, "R4uFrame_00243638.f_288");
_Static_assert(offsetof(R4uFrame_00243638, f_287) == 0x59, "R4uFrame_00243638.f_287");
_Static_assert(offsetof(R4uFrame_00243638, f_286) == 0x5a, "R4uFrame_00243638.f_286");
_Static_assert(offsetof(R4uFrame_00243638, f_285) == 0x5b, "R4uFrame_00243638.f_285");
_Static_assert(offsetof(R4uFrame_00243638, f_284) == 0x5c, "R4uFrame_00243638.f_284");
_Static_assert(offsetof(R4uFrame_00243638, f_283) == 0x5d, "R4uFrame_00243638.f_283");
_Static_assert(offsetof(R4uFrame_00243638, f_282) == 0x5e, "R4uFrame_00243638.f_282");
_Static_assert(offsetof(R4uFrame_00243638, f_281) == 0x5f, "R4uFrame_00243638.f_281");
_Static_assert(offsetof(R4uFrame_00243638, f_280) == 0x60, "R4uFrame_00243638.f_280");
_Static_assert(offsetof(R4uFrame_00243638, f_27f) == 0x61, "R4uFrame_00243638.f_27f");
_Static_assert(offsetof(R4uFrame_00243638, f_27e) == 0x62, "R4uFrame_00243638.f_27e");
_Static_assert(offsetof(R4uFrame_00243638, f_27d) == 0x63, "R4uFrame_00243638.f_27d");
_Static_assert(offsetof(R4uFrame_00243638, f_27c) == 0x64, "R4uFrame_00243638.f_27c");
_Static_assert(offsetof(R4uFrame_00243638, f_27b) == 0x65, "R4uFrame_00243638.f_27b");
_Static_assert(offsetof(R4uFrame_00243638, f_27a) == 0x66, "R4uFrame_00243638.f_27a");
_Static_assert(offsetof(R4uFrame_00243638, f_279) == 0x67, "R4uFrame_00243638.f_279");
_Static_assert(offsetof(R4uFrame_00243638, f_278) == 0x68, "R4uFrame_00243638.f_278");
_Static_assert(offsetof(R4uFrame_00243638, f_277) == 0x69, "R4uFrame_00243638.f_277");
_Static_assert(offsetof(R4uFrame_00243638, f_276) == 0x6a, "R4uFrame_00243638.f_276");
_Static_assert(offsetof(R4uFrame_00243638, f_275) == 0x6b, "R4uFrame_00243638.f_275");
_Static_assert(offsetof(R4uFrame_00243638, f_273) == 0x6d, "R4uFrame_00243638.f_273");
_Static_assert(offsetof(R4uFrame_00243638, f_271) == 0x6f, "R4uFrame_00243638.f_271");
_Static_assert(offsetof(R4uFrame_00243638, f_26f) == 0x71, "R4uFrame_00243638.f_26f");
_Static_assert(offsetof(R4uFrame_00243638, f_26d) == 0x73, "R4uFrame_00243638.f_26d");
_Static_assert(offsetof(R4uFrame_00243638, f_26b) == 0x75, "R4uFrame_00243638.f_26b");
_Static_assert(offsetof(R4uFrame_00243638, f_26a) == 0x76, "R4uFrame_00243638.f_26a");
_Static_assert(offsetof(R4uFrame_00243638, f_269) == 0x77, "R4uFrame_00243638.f_269");
_Static_assert(offsetof(R4uFrame_00243638, f_268) == 0x78, "R4uFrame_00243638.f_268");
_Static_assert(offsetof(R4uFrame_00243638, f_267) == 0x79, "R4uFrame_00243638.f_267");
_Static_assert(offsetof(R4uFrame_00243638, f_266) == 0x7a, "R4uFrame_00243638.f_266");
_Static_assert(offsetof(R4uFrame_00243638, f_265) == 0x7b, "R4uFrame_00243638.f_265");
_Static_assert(offsetof(R4uFrame_00243638, f_264) == 0x7c, "R4uFrame_00243638.f_264");
_Static_assert(offsetof(R4uFrame_00243638, f_263) == 0x7d, "R4uFrame_00243638.f_263");
_Static_assert(offsetof(R4uFrame_00243638, f_262) == 0x7e, "R4uFrame_00243638.f_262");
_Static_assert(offsetof(R4uFrame_00243638, f_261) == 0x7f, "R4uFrame_00243638.f_261");
_Static_assert(offsetof(R4uFrame_00243638, f_260) == 0x80, "R4uFrame_00243638.f_260");
_Static_assert(offsetof(R4uFrame_00243638, f_25f) == 0x81, "R4uFrame_00243638.f_25f");
_Static_assert(offsetof(R4uFrame_00243638, f_25e) == 0x82, "R4uFrame_00243638.f_25e");
_Static_assert(offsetof(R4uFrame_00243638, f_25c) == 0x84, "R4uFrame_00243638.f_25c");
_Static_assert(offsetof(R4uFrame_00243638, f_258) == 0x88, "R4uFrame_00243638.f_258");
_Static_assert(offsetof(R4uFrame_00243638, f_254) == 0x8c, "R4uFrame_00243638.f_254");
_Static_assert(offsetof(R4uFrame_00243638, f_250) == 0x90, "R4uFrame_00243638.f_250");
_Static_assert(offsetof(R4uFrame_00243638, f_24c) == 0x94, "R4uFrame_00243638.f_24c");
_Static_assert(offsetof(R4uFrame_00243638, f_248) == 0x98, "R4uFrame_00243638.f_248");
_Static_assert(offsetof(R4uFrame_00243638, f_244) == 0x9c, "R4uFrame_00243638.f_244");
_Static_assert(offsetof(R4uFrame_00243638, f_240) == 0xa0, "R4uFrame_00243638.f_240");
_Static_assert(offsetof(R4uFrame_00243638, f_23c) == 0xa4, "R4uFrame_00243638.f_23c");
_Static_assert(offsetof(R4uFrame_00243638, f_238) == 0xa8, "R4uFrame_00243638.f_238");
_Static_assert(offsetof(R4uFrame_00243638, f_234) == 0xac, "R4uFrame_00243638.f_234");
_Static_assert(offsetof(R4uFrame_00243638, f_230) == 0xb0, "R4uFrame_00243638.f_230");
_Static_assert(offsetof(R4uFrame_00243638, f_22c) == 0xb4, "R4uFrame_00243638.f_22c");
_Static_assert(offsetof(R4uFrame_00243638, f_228) == 0xb8, "R4uFrame_00243638.f_228");
_Static_assert(offsetof(R4uFrame_00243638, f_224) == 0xbc, "R4uFrame_00243638.f_224");
_Static_assert(offsetof(R4uFrame_00243638, f_220) == 0xc0, "R4uFrame_00243638.f_220");
_Static_assert(offsetof(R4uFrame_00243638, f_21c) == 0xc4, "R4uFrame_00243638.f_21c");
_Static_assert(offsetof(R4uFrame_00243638, f_218) == 0xc8, "R4uFrame_00243638.f_218");
_Static_assert(offsetof(R4uFrame_00243638, f_214) == 0xcc, "R4uFrame_00243638.f_214");
_Static_assert(offsetof(R4uFrame_00243638, f_210) == 0xd0, "R4uFrame_00243638.f_210");
_Static_assert(offsetof(R4uFrame_00243638, f_20c) == 0xd4, "R4uFrame_00243638.f_20c");
_Static_assert(offsetof(R4uFrame_00243638, f_208) == 0xd8, "R4uFrame_00243638.f_208");
_Static_assert(offsetof(R4uFrame_00243638, f_204) == 0xdc, "R4uFrame_00243638.f_204");
_Static_assert(offsetof(R4uFrame_00243638, f_200) == 0xe0, "R4uFrame_00243638.f_200");
_Static_assert(offsetof(R4uFrame_00243638, f_1fc) == 0xe4, "R4uFrame_00243638.f_1fc");
_Static_assert(offsetof(R4uFrame_00243638, f_1f8) == 0xe8, "R4uFrame_00243638.f_1f8");
_Static_assert(offsetof(R4uFrame_00243638, f_1f4) == 0xec, "R4uFrame_00243638.f_1f4");
_Static_assert(offsetof(R4uFrame_00243638, f_1f0) == 0xf0, "R4uFrame_00243638.f_1f0");
_Static_assert(offsetof(R4uFrame_00243638, f_1ec) == 0xf4, "R4uFrame_00243638.f_1ec");
_Static_assert(offsetof(R4uFrame_00243638, f_1e8) == 0xf8, "R4uFrame_00243638.f_1e8");
_Static_assert(offsetof(R4uFrame_00243638, f_1e4) == 0xfc, "R4uFrame_00243638.f_1e4");
_Static_assert(offsetof(R4uFrame_00243638, f_1e0) == 0x100, "R4uFrame_00243638.f_1e0");
_Static_assert(offsetof(R4uFrame_00243638, f_1dc) == 0x104, "R4uFrame_00243638.f_1dc");
_Static_assert(offsetof(R4uFrame_00243638, f_1d8) == 0x108, "R4uFrame_00243638.f_1d8");
_Static_assert(offsetof(R4uFrame_00243638, f_1d4) == 0x10c, "R4uFrame_00243638.f_1d4");
_Static_assert(offsetof(R4uFrame_00243638, f_1d0) == 0x110, "R4uFrame_00243638.f_1d0");
_Static_assert(offsetof(R4uFrame_00243638, f_1cc) == 0x114, "R4uFrame_00243638.f_1cc");
_Static_assert(offsetof(R4uFrame_00243638, f_1c8) == 0x118, "R4uFrame_00243638.f_1c8");
_Static_assert(offsetof(R4uFrame_00243638, f_1c4) == 0x11c, "R4uFrame_00243638.f_1c4");
_Static_assert(offsetof(R4uFrame_00243638, f_1c0) == 0x120, "R4uFrame_00243638.f_1c0");
_Static_assert(offsetof(R4uFrame_00243638, f_1bc) == 0x124, "R4uFrame_00243638.f_1bc");
_Static_assert(offsetof(R4uFrame_00243638, f_1b8) == 0x128, "R4uFrame_00243638.f_1b8");
_Static_assert(offsetof(R4uFrame_00243638, f_1b4) == 0x12c, "R4uFrame_00243638.f_1b4");
_Static_assert(offsetof(R4uFrame_00243638, f_1b0) == 0x130, "R4uFrame_00243638.f_1b0");
_Static_assert(offsetof(R4uFrame_00243638, f_1ac) == 0x134, "R4uFrame_00243638.f_1ac");
_Static_assert(offsetof(R4uFrame_00243638, f_1a8) == 0x138, "R4uFrame_00243638.f_1a8");
_Static_assert(offsetof(R4uFrame_00243638, f_1a4) == 0x13c, "R4uFrame_00243638.f_1a4");
_Static_assert(offsetof(R4uFrame_00243638, f_1a0) == 0x140, "R4uFrame_00243638.f_1a0");
_Static_assert(offsetof(R4uFrame_00243638, f_19c) == 0x144, "R4uFrame_00243638.f_19c");
_Static_assert(offsetof(R4uFrame_00243638, f_198) == 0x148, "R4uFrame_00243638.f_198");
_Static_assert(offsetof(R4uFrame_00243638, f_194) == 0x14c, "R4uFrame_00243638.f_194");
_Static_assert(offsetof(R4uFrame_00243638, f_190) == 0x150, "R4uFrame_00243638.f_190");
_Static_assert(offsetof(R4uFrame_00243638, f_18c) == 0x154, "R4uFrame_00243638.f_18c");
_Static_assert(offsetof(R4uFrame_00243638, f_188) == 0x158, "R4uFrame_00243638.f_188");
_Static_assert(offsetof(R4uFrame_00243638, f_184) == 0x15c, "R4uFrame_00243638.f_184");
_Static_assert(offsetof(R4uFrame_00243638, f_180) == 0x160, "R4uFrame_00243638.f_180");
_Static_assert(offsetof(R4uFrame_00243638, f_17c) == 0x164, "R4uFrame_00243638.f_17c");
_Static_assert(offsetof(R4uFrame_00243638, f_178) == 0x168, "R4uFrame_00243638.f_178");
_Static_assert(offsetof(R4uFrame_00243638, f_174) == 0x16c, "R4uFrame_00243638.f_174");
_Static_assert(offsetof(R4uFrame_00243638, f_170) == 0x170, "R4uFrame_00243638.f_170");
_Static_assert(offsetof(R4uFrame_00243638, f_16c) == 0x174, "R4uFrame_00243638.f_16c");
_Static_assert(offsetof(R4uFrame_00243638, f_168) == 0x178, "R4uFrame_00243638.f_168");
_Static_assert(offsetof(R4uFrame_00243638, f_164) == 0x17c, "R4uFrame_00243638.f_164");
_Static_assert(offsetof(R4uFrame_00243638, f_160) == 0x180, "R4uFrame_00243638.f_160");
_Static_assert(offsetof(R4uFrame_00243638, f_15c) == 0x184, "R4uFrame_00243638.f_15c");
_Static_assert(offsetof(R4uFrame_00243638, f_158) == 0x188, "R4uFrame_00243638.f_158");
_Static_assert(offsetof(R4uFrame_00243638, f_154) == 0x18c, "R4uFrame_00243638.f_154");
_Static_assert(offsetof(R4uFrame_00243638, f_150) == 0x190, "R4uFrame_00243638.f_150");
_Static_assert(offsetof(R4uFrame_00243638, f_14c) == 0x194, "R4uFrame_00243638.f_14c");
_Static_assert(offsetof(R4uFrame_00243638, f_148) == 0x198, "R4uFrame_00243638.f_148");
_Static_assert(offsetof(R4uFrame_00243638, f_144) == 0x19c, "R4uFrame_00243638.f_144");
_Static_assert(offsetof(R4uFrame_00243638, f_140) == 0x1a0, "R4uFrame_00243638.f_140");
_Static_assert(offsetof(R4uFrame_00243638, f_13c) == 0x1a4, "R4uFrame_00243638.f_13c");
_Static_assert(offsetof(R4uFrame_00243638, f_138) == 0x1a8, "R4uFrame_00243638.f_138");
_Static_assert(offsetof(R4uFrame_00243638, f_134) == 0x1ac, "R4uFrame_00243638.f_134");
_Static_assert(offsetof(R4uFrame_00243638, f_130) == 0x1b0, "R4uFrame_00243638.f_130");
_Static_assert(offsetof(R4uFrame_00243638, f_12c) == 0x1b4, "R4uFrame_00243638.f_12c");
_Static_assert(offsetof(R4uFrame_00243638, f_128) == 0x1b8, "R4uFrame_00243638.f_128");
_Static_assert(offsetof(R4uFrame_00243638, f_124) == 0x1bc, "R4uFrame_00243638.f_124");
_Static_assert(offsetof(R4uFrame_00243638, f_120) == 0x1c0, "R4uFrame_00243638.f_120");
_Static_assert(offsetof(R4uFrame_00243638, f_11c) == 0x1c4, "R4uFrame_00243638.f_11c");
_Static_assert(offsetof(R4uFrame_00243638, f_118) == 0x1c8, "R4uFrame_00243638.f_118");
_Static_assert(offsetof(R4uFrame_00243638, f_114) == 0x1cc, "R4uFrame_00243638.f_114");
_Static_assert(offsetof(R4uFrame_00243638, f_110) == 0x1d0, "R4uFrame_00243638.f_110");
_Static_assert(offsetof(R4uFrame_00243638, f_10c) == 0x1d4, "R4uFrame_00243638.f_10c");
_Static_assert(offsetof(R4uFrame_00243638, f_108) == 0x1d8, "R4uFrame_00243638.f_108");
_Static_assert(offsetof(R4uFrame_00243638, f_104) == 0x1dc, "R4uFrame_00243638.f_104");
_Static_assert(offsetof(R4uFrame_00243638, f_100) == 0x1e0, "R4uFrame_00243638.f_100");
_Static_assert(offsetof(R4uFrame_00243638, f_fc) == 0x1e4, "R4uFrame_00243638.f_fc");
_Static_assert(offsetof(R4uFrame_00243638, f_f8) == 0x1e8, "R4uFrame_00243638.f_f8");
_Static_assert(offsetof(R4uFrame_00243638, f_f4) == 0x1ec, "R4uFrame_00243638.f_f4");
_Static_assert(offsetof(R4uFrame_00243638, f_f0) == 0x1f0, "R4uFrame_00243638.f_f0");
_Static_assert(offsetof(R4uFrame_00243638, f_ec) == 0x1f4, "R4uFrame_00243638.f_ec");
_Static_assert(offsetof(R4uFrame_00243638, f_e8) == 0x1f8, "R4uFrame_00243638.f_e8");
_Static_assert(offsetof(R4uFrame_00243638, f_e4) == 0x1fc, "R4uFrame_00243638.f_e4");
_Static_assert(offsetof(R4uFrame_00243638, f_e0) == 0x200, "R4uFrame_00243638.f_e0");
_Static_assert(offsetof(R4uFrame_00243638, f_dc) == 0x204, "R4uFrame_00243638.f_dc");
_Static_assert(offsetof(R4uFrame_00243638, f_d8) == 0x208, "R4uFrame_00243638.f_d8");
_Static_assert(offsetof(R4uFrame_00243638, f_d4) == 0x20c, "R4uFrame_00243638.f_d4");
_Static_assert(offsetof(R4uFrame_00243638, f_d0) == 0x210, "R4uFrame_00243638.f_d0");
_Static_assert(offsetof(R4uFrame_00243638, f_cc) == 0x214, "R4uFrame_00243638.f_cc");
_Static_assert(offsetof(R4uFrame_00243638, f_c8) == 0x218, "R4uFrame_00243638.f_c8");
_Static_assert(offsetof(R4uFrame_00243638, f_c4) == 0x21c, "R4uFrame_00243638.f_c4");
_Static_assert(offsetof(R4uFrame_00243638, f_c0) == 0x220, "R4uFrame_00243638.f_c0");
_Static_assert(offsetof(R4uFrame_00243638, f_bc) == 0x224, "R4uFrame_00243638.f_bc");
_Static_assert(offsetof(R4uFrame_00243638, f_b8) == 0x228, "R4uFrame_00243638.f_b8");
_Static_assert(offsetof(R4uFrame_00243638, f_b4) == 0x22c, "R4uFrame_00243638.f_b4");
_Static_assert(offsetof(R4uFrame_00243638, f_b0) == 0x230, "R4uFrame_00243638.f_b0");
_Static_assert(offsetof(R4uFrame_00243638, f_ac) == 0x234, "R4uFrame_00243638.f_ac");
_Static_assert(offsetof(R4uFrame_00243638, f_a8) == 0x238, "R4uFrame_00243638.f_a8");
_Static_assert(offsetof(R4uFrame_00243638, f_a4) == 0x23c, "R4uFrame_00243638.f_a4");
_Static_assert(offsetof(R4uFrame_00243638, f_a0) == 0x240, "R4uFrame_00243638.f_a0");
_Static_assert(offsetof(R4uFrame_00243638, f_9c) == 0x244, "R4uFrame_00243638.f_9c");
_Static_assert(offsetof(R4uFrame_00243638, f_98) == 0x248, "R4uFrame_00243638.f_98");
_Static_assert(offsetof(R4uFrame_00243638, f_50) == 0x290, "R4uFrame_00243638.f_50");
_Static_assert(offsetof(R4uFrame_00243638, f_4c) == 0x294, "R4uFrame_00243638.f_4c");
#endif

typedef u32 (*R4uVfn_00243638_1)(void *);

typedef void (*R4uVfn_00243638_2)(void *, void *);

struct R4uVt_00243638_tmp6 {
    u8 pad_0[84];
    GT_FNPTR32(R4uVfn_00243638_1) f_54;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00243638_tmp6, f_54) == 0x54, "R4uVt_00243638_tmp6.f_54");
#endif

struct R4uVt_00243638_tmp2 {
    u8 pad_0[84];
    GT_FNPTR32(R4uVfn_00243638_1) f_54;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00243638_tmp2, f_54) == 0x54, "R4uVt_00243638_tmp2.f_54");
#endif

struct R4uVt_00243638_ptr2 {
    u8 pad_0[12];
    GT_FNPTR32(R4uVfn_00243638_2) f_c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00243638_ptr2, f_c) == 0xc, "R4uVt_00243638_ptr2.f_c");
#endif

struct R4uObj_002402dc_object {
    GT_PTR32(R4uVt_002402dc_object) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002402dc_object, f_0) == 0x0, "R4uObj_002402dc_object.f_0");
_Static_assert(offsetof(R4uObj_002402dc_object, f_38) == 0x38, "R4uObj_002402dc_object.f_38");
#endif

struct R4uObj_00240460_object {
    GT_PTR32(void) f_0;
    u8 pad_4[16];
    u32 f_14;
    u32 f_18;
    u8 f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00240460_object, f_0) == 0x0, "R4uObj_00240460_object.f_0");
_Static_assert(offsetof(R4uObj_00240460_object, f_14) == 0x14, "R4uObj_00240460_object.f_14");
_Static_assert(offsetof(R4uObj_00240460_object, f_18) == 0x18, "R4uObj_00240460_object.f_18");
_Static_assert(offsetof(R4uObj_00240460_object, f_1c) == 0x1c, "R4uObj_00240460_object.f_1c");
#endif

struct R4uObj_0024049c_object {
    GT_PTR32(void) f_0;
    u8 pad_4[16];
    u32 f_14;
    u32 f_18;
    u8 f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024049c_object, f_0) == 0x0, "R4uObj_0024049c_object.f_0");
_Static_assert(offsetof(R4uObj_0024049c_object, f_14) == 0x14, "R4uObj_0024049c_object.f_14");
_Static_assert(offsetof(R4uObj_0024049c_object, f_18) == 0x18, "R4uObj_0024049c_object.f_18");
_Static_assert(offsetof(R4uObj_0024049c_object, f_1c) == 0x1c, "R4uObj_0024049c_object.f_1c");
#endif

struct R4uObj_002404fc_object {
    GT_PTR32(void) f_0;
    u8 pad_4[16];
    u32 f_14;
    u32 f_18;
    u8 f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002404fc_object, f_0) == 0x0, "R4uObj_002404fc_object.f_0");
_Static_assert(offsetof(R4uObj_002404fc_object, f_14) == 0x14, "R4uObj_002404fc_object.f_14");
_Static_assert(offsetof(R4uObj_002404fc_object, f_18) == 0x18, "R4uObj_002404fc_object.f_18");
_Static_assert(offsetof(R4uObj_002404fc_object, f_1c) == 0x1c, "R4uObj_002404fc_object.f_1c");
#endif

struct R4uObj_0024055c_value {
    u8 pad_0[20];
    u32 f_14;
    u32 f_18;
    union {
        s8 f_1c;
        u8 f_1c_u8;
    };
};

_Static_assert(offsetof(R4uObj_0024055c_value, f_14) == 0x14, "R4uObj_0024055c_value.f_14");
_Static_assert(offsetof(R4uObj_0024055c_value, f_18) == 0x18, "R4uObj_0024055c_value.f_18");
_Static_assert(offsetof(R4uObj_0024055c_value, f_1c) == 0x1c, "R4uObj_0024055c_value.f_1c");

struct R4uObj_00240598_value {
    u8 pad_0[20];
    u32 f_14;
    u32 f_18;
    u8 f_1c;
};

_Static_assert(offsetof(R4uObj_00240598_value, f_14) == 0x14, "R4uObj_00240598_value.f_14");
_Static_assert(offsetof(R4uObj_00240598_value, f_18) == 0x18, "R4uObj_00240598_value.f_18");
_Static_assert(offsetof(R4uObj_00240598_value, f_1c) == 0x1c, "R4uObj_00240598_value.f_1c");

struct R4uObj_002405f4_value {
    u8 pad_0[20];
    s32 f_14;
    u32 f_18;
};

_Static_assert(offsetof(R4uObj_002405f4_value, f_14) == 0x14, "R4uObj_002405f4_value.f_14");
_Static_assert(offsetof(R4uObj_002405f4_value, f_18) == 0x18, "R4uObj_002405f4_value.f_18");

struct R4uObj_00240614_value {
    u8 pad_0[20];
    GT_PTR32(void) f_14;
    u32 f_18;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00240614_value, f_14) == 0x14, "R4uObj_00240614_value.f_14");
_Static_assert(offsetof(R4uObj_00240614_value, f_18) == 0x18, "R4uObj_00240614_value.f_18");
#endif

struct R4uObj_00240710_value {
    u8 pad_0[20];
    GT_PTR32(void) f_14;
    s32 f_18;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00240710_value, f_14) == 0x14, "R4uObj_00240710_value.f_14");
_Static_assert(offsetof(R4uObj_00240710_value, f_18) == 0x18, "R4uObj_00240710_value.f_18");
#endif

struct R4uObj_0024084c_object2 {
    GT_PTR32(R4uObj_0024084c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024084c_object2, f_0) == 0x0, "R4uObj_0024084c_object2.f_0");
#endif

struct R4uObj_0024084c_value {
    u8 pad_0[20];
    union {
        s32 f_14;
        GT_PTR32(void) f_14_ptr;
    };
    s32 f_18;
    union {
        s8 f_1c;
        u8 f_1c_u8;
    };
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024084c_value, f_14) == 0x14, "R4uObj_0024084c_value.f_14");
_Static_assert(offsetof(R4uObj_0024084c_value, f_18) == 0x18, "R4uObj_0024084c_value.f_18");
_Static_assert(offsetof(R4uObj_0024084c_value, f_1c) == 0x1c, "R4uObj_0024084c_value.f_1c");
#endif

struct R4uObj_0024084c_ptr {
    GT_PTR32(R4uVt_0024084c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024084c_ptr, f_0) == 0x0, "R4uObj_0024084c_ptr.f_0");
#endif

struct R4uObj_002409f8_obj1 {
    GT_PTR32(R4uVt_002409f8_obj1) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002409f8_obj1, f_0) == 0x0, "R4uObj_002409f8_obj1.f_0");
#endif

struct R4uObj_002409f8_object4 {
    GT_PTR32(R4uObj_002409f8_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002409f8_object4, f_0) == 0x0, "R4uObj_002409f8_object4.f_0");
#endif

struct R4uObj_002409f8_ptr {
    GT_PTR32(R4uVt_002409f8_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002409f8_ptr, f_0) == 0x0, "R4uObj_002409f8_ptr.f_0");
#endif

struct R4uObjNest_00240adc_1 {
    u8 pad_0[24];
    u32 f_18;
};

_Static_assert(offsetof(R4uObjNest_00240adc_1, f_18) == 0x18, "R4uObjNest_00240adc_1.f_18");

struct R4uObj_00240b64_object4 {
    GT_PTR32(R4uObj_00240b64_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00240b64_object4, f_0) == 0x0, "R4uObj_00240b64_object4.f_0");
#endif

struct R4uObj_00240b64_ptr {
    GT_PTR32(R4uVt_00240b64_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00240b64_ptr, f_0) == 0x0, "R4uObj_00240b64_ptr.f_0");
#endif

struct R4uObj_00240c28_value2 {
    u8 pad_0[20];
    s32 f_14;
    u32 f_18;
};

_Static_assert(offsetof(R4uObj_00240c28_value2, f_14) == 0x14, "R4uObj_00240c28_value2.f_14");
_Static_assert(offsetof(R4uObj_00240c28_value2, f_18) == 0x18, "R4uObj_00240c28_value2.f_18");

struct R4uObj_00240c28_object {
    GT_PTR32(void) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00240c28_object, f_0) == 0x0, "R4uObj_00240c28_object.f_0");
#endif

struct R4uObj_00240e1c_object4 {
    GT_PTR32(R4uObj_00240e1c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00240e1c_object4, f_0) == 0x0, "R4uObj_00240e1c_object4.f_0");
#endif

struct R4uObj_00240e1c_object {
    GT_PTR32(R4uVt_00240e1c_object) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00240e1c_object, f_0) == 0x0, "R4uObj_00240e1c_object.f_0");
#endif

struct R4uObj_00240e1c_ptr {
    GT_PTR32(R4uVt_00240e1c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00240e1c_ptr, f_0) == 0x0, "R4uObj_00240e1c_ptr.f_0");
#endif

struct R4uObj_00240f5c_object4 {
    GT_PTR32(R4uObj_00240f5c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00240f5c_object4, f_0) == 0x0, "R4uObj_00240f5c_object4.f_0");
#endif

struct R4uObj_00240f5c_object {
    GT_PTR32(R4uVt_00240f5c_object) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00240f5c_object, f_0) == 0x0, "R4uObj_00240f5c_object.f_0");
#endif

struct R4uObj_00240f5c_ptr {
    GT_PTR32(R4uVt_00240f5c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00240f5c_ptr, f_0) == 0x0, "R4uObj_00240f5c_ptr.f_0");
#endif

struct R4uObj_00241144_object {
    GT_PTR32(void) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00241144_object, f_0) == 0x0, "R4uObj_00241144_object.f_0");
#endif

struct R4uObj_00241188_object {
    GT_PTR32(R4uVt_00241188_object) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00241188_object, f_0) == 0x0, "R4uObj_00241188_object.f_0");
_Static_assert(offsetof(R4uObj_00241188_object, f_38) == 0x38, "R4uObj_00241188_object.f_38");
#endif

struct R4uObj_00241330_object4 {
    GT_PTR32(R4uObj_00241330_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00241330_object4, f_0) == 0x0, "R4uObj_00241330_object4.f_0");
#endif

struct R4uObj_00241330_ptr {
    GT_PTR32(R4uVt_00241330_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00241330_ptr, f_0) == 0x0, "R4uObj_00241330_ptr.f_0");
#endif

struct R4uObj_00242f64_object3 {
    GT_PTR32(R4uObj_00242f64_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00242f64_object3, f_0) == 0x0, "R4uObj_00242f64_object3.f_0");
#endif

struct R4uObj_00242f64_ptr {
    GT_PTR32(R4uVt_00242f64_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00242f64_ptr, f_0) == 0x0, "R4uObj_00242f64_ptr.f_0");
#endif

struct R4uObj_002430a8_object3 {
    GT_PTR32(R4uObj_002430a8_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002430a8_object3, f_0) == 0x0, "R4uObj_002430a8_object3.f_0");
#endif

struct R4uObj_002430a8_ptr {
    GT_PTR32(R4uVt_002430a8_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002430a8_ptr, f_0) == 0x0, "R4uObj_002430a8_ptr.f_0");
#endif

struct R4uObj_002431a0_object3 {
    GT_PTR32(R4uObj_002431a0_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002431a0_object3, f_0) == 0x0, "R4uObj_002431a0_object3.f_0");
#endif

struct R4uObj_002431a0_ptr {
    GT_PTR32(R4uVt_002431a0_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002431a0_ptr, f_0) == 0x0, "R4uObj_002431a0_ptr.f_0");
#endif

struct R4uObj_00243294_object3 {
    GT_PTR32(R4uObj_00243294_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00243294_object3, f_0) == 0x0, "R4uObj_00243294_object3.f_0");
#endif

struct R4uObj_00243294_ptr {
    GT_PTR32(R4uVt_00243294_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00243294_ptr, f_0) == 0x0, "R4uObj_00243294_ptr.f_0");
#endif

struct R4uObj_002433d0_object2 {
    GT_PTR32(void) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002433d0_object2, f_0) == 0x0, "R4uObj_002433d0_object2.f_0");
#endif

struct R4uObj_00243638_obj1 {
    GT_PTR32(R4uVt_00243638_tmp6) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00243638_obj1, f_0) == 0x0, "R4uObj_00243638_obj1.f_0");
#endif

struct R4uObj_00243638_obj12 {
    GT_PTR32(R4uVt_00243638_tmp2) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00243638_obj12, f_0) == 0x0, "R4uObj_00243638_obj12.f_0");
#endif

struct R4uObj_00243638_object3 {
    GT_PTR32(R4uObj_00243638_ptr2) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00243638_object3, f_0) == 0x0, "R4uObj_00243638_object3.f_0");
#endif

struct R4uObj_00243638_ptr2 {
    GT_PTR32(R4uVt_00243638_ptr2) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00243638_ptr2, f_0) == 0x0, "R4uObj_00243638_ptr2.f_0");
#endif

struct R4uObjNest_00243638_1 {
    u32 f_0;
};

_Static_assert(offsetof(R4uObjNest_00243638_1, f_0) == 0x0, "R4uObjNest_00243638_1.f_0");

extern s32 r4u_arrs32_0056550c[];
extern s32 r4u_callee2_00331fd8(u8 *object, void *object2);
extern s32 r4u_callee2_0035c804(s32 *object, s32 value2);
extern s32 r4u_callee3_0035c804(void *object, void *object2, u32 value3);
extern s32 r4u_callee4_0035c804(u32 value, s32 value2);
extern s32 r4u_callee5_0035c804(void *object, u32 value2, u32 value3);
extern s32 r4u_callee6_0035c804(float fvalue, u32 value2, u32 value3);
extern s32 r4u_callee_00331f60(u32 *object);
extern s32 r4u_callee_00331fd8(u8 *object, u8 *object2);
extern s32 r4u_callee_00332170(u8 *object, u8 *object2, s32 value3);
extern s32 r4u_callee_0035c804(void *object, s32 value2);
extern s32 r4u_callee_0041889c(void *object, s8 value2, u32 value3);
extern s8 r4u_arrs8_00570fd0[];
extern u32 r4u_arru32_004f289c[];
extern u32 r4u_arru32_00570fd0[];
extern u32 r4u_callee2_002433d0(void *object, void *object2);
extern u32 r4u_callee3_003ead1c(void *object, u8 *object2, u32 value3);
extern u32 r4u_callee4_00381eb8(void *object, void *object2, void *object3);
extern u32 r4u_callee_002433d0(void *object, s32 *object2);
extern u32 r4u_callee_0031a528(void *object);
extern u32 r4u_callee_00356edc(void *object);
extern u32 r4u_callee_0036cf28(void *object);
extern u32 r4u_callee_0036d328(u32 value, u32 value2, u32 value3, u32 value4);
extern float r4u_callee_00379c58(u32 value, u32 value2);
extern u32 r4u_callee_00379f7c(u32 value, u32 value2, u32 value3);
extern u32 r4u_callee_00385124(void *object, void *object2, void *object3);
extern u32 r4u_data_00243638[];
extern u32 r4u_data_00344d68;
extern u32 r4u_data_0038996c;
extern u32 r4u_data_003ead1c;
extern u32 r4u_data_0048a868;
extern u32 r4u_data_0048a870;
extern u32 r4u_data_00565524;
extern u32 r4u_func_0023ff60[];
extern u32 r4u_func_0024012c[];
extern u32 r4u_func_002403ec[];
extern u32 r4u_func_002409f8[];
extern u32 r4u_func_00240adc[];
extern u32 r4u_func_00240b64[];
extern u32 r4u_func_0024109c[];
extern u32 r4u_func_00241330[];
extern u32 r4u_func_00242f64[];
extern u32 r4u_func_002430a8[];
extern u32 r4u_func_002431a0[];
extern u32 r4u_func_00243294[];
extern GT_PTR32(u8) r4u_tbl_004aac64[];
extern GT_PTR32(u8) r4u_tbl_004aacb4[];
extern GT_PTR32(u8) r4u_tbl_004aace4[];
extern GT_PTR32(u8) r4u_tbl_004aacf0[];
extern GT_PTR32(u8) r4u_tbl_004ba340[];
extern GT_PTR32(u8) r4u_tbl_004dad48[];
extern GT_PTR32(u8) r4u_tbl_004dad60[];
extern GT_PTR32(u8) r4u_tbl_004dad78[];
extern GT_PTR32(u8) r4u_tbl_004dad98[];
extern GT_PTR32(u8) r4u_tbl_004dada8[];
extern GT_PTR32(u8) r4u_tbl_004dadd8[];
extern GT_PTR32(u8) r4u_tbl_004dadf8[];
extern GT_PTR32(u8) r4u_tbl_004dae08[];
extern GT_PTR32(u8) r4u_tbl_004dae40[];
extern GT_PTR32(u8) r4u_tbl_004dae58[];
extern GT_PTR32(u8) r4u_tbl_004dae68[];
extern GT_PTR32(u8) r4u_tbl_004dae98[];
extern GT_PTR32(u8) r4u_tbl_004daeb8[];
extern GT_PTR32(u8) r4u_tbl_004daed0[];
extern GT_PTR32(u8) r4u_tbl_004daf40[];
extern GT_PTR32(u8) r4u_tbl_004dafa0[];
extern GT_PTR32(u8) r4u_tbl_004dafd8[];
extern GT_PTR32(u8) r4u_tbl_004db018[];
extern GT_PTR32(u8) r4u_tbl_004db038[];
extern GT_PTR32(u8) r4u_tbl_004db190[];
extern GT_PTR32(u8) r4u_tbl_004db3e8[];
extern GT_PTR32(u8) r4u_tbl_004db3f8[];
extern u8 r4u_arru8_004a9e5c[];
extern u8 r4u_arru8_004aac4c[];
extern u8 r4u_arru8_004aac50[];
extern u8 r4u_arru8_004aac54[];
extern u8 r4u_arru8_004aac60[];
extern u8 r4u_arru8_004aac68[];
extern u8 r4u_arru8_004aac70[];
extern u8 r4u_arru8_004aac78[];
extern u8 r4u_arru8_004aac80[];
extern u8 r4u_arru8_004aac88[];
extern u8 r4u_arru8_004aac90[];
extern u8 r4u_arru8_004aaca0[];
extern u8 r4u_arru8_004aaca4[];
extern u8 r4u_arru8_004aacc0[];
extern u8 r4u_arru8_004aaccc[];
extern u8 r4u_arru8_004aacd8[];
extern u8 r4u_arru8_004aacf4[];
extern u8 r4u_arru8_004aacf8[];
extern u8 r4u_arru8_004aacfc[];
extern u8 r4u_arru8_004aad00[];
extern u8 r4u_arru8_004aad04[];
extern u8 r4u_arru8_004aad08[];
extern u8 r4u_arru8_004aad0c[];
extern u8 r4u_arru8_004aad18[];
extern u8 r4u_arru8_004aad1c[];
extern u8 r4u_arru8_004aad20[];
extern u8 r4u_arru8_004aad24[];
extern u8 r4u_arru8_004aad28[];
extern u8 r4u_arru8_004aad2c[];
extern u8 r4u_arru8_004f2f14[];
extern u8 r4u_arru8_004f2f24[];
extern u8 r4u_arru8_004f2f9c[];
extern u8 r4u_arru8_004f2fc0[];
extern u8 r4u_arru8_0056550c[];
extern u8 r4u_arru8_00570fd0[];
extern u8 r4u_arru8_00570fdc[];
extern u8 r4u_callee_0031a390(void * value, u8 value2);
extern u8 r4u_code_00240410[];
extern u8 r4u_code_00241324[];
extern u8 r4u_str_004a9d98[];
extern u8 r4u_str_004a9da0[];
extern u8 r4u_str_004a9da8[];
extern u8 r4u_str_004a9df4[];
extern u8 r4u_str_004a9dfc[];
extern u8 r4u_str_004a9e28[];
extern u8 r4u_str_004a9e64[];
extern u8 r4u_str_004a9e6c[];
extern u8 r4u_str_004a9ef0[];
extern u8 r4u_str_004a9f00[];
extern u8 r4u_str_004a9f30[];
extern u8 r4u_str_004a9f44[];
extern u8 r4u_str_004a9f88[];
extern u8 r4u_str_004a9fcc[];
extern u8 r4u_str_004a9fe0[];
extern u8 r4u_str_004aa02c[];
extern u8 r4u_str_004aa040[];
extern u8 r4u_str_004aa068[];
extern u8 r4u_str_004aa088[];
extern u8 r4u_str_004aa0d0[];
extern u8 r4u_str_004aa10c[];
extern u8 r4u_str_004aa128[];
extern u8 r4u_str_004aa174[];
extern u8 r4u_str_004aa1a4[];
extern u8 r4u_str_004aa1d8[];
extern u8 r4u_str_004aa234[];
extern u8 r4u_str_004aa240[];
extern u8 r4u_str_004aa358[];
extern u8 r4u_str_004aa370[];
extern u8 r4u_str_004aa3c4[];
extern u8 r4u_str_004aa414[];
extern u8 r4u_str_004aa464[];
extern u8 r4u_str_004aa680[];
extern u8 r4u_str_004aa90c[];
extern u8 r4u_str_004aa940[];
extern u8 r4u_str_004aa954[];
extern u8 r4u_str_004aaa64[];
extern u8 r4u_str_004aaa70[];
extern u8 r4u_str_004aaa9c[];
extern u8 r4u_str_004aaaa4[];
extern u8 r4u_str_004aaab4[];
extern u8 r4u_str_004aaabc[];
extern u8 r4u_str_004aaac4[];
extern u8 r4u_str_004aaad0[];
extern u8 r4u_str_004aaadc[];
extern u8 r4u_str_004aaaec[];
extern u8 r4u_str_004aab8c[];
extern u8 r4u_str_004aab94[];
extern u8 r4u_str_004aab9c[];
extern u8 r4u_str_004aac34[];
extern u8 r4u_str_004aac58[];
extern u8 r4u_str_004aac98[];
extern u8 r4u_str_004aacac[];
extern u8 r4u_str_004aacb8[];
extern u8 r4u_str_004aacc4[];
extern u8 r4u_str_004aacd0[];
extern u8 r4u_str_004aacdc[];
extern u8 r4u_str_004aace8[];
extern u8 r4u_str_004aad10[];
extern u8 r4u_str_004aad30[];
extern GT_PTR32(u8) r4u_arru8ptr_004db4a8[];
extern void * r4u_callee_00257c20(u32 value, u32 value2);
extern void * r4u_callee_00272a94(void);
extern void * r4u_callee_003275e0(u32 value);
extern void * r4u_callee_00344bfc(s32 *object);
extern void * r4u_callee_00344c30(void *object);
extern void * r4u_callee_00344cb8(void *object);
extern void * r4u_callee_00344cfc(void *object);
extern void * r4u_callee_00344d68(void *object);
extern void * r4u_callee_00344e10(s32 *object);
extern void * r4u_callee_00344e44(s32 *object);
extern void * r4u_callee_00344eac(float fvalue, s32 *object2);
extern void * r4u_callee_00344f04(void *object, void *object2);
extern void * r4u_callee_00344f54(void *object, void *object2);
extern void * r4u_callee_00344fa0(void *object, void *object2);
extern void * r4u_callee_00345150(float fvalue, s32 *object2);
extern void * r4u_callee_003451a8(void *object, s32 *object2);
extern void * r4u_callee_0036ddc8(u32 value, u32 value2);
extern GT_PTR32(void) r4u_ptr_0048a864;
extern GT_PTR32(void) r4u_ptr_0048a86c;
extern void r4u_callee2_00240598(s32 value, void *object2, u32 value3, u8 value4);
extern void r4u_callee2_002409b8(void *object, u32 value2);
extern u32 r4u_callee2_002579ec(s32 *object);
extern void r4u_callee2_00257ad8(s32 *object, s32 value2);
extern void r4u_callee2_00281b1c(void *object, void *object2);
extern void r4u_callee2_00331254(s32);
extern void r4u_callee2_0033367c(void *object, u32 value2, void *object3);
extern void r4u_callee2_0036cf28(void *object);
extern void r4u_callee2_00375a88(void *object, u32 *object2, u32 value3);
extern void r4u_callee2_0038142c(void *object, void *object2, void *object3);
extern void r4u_callee2_003815e0(void *object, s32 *object2);
extern void r4u_callee2_00381eb8(void *object, s32 value2, void *object3);
extern void r4u_callee2_00382fb0(u32 value, void *object2, u32 value3);
extern void r4u_callee2_0038996c(void *object, void *object2, u32 value3, u32 value4);
extern void r4u_callee2_003ead1c(s32 *object, u8 *object2, u32 value3);
extern void r4u_callee3_00331254(void *object, u32 value2, u32 value3);
extern void r4u_callee3_0036cf28(float fvalue);
extern void r4u_callee3_0038142c(float fvalue, void *object2, void *object3);
extern void r4u_callee3_00381eb8(u32 *object, void *object2, void *object3);
extern void r4u_callee5_00381eb8(void *object, void *object2);
extern void r4u_callee_00240460(u32 *object);
extern void r4u_callee_002404fc(u32 *object, u32 value2, u32 value3, u8 value4);
extern void r4u_callee_0024055c(void *);
extern void r4u_callee_00240598(void *object, void *object2, u32 value3, u8 value4);
extern void r4u_callee_00240710(s32 value, void *object2);
extern void r4u_callee_002409b8(void *object, u32);
extern void r4u_callee_00257930(s32 *object);
extern u32 r4u_callee_002579ec(void *object);
extern void r4u_callee_00257a08(void *object);
extern u32 r4u_callee_00257ab8(s32 *object, void *object2);
extern void r4u_callee_00257ad8(void *object, s32 value2);
extern void r4u_callee_00257b7c(void *object);
extern void r4u_callee_00265b3c(void *object, void *object2);
extern void r4u_callee_00265d68(void *object);
extern void r4u_callee_002692d4(void *object, void *object2);
extern void r4u_callee_00272aa0(void *object);
extern void r4u_callee_00272acc(void *source_object);
extern void r4u_callee_002740b0(void *object);
extern void r4u_callee_00278e50(u32 value, s32 *object2);
extern void r4u_callee_0027a914(u32 *object, void *object2);
extern void r4u_callee_00281b1c(void *object, u32 value2);
extern void r4u_callee_00283eec(void *out_slot, float value);
extern void r4u_callee_0028e114(u32 *object, void *object2, u32 value3, u32 value4, void *object5, void *object6);
extern void r4u_callee_00293a6c(void *object, u8 value2);
extern void r4u_callee_00331254(s32 value);
extern void r4u_callee_00332018(u32 *object, u32 value2, u32 value3);
extern void r4u_callee_0033367c(void *object, u32 value2, void *object3, void *object4);
extern void *r4u_callee_00375a88(u32 *object, u32 *object2, u32 value3);
extern void r4u_callee_00378830(s8 *object, s8 *object2, u32 value3);
extern void r4u_callee_0038142c(void *object, void *object2);
extern void r4u_callee_003815e0(void *object, void *object2);
extern void r4u_callee_00381eb8(void *object, void *object2, void *object3);
extern void r4u_callee_003824ec(void *object, u32 value2);
extern void r4u_callee_00382e98(u32 value, void *object2, void *object3);
extern u32 r4u_callee_00382fb0(void *object, void *object2, u32 value3);
extern void r4u_callee_00383108(void *object, void *object2, u32 value3);
extern void r4u_callee_0038450c(void *object, void *object2, u32 value3);
extern void r4u_callee_00384f44(s32 *object, s32 *object2);
extern void r4u_callee_00384ff8(void *object);
extern void r4u_callee_00385054(void *object, void *object2);
extern void r4u_callee_00386004(void *object, void *object2, u32 value3);
extern void r4u_callee_0038951c(void *object, void *object2, u32 value3, u32 value4);
extern void r4u_callee_0038996c(void *object, void *object2, u32 value3);
extern void r4u_callee_003ead1c(void *object, u8 *object2, u32 value3);
extern void r4u_callee_003fcad4(void *object, s32 value2, s32 value3, void *object4);
extern u32 r4u_callee_00418854(void *object, void *object2, void *object3);

R4uObj_00240c28_object *r4u_adhoc_00240c28(R4uObj_00240c28_object *object, R4uObj_00240c28_value2 *value2);
s32 r4u_adhoc_002405f4(R4uObj_002405f4_value *value, u32 value2);
void *r4u_adhoc_002433d0(void *value, R4uObj_002433d0_object2 *object2);
void fn_str_adhocdiscovermode_00241788(s32 *object);
u32 fn_str_adhocmatchingmessagetype_0024165c(s32 *object);
void fn_str_adhocmatchingmode_00241530(s32 *object);
void fn_str_adhocscanstate_00241404(s32 *object);
void fn_str_broadcast_00241fbc(s32 *object);
u32 fn_str_copyfromstring_00241188(R4uObj_00241188_object *object);
u32 fn_str_disconnect_00242598(s32 *object);
u32 fn_str_disconnect_002426c4(s32 *object);
u32 fn_str_disconnect_002427f0(s32 *object);
u32 fn_str_dualshock2_small_0024246c(s32 *object);
void fn_str_fileerror_00242ca0(s32 *object);
void fn_str_gametype_00241d64(s32 *object);
void fn_str_getfloat_00242dcc(s32 *object);
void fn_str_hbinaryreader_00243638(u32 *object, u32 value2, R4uObj_00243638_object3 *object3);
void fn_str_inactive_00242a48(s32 *object);
void fn_str_internet_00241b0c(s32 *object);
void fn_str_language_00242340(s32 *object);
void fn_str_logitechassignmode_00242b74(s32 *object);
void fn_str_networkerror_00242214(s32 *object);
void fn_str_networksystemtype_00241c38(s32 *object);
void fn_str_stick_bx1_0024291c(s32 *object);
void fn_str_systemdefault_002418b4(s32 *object);
void fn_str_textconv_00243388(s32 *object);
void fn_str_timeouttype_002420e8(s32 *object);
void fn_str_topologytype_00241e90(s32 *object);
void fn_str_transmitchannel_002419e0(s32 *object);
u32 r4u_adhoc_002402dc(R4uObj_002402dc_object *object);
void r4u_adhoc_00240460(R4uObj_00240460_object *object);
void r4u_adhoc_0024049c(R4uObj_0024049c_object *object, u32 value2, u32 value3, u8 value4);
void r4u_adhoc_002404fc(R4uObj_002404fc_object *object, u32 value2, u32 value3, u8 value4);
void r4u_adhoc_0024055c(R4uObj_0024055c_value *value);
void r4u_adhoc_00240598(R4uObj_00240598_value *value, u32 value2, u32 value3, u8 value4);
void *r4u_adhoc_00240614(R4uObj_00240614_value *value, s32 value2, void *value3, s32 value4);
void r4u_adhoc_002406b4(s32 value, s32 value2);
void r4u_adhoc_00240710(R4uObj_00240710_value *value, void *value2);
void r4u_adhoc_0024084c(R4uObj_0024084c_value *value, R4uObj_0024084c_object2 *object2);
void r4u_adhoc_002409f8(u32 value, u32 value2, s32 value3, R4uObj_002409f8_object4 *object4);
void r4u_adhoc_00240adc(u32 *object, u32 value2, s32 value3);
void r4u_adhoc_00240b64(u32 value, u32 value2, s32 value3, R4uObj_00240b64_object4 *object4);
u32 r4u_adhoc_00240c7c(void *value);
void r4u_adhoc_00240ccc(void *value);
u32 r4u_adhoc_00240d1c(void *value, u32 value2, u32 value3, u8 value4);
void r4u_adhoc_00240d9c(void *value, u32 value2, u32 value3, u32 value4_word);
u32 r4u_adhoc_00240e1c(R4uObj_00240e1c_object *object, u32 *object2, u32 value3, R4uObj_00240e1c_object4 *object4);
u32 r4u_adhoc_00240f5c(R4uObj_00240f5c_object *object, u32 *object2, u32 value3, R4uObj_00240f5c_object4 *object4);
void r4u_adhoc_00241144(R4uObj_00241144_object *object);
void r4u_adhoc_00241330(u32 value, u32 value2, s32 value3, R4uObj_00241330_object4 *object4);
void r4u_adhoc_00242f64(u32 *object, s32 value2, R4uObj_00242f64_object3 *object3);
void r4u_adhoc_002430a8(u32 *object, s32 value2, R4uObj_002430a8_object3 *object3);
void r4u_adhoc_002431a0(u32 *object, s32 value2, R4uObj_002431a0_object3 *object3);
void r4u_adhoc_00243294(u32 *object, s32 value2, R4uObj_00243294_object3 *object3);

#endif
