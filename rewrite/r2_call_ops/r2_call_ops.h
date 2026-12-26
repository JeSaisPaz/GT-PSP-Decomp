/* GT PSP EBOOT call-containing operations (Range 2). */
#ifndef R2_CALL_OPS_H
#define R2_CALL_OPS_H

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
typedef struct GenObj_mech_co_000b7e0c_tmp GenObj_mech_co_000b7e0c_tmp;
typedef struct GenObj_mech_co_000db160_tmp GenObj_mech_co_000db160_tmp;
typedef struct GenObj_mech_co_000dffb8_tmp2 GenObj_mech_co_000dffb8_tmp2;
typedef struct GenObj_mech_co_arg2_999d2e GenObj_mech_co_arg2_999d2e;
typedef struct GenObj_mech_co_arg0_11b1d0 GenObj_mech_co_arg0_11b1d0;
typedef struct GenObj_mech_co_000f99d0_tmp GenObj_mech_co_000f99d0_tmp;
typedef struct GenObj_mech_co_000f9a84_tmp GenObj_mech_co_000f9a84_tmp;
typedef struct GenObj_mech_co_000f9b9c_tmp GenObj_mech_co_000f9b9c_tmp;
typedef struct GenObj_mech_co_arg0_f46eab GenObj_mech_co_arg0_f46eab;
typedef struct GenObj_mech_co_00123eac_tmp GenObj_mech_co_00123eac_tmp;
typedef struct GenObj_mech_co_00124124_tmp GenObj_mech_co_00124124_tmp;
typedef struct GenObj_mech_co_00124154_tmp GenObj_mech_co_00124154_tmp;
typedef struct GenObj_mech_co_00124174_tmp GenObj_mech_co_00124174_tmp;
typedef struct GenObj_mech_co_001249d0_tmp GenObj_mech_co_001249d0_tmp;
typedef struct GenObj_mech_co_00124d44_tmp GenObj_mech_co_00124d44_tmp;
typedef struct GenObj_mech_co_arg0_6eb385 GenObj_mech_co_arg0_6eb385;
typedef struct GenObj_mech_co_0012e0a4_tmp GenObj_mech_co_0012e0a4_tmp;
typedef struct GenObj_mech_co_0012e100_tmp GenObj_mech_co_0012e100_tmp;
typedef struct GenTailObj_001232ec GenTailObj_001232ec;
struct GenTailObj_001232ec {
    u8 pad_0[1];
};
struct __attribute__((may_alias)) GenObj_mech_co_000b7e0c_tmp {
    u8 pad_0[20];
    u32 f_14;
};
_Static_assert(offsetof(GenObj_mech_co_000b7e0c_tmp, f_14) == 0x14, "GenObj_mech_co_000b7e0c_tmp.f_14");
struct __attribute__((may_alias)) GenObj_mech_co_000db160_tmp {
    u8 pad_0[120];
    u32 f_78;
};
_Static_assert(offsetof(GenObj_mech_co_000db160_tmp, f_78) == 0x78, "GenObj_mech_co_000db160_tmp.f_78");
struct __attribute__((may_alias)) GenObj_mech_co_000dffb8_tmp2 {
    u8 pad_0[1332];
    u32 f_534;
};
_Static_assert(offsetof(GenObj_mech_co_000dffb8_tmp2, f_534) == 0x534, "GenObj_mech_co_000dffb8_tmp2.f_534");
struct __attribute__((may_alias)) GenObj_mech_co_arg2_999d2e {
    u8 pad_0[24];
    union __attribute__((packed)) {
        GT_PTR32(GenObj_mech_co_arg0_11b1d0) f_18;
        GT_PTR32(GenObj_mech_co_arg0_11b1d0) f_18_ptr1;
    };
    u8 pad_1c[4];
    u32 f_20;
    float f_24;
    float f_28;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_co_arg2_999d2e, f_18) == 0x18, "GenObj_mech_co_arg2_999d2e.f_18");
_Static_assert(offsetof(GenObj_mech_co_arg2_999d2e, f_20) == 0x20, "GenObj_mech_co_arg2_999d2e.f_20");
_Static_assert(offsetof(GenObj_mech_co_arg2_999d2e, f_24) == 0x24, "GenObj_mech_co_arg2_999d2e.f_24");
_Static_assert(offsetof(GenObj_mech_co_arg2_999d2e, f_28) == 0x28, "GenObj_mech_co_arg2_999d2e.f_28");
#endif
struct __attribute__((may_alias)) GenObj_mech_co_arg0_11b1d0 {
    u8 pad_0[24];
    float f_18;
    u8 pad_1c[4];
    float f_20;
    float f_24;
    float f_28;
};
_Static_assert(offsetof(GenObj_mech_co_arg0_11b1d0, f_18) == 0x18, "GenObj_mech_co_arg0_11b1d0.f_18");
_Static_assert(offsetof(GenObj_mech_co_arg0_11b1d0, f_20) == 0x20, "GenObj_mech_co_arg0_11b1d0.f_20");
_Static_assert(offsetof(GenObj_mech_co_arg0_11b1d0, f_24) == 0x24, "GenObj_mech_co_arg0_11b1d0.f_24");
_Static_assert(offsetof(GenObj_mech_co_arg0_11b1d0, f_28) == 0x28, "GenObj_mech_co_arg0_11b1d0.f_28");
struct __attribute__((may_alias)) GenObj_mech_co_000f99d0_tmp {
    u8 pad_0[16];
    u8 f_10;
};
_Static_assert(offsetof(GenObj_mech_co_000f99d0_tmp, f_10) == 0x10, "GenObj_mech_co_000f99d0_tmp.f_10");
struct __attribute__((may_alias)) GenObj_mech_co_000f9a84_tmp {
    u8 pad_0[4];
    u32 f_4;
};
_Static_assert(offsetof(GenObj_mech_co_000f9a84_tmp, f_4) == 0x4, "GenObj_mech_co_000f9a84_tmp.f_4");
struct __attribute__((may_alias)) GenObj_mech_co_000f9b9c_tmp {
    u8 pad_0[4];
    u32 f_4;
};
_Static_assert(offsetof(GenObj_mech_co_000f9b9c_tmp, f_4) == 0x4, "GenObj_mech_co_000f9b9c_tmp.f_4");
struct __attribute__((may_alias)) GenObj_mech_co_arg0_f46eab {
    u8 pad_0[8112];
    u32 f_1fb0;
};
_Static_assert(offsetof(GenObj_mech_co_arg0_f46eab, f_1fb0) == 0x1fb0, "GenObj_mech_co_arg0_f46eab.f_1fb0");
struct __attribute__((may_alias)) GenObj_mech_co_00123eac_tmp {
    u8 pad_0[84];
    s32 f_54;
};
_Static_assert(offsetof(GenObj_mech_co_00123eac_tmp, f_54) == 0x54, "GenObj_mech_co_00123eac_tmp.f_54");
struct __attribute__((may_alias)) GenObj_mech_co_00124124_tmp {
    u8 pad_0[148];
    float f_94;
};
_Static_assert(offsetof(GenObj_mech_co_00124124_tmp, f_94) == 0x94, "GenObj_mech_co_00124124_tmp.f_94");
struct __attribute__((may_alias)) GenObj_mech_co_00124154_tmp {
    u8 pad_0[152];
    float f_98;
};
_Static_assert(offsetof(GenObj_mech_co_00124154_tmp, f_98) == 0x98, "GenObj_mech_co_00124154_tmp.f_98");
struct __attribute__((may_alias)) GenObj_mech_co_00124174_tmp {
    u8 pad_0[156];
    float f_9c;
};
_Static_assert(offsetof(GenObj_mech_co_00124174_tmp, f_9c) == 0x9c, "GenObj_mech_co_00124174_tmp.f_9c");
struct __attribute__((may_alias)) GenObj_mech_co_001249d0_tmp {
    u8 pad_0[16];
    s32 f_10;
};
_Static_assert(offsetof(GenObj_mech_co_001249d0_tmp, f_10) == 0x10, "GenObj_mech_co_001249d0_tmp.f_10");
struct __attribute__((may_alias)) GenObj_mech_co_00124d44_tmp {
    u8 pad_0[128];
    float f_80;
};
_Static_assert(offsetof(GenObj_mech_co_00124d44_tmp, f_80) == 0x80, "GenObj_mech_co_00124d44_tmp.f_80");
struct __attribute__((may_alias)) GenObj_mech_co_arg0_6eb385 {
    u8 pad_0[24];
    union __attribute__((packed)) {
        u32 f_18;
        GT_PTR32(void) f_18_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_co_arg0_6eb385, f_18) == 0x18, "GenObj_mech_co_arg0_6eb385.f_18");
#endif
struct __attribute__((may_alias)) GenObj_mech_co_0012e0a4_tmp {
    u8 pad_0[16];
    u32 f_10;
    u32 f_14;
};
_Static_assert(offsetof(GenObj_mech_co_0012e0a4_tmp, f_10) == 0x10, "GenObj_mech_co_0012e0a4_tmp.f_10");
_Static_assert(offsetof(GenObj_mech_co_0012e0a4_tmp, f_14) == 0x14, "GenObj_mech_co_0012e0a4_tmp.f_14");
struct __attribute__((may_alias)) GenObj_mech_co_0012e100_tmp {
    u8 pad_0[8];
    u32 f_8;
    u32 f_c;
};
_Static_assert(offsetof(GenObj_mech_co_0012e100_tmp, f_8) == 0x8, "GenObj_mech_co_0012e100_tmp.f_8");
_Static_assert(offsetof(GenObj_mech_co_0012e100_tmp, f_c) == 0xc, "GenObj_mech_co_0012e100_tmp.f_c");
extern float r2_fn_00362524(float fvalue);
extern void r2_fn_000a3310(u32 *object);
extern float r2_fn_000f9b9c(u32 *object, s32 value2);
extern float r2_fn_003622c4(float fvalue);
extern s64 r2_fn_0036d328(u32 value, u32 value2, u32 value3, u32 value4);
extern s64 r2_fn_0036d720(u32 value, u32 value2, u32 value3, u32 value4);
extern s64 r2_fn_0036d394(u32 value, u32 value2, u32 value3, u32 value4);
extern GenObj_mech_co_001249d0_tmp * r2_fn_000d65f4(s32 value, s32 value2);
extern float r2_fn_0036dec8(u32 value, u32 value2);
extern u32 r2_fn_001323fc(u32 value);
extern u32 r2_fn_00131640(u32 *object, u32 value2, u32 value3, u32 value4);
extern u32 r2_fn_b_001323fc(void);
extern u32 r2_fn_001233b4(s32 value);
extern u32 r2_fn_0012e05c(void *object, u32 value2);
extern u32 r2_fn_000ecff8(void);
extern u32 r2_fn_00132584(void *object, u64 code, void *out);
extern u32 r2_fn_0013265c(u32 value, u64);
extern u32 r2_fn_0012cb60(u32 value, u32 value2, u32 value3);
extern u64 r2_fn_0036ae80(s32 value, u32 value2);
extern u32 r2_fn_a_001323fc(u32 value, u32 value2);
extern u32 r2_fn_0013256c(u32 value, u64);
extern GenObj_mech_co_000b7e0c_tmp * r2_fn_000b7db8(s32 value);
extern u32 r2_fn_000f9a60(void *);
extern u32 r2_fn_0036ae4c(u32 value, s32 value2, u32 value3, s32 value4);
extern u32 r2_fn_000f9a84(u32 *object, s32 value2);
extern u32 r2_fn_001237bc(u32 value);
extern u32 r2_fn_00131098(u32 *object, u32 value2, u32 value3, u32 value4);
extern u32 r2_fn_a_00131640(u32 value, u32, u32, u32);
extern u32 r2_fn_0035e344(s32 value);
extern u32 r2_fn_b_00131640(void *, u32, u32, u32);
extern u64 r2_fn_0036cf28(float fvalue);
extern u32 r2_fn_000eced8(void);
extern u32 r2_fn_00131b10(u32 value, u32 value2, u32 value3, u32 value4);
extern s32 r2_fn_001235a8(s32 value);
extern u64 r2_fn_0012c244(u32 value, u32 value2);
extern u32 r2_fn_000b7c40(s32 value);
extern u32 r2_tailcallee_000eb80c_000eb8c4(u32 value1);
extern void r2_tailcallee_001232ec_00121b70(void *value1, u32 value2, u32 value3);
extern u64 r2_fn_0012e0a4(s32 value, s32 value2);
extern u64 r2_fn_0036b1b8(u32 value, u32 value2);
extern u64 r2_fn_0012e100(s32 value, s32 value2);
extern u64 r2_fn_000d6af4(void *);
extern u64 r2_fn_001324ac(s32 value, u32 value2, s32 value3);
extern u8 r2_fn_000d0c9c(void * value);
extern u8 r2_fn_0012e748(void * value, s32 value2);
extern void * r2_fn_a_0035e344(s32 value);
extern s32 r2_fn_003052f0(void);
extern s32 r2_fn_00305308(void);
extern void * r2_fn_a_000f9a84(u32 *object, s32 value2);
extern void * r2_fn_000f99ac(void *object);
extern void * r2_fn_001325f8(u32 value, u64);
extern void * r2_fn_a_000db13c(void *, s32);
extern void * r2_fn_c_001323fc(void);
extern void * r2_fn_a_000f99ac(void *);
extern void * r2_fn_001237b4(void *);
extern void * r2_fn_002ee6f0(u32 value);
extern void * r2_fn_00123120(void *);
extern u32 r2_fn_a_000f9a60(void *);
extern void * r2_fn_000db13c(s32 value, u32 value2);
extern void * r2_fn_a_001325f8(void *object, u64);
extern void r2_fn_000af834(u32 *object, u32 value2, u32 value3);
extern void r2_fn_000e7088(u32 *object, u32 value2_word);
extern void r2_fn_00101f54(s32 value, u32 value2);
extern void r2_fn_00105af0(u32 value, u32 *object2);
extern void r2_fn_a_000e6a7c(void *object);
extern void r2_fn_001241e4(s32 value, s32 value2);
extern void r2_fn_a_000e7088(void *object, u32 value2_word);
extern void r2_fn_000c23fc(u32 *object);
extern u32 r2_fn_00132578(u32 value, u64);
extern void r2_fn_00377b6c(u32 *object, u32 *object2);
extern void r2_fn_00122384(void *object, float fvalue);
extern void r2_fn_00378830(void *object, s8 *object2, u32 value3);
extern void r2_fn_00101eb4(u32 value, s32 value2, float fvalue);
extern void r2_fn_000e0114(u32 *object, void *object2, void *object3);
extern void r2_fn_00101fd8(s32 value, u32 value2);
extern void r2_fn_000e6a7c(u32 *object);
extern void r2_fn_000a1450(void *object, s32 value2);
extern void r2_fn_000ecd34(u32 value, u32 value2);

typedef struct R2CallObjA R2CallObjA;
typedef struct R2CallObjB R2CallObjB;
typedef struct R2CallObjC R2CallObjC;
typedef struct R2CallObjD R2CallObjD;
typedef struct R2CallObjE R2CallObjE;
typedef struct R2CallObjF R2CallObjF;
typedef struct R2CallObjG R2CallObjG;
typedef struct R2CallObjH R2CallObjH;
typedef struct R2CallObjI R2CallObjI;
typedef struct R2CallObjJ R2CallObjJ;
typedef struct R2CallObjK R2CallObjK;
typedef struct R2CallObjL R2CallObjL;
typedef struct R2CallObjM R2CallObjM;
typedef struct R2CallObjN R2CallObjN;
typedef struct R2CallObjO R2CallObjO;
typedef struct R2CallObjP R2CallObjP;
typedef struct R2CallObjQ R2CallObjQ;
typedef struct R2CallObjR R2CallObjR;
typedef struct R2CallObjS R2CallObjS;
typedef struct R2CallObjT R2CallObjT;
typedef struct R2CallObjU R2CallObjU;
typedef struct R2CallObjV R2CallObjV;

#define CONCAT44(hi, lo) (((u64)(hi) << 32) | (u32)(lo))
static __inline__ __attribute__((unused)) u64 r2_concat44(u32 hi, u32 lo) { return ((u64)hi << 32) | lo; }

typedef struct R2LeafObj {
    u8 bytes[0x4000];
} R2LeafObj;
_Static_assert(sizeof(R2LeafObj) == 0x4000, "R2LeafObj size");

/* Objects with a float at +0x14 (0x000b7e0c). */
typedef struct R2KeyObject {
    u8 pad[0x14];
    float value_14;
} R2KeyObject;
_Static_assert(offsetof(R2KeyObject, value_14) == 0x14, "R2KeyObject value offset");

/* Angle state (0x000f25e4): four floats at +0x18..+0x28. */
typedef struct R2AngleState {
    u8 pad_000[0x18];
    float value_18;
    u8 pad_01c[4];
    float value_20;
    float value_24;
    float value_28;
} R2AngleState;
_Static_assert(offsetof(R2AngleState, value_18) == 0x18, "R2AngleState value_18 offset");
_Static_assert(offsetof(R2AngleState, value_20) == 0x20, "R2AngleState value_20 offset");
_Static_assert(offsetof(R2AngleState, value_28) == 0x28, "R2AngleState value_28 offset");

/* Four-word clearing block (0x00122384/0x00122440): words +4..+0x10. */
typedef struct R2ClearBlock {
    u32 word_0;
    u32 value_4;
    u32 value_8;
    u32 value_c;
    u32 value_10;
} R2ClearBlock;
_Static_assert(offsetof(R2ClearBlock, value_4) == 4, "R2ClearBlock value_4 offset");
_Static_assert(offsetof(R2ClearBlock, value_10) == 0x10, "R2ClearBlock value_10 offset");

/* Host object for 0x00114bb8: a clearing block at +0x20c and six more after. */
typedef struct R2ClearSlot {
    u32 word_0;
    u32 value_4;
    u32 value_8;
    u32 value_c;
    u32 value_10;
} R2ClearSlot;
_Static_assert(sizeof(R2ClearSlot) == 0x14, "R2ClearSlot size");
typedef struct R2ClearHost {
    u8 pad_000[0x20c];
    R2ClearSlot slot_20c;
    u8 pad_220[0x268 - 0x220];
    R2ClearSlot slot_268;
    u8 pad_27c[0x2c4 - 0x27c];
    R2ClearSlot slot_2c4;
    u8 pad_2d8[0x2f0 - 0x2d8];
    R2ClearSlot slot_2f0;
    u8 pad_304[0x31c - 0x304];
    R2ClearSlot slot_31c;
    u8 pad_330[0x348 - 0x330];
    R2ClearSlot slot_348;
    u8 pad_35c[0x374 - 0x35c];
    R2ClearSlot slot_374;
    u8 pad_388[0x3a0 - 0x388];
    R2ClearSlot slot_3a0;
} R2ClearHost;
_Static_assert(offsetof(R2ClearHost, slot_20c) == 0x20c, "R2ClearHost slot_20c");
_Static_assert(offsetof(R2ClearHost, slot_3a0) == 0x3a0, "R2ClearHost slot_3a0");

/* Tail target subobject at +0x1fd4 (0x001232ec). */
typedef struct R2ThunkSub {
    u32 word_0;
    u32 extra_4;
} R2ThunkSub;
typedef struct R2ThunkHost {
    u8 pad[0x1fd4];
    R2ThunkSub sub_1fd4;
} R2ThunkHost;
_Static_assert(offsetof(R2ThunkHost, sub_1fd4) == 0x1fd4, "R2ThunkHost sub_1fd4");

extern u8 r2_data_0049d784[]; /* 0x0049d784 */
extern u8 r2_data_004d9d50[]; /* 0x004d9d50 */
extern u8 r2_data_004df0d4[]; /* 0x004df0d4 */
extern u8 r2_data_004dfbd0[]; /* 0x004dfbd0 */
extern u8 r2_data_004ee05c[]; /* 0x004ee05c */
extern u8 r2_data_004ee90c[]; /* 0x004ee90c */
extern u8 r2_data_004ee950[]; /* 0x004ee950 */
extern u8 r2_data_004ee958[]; /* 0x004ee958 */
extern u8 r2_data_004ee960[]; /* 0x004ee960 */

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wstrict-prototypes"
extern float r2_ext_000bf808(s32 a0, s32 a1);
extern float r2_ext_000c0ae0(s32 a0);
extern float r2_ext_000fd0a0(float a0, float a1, s32 a2, u32 a3_word);
extern float r2_ext_000ff568(float a0, float a1, s32 a2, u32 a3_word);
extern float r2_ext_00103874(float a0, s32 * a1);
extern float r2_ext_00103910(float a0, s32 * a1);
extern s32 r2_ext_00105b60(float a0, float a1, float a2, s32 a3);
extern float r2_ext_003459b8(float a0);
extern float r2_ext_003622c4(float a0);
extern float r2_ext_00362524(float a0);
extern float r2_ext_00362604(float a0);
extern u32 fn_str_copy_disable_00133a60(const void *, u32);
extern float fn_str_hbinaryreader_00361f0c(float value);
extern u32 r2_ext_000a1450(void *, void *);
extern u64 r2_ext_000a1ee0(void *);
extern u32 r2_ext_000a3310(void *);
extern R2CallObjB * r2_ext_000a5a0c(void *);
extern s32 r2_ext_000a74a4(void *, void *, s32);
extern u32 r2_ext_000af834(void *, u32, u32);
extern s32 r2_ext_000afd20(s32);
extern void r2_ext_000b0080(void *, u32);
extern void r2_ext_000b1d24(u32);
extern void r2_ext_000b6628(void *, void *);
extern u32 r2_ext_000b7c40(u32 key);
extern R2KeyObject * r2_ext_000b7db8(u32 key);
extern u32 r2_ext_000eb8c4(u32 arg);
extern float r2_ext_000b9574(void *);
extern u8 r2_ext_000c09fc(void *);
extern void r2_ext_000c14ac(u32 value, s32 value2, u32 value3);
extern u32 r2_ext_000c23fc(void *);
extern void r2_ext_000c3834(void *);
extern void r2_ext_000c5544(void *, u32, u32);
extern void r2_ext_000c55d0(void *, u32, u32);
extern void r2_ext_000c5600(void *);
extern u8 * r2_ext_000c7360(s32);
extern s32 r2_ext_000c7430(u32, s32);
extern s32 r2_ext_000cb978(void *);
extern void r2_ext_000cc4f0(void *);
extern u32 * r2_ext_000cc4fc(void *, void *);
extern s32 r2_ext_000cc6ac(void *, void *, u32);
extern void r2_ext_000cc918(void *);
extern s32 r2_ext_000cd76c(void *, void *);
extern void r2_ext_000cde80(void *);
extern s32 r2_ext_000ce01c(void *);
extern u32 r2_ext_000ce090(void);
extern void r2_ext_000d03a8(void *);
extern s32 r2_ext_000d0c9c(const void *);
extern R2CallObjI * r2_ext_000d0d88(void *);
extern s32 r2_ext_000d0d9c(void *);
extern u8 r2_ext_000d0fc0(void *);
extern s32 r2_ext_000d1028(void *, void *);
extern u16 r2_ext_000d1d88(const void *);
extern u16 r2_ext_000d1d98(void *);
extern u32 r2_ext_000d1da8(const void *);
extern u64 r2_ext_000d1e80(void *);
extern void r2_ext_000d1ed0(void *, u32, u32, u32, u32);
extern u8 * r2_ext_000d20b4(void *);
extern u32 r2_ext_000d2114(void *, void *);
extern s32 r2_ext_000d21c4(void *, u32);
extern s32 r2_ext_000d22fc(const void *);
extern s32 r2_ext_000d2358(const void *);
extern s32 r2_ext_000d23d4(const void *);
extern u32 r2_ext_000d3f94(void);
extern void r2_ext_000d4074(void *, u32, u32, u32);
extern void r2_ext_000d40c0(void *);
extern void r2_ext_000d476c(void *value, u32 value2);
extern u32 r2_ext_000d4918(void *, u32);
extern u32 r2_ext_000d5178(void *, u32);
extern u32 r2_ext_000d5588(void *, u32);
extern s32 r2_ext_000d5b9c(void *, s32);
extern void r2_ext_000d5bbc(void *, u32, u32);
extern s64 r2_ext_000d5c70(void *);
extern u8 r2_ext_000d5e58(void *);
extern u32 r2_ext_000d5f80(void *);
extern u32 r2_ext_000d65f4(void *, s32);
extern u32 r2_ext_000d66a8(void *, u32, u32, u32);
extern s32 r2_ext_000d6788(void *, s32);
extern u64 r2_ext_000d6af4(void *);
extern s32 r2_ext_000d6db4(void *);
extern u32 r2_ext_000d890c(void *, s32);
extern u32 r2_ext_000d8d28(void *, s32);
extern u32 r2_ext_000d8d90(void *, s32);
extern s32 r2_ext_000d8df8(void *, void *);
extern u32 r2_ext_000da24c(void *, u32, s32);
extern s32 r2_ext_000db13c(void *, s32);
extern u32 r2_ext_000e0114(void *, u32, u32);
extern void r2_ext_000e03c0(s32);
extern u32 r2_ext_000e111c(void *);
extern void r2_ext_000e44b8(void *, u32, u32, u32);
extern void r2_ext_000e462c(void *, u32);
extern u32 r2_ext_000e6a7c(void *);
extern u32 r2_ext_000e7088(void *, u32);
extern u32 r2_ext_000ecd34(void *);
extern u32 r2_ext_000eced8(void);
extern void r2_ext_000ecfbc(void *);
extern u32 r2_ext_000ecff8(u32 arg);
extern u64 r2_ext_000ed288(void *);
extern void r2_ext_000f0ab8(void *, u32);
extern void r2_ext_000f0c70(void *, u32, u32, void *);
extern u32 * r2_ext_000f6c80(void *, void *, void *, float);
extern u32 r2_ext_000f73d8(void *, void *, void *, s32);
extern R2CallObjM * r2_ext_000f99ac(void *);
extern u32 r2_ext_000f9a60(void *);
extern u32 r2_ext_000f9a84(void *, s32);
extern float r2_ext_000f9b9c(void *, s32);
extern float r2_ext_000f9c78(void *, s32);
extern void r2_ext_000f9f98(void *);
extern void r2_ext_000f9fe0(void *);
extern u8 r2_ext_000fa2a4(void *);
extern void r2_ext_0010199c(void *);
extern void r2_ext_00101eb4(u32 self, u32 mode, float value);
extern void r2_ext_00101f54(u32 self, u32 mode);
extern void r2_ext_00101fd8(u32 self, u32 mode);
extern void r2_ext_0010415c(void *);
extern void r2_ext_00105af0(u32 self, u32 value);
extern void r2_ext_00106fc0(void *);
extern u32 r2_ext_0010706c(u32);
extern void r2_ext_001073d8(void *);
extern R2CallObjP * r2_ext_00107428(void *, s32);
extern void r2_ext_0010756c(void *);
extern void r2_ext_0010b664(void *, void *, void *);
extern void r2_ext_0011212c(void *);
extern void r2_ext_00112408(void *, void *);
extern float r2_ext_00116698(void *);
extern void r2_ext_001166a0(float, float, void *);
extern void r2_ext_001167cc(float, float, void *);
extern u32 * r2_ext_00116898(void *, void *);
extern u32 * r2_ext_001169b4(void *, void *);
extern u32 r2_ext_0011c064(u32, u32, s32);
extern void r2_ext_00121b68(void *, u32);
extern void r2_ext_001220d8(void *);
extern void r2_ext_00122384(R2ClearSlot *self, float value);
extern void r2_ext_00122488(void *, void *, u32, u32, u32, u32, float, float, float);
extern void r2_ext_001224e8(void *, void *, u32, u32, u32, u32, float, float);
extern void r2_ext_00122ab8(void *, void *);
extern void r2_ext_00122c2c(void *);
extern u32 r2_ext_00123120(void *);
extern u32 r2_ext_001233b4(void *);
extern u32 r2_ext_001235a8(void *);
extern u32 r2_ext_001237b4(void *);
extern u32 r2_ext_001237bc(void *);
extern void r2_ext_00123a0c(void *, void *);
extern u32 * r2_ext_00124194(void *, void *);
extern u32 * r2_ext_001241b8(void *, void *);
extern u32 r2_ext_001241e4(void *, s32);
extern s32 r2_ext_00125fd8(void *);
extern void r2_ext_001263e4(void *);
extern void r2_ext_00126414(void *);
extern void r2_ext_00126454(void *, void *);
extern void r2_ext_0012658c(void *, void *);
extern void r2_ext_00126604(void *);
extern s32 r2_ext_00126958(s32);
extern void r2_ext_00127724(void *, u32, u32);
extern s32 r2_ext_0012b8a4(u32, u32);
extern u64 r2_ext_0012b95c(u32, u32, s32);
extern u32 r2_ext_0012bce0(void *, u32, u32, u32);
extern u32 r2_ext_0012c0cc(u32, u32);
extern u64 r2_ext_0012c110(u32);
extern s64 r2_ext_0012c140(u32);
extern u64 r2_ext_0012c170(u32);
extern u64 r2_ext_0012c244(u32 arg0, u32 arg1);
extern u32 r2_ext_0012c2d0(void *);
extern u32 r2_ext_0012c338(u32, u32, void *);
extern u8 r2_ext_0012c69c(u32, u32);
extern s64 r2_ext_0012c918(u32);
extern void r2_ext_0012ca9c(u32, u32, void *, u32);
extern u32 r2_ext_0012cb60(u32 lo, u32 hi, u32 arg2);
extern u64 r2_ext_0012d014(u32);
extern u32 r2_ext_0012d0a0(u32, s32, void *, s32);
extern void r2_ext_0012d1ec(u32, u32, void *, u32);
extern void r2_ext_0012db20(void *);
extern s32 r2_ext_0012dca0(void *, u32, u32, u32);
extern u32 r2_ext_0012dd70(void *, u32, s32, s32);
extern u32 r2_ext_0012e05c(void *, u32);
extern u64 r2_ext_0012e0a4(void *, s32);
extern u64 r2_ext_0012e100(void *, s32);
extern u32 r2_ext_0012e4dc(void *);
extern u32 r2_ext_0012e73c(void *);
extern s32 r2_ext_0012e748(void *, s32);
extern u32 r2_ext_0012ebfc(void *, u32);
extern s32 r2_ext_0012f8c4(void *);
extern s32 r2_ext_0012f9d4(void *);
extern s32 r2_ext_0012fa64(void *);
extern s32 r2_ext_0012fb0c(void *);
extern s32 r2_ext_0012fbb4(void *);
extern u32 r2_ext_0012fc5c(void *);
extern s32 r2_ext_0012feb0(void *);
extern s32 r2_ext_0012ffb8(void *);
extern s32 r2_ext_00130090(void *);
extern s32 r2_ext_00130120(void *);
extern s32 r2_ext_001301a0(void *);
extern void r2_ext_00131098(u32 self, u32 a1, u32 a2, u32 a3);
extern u32 r2_ext_00131640(u32 self, u32 a1, u32 a2, u32 a3);
extern u32 r2_ext_00131b10(void *, u32, u32, u32);
extern u32 r2_ext_00132184(u32 arg0, u32 arg1);
extern u32 r2_ext_001323fc(void);
extern u32 r2_ext_00132578(u32 arg0, u32 arg1, u32 arg2, u32 arg3);
extern u32 r2_ext_00132584(u32 arg0, u64, u32 arg4);
extern u32 r2_ext_001325f8(u32 arg0, u64);
extern void r2_ext_0013265c(u32 arg0, u32 arg1, u32 arg2, u32 arg3);
extern u64 r2_ext_001324ac(u32 arg0, u32 arg1, u32 arg2);
extern u32 r2_ext_0013256c(u32 arg0, u32 arg1, u32 arg2, u32 arg3);
extern void r2_ext_00121b70(R2ThunkSub *self, u32 arg1, u32 arg2);
extern u32 r2_ext_001326ec(void *, u32);
extern u32 r2_ext_001328dc(u32 value, u64);
extern s32 r2_ext_001340d8(void *, const void *);
extern u32 r2_ext_0015fd70(void);
extern u32 r2_ext_002b4768(float, void *);
extern void r2_ext_002b4774(void *, u32);
extern s32 r2_ext_002b8388(u32, u32);
extern u32 r2_ext_002ee6f0(u32 x);
extern s32 r2_ext_002f169c(void *, u32);
extern s32 r2_ext_00304ac0(void *);
extern u32 r2_ext_003052f0(void);
extern u32 r2_ext_00305308(void);
extern void r2_ext_00305760(void);
extern u8 r2_ext_0030576c(void);
extern s32 r2_ext_0030580c(void *);
extern u32 r2_ext_003059a4(void *, u32);
extern void r2_ext_00305c54(void *);
extern void r2_ext_003061cc(void *);
extern void r2_ext_003063a4(u32, u32);
extern u64 r2_ext_00318490(void);
extern s32 r2_ext_0031c968(void *, s32);
extern u32 r2_ext_0031ca54(void *, u32, u32);
extern u32 r2_ext_00325e88(u32 crc, const void *data, u32 size);
extern u32 * r2_ext_00332018(void *, u32, u32);
extern s32 r2_ext_00332170(void *, void *, s32);
extern void r2_ext_0034a648(void *);
extern void r2_ext_0034a9d4(void *, void *);
extern u32 r2_ext_0034b2e4(float, void *);
extern u32 r2_ext_0035e344(s32);
extern u32 r2_ext_0036ae4c(u32, s32, u32, s32);
extern u32 r2_ext_0036ae80(s32, u32);
extern u64 r2_ext_0036b1b8(u32, u32);
extern u64 r2_ext_0036cf28(float value);
extern u32 r2_ext_0036d328(u32, u32, u32, u32);
extern u64 r2_ext_0036d394(u64 value, u64 pi);
extern u64 r2_ext_0036d720(u64 value, u64 full_turn);
extern float r2_ext_0036dec8(u64 value);
extern u32 * r2_ext_00375bac(void *, void *, u32);
extern u32 * r2_ext_00377b6c(void *, const void *);
extern void r2_ext_00378830(u8 *out, u32 key, u32 size);
extern u32 r2_ext_003b4cfc(void *, void *);
extern u32 r2_ext_003b4d28(void *, void *);
extern u64 r2_ext_003b4d60(void *, void *, void *);
extern u32 r2_ext_003b4e14(void *, void *);
extern u32 r2_ext_003b4e40(void *, void *);
extern u32 r2_ext_003cebd8(void *, s32);
extern u32 r2_ext_003cebf0(void *, s32);
extern u32 r2_ext_003cec08(void *, s32);
extern u32 r2_ext_003cec20(void *, s32);
extern u32 r2_ext_003cec38(void *, s32);
extern u32 r2_ext_003cec68(void *, s32);
extern u32 r2_ext_003cec94(void *, void *);
extern u32 r2_ext_003cecb8(void *, s32);
extern u32 r2_ext_003cecdc(void *, s32);
extern u32 r2_ext_003ced00(void *, s32);
extern u32 r2_ext_003ced24(void *, s32);
extern void r2_ext_003d1b0c(s32, void *);
extern u32 thunk_FUN_00305314(void);
extern u32 thunk_FUN_0034cd70(u32);
#pragma GCC diagnostic pop

void *r2_call_000a3398_op(u32 value);
void *r2_call_000ad350_op(u32 value, u32 value2, u32 value3);
float r2_call_000b7e0c_op(u32 ignored, u32 key);
void r2_call_000bf858_store_int_0x24(R2LeafObj *p_param_1, R2LeafObj *p_param_2);
float r2_call_000c0b30_op(u32 param_1, u32 param_2);
u32 r2_call_000c0e68_get_undefined4_0x10(R2LeafObj *p_param_1, u32 param_2, u32 *param_3);
void *r2_call_000c13c8_op(void);
u32 r2_call_000c74fc_op(void);
s32 r2_call_000c751c_op(void);
s32 r2_call_000c7938_op(void);
u64 r2_call_000d6b68_op(void *object1);
u32 r2_call_000db160_op(void *object1, u32 value2);
void *r2_call_000dffb8_op(void);
u32 r2_call_000eb7b4_op(void);
u32 r2_call_000eb80c_op(void);
u32 r2_call_000eb8c4_op(void);
void r2_call_000ed288_op(u32 *param_1);
void r2_call_000f25e4_op(R2AngleState *state, float value_18, float value_20);
u8 r2_call_000f99d0_op(void *object1);
u32 r2_call_000f9a60_op(void);
u32 r2_call_000f9a84_op(u32 *object, s32 value2);
float r2_call_000f9b9c_op(u32 *object, s32 value2);
float r2_call_000f9c18_op(void *value);
u32 r2_call_000f9c78_op(u32 *param_1, s32 param_2);
float r2_call_000fd0ec_op(u32 param_1, u32 param_2, u32 param_3, u32 param_4);
u32 r2_call_000fd1e4_op(u32 param_1, u32 param_2, u32 param_3, u32 param_4);
float r2_call_000ff5b4_op(u32 param_1, u32 param_2, u32 param_3, u32 param_4);
u32 r2_call_000ff6ac_op(u32 param_1, u32 param_2, u32 param_3, u32 param_4);
void r2_call_00101be0_op(s32 *param_1);
void r2_call_00102038_op(float fvalue, u32 value2);
void r2_call_00103a44_op(u32 param_1, s8 param_2);
void r2_call_00105b00_op(u32 value, u32 value2);
u32 r2_call_00105c84_get_int_0x34(R2LeafObj *p_param_1);
void r2_call_001070f4_op(u32 *param_1, u32 param_2, s8 param_3);
void r2_call_00114bb8_op(R2ClearHost *host);
void r2_call_0011f00c_op(u32 param_1, u32 param_2);
float r2_call_001220fc_op(u32 param_1, float param_2, float param_3);
void r2_call_001232ec_store_undefined4_0x1fd8(GenTailObj_001232ec *value, u32 value2, u32 value3);
u32 r2_call_00123eac_get_undefined4_0x1fb0(GenObj_mech_co_arg0_f46eab *value, u32 value2);
float r2_call_00124124_op(void *object1);
float r2_call_00124154_op(void *object1);
float r2_call_00124174_op(void *object1);
void r2_call_001249d0_op(u32 value, s32 value2);
float r2_call_00124d44_op(void *object1);
u8 * r2_call_0012607c_op(void);
u8 r2_call_001287c8_op(void);
void r2_call_00128810_op(u32 param_1);
u32 r2_call_0012bfe0_op(s32 value, s32 value2, u8 *object3, u32 value4);
u64 r2_call_0012c244_op(u32 value, u32 value2);
s32 r2_call_0012c290_op(u32 value, u32 value2);
u32 r2_call_0012cc0c_op(u32 value, u32 value2);
u64 r2_call_0012e0a4_get_int_0x18(GenObj_mech_co_arg0_6eb385 *value, s32 value2);
u64 r2_call_0012e100_get_int_0x18(GenObj_mech_co_arg0_6eb385 *value, s32 value2);
s64 r2_call_0012e15c_op(u32 value, u32 value2, u32 value3);
void r2_call_0012eb74_op(u32 param_1, u32 *param_2, s32 *param_3, s32 *param_4, u32 *param_5);
u32 r2_call_0012ec5c_op(u32 param_1);
s32 r2_call_0012fbb4_store_undefined1_0x130(R2LeafObj *p_param_1);
u32 r2_call_001303a8_op(u32 param_1, s32 param_2);
void r2_call_00130e38_op(s32 value, s32 value2, void *value3);
s64 r2_call_00131aa4_op(void *value, u32 value2);
u32 r2_call_00131b10_op(void *value, u32 value2, u32 value3, u32 value4);
u32 r2_call_00131b88_op(u32 value, u32 value2);

static __inline__ __attribute__((unused)) u32 r2_f32_bits(float f) { u32 v; __builtin_memcpy(&v, &f, 4); return v; }
static __inline__ __attribute__((unused)) float r2_bits_f32(u32 v) { float f; __builtin_memcpy(&f, &v, 4); return f; }
typedef struct R2CallObjA R2CallObjA;
typedef struct R2CallObjB R2CallObjB;
typedef struct R2CallObjC R2CallObjC;
typedef struct R2CallObjD R2CallObjD;
typedef struct R2CallObjE R2CallObjE;
typedef struct R2CallObjF R2CallObjF;
typedef struct R2CallObjG R2CallObjG;
typedef struct R2CallObjH R2CallObjH;
typedef struct R2CallObjI R2CallObjI;
typedef struct R2CallObjJ R2CallObjJ;
typedef struct R2CallObjK R2CallObjK;
typedef struct R2CallObjL R2CallObjL;
typedef struct R2CallObjM R2CallObjM;
typedef struct R2CallObjN R2CallObjN;
typedef struct R2CallObjO R2CallObjO;
typedef struct R2CallObjP R2CallObjP;
typedef struct R2CallObjQ R2CallObjQ;
typedef struct R2CallObjR R2CallObjR;
typedef struct R2CallObjS R2CallObjS;
typedef struct R2CallObjT R2CallObjT;
typedef struct R2CallObjU R2CallObjU;
typedef struct R2CallObjV R2CallObjV;
/* R2CallObjA: guest object layout at 0xa3c20; 1 access sites */
typedef struct __attribute__((packed)) R2CallObjA {
    u8 pad_0[0x9c];
    s32 s32_9c; /* +0x9c */
} R2CallObjA;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2CallObjA, s32_9c) == 0x9c, "R2CallObjA.s32_9c offset");
_Static_assert(sizeof(R2CallObjA) == 0xa0, "R2CallObjA size");
#endif
/* R2CallObjB: guest object layout at 0xa5a88; 2 access sites */
typedef struct __attribute__((packed)) R2CallObjB {
    u8 pad_0[0x2d];
    u8 u8_2d; /* +0x2d */
    u8 pad_2e[0x1];
    u8 u8_2f; /* +0x2f */
} R2CallObjB;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2CallObjB, u8_2d) == 0x2d, "R2CallObjB.u8_2d offset");
_Static_assert(offsetof(R2CallObjB, u8_2f) == 0x2f, "R2CallObjB.u8_2f offset");
_Static_assert(sizeof(R2CallObjB) == 0x30, "R2CallObjB size");
#endif
/* R2CallObjC: guest object layout at 0xb2664; 1 access sites */
typedef struct __attribute__((packed)) R2CallObjC {
    u8 pad_0[0x18c];
    u32 u32_18c; /* +0x18c */
    u32 u32_190; /* +0x190 */
    u32 u32_194; /* +0x194 */
    u32 u32_198; /* +0x198 */
} R2CallObjC;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2CallObjC, u32_18c) == 0x18c, "R2CallObjC.u32_18c offset");
_Static_assert(offsetof(R2CallObjC, u32_190) == 0x190, "R2CallObjC.u32_190 offset");
_Static_assert(offsetof(R2CallObjC, u32_194) == 0x194, "R2CallObjC.u32_194 offset");
_Static_assert(offsetof(R2CallObjC, u32_198) == 0x198, "R2CallObjC.u32_198 offset");
_Static_assert(sizeof(R2CallObjC) == 0x19c, "R2CallObjC size");
#endif
/* R2CallObjD: guest object layout at 0xb6db4; 2 access sites */
typedef struct __attribute__((packed)) R2CallObjD {
    u8 pad_0[0xe];
    u8 u8_e; /* +0xe */
    u8 u8_f; /* +0xf */
    u8 pad_10[0x28];
    u8 u8_38; /* +0x38 */
} R2CallObjD;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2CallObjD, u8_e) == 0xe, "R2CallObjD.u8_e offset");
_Static_assert(offsetof(R2CallObjD, u8_f) == 0xf, "R2CallObjD.u8_f offset");
_Static_assert(offsetof(R2CallObjD, u8_38) == 0x38, "R2CallObjD.u8_38 offset");
_Static_assert(sizeof(R2CallObjD) == 0x39, "R2CallObjD size");
#endif
/* R2CallObjE: guest object layout at 0xca9a0; 7 access sites */
typedef struct __attribute__((packed)) R2CallObjE {
    u8 u8_0; /* +0x0 */
    u8 pad_1[0x3];
    u32 u32_4; /* +0x4 */
    s16 s16_8; /* +0x8 */
    s16 s16_a; /* +0xa */
    s16 s16_c; /* +0xc */
    s16 s16_e; /* +0xe */
    s16 s16_10; /* +0x10 */
    u8 pad_12[0x2];
    u8 u8_14; /* +0x14 */
    u8 pad_15[0x2ef];
    u32 u32_304; /* +0x304 */
    u32 u32_308; /* +0x308 */
    u32 u32_30c; /* +0x30c */
    u32 u32_310; /* +0x310 */
} R2CallObjE;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2CallObjE, u8_0) == 0x0, "R2CallObjE.u8_0 offset");
_Static_assert(offsetof(R2CallObjE, u32_4) == 0x4, "R2CallObjE.u32_4 offset");
_Static_assert(offsetof(R2CallObjE, s16_8) == 0x8, "R2CallObjE.s16_8 offset");
_Static_assert(offsetof(R2CallObjE, s16_a) == 0xa, "R2CallObjE.s16_a offset");
_Static_assert(offsetof(R2CallObjE, s16_c) == 0xc, "R2CallObjE.s16_c offset");
_Static_assert(offsetof(R2CallObjE, s16_e) == 0xe, "R2CallObjE.s16_e offset");
_Static_assert(offsetof(R2CallObjE, s16_10) == 0x10, "R2CallObjE.s16_10 offset");
_Static_assert(offsetof(R2CallObjE, u8_14) == 0x14, "R2CallObjE.u8_14 offset");
_Static_assert(offsetof(R2CallObjE, u32_304) == 0x304, "R2CallObjE.u32_304 offset");
_Static_assert(offsetof(R2CallObjE, u32_308) == 0x308, "R2CallObjE.u32_308 offset");
_Static_assert(offsetof(R2CallObjE, u32_30c) == 0x30c, "R2CallObjE.u32_30c offset");
_Static_assert(offsetof(R2CallObjE, u32_310) == 0x310, "R2CallObjE.u32_310 offset");
_Static_assert(sizeof(R2CallObjE) == 0x314, "R2CallObjE size");
#endif
/* R2CallObjF: guest object layout at 0xcb5f4; 1 access sites */
typedef struct __attribute__((packed)) R2CallObjF {
    u8 pad_0[0x44];
    u8 u8_44; /* +0x44 */
    u8 u8_45; /* +0x45 */
    u8 u8_46; /* +0x46 */
    u8 u8_47; /* +0x47 */
    u8 u8_48; /* +0x48 */
    u8 u8_49; /* +0x49 */
    u8 pad_4a[0x72];
    s32 s32_bc; /* +0xbc */
    u32 u32_c0; /* +0xc0 */
    float float_c4; /* +0xc4 */
} R2CallObjF;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2CallObjF, u8_44) == 0x44, "R2CallObjF.u8_44 offset");
_Static_assert(offsetof(R2CallObjF, u8_45) == 0x45, "R2CallObjF.u8_45 offset");
_Static_assert(offsetof(R2CallObjF, u8_46) == 0x46, "R2CallObjF.u8_46 offset");
_Static_assert(offsetof(R2CallObjF, u8_47) == 0x47, "R2CallObjF.u8_47 offset");
_Static_assert(offsetof(R2CallObjF, u8_48) == 0x48, "R2CallObjF.u8_48 offset");
_Static_assert(offsetof(R2CallObjF, u8_49) == 0x49, "R2CallObjF.u8_49 offset");
_Static_assert(offsetof(R2CallObjF, s32_bc) == 0xbc, "R2CallObjF.s32_bc offset");
_Static_assert(offsetof(R2CallObjF, u32_c0) == 0xc0, "R2CallObjF.u32_c0 offset");
_Static_assert(offsetof(R2CallObjF, float_c4) == 0xc4, "R2CallObjF.float_c4 offset");
_Static_assert(sizeof(R2CallObjF) == 0xc8, "R2CallObjF size");
#endif
/* R2CallObjG: guest object layout at 0xcba28; 1 access sites */
typedef struct __attribute__((packed)) R2CallObjG {
    u8 pad_0[0xb4];
    s32 s32_b4; /* +0xb4 */
} R2CallObjG;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2CallObjG, s32_b4) == 0xb4, "R2CallObjG.s32_b4 offset");
_Static_assert(sizeof(R2CallObjG) == 0xb8, "R2CallObjG size");
#endif
/* R2CallObjH: guest object layout at 0xd03e4; 1 access sites */
typedef struct __attribute__((packed)) R2CallObjH {
    u8 pad_0[0x7c];
    u32 u32_7c; /* +0x7c */
    u8 u8_80; /* +0x80 */
    u8 u8_81; /* +0x81 */
    u8 pad_82[0x2];
    u32 u32_84; /* +0x84 */
} R2CallObjH;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2CallObjH, u32_7c) == 0x7c, "R2CallObjH.u32_7c offset");
_Static_assert(offsetof(R2CallObjH, u8_80) == 0x80, "R2CallObjH.u8_80 offset");
_Static_assert(offsetof(R2CallObjH, u8_81) == 0x81, "R2CallObjH.u8_81 offset");
_Static_assert(offsetof(R2CallObjH, u32_84) == 0x84, "R2CallObjH.u32_84 offset");
_Static_assert(sizeof(R2CallObjH) == 0x88, "R2CallObjH size");
#endif
/* R2CallObjI: guest object layout at 0xd236c; 5 access sites */
typedef struct __attribute__((packed)) R2CallObjI {
    u16 u16_0; /* +0x0 */
} R2CallObjI;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2CallObjI, u16_0) == 0x0, "R2CallObjI.u16_0 offset");
_Static_assert(sizeof(R2CallObjI) == 0x2, "R2CallObjI size");
#endif
/* R2CallObjJ: guest object layout at 0xd2e9c; 1 access sites */
typedef struct __attribute__((packed)) R2CallObjJ {
    u8 pad_0[0x21];
    u8 u8_21; /* +0x21 */
} R2CallObjJ;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2CallObjJ, u8_21) == 0x21, "R2CallObjJ.u8_21 offset");
_Static_assert(sizeof(R2CallObjJ) == 0x22, "R2CallObjJ size");
#endif
/* R2CallObjK: guest object layout at 0xd60cc; 2 access sites */
typedef struct __attribute__((packed)) R2CallObjK {
    u8 pad_0[0xa0];
    u32 u32_a0; /* +0xa0 */
    s32 s32_a4; /* +0xa4 */
    s64 s64_a8; /* +0xa8 */
    u8 pad_b0[0x88];
    GT_PTR32(u16) ptr_138; /* +0x138 */
} R2CallObjK;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2CallObjK, u32_a0) == 0xa0, "R2CallObjK.u32_a0 offset");
_Static_assert(offsetof(R2CallObjK, s32_a4) == 0xa4, "R2CallObjK.s32_a4 offset");
_Static_assert(offsetof(R2CallObjK, s64_a8) == 0xa8, "R2CallObjK.s64_a8 offset");
_Static_assert(offsetof(R2CallObjK, ptr_138) == 0x138, "R2CallObjK.ptr_138 offset");
_Static_assert(sizeof(R2CallObjK) == 0x13c, "R2CallObjK size");
#endif
/* R2CallObjL: guest object layout at 0xd6288; 5 access sites */
typedef struct __attribute__((packed)) R2CallObjL {
    u8 pad_0[0xa8];
    u32 u32_a8; /* +0xa8 */
    u32 u32_ac; /* +0xac */
    u8 pad_b0[0x148];
    u32 u32_1f8; /* +0x1f8 */
    s32 s32_1fc; /* +0x1fc */
} R2CallObjL;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2CallObjL, u32_a8) == 0xa8, "R2CallObjL.u32_a8 offset");
_Static_assert(offsetof(R2CallObjL, u32_ac) == 0xac, "R2CallObjL.u32_ac offset");
_Static_assert(offsetof(R2CallObjL, u32_1f8) == 0x1f8, "R2CallObjL.u32_1f8 offset");
_Static_assert(offsetof(R2CallObjL, s32_1fc) == 0x1fc, "R2CallObjL.s32_1fc offset");
_Static_assert(sizeof(R2CallObjL) == 0x200, "R2CallObjL size");
#endif
/* R2CallObjM: guest object layout at 0xd69e0; 27 access sites */
typedef struct __attribute__((packed)) R2CallObjM {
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
    u32 u32_30; /* +0x30 */
    u32 u32_34; /* +0x34 */
    u32 u32_38; /* +0x38 */
    u32 u32_3c; /* +0x3c */
    u32 u32_40; /* +0x40 */
    u32 u32_44; /* +0x44 */
    u32 u32_48; /* +0x48 */
    u32 u32_4c; /* +0x4c */
    u32 u32_50; /* +0x50 */
    u32 u32_54; /* +0x54 */
    u32 u32_58; /* +0x58 */
    u32 u32_5c; /* +0x5c */
    u32 u32_60; /* +0x60 */
    u32 u32_64; /* +0x64 */
    u32 u32_68; /* +0x68 */
    u32 u32_6c; /* +0x6c */
    u8 pad_70[0x8];
    u32 u32_78; /* +0x78 */
    u32 u32_7c; /* +0x7c */
    u8 pad_80[0x28];
    u32 u32_a8; /* +0xa8 */
    u32 u32_ac; /* +0xac */
    u8 pad_b0[0x8];
    s32 s32_b8; /* +0xb8 */
    s32 s32_bc; /* +0xbc */
    GT_PTR32(R2CallObjM) ptr_c0; /* +0xc0 */
    u8 pad_c4[0x4];
    u32 u32_c8; /* +0xc8 */
    u8 pad_cc[0xc];
    u32 u32_d8; /* +0xd8 */
    u32 u32_dc; /* +0xdc */
    u32 u32_e0; /* +0xe0 */
    u32 u32_e4; /* +0xe4 */
    u8 pad_e8[0x114];
    s32 s32_1fc; /* +0x1fc */
    u8 tail_pad[0xf8];
} R2CallObjM;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2CallObjM, u32_0) == 0x0, "R2CallObjM.u32_0 offset");
_Static_assert(offsetof(R2CallObjM, u32_4) == 0x4, "R2CallObjM.u32_4 offset");
_Static_assert(offsetof(R2CallObjM, u32_8) == 0x8, "R2CallObjM.u32_8 offset");
_Static_assert(offsetof(R2CallObjM, u32_c) == 0xc, "R2CallObjM.u32_c offset");
_Static_assert(offsetof(R2CallObjM, u32_10) == 0x10, "R2CallObjM.u32_10 offset");
_Static_assert(offsetof(R2CallObjM, u32_14) == 0x14, "R2CallObjM.u32_14 offset");
_Static_assert(offsetof(R2CallObjM, u32_18) == 0x18, "R2CallObjM.u32_18 offset");
_Static_assert(offsetof(R2CallObjM, u32_1c) == 0x1c, "R2CallObjM.u32_1c offset");
_Static_assert(offsetof(R2CallObjM, u32_20) == 0x20, "R2CallObjM.u32_20 offset");
_Static_assert(offsetof(R2CallObjM, u32_24) == 0x24, "R2CallObjM.u32_24 offset");
_Static_assert(offsetof(R2CallObjM, u32_28) == 0x28, "R2CallObjM.u32_28 offset");
_Static_assert(offsetof(R2CallObjM, u32_2c) == 0x2c, "R2CallObjM.u32_2c offset");
_Static_assert(offsetof(R2CallObjM, u32_30) == 0x30, "R2CallObjM.u32_30 offset");
_Static_assert(offsetof(R2CallObjM, u32_34) == 0x34, "R2CallObjM.u32_34 offset");
_Static_assert(offsetof(R2CallObjM, u32_38) == 0x38, "R2CallObjM.u32_38 offset");
_Static_assert(offsetof(R2CallObjM, u32_3c) == 0x3c, "R2CallObjM.u32_3c offset");
_Static_assert(offsetof(R2CallObjM, u32_40) == 0x40, "R2CallObjM.u32_40 offset");
_Static_assert(offsetof(R2CallObjM, u32_44) == 0x44, "R2CallObjM.u32_44 offset");
_Static_assert(offsetof(R2CallObjM, u32_48) == 0x48, "R2CallObjM.u32_48 offset");
_Static_assert(offsetof(R2CallObjM, u32_4c) == 0x4c, "R2CallObjM.u32_4c offset");
_Static_assert(offsetof(R2CallObjM, u32_50) == 0x50, "R2CallObjM.u32_50 offset");
_Static_assert(offsetof(R2CallObjM, u32_54) == 0x54, "R2CallObjM.u32_54 offset");
_Static_assert(offsetof(R2CallObjM, u32_58) == 0x58, "R2CallObjM.u32_58 offset");
_Static_assert(offsetof(R2CallObjM, u32_5c) == 0x5c, "R2CallObjM.u32_5c offset");
_Static_assert(offsetof(R2CallObjM, u32_60) == 0x60, "R2CallObjM.u32_60 offset");
_Static_assert(offsetof(R2CallObjM, u32_64) == 0x64, "R2CallObjM.u32_64 offset");
_Static_assert(offsetof(R2CallObjM, u32_68) == 0x68, "R2CallObjM.u32_68 offset");
_Static_assert(offsetof(R2CallObjM, u32_6c) == 0x6c, "R2CallObjM.u32_6c offset");
_Static_assert(offsetof(R2CallObjM, u32_78) == 0x78, "R2CallObjM.u32_78 offset");
_Static_assert(offsetof(R2CallObjM, u32_7c) == 0x7c, "R2CallObjM.u32_7c offset");
_Static_assert(offsetof(R2CallObjM, u32_a8) == 0xa8, "R2CallObjM.u32_a8 offset");
_Static_assert(offsetof(R2CallObjM, u32_ac) == 0xac, "R2CallObjM.u32_ac offset");
_Static_assert(offsetof(R2CallObjM, s32_b8) == 0xb8, "R2CallObjM.s32_b8 offset");
_Static_assert(offsetof(R2CallObjM, s32_bc) == 0xbc, "R2CallObjM.s32_bc offset");
_Static_assert(offsetof(R2CallObjM, ptr_c0) == 0xc0, "R2CallObjM.ptr_c0 offset");
_Static_assert(offsetof(R2CallObjM, u32_c8) == 0xc8, "R2CallObjM.u32_c8 offset");
_Static_assert(offsetof(R2CallObjM, u32_d8) == 0xd8, "R2CallObjM.u32_d8 offset");
_Static_assert(offsetof(R2CallObjM, u32_dc) == 0xdc, "R2CallObjM.u32_dc offset");
_Static_assert(offsetof(R2CallObjM, u32_e0) == 0xe0, "R2CallObjM.u32_e0 offset");
_Static_assert(offsetof(R2CallObjM, u32_e4) == 0xe4, "R2CallObjM.u32_e4 offset");
_Static_assert(offsetof(R2CallObjM, s32_1fc) == 0x1fc, "R2CallObjM.s32_1fc offset");
_Static_assert(sizeof(R2CallObjM) == 0x2f8, "R2CallObjM size");
#endif
/* R2CallObjN: guest object layout at 0xd71b0; 2 access sites */
typedef struct __attribute__((packed)) R2CallObjN {
    u8 pad_0[0x90];
    u64 u64_90; /* +0x90 */
    u8 pad_98[0xa8];
    GT_PTR32(u16) ptr_140; /* +0x140 */
} R2CallObjN;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2CallObjN, u64_90) == 0x90, "R2CallObjN.u64_90 offset");
_Static_assert(offsetof(R2CallObjN, ptr_140) == 0x140, "R2CallObjN.ptr_140 offset");
_Static_assert(sizeof(R2CallObjN) == 0x144, "R2CallObjN size");
#endif
/* R2CallObjO: guest object layout at 0xe12cc; 1 access sites */
typedef struct __attribute__((packed)) R2CallObjO {
    u8 pad_0[0x19];
    u8 u8_19; /* +0x19 */
} R2CallObjO;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2CallObjO, u8_19) == 0x19, "R2CallObjO.u8_19 offset");
_Static_assert(sizeof(R2CallObjO) == 0x1a, "R2CallObjO size");
#endif
/* R2CallObjP: guest object layout at 0xfa2b4; 2 access sites */
typedef struct __attribute__((packed)) R2CallObjP {
    u8 pad_0[0x8];
    u8 u8_8; /* +0x8 */
    u8 pad_9[0x3];
    u8 u8_c; /* +0xc */
} R2CallObjP;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2CallObjP, u8_8) == 0x8, "R2CallObjP.u8_8 offset");
_Static_assert(offsetof(R2CallObjP, u8_c) == 0xc, "R2CallObjP.u8_c offset");
_Static_assert(sizeof(R2CallObjP) == 0xd, "R2CallObjP size");
#endif
/* R2CallObjQ: guest object layout at 0xfc0cc; 1 access sites */
typedef struct __attribute__((packed)) R2CallObjQ {
    u8 pad_0[0x4b8];
    u32 u32_4b8; /* +0x4b8 */
} R2CallObjQ;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2CallObjQ, u32_4b8) == 0x4b8, "R2CallObjQ.u32_4b8 offset");
_Static_assert(sizeof(R2CallObjQ) == 0x4bc, "R2CallObjQ size");
#endif
/* R2CallObjR: guest object layout at 0x113f78; 2 access sites */
typedef struct __attribute__((packed)) R2CallObjR {
    u8 pad_0[0x8];
    u32 arr_u32_8[1]; /* +0x8 */
} R2CallObjR;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2CallObjR, arr_u32_8) == 0x8, "R2CallObjR.arr_u32_8 offset");
_Static_assert(sizeof(R2CallObjR) == 0xc, "R2CallObjR size");
#endif
/* R2CallObjS: guest object layout at 0x118724; 2 access sites */
typedef struct __attribute__((packed)) R2CallObjS {
    u8 pad_0[0x1f8];
    u32 u32_1f8; /* +0x1f8 */
    u32 u32_1fc; /* +0x1fc */
    u32 u32_200; /* +0x200 */
    u32 u32_204; /* +0x204 */
    u32 u32_208; /* +0x208 */
    u32 u32_20c; /* +0x20c */
    u32 u32_210; /* +0x210 */
    u32 u32_214; /* +0x214 */
    u32 u32_218; /* +0x218 */
    u32 u32_21c; /* +0x21c */
    u8 pad_220[0x4];
    u32 u32_224; /* +0x224 */
    u32 u32_228; /* +0x228 */
    u8 u8_22c; /* +0x22c */
    u8 pad_22d[0xb];
    u32 u32_238; /* +0x238 */
    u32 u32_23c; /* +0x23c */
} R2CallObjS;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2CallObjS, u32_1f8) == 0x1f8, "R2CallObjS.u32_1f8 offset");
_Static_assert(offsetof(R2CallObjS, u32_1fc) == 0x1fc, "R2CallObjS.u32_1fc offset");
_Static_assert(offsetof(R2CallObjS, u32_200) == 0x200, "R2CallObjS.u32_200 offset");
_Static_assert(offsetof(R2CallObjS, u32_204) == 0x204, "R2CallObjS.u32_204 offset");
_Static_assert(offsetof(R2CallObjS, u32_208) == 0x208, "R2CallObjS.u32_208 offset");
_Static_assert(offsetof(R2CallObjS, u32_20c) == 0x20c, "R2CallObjS.u32_20c offset");
_Static_assert(offsetof(R2CallObjS, u32_210) == 0x210, "R2CallObjS.u32_210 offset");
_Static_assert(offsetof(R2CallObjS, u32_214) == 0x214, "R2CallObjS.u32_214 offset");
_Static_assert(offsetof(R2CallObjS, u32_218) == 0x218, "R2CallObjS.u32_218 offset");
_Static_assert(offsetof(R2CallObjS, u32_21c) == 0x21c, "R2CallObjS.u32_21c offset");
_Static_assert(offsetof(R2CallObjS, u32_224) == 0x224, "R2CallObjS.u32_224 offset");
_Static_assert(offsetof(R2CallObjS, u32_228) == 0x228, "R2CallObjS.u32_228 offset");
_Static_assert(offsetof(R2CallObjS, u8_22c) == 0x22c, "R2CallObjS.u8_22c offset");
_Static_assert(offsetof(R2CallObjS, u32_238) == 0x238, "R2CallObjS.u32_238 offset");
_Static_assert(offsetof(R2CallObjS, u32_23c) == 0x23c, "R2CallObjS.u32_23c offset");
_Static_assert(sizeof(R2CallObjS) == 0x240, "R2CallObjS size");
#endif
/* R2CallObjT: guest object layout at 0x11bef0; 3 access sites */
typedef struct __attribute__((packed)) R2CallObjT {
    u8 pad_0[0x1fc];
    u32 u32_1fc; /* +0x1fc */
    u8 pad_200[0x44];
    u32 u32_244; /* +0x244 */
    u32 u32_248; /* +0x248 */
} R2CallObjT;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2CallObjT, u32_1fc) == 0x1fc, "R2CallObjT.u32_1fc offset");
_Static_assert(offsetof(R2CallObjT, u32_244) == 0x244, "R2CallObjT.u32_244 offset");
_Static_assert(offsetof(R2CallObjT, u32_248) == 0x248, "R2CallObjT.u32_248 offset");
_Static_assert(sizeof(R2CallObjT) == 0x24c, "R2CallObjT size");
#endif
/* R2CallObjU: guest object layout at 0x12658c; 1 access sites */
typedef struct __attribute__((packed)) R2CallObjU {
    u16 u16_0; /* +0x0 */
    u8 pad_2[0x2];
    u32 u32_4; /* +0x4 */
} R2CallObjU;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2CallObjU, u16_0) == 0x0, "R2CallObjU.u16_0 offset");
_Static_assert(offsetof(R2CallObjU, u32_4) == 0x4, "R2CallObjU.u32_4 offset");
_Static_assert(sizeof(R2CallObjU) == 0x8, "R2CallObjU size");
#endif
/* R2CallObjV: guest object layout at 0x12e748; 1 access sites */
typedef struct __attribute__((packed)) R2CallObjV {
    u8 pad_0[0x10];
    s8 s8_10; /* +0x10 */
} R2CallObjV;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2CallObjV, s8_10) == 0x10, "R2CallObjV.s8_10 offset");
_Static_assert(sizeof(R2CallObjV) == 0x11, "R2CallObjV size");
#endif

s32 r2_call_000a1f00_op(u32 value, u32 value_b);
s32 r2_call_000a3c20_get_int_0x9c(R2CallObjA *self, u32 value2);
u32 r2_call_000a5a88_op(void *object1);
u32 r2_call_000a5c90_op(void *object1);
u32 r2_call_000a7560_op(u32 value, u32 value_b);
u32 r2_call_000a757c_op(u32 value, u32 value_b);
u32 r2_call_000a7598_op(u32 value, u32 value_b);
u32 r2_call_000a75b4_op(u32 value, u32 value_b);
s32 r2_call_000ad888_op(u32 value1);
void r2_call_000b00f8_op(u32 value);
void *r2_call_000b1d24_op(u32 value);
void r2_call_000b2664_store_undefined4_0x198(R2CallObjC *self);
void r2_call_000b6db4_store_undefined1_0xe(R2CallObjD *self, R2CallObjD *other, u32 value_word);
float r2_call_000b9678_op(u32 value, u32 value_b);
u32 r2_call_000c0a08_op(void *object1);
void r2_call_000c157c_op(u32 value, u32 value_b, s32 value_c);
void r2_call_000c15a0_op(u32 value, u32 value_b, s32 value_c);
void r2_call_000c38b4_op(void);
void r2_call_000c55c4_op(u32 value1, u32 value2, u32 value3);
void r2_call_000c5780_op(void);
void r2_call_000c62b0_op(u32 value1, u32 value2, u32 value3);
s32 r2_call_000c7454_op(u32 value);
s32 r2_call_000ca9a0_get_int_0x4(R2CallObjE *self);
void r2_call_000cb5f4_op(float value, float value_b, float value_c, R2CallObjF *self);
s32 r2_call_000cba28_get_int_0xb4(R2CallObjG *self);
void r2_call_000cc674_op(s32 value);
s32 r2_call_000ccc80_op(float value, u32 value_b, u32 value_c);
void r2_call_000cdf14_store_undefined4_0x310(R2CallObjE *self);
void r2_call_000d03e4_store_undefined4_0x7c(R2CallObjH *self);
u32 r2_call_000d1eac_op(void *object1);
void r2_call_000d1fa4_op(u32 value, u32 value_b);
s32 r2_call_000d21a4_op(void *object1, void *object2);
float r2_call_000d21e0_op(void *object1, u32 value2);
u32 r2_call_000d2310_op(u32 value);
s32 r2_call_000d236c_param(u32 value, s32 value_b);
void r2_call_000d2e2c_op(u32 value, u32 value_b, u32 value_c_word);
void r2_call_000d2e9c_store_undefined1_0x21(R2CallObjJ *self);
void r2_call_000d48a8_op(u32 value, u32 value_b, u32 value_c, u32 value_d, u32 value_e, u32 value_f, u32 value_g);
u32 r2_call_000d5b1c_op(u32 value, u32 value_b_word);
u32 r2_call_000d5d50_op(s32 value);
u32 r2_call_000d5fd8_op(void);
void r2_call_000d60ac_op(u32 value, u32 value_b);
void r2_call_000d60cc_store_uint_0xa0(R2CallObjK *self, u32 value, u32 value_b, s32 value_c);
u32 r2_call_000d6170_get_ushort_0x138(R2CallObjK *self, s32 value);
u32 r2_call_000d6288_get_uint_0xa8(R2CallObjL *self);
void *r2_call_000d6458_op(s32 value);
void r2_call_000d657c_op(u32 value);
void r2_call_000d67ac_op(u32 value, u32 value_b, u32 value_c, u32 value_d_word);
s32 r2_call_000d69e0_get_int_0xc0(R2CallObjM *self, s32 value);
u32 r2_call_000d6a8c_op(s32 value);
s32 r2_call_000d6e00_op(s32 value, u32 value_b_word);
s32 r2_call_000d71b0_get_short_0x140(R2CallObjN *self, s32 value);
void r2_call_000d74f8_store_undefined8_0x90(R2CallObjN *self);
u32 r2_call_000d8858_get_undefined4_0xc0(R2CallObjM *self, s32 value);
u32 r2_call_000d890c_get_undefined4_0xc0(R2CallObjM *self, s32 value);
u32 r2_call_000d8d28_get_undefined4_0xc0(R2CallObjM *self, s32 value);
u32 r2_call_000d8d90_get_undefined4_0xc0(R2CallObjM *self, s32 value);
s32 r2_call_000d90e4_get_int_0xc0(R2CallObjM *self, s32 value);
u32 r2_call_000da700_op(u32 value, u32 value_b);
void *r2_call_000db1f4_op(u32 value, u32 value_b, u32 value_c);
u32 r2_call_000e012c_op(u32 value_word);
u32 r2_call_000e0924_op(void);
u32 r2_call_000e09ec_op(u32 value, u32 value_b);
u32 r2_call_000e0ec0_const(void);
void r2_call_000e12cc_op(u32 value, R2CallObjO *self);
void r2_call_000e44e4_op(s32 value, u32 value_b);
void r2_call_000e8ad0_op(u32 value, u32 value_b);
void r2_call_000e8b0c_op(u32 value, u32 value_b);
void r2_call_000e8b14_op(u32 value, u32 value_b);
u32 r2_call_000ecf24_op(u32 value, u32 value_b, u32 value_c, u32 value_d, u32 value_e_word);
void *r2_call_000ecf9c_op(u32 value, u32 value_b);
void *r2_call_000ecfac_op(u32 value, u32 value_b);
void *r2_call_000ed268_op(s32 value, u32 value_b);
void *r2_call_000ed278_op(s32 value, u32 value_b);
u32 r2_call_000ed2c0_op(void *object1);
void r2_call_000ed2e0_op(s32 value);
void r2_call_000f153c_op(u32 value, u32 value_b, u32 value_c, u32 value_d, u32 value_e);
u32 r2_call_000f78f8_op(u32 value, u32 value_b, u32 value_c, u32 value_d, u32 value_e);
float r2_call_000f9cf4_op(u32 value, u32 value_b);
float r2_call_000f9d40_op(void *object1);
float r2_call_000f9d68_op(void *object1);
void r2_call_000fa03c_op(R2CallObjM *self, s32 value);
void r2_call_000fa2b4_store_undefined1_0xc(R2CallObjP *self);
u32 r2_call_000fc0cc_store_undefined4_0x4b8(R2CallObjQ *self);
void r2_call_001019d4_op(s32 value);
void r2_call_00103634_store_uint_0x4(R2CallObjM *self, s32 value);
void r2_call_00104ef0_op(s32 value, u32 value_b);
s32 r2_call_00106e00_op(R2CallObjM *self, u32 value, u32 value_b, u32 value_c, u32 value_d);
s32 r2_call_00106e68_op(R2CallObjM *self, void *object2, u32 value3);
u32 r2_call_00107454_op(void *object1, u32 value2);
void r2_call_001075a0_op(u32 value);
void r2_call_0010af6c_store_undefined4_0x8(R2CallObjM *self, R2CallObjM *other);
void *r2_call_0010b838_op(u32 value, u32 value_b, u32 value_c, u32 value_d);
void r2_call_00112194_op(void);
void r2_call_00112468_op(u32 value1, void *object2);
void r2_call_00112ab8_op(s32 value);
u32 r2_call_00113f78_param(u32 value, R2CallObjR *self, s32 value_b);
u32 r2_call_00113fac_param(u32 value, R2CallObjR *self, s32 value_b);
void r2_call_00116508_store_undefined4_0xa8(R2CallObjL *self);
void r2_call_001167d8_store_int_0x1fc(R2CallObjL *self, s32 value);
u32 r2_call_001168c4_param(u32 value, R2CallObjL *self);
u32 r2_call_001169e0_param(u32 value, R2CallObjL *self);
void r2_call_00118724_store_undefined4_0x224(R2CallObjS *self);
void r2_call_00118840_store_undefined4_0x200(R2CallObjS *self);
void r2_call_0011bef0_store_undefined4_0x248(R2CallObjT *self);
void r2_call_0011bf24_store_undefined4_0x1fc(R2CallObjT *self, u32 value);
u32 r2_call_0011c064_op(u32 value, u32 value_b, s32 value_c);
void r2_call_0011c0cc_store_undefined4_0x244(R2CallObjT *self, u32 value2, u32 value3);
void r2_call_0011c85c_op(u32 value, s32 value_b);
void r2_call_00121b70_store_undefined4_0x4(R2CallObjM *self, u32 value, u32 value_b);
float r2_call_00122140_op(float value);
void r2_call_00122514_op(s32 value, u32 value_b, u32 value_c_word, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9);
void r2_call_001239b4_op(u32 value, u32 value_b);
u32 r2_call_00123a88_param(u32 value, u32 value_b);
void r2_call_00126424_op(R2CallObjM *self);
void r2_call_0012658c_op(R2CallObjI *self, R2CallObjU *other);
void r2_call_00126614_op(s32 value, u32 value_b);
void r2_call_00126650_op(s32 value, u32 value_b);
void r2_call_0012668c_op(R2CallObjI *self);
void r2_call_001269e4_store_short_0x8(R2CallObjE *self, u32 value, u8 value_b);
void r2_call_00126a38_store_short_0xa(R2CallObjE *self, u32 value);
void r2_call_00126a78_store_short_0x10(R2CallObjE *self, u32 value, u32 value_b_word);
void r2_call_00126acc_store_short_0xe(R2CallObjE *self, u32 value);
void r2_call_00126b0c_store_short_0xc(R2CallObjE *self, u32 value);
s32 r2_call_00127538_op(u32 value, u32 value_b);
void r2_call_0012774c_op(u32 value);
s32 r2_call_00128880_op(u32 value);
u32 r2_call_001288a4_op(u32 value);
s32 r2_call_001288b8_op(u32 value);
s32 r2_call_00128964_op(u32 value);
u32 r2_call_0012ba50_op(u32 value, u32 value_b);
s32 r2_call_0012babc_op(u32 value1, u32 value2, u32 value3);
u32 r2_call_0012bf50_op(u32 value, u32 value_b);
u32 r2_call_0012bfa0_op(u32 value, u32 value2);
u64 r2_call_0012c074_op(u32 value, u32 value_b);
s32 r2_call_0012c0cc_op(u32 value, u32 value_b);
u64 r2_call_0012c110_op(u32 value);
u64 r2_call_0012c140_op(u32 value);
u64 r2_call_0012c170_op(u32 value);
u32 r2_call_0012c1b8_op(u32 value);
s32 r2_call_0012c2d8_op(void *object1);
u64 r2_call_0012c308_op(u32 value);
void r2_call_0012cafc_op(u32 value, u32 value_b, u32 value_c);
u32 r2_call_0012cf10_op(u32 value, u32 value_b);
u64 r2_call_0012d014_op(u32 value);
u32 r2_call_0012d19c_op(u32 value, u32 value_b, u32 value_c);
u32 r2_call_0012d1b4_op(u32 value, u32 value_b, u32 value_c);
s32 r2_call_0012d1cc_op(void);
void r2_call_0012d24c_op(u32 value, u32 value_b, u32 value_c);
void *r2_call_0012d910_get_undefined4_0x8(R2CallObjM *self, u32 value);
void *r2_call_0012d940_get_undefined4_0x10(R2CallObjM *self, u32 value);
void r2_call_0012db58_store_undefined4_0x10(R2CallObjM *self);
s32 r2_call_0012dca0_store_undefined4_0x10(R2CallObjM *self, u32 value, u32 value_b, u32 value_c);
u32 r2_call_0012dd04_op(u32 value, u32 value_b);
u32 r2_call_0012de54_op(u32 value, u32 value_b);
s32 r2_call_0012e494_op(u32 value, u32 value_b);
s32 r2_call_0012e748_store_char_0x10(R2CallObjV *self, s32 value);
u32 r2_call_0012f5f0_get_undefined4_0x18(R2CallObjM *self, u32 value);
u32 r2_call_00130238_op(u32 value);
u32 r2_call_001321a8_op(u32 value, u32 value_b);
#endif
