/* GT PSP EBOOT holder-argument leaf operations (Range 2). */
#ifndef R2_LEAF_HOLDER_H
#define R2_LEAF_HOLDER_H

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
typedef struct GenObj_mech_lh_arg0_9547ff GenObj_mech_lh_arg0_9547ff;
typedef struct GenObj_mech_lh_GenObjNest_000a6744_1 GenObj_mech_lh_GenObjNest_000a6744_1;
typedef struct GenObj_mech_lh_arg0_aa0ca0 GenObj_mech_lh_arg0_aa0ca0;
typedef struct GenObj_mech_lh_GenObjNest_000d0d88_1 GenObj_mech_lh_GenObjNest_000d0d88_1;
typedef struct GenObj_mech_lh_arg0_4f2ae1 GenObj_mech_lh_arg0_4f2ae1;
typedef struct GenObj_mech_lh_000e0380_tmp GenObj_mech_lh_000e0380_tmp;
typedef struct GenObj_mech_lh_GenObjNest_000e0380_1 GenObj_mech_lh_GenObjNest_000e0380_1;
typedef struct GenObj_mech_lh_arg0_1c3af1 GenObj_mech_lh_arg0_1c3af1;
typedef struct GenObj_mech_lh_000e0bc8_tmp2 GenObj_mech_lh_000e0bc8_tmp2;
typedef struct GenObj_mech_lh_GenObjNest_000e0bc8_1 GenObj_mech_lh_GenObjNest_000e0bc8_1;
typedef struct GenObj_mech_lh_arg0_1749d7 GenObj_mech_lh_arg0_1749d7;
typedef struct GenObj_mech_lh_000f0be0_tmp GenObj_mech_lh_000f0be0_tmp;
typedef struct GenObj_mech_lh_GenObjNest_000f0be0_1 GenObj_mech_lh_GenObjNest_000f0be0_1;
typedef struct GenObj_mech_lh_arg0_20e3a4 GenObj_mech_lh_arg0_20e3a4;
typedef struct GenObj_mech_lh_000f5c80_ptr2 GenObj_mech_lh_000f5c80_ptr2;
typedef struct GenObj_mech_lh_GenObjNest_000f5c80_1 GenObj_mech_lh_GenObjNest_000f5c80_1;
typedef struct GenObj_mech_lh_arg0_5001b3 GenObj_mech_lh_arg0_5001b3;
typedef struct GenObj_mech_lh_000fa3a4_tmp GenObj_mech_lh_000fa3a4_tmp;
typedef struct GenObj_mech_lh_GenObjNest_000fa3a4_1 GenObj_mech_lh_GenObjNest_000fa3a4_1;
typedef struct GenObj_mech_lh_GenObjNest_000fa3a4_2 GenObj_mech_lh_GenObjNest_000fa3a4_2;
typedef struct GenObj_mech_lh_arg0_f68df3 GenObj_mech_lh_arg0_f68df3;
typedef struct GenObj_mech_lh_000fa6a0_tmp GenObj_mech_lh_000fa6a0_tmp;
typedef struct GenObj_mech_lh_GenObjNest_000fa6a0_1 GenObj_mech_lh_GenObjNest_000fa6a0_1;
typedef struct GenObj_mech_lh_GenObjNest_000fa6a0_2 GenObj_mech_lh_GenObjNest_000fa6a0_2;
typedef struct GenObj_mech_lh_arg1_eec1da GenObj_mech_lh_arg1_eec1da;
typedef struct GenObj_mech_lh_arg0_d00e46 GenObj_mech_lh_arg0_d00e46;
typedef struct GenObj_mech_lh_GenObjNest_0010238c_1 GenObj_mech_lh_GenObjNest_0010238c_1;
struct __attribute__((may_alias)) GenObj_mech_lh_arg0_9547ff {
    GT_PTR32(GenObj_mech_lh_GenObjNest_000a6744_1) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lh_arg0_9547ff, f_0) == 0x0, "GenObj_mech_lh_arg0_9547ff.f_0");
#endif
struct __attribute__((may_alias)) GenObj_mech_lh_GenObjNest_000a6744_1 {
    u8 pad_0[0x5c];
    u8 f_5c[0x280];
    union __attribute__((packed)) {
        s8 f_2dc;
        u8 f_2dc_u8;
    };
};
_Static_assert(offsetof(GenObj_mech_lh_GenObjNest_000a6744_1, f_2dc) == 0x2dc, "GenObj_mech_lh_GenObjNest_000a6744_1.f_2dc");
struct __attribute__((may_alias)) GenObj_mech_lh_arg0_aa0ca0 {
    GT_PTR32(GenObj_mech_lh_GenObjNest_000d0d88_1) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lh_arg0_aa0ca0, f_0) == 0x0, "GenObj_mech_lh_arg0_aa0ca0.f_0");
#endif
struct __attribute__((may_alias)) GenObj_mech_lh_GenObjNest_000d0d88_1 {
    u8 pad_0[78];
    s8 f_4e;
};
_Static_assert(offsetof(GenObj_mech_lh_GenObjNest_000d0d88_1, f_4e) == 0x4e, "GenObj_mech_lh_GenObjNest_000d0d88_1.f_4e");
struct __attribute__((may_alias)) GenObj_mech_lh_arg0_4f2ae1 {
    GT_PTR32(GenObj_mech_lh_000e0380_tmp) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lh_arg0_4f2ae1, f_0) == 0x0, "GenObj_mech_lh_arg0_4f2ae1.f_0");
#endif
struct __attribute__((may_alias)) __attribute__((packed)) GenObj_mech_lh_000e0380_tmp {
    u8 pad_0[1196];
    u8 f_4ac;
    u8 pad_4ad[126];
    union __attribute__((packed)) {
        u32 f_52b;
        u8 f_52b_u8;
    };
};
_Static_assert(offsetof(GenObj_mech_lh_000e0380_tmp, f_4ac) == 0x4ac, "GenObj_mech_lh_000e0380_tmp.f_4ac");
_Static_assert(offsetof(GenObj_mech_lh_000e0380_tmp, f_52b) == 0x52b, "GenObj_mech_lh_000e0380_tmp.f_52b");
struct __attribute__((may_alias)) GenObj_mech_lh_GenObjNest_000e0380_1 {
    u8 pad_0[1323];
    u8 f_52b;
};
_Static_assert(offsetof(GenObj_mech_lh_GenObjNest_000e0380_1, f_52b) == 0x52b, "GenObj_mech_lh_GenObjNest_000e0380_1.f_52b");
struct __attribute__((may_alias)) GenObj_mech_lh_arg0_1c3af1 {
    GT_PTR32(GenObj_mech_lh_000e0bc8_tmp2) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lh_arg0_1c3af1, f_0) == 0x0, "GenObj_mech_lh_arg0_1c3af1.f_0");
#endif
struct __attribute__((may_alias)) GenObj_mech_lh_000e0bc8_tmp2 {
    u8 pad_0[538];
    s16 f_21a;
    u8 pad_21c[128];
    u32 f_29c;
    u8 f_2a0;
    u8 f_2a1;
    u8 pad_2a2[634];
    u32 f_51c;
};
_Static_assert(offsetof(GenObj_mech_lh_000e0bc8_tmp2, f_21a) == 0x21a, "GenObj_mech_lh_000e0bc8_tmp2.f_21a");
_Static_assert(offsetof(GenObj_mech_lh_000e0bc8_tmp2, f_29c) == 0x29c, "GenObj_mech_lh_000e0bc8_tmp2.f_29c");
_Static_assert(offsetof(GenObj_mech_lh_000e0bc8_tmp2, f_2a0) == 0x2a0, "GenObj_mech_lh_000e0bc8_tmp2.f_2a0");
_Static_assert(offsetof(GenObj_mech_lh_000e0bc8_tmp2, f_2a1) == 0x2a1, "GenObj_mech_lh_000e0bc8_tmp2.f_2a1");
_Static_assert(offsetof(GenObj_mech_lh_000e0bc8_tmp2, f_51c) == 0x51c, "GenObj_mech_lh_000e0bc8_tmp2.f_51c");
struct __attribute__((may_alias)) GenObj_mech_lh_GenObjNest_000e0bc8_1 {
    u8 pad_0[1308];
    u32 f_51c;
};
_Static_assert(offsetof(GenObj_mech_lh_GenObjNest_000e0bc8_1, f_51c) == 0x51c, "GenObj_mech_lh_GenObjNest_000e0bc8_1.f_51c");
struct __attribute__((may_alias)) GenObj_mech_lh_arg0_1749d7 {
    GT_PTR32(GenObj_mech_lh_000f0be0_tmp) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lh_arg0_1749d7, f_0) == 0x0, "GenObj_mech_lh_arg0_1749d7.f_0");
#endif
struct __attribute__((may_alias)) GenObj_mech_lh_000f0be0_tmp {
    u8 pad_0[1028];
    union __attribute__((packed)) {
        s32 f_404;
        u32 f_404_u32;
    };
    u8 pad_408[1028];
    union __attribute__((packed)) {
        s32 f_80c;
        u32 f_80c_u32;
    };
    u8 pad_810[20];
    union __attribute__((packed)) {
        s8 f_824;
        u8 f_824_u8;
    };
};
_Static_assert(offsetof(GenObj_mech_lh_000f0be0_tmp, f_404) == 0x404, "GenObj_mech_lh_000f0be0_tmp.f_404");
_Static_assert(offsetof(GenObj_mech_lh_000f0be0_tmp, f_80c) == 0x80c, "GenObj_mech_lh_000f0be0_tmp.f_80c");
_Static_assert(offsetof(GenObj_mech_lh_000f0be0_tmp, f_824) == 0x824, "GenObj_mech_lh_000f0be0_tmp.f_824");
struct __attribute__((may_alias)) GenObj_mech_lh_GenObjNest_000f0be0_1 {
    u8 pad_0[1028];
    u32 f_404;
    u8 pad_408[1028];
    u32 f_80c;
    u8 pad_810[20];
    u8 f_824;
};
_Static_assert(offsetof(GenObj_mech_lh_GenObjNest_000f0be0_1, f_404) == 0x404, "GenObj_mech_lh_GenObjNest_000f0be0_1.f_404");
_Static_assert(offsetof(GenObj_mech_lh_GenObjNest_000f0be0_1, f_80c) == 0x80c, "GenObj_mech_lh_GenObjNest_000f0be0_1.f_80c");
_Static_assert(offsetof(GenObj_mech_lh_GenObjNest_000f0be0_1, f_824) == 0x824, "GenObj_mech_lh_GenObjNest_000f0be0_1.f_824");
struct __attribute__((may_alias)) GenObj_mech_lh_arg0_20e3a4 {
    GT_PTR32(GenObj_mech_lh_000f5c80_ptr2) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lh_arg0_20e3a4, f_0) == 0x0, "GenObj_mech_lh_arg0_20e3a4.f_0");
#endif
struct __attribute__((may_alias)) GenObj_mech_lh_000f5c80_ptr2 {
    s16 f_0;
    s16 f_2;
    union __attribute__((packed)) {
        GT_PTR32(GenObj_mech_lh_000f5c80_ptr2) f_4;
        GT_PTR32(void) f_4_ptr1;
    };
    union __attribute__((packed)) {
        GT_PTR32(s16) f_8;
        GT_PTR32(void) f_8_ptr1;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lh_000f5c80_ptr2, f_0) == 0x0, "GenObj_mech_lh_000f5c80_ptr2.f_0");
_Static_assert(offsetof(GenObj_mech_lh_000f5c80_ptr2, f_2) == 0x2, "GenObj_mech_lh_000f5c80_ptr2.f_2");
_Static_assert(offsetof(GenObj_mech_lh_000f5c80_ptr2, f_4) == 0x4, "GenObj_mech_lh_000f5c80_ptr2.f_4");
_Static_assert(offsetof(GenObj_mech_lh_000f5c80_ptr2, f_8) == 0x8, "GenObj_mech_lh_000f5c80_ptr2.f_8");
#endif
struct __attribute__((may_alias)) GenObj_mech_lh_GenObjNest_000f5c80_1 {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lh_GenObjNest_000f5c80_1, f_4) == 0x4, "GenObj_mech_lh_GenObjNest_000f5c80_1.f_4");
_Static_assert(offsetof(GenObj_mech_lh_GenObjNest_000f5c80_1, f_8) == 0x8, "GenObj_mech_lh_GenObjNest_000f5c80_1.f_8");
#endif
struct __attribute__((may_alias)) GenObj_mech_lh_arg0_5001b3 {
    GT_PTR32(GenObj_mech_lh_000fa3a4_tmp) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lh_arg0_5001b3, f_0) == 0x0, "GenObj_mech_lh_arg0_5001b3.f_0");
#endif
struct __attribute__((may_alias)) GenObj_mech_lh_000fa3a4_tmp {
    u8 pad_0[32];
    union __attribute__((packed)) {
        GT_PTR32(GenObj_mech_lh_GenObjNest_000fa3a4_2) f_20;
        u32 f_20_u32;
    };
    u8 pad_24[68];
    u32 f_68;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lh_000fa3a4_tmp, f_20) == 0x20, "GenObj_mech_lh_000fa3a4_tmp.f_20");
_Static_assert(offsetof(GenObj_mech_lh_000fa3a4_tmp, f_68) == 0x68, "GenObj_mech_lh_000fa3a4_tmp.f_68");
#endif
struct __attribute__((may_alias)) GenObj_mech_lh_GenObjNest_000fa3a4_1 {
    u8 pad_0[32];
    GT_PTR32(GenObj_mech_lh_GenObjNest_000fa3a4_2) f_20;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lh_GenObjNest_000fa3a4_1, f_20) == 0x20, "GenObj_mech_lh_GenObjNest_000fa3a4_1.f_20");
#endif
struct __attribute__((may_alias)) GenObj_mech_lh_GenObjNest_000fa3a4_2 {
    u8 pad_0[72];
    union __attribute__((packed)) {
        s32 f_48;
        GT_PTR32(void) f_48_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lh_GenObjNest_000fa3a4_2, f_48) == 0x48, "GenObj_mech_lh_GenObjNest_000fa3a4_2.f_48");
#endif
struct __attribute__((may_alias)) GenObj_mech_lh_arg0_f68df3 {
    GT_PTR32(GenObj_mech_lh_000fa6a0_tmp) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lh_arg0_f68df3, f_0) == 0x0, "GenObj_mech_lh_arg0_f68df3.f_0");
#endif
struct __attribute__((may_alias)) GenObj_mech_lh_000fa6a0_tmp {
    u8 pad_0[32];
    union __attribute__((packed)) {
        GT_PTR32(GenObj_mech_lh_GenObjNest_000fa6a0_2) f_20;
        u32 f_20_u32;
    };
    u8 pad_24[64];
    u32 f_64;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lh_000fa6a0_tmp, f_20) == 0x20, "GenObj_mech_lh_000fa6a0_tmp.f_20");
_Static_assert(offsetof(GenObj_mech_lh_000fa6a0_tmp, f_64) == 0x64, "GenObj_mech_lh_000fa6a0_tmp.f_64");
#endif
struct __attribute__((may_alias)) GenObj_mech_lh_GenObjNest_000fa6a0_1 {
    u8 pad_0[32];
    GT_PTR32(GenObj_mech_lh_GenObjNest_000fa6a0_2) f_20;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lh_GenObjNest_000fa6a0_1, f_20) == 0x20, "GenObj_mech_lh_GenObjNest_000fa6a0_1.f_20");
#endif
struct __attribute__((may_alias)) GenObj_mech_lh_GenObjNest_000fa6a0_2 {
    u8 pad_0[72];
    union __attribute__((packed)) {
        s32 f_48;
        GT_PTR32(void) f_48_ptr;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lh_GenObjNest_000fa6a0_2, f_48) == 0x48, "GenObj_mech_lh_GenObjNest_000fa6a0_2.f_48");
#endif
struct __attribute__((may_alias)) GenObj_mech_lh_arg1_eec1da {
    GT_PTR32(GenObj_mech_lh_GenObjNest_0010238c_1) f_0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lh_arg1_eec1da, f_0) == 0x0, "GenObj_mech_lh_arg1_eec1da.f_0");
#endif
struct __attribute__((may_alias)) GenObj_mech_lh_arg0_d00e46 {
    u32 f_0;
};
_Static_assert(offsetof(GenObj_mech_lh_arg0_d00e46, f_0) == 0x0, "GenObj_mech_lh_arg0_d00e46.f_0");
struct __attribute__((may_alias)) GenObj_mech_lh_GenObjNest_0010238c_1 {
    u8 pad_0[340];
    union __attribute__((packed)) {
        GT_PTR32(GenObj_mech_lh_arg0_d00e46) f_154;
        u32 f_154_u32;
    };
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(GenObj_mech_lh_GenObjNest_0010238c_1, f_154) == 0x154, "GenObj_mech_lh_GenObjNest_0010238c_1.f_154");
#endif

typedef struct R2HoldRef1 R2HoldRef1;
typedef struct R2HoldObjA R2HoldObjA;
typedef struct R2HoldRef2 R2HoldRef2;
typedef struct R2HoldObjB R2HoldObjB;
typedef struct R2HoldObjC R2HoldObjC;
typedef struct R2HoldObjD R2HoldObjD;
typedef struct R2HoldRef3 R2HoldRef3;
typedef struct R2HoldObjE R2HoldObjE;

#define CONCAT44(hi, lo) (((u64)(hi) << 32) | (u32)(lo))
static __inline__ __attribute__((unused)) u64 r2_concat44(u32 hi, u32 lo) { return ((u64)hi << 32) | lo; }

typedef struct R2LeafObj {
    u8 bytes[0x4000];
} R2LeafObj;
typedef struct R2LeafHolder {
    GT_PTR32(R2LeafObj) object;
} R2LeafHolder;
_Static_assert(sizeof(R2LeafObj) == 0x4000, "R2LeafObj size");
_Static_assert(offsetof(R2LeafHolder, object) == 0, "R2LeafHolder object offset");

/* Float at +0x154 of the held object (0x0010238c). */
typedef struct R2HolderTarget {
    u8 pad[0x154];
    float value_154;
} R2HolderTarget;
typedef struct R2HolderFloat {
    GT_PTR32(R2HolderTarget) object;
} R2HolderFloat;
_Static_assert(offsetof(R2HolderTarget, value_154) == 0x154, "R2HolderTarget value_154");
_Static_assert(offsetof(R2HolderFloat, object) == 0, "R2HolderFloat object");

extern u8 r2_data_0048646c[]; /* 0x0048646c */

u8 *r2_leafh_000a6744_get_char_0x2dc(GenObj_mech_lh_arg0_9547ff *object);
GenObj_mech_lh_GenObjNest_000d0d88_1 *r2_leafh_000d0d88_get_char_0x4e(GenObj_mech_lh_arg0_aa0ca0 *object);
void r2_leafh_000e0380_store_undefined1_0x52b(GenObj_mech_lh_arg0_4f2ae1 *object);
void r2_leafh_000e0bc8_store_undefined4_0x51c(GenObj_mech_lh_arg0_1c3af1 *object, s32 value2);
void r2_leafh_000f0be0_store_undefined4_0x404(GenObj_mech_lh_arg0_1749d7 *object);
s32 r2_leafh_000f5c80_op(GenObj_mech_lh_arg0_20e3a4 *object, s32 value2);
u32 r2_leafh_000fa3a4_get_int_0x20(GenObj_mech_lh_arg0_5001b3 *object);
u32 r2_leafh_000fa6a0_get_int_0x20(GenObj_mech_lh_arg0_f68df3 *object);
void r2_leafh_0010238c_op(R2HolderFloat *holder, float value);

static __inline__ __attribute__((unused)) u32 r2_f32_bits(float f) { u32 v; __builtin_memcpy(&v, &f, 4); return v; }
static __inline__ __attribute__((unused)) float r2_bits_f32(u32 v) { float f; __builtin_memcpy(&f, &v, 4); return f; }
typedef struct R2HoldRef1 R2HoldRef1;
typedef struct R2HoldObjA R2HoldObjA;
typedef struct R2HoldRef2 R2HoldRef2;
typedef struct R2HoldObjB R2HoldObjB;
typedef struct R2HoldObjC R2HoldObjC;
typedef struct R2HoldObjD R2HoldObjD;
typedef struct R2HoldRef3 R2HoldRef3;
typedef struct R2HoldObjE R2HoldObjE;
/* R2HoldRef1: guest object layout at 0xa2c54; 34 access sites */
typedef struct __attribute__((packed)) R2HoldRef1 {
    GT_PTR32(R2HoldObjA) object; /* +0x0 */
} R2HoldRef1;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2HoldRef1, object) == 0x0, "R2HoldRef1.object offset");
_Static_assert(sizeof(R2HoldRef1) == 0x4, "R2HoldRef1 size");
#endif
/* R2HoldObjA: guest object layout at 0xa2c54; 35 access sites */
typedef struct __attribute__((packed)) R2HoldObjA {
    u8 pad_0[0x4];
    u32 u32_4; /* +0x4 */
    u8 pad_8[0x18];
    u32 u32_20; /* +0x20 */
    u8 pad_24[0x4];
    u32 u32_28; /* +0x28 */
    u32 u32_2c; /* +0x2c */
    u32 u32_30; /* +0x30 */
    u32 u32_34; /* +0x34 */
    u8 pad_38[0x14];
    s32 s32_4c; /* +0x4c */
    u8 pad_50[0x4];
    u8 u8_54; /* +0x54 */
    u8 pad_55[0xb];
    s8 s8_60; /* +0x60 */
    u8 pad_61[0xd];
    u8 u8_6e; /* +0x6e */
    u8 u8_6f; /* +0x6f */
    u8 u8_70; /* +0x70 */
    u8 pad_71[0x1];
    u8 u8_72; /* +0x72 */
    u8 u8_73; /* +0x73 */
    u8 u8_74; /* +0x74 */
    u8 u8_75; /* +0x75 */
    u8 pad_76[0x3a];
    u32 u32_b0; /* +0xb0 */
    u32 u32_b4; /* +0xb4 */
    u32 u32_b8; /* +0xb8 */
    u32 u32_bc; /* +0xbc */
    u32 u32_c0; /* +0xc0 */
    u8 pad_c4[0x94];
    u8 u8_158; /* +0x158 */
    u8 pad_159[0x97];
    u32 u32_1f0; /* +0x1f0 */
    u32 u32_1f4; /* +0x1f4 */
    u32 u32_1f8; /* +0x1f8 */
    u32 u32_1fc; /* +0x1fc */
    u8 pad_200[0x268];
    u64 arr_u64_468[1]; /* +0x468 */
    u8 pad_470[0x18];
    u64 arr_u64_488[1]; /* +0x488 */
    u8 pad_490[0x18];
    s8 arr_s8_4a8[1]; /* +0x4a8 */
    u8 pad_4a9[0x37];
    u32 u32_4e0; /* +0x4e0 */
    u32 u32_4e4; /* +0x4e4 */
    u8 pad_4e8[0xc];
    u32 u32_4f4; /* +0x4f4 */
    u32 u32_4f8; /* +0x4f8 */
    u8 pad_4fc[0x18];
    u8 u8_514; /* +0x514 */
    u8 pad_515[0xf];
    u8 u8_524; /* +0x524 */
    s8 s8_525; /* +0x525 */
    u8 pad_526[0x1];
    u8 u8_527; /* +0x527 */
    u8 pad_528[0x2];
    u8 u8_52a; /* +0x52a */
    u8 pad_52b[0x1];
    u8 u8_52c; /* +0x52c */
    u8 pad_52d[0x3];
    s32 s32_530; /* +0x530 */
    u8 pad_534[0x14];
    s32 s32_548; /* +0x548 */
    s32 s32_54c; /* +0x54c */
    u8 pad_550[0x4];
    s8 s8_554; /* +0x554 */
    u8 pad_555[0x2cb];
    u32 u32_820; /* +0x820 */
    u8 u8_824; /* +0x824 */
} R2HoldObjA;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2HoldObjA, u32_4) == 0x4, "R2HoldObjA.u32_4 offset");
_Static_assert(offsetof(R2HoldObjA, u32_20) == 0x20, "R2HoldObjA.u32_20 offset");
_Static_assert(offsetof(R2HoldObjA, u32_28) == 0x28, "R2HoldObjA.u32_28 offset");
_Static_assert(offsetof(R2HoldObjA, u32_2c) == 0x2c, "R2HoldObjA.u32_2c offset");
_Static_assert(offsetof(R2HoldObjA, u32_30) == 0x30, "R2HoldObjA.u32_30 offset");
_Static_assert(offsetof(R2HoldObjA, u32_34) == 0x34, "R2HoldObjA.u32_34 offset");
_Static_assert(offsetof(R2HoldObjA, s32_4c) == 0x4c, "R2HoldObjA.s32_4c offset");
_Static_assert(offsetof(R2HoldObjA, u8_54) == 0x54, "R2HoldObjA.u8_54 offset");
_Static_assert(offsetof(R2HoldObjA, s8_60) == 0x60, "R2HoldObjA.s8_60 offset");
_Static_assert(offsetof(R2HoldObjA, u8_6e) == 0x6e, "R2HoldObjA.u8_6e offset");
_Static_assert(offsetof(R2HoldObjA, u8_6f) == 0x6f, "R2HoldObjA.u8_6f offset");
_Static_assert(offsetof(R2HoldObjA, u8_70) == 0x70, "R2HoldObjA.u8_70 offset");
_Static_assert(offsetof(R2HoldObjA, u8_72) == 0x72, "R2HoldObjA.u8_72 offset");
_Static_assert(offsetof(R2HoldObjA, u8_73) == 0x73, "R2HoldObjA.u8_73 offset");
_Static_assert(offsetof(R2HoldObjA, u8_74) == 0x74, "R2HoldObjA.u8_74 offset");
_Static_assert(offsetof(R2HoldObjA, u8_75) == 0x75, "R2HoldObjA.u8_75 offset");
_Static_assert(offsetof(R2HoldObjA, u32_b0) == 0xb0, "R2HoldObjA.u32_b0 offset");
_Static_assert(offsetof(R2HoldObjA, u32_b4) == 0xb4, "R2HoldObjA.u32_b4 offset");
_Static_assert(offsetof(R2HoldObjA, u32_b8) == 0xb8, "R2HoldObjA.u32_b8 offset");
_Static_assert(offsetof(R2HoldObjA, u32_bc) == 0xbc, "R2HoldObjA.u32_bc offset");
_Static_assert(offsetof(R2HoldObjA, u32_c0) == 0xc0, "R2HoldObjA.u32_c0 offset");
_Static_assert(offsetof(R2HoldObjA, u8_158) == 0x158, "R2HoldObjA.u8_158 offset");
_Static_assert(offsetof(R2HoldObjA, u32_1f0) == 0x1f0, "R2HoldObjA.u32_1f0 offset");
_Static_assert(offsetof(R2HoldObjA, u32_1f4) == 0x1f4, "R2HoldObjA.u32_1f4 offset");
_Static_assert(offsetof(R2HoldObjA, u32_1f8) == 0x1f8, "R2HoldObjA.u32_1f8 offset");
_Static_assert(offsetof(R2HoldObjA, u32_1fc) == 0x1fc, "R2HoldObjA.u32_1fc offset");
_Static_assert(offsetof(R2HoldObjA, arr_u64_468) == 0x468, "R2HoldObjA.arr_u64_468 offset");
_Static_assert(offsetof(R2HoldObjA, arr_u64_488) == 0x488, "R2HoldObjA.arr_u64_488 offset");
_Static_assert(offsetof(R2HoldObjA, arr_s8_4a8) == 0x4a8, "R2HoldObjA.arr_s8_4a8 offset");
_Static_assert(offsetof(R2HoldObjA, u32_4e0) == 0x4e0, "R2HoldObjA.u32_4e0 offset");
_Static_assert(offsetof(R2HoldObjA, u32_4e4) == 0x4e4, "R2HoldObjA.u32_4e4 offset");
_Static_assert(offsetof(R2HoldObjA, u32_4f4) == 0x4f4, "R2HoldObjA.u32_4f4 offset");
_Static_assert(offsetof(R2HoldObjA, u32_4f8) == 0x4f8, "R2HoldObjA.u32_4f8 offset");
_Static_assert(offsetof(R2HoldObjA, u8_514) == 0x514, "R2HoldObjA.u8_514 offset");
_Static_assert(offsetof(R2HoldObjA, u8_524) == 0x524, "R2HoldObjA.u8_524 offset");
_Static_assert(offsetof(R2HoldObjA, s8_525) == 0x525, "R2HoldObjA.s8_525 offset");
_Static_assert(offsetof(R2HoldObjA, u8_527) == 0x527, "R2HoldObjA.u8_527 offset");
_Static_assert(offsetof(R2HoldObjA, u8_52a) == 0x52a, "R2HoldObjA.u8_52a offset");
_Static_assert(offsetof(R2HoldObjA, u8_52c) == 0x52c, "R2HoldObjA.u8_52c offset");
_Static_assert(offsetof(R2HoldObjA, s32_530) == 0x530, "R2HoldObjA.s32_530 offset");
_Static_assert(offsetof(R2HoldObjA, s32_548) == 0x548, "R2HoldObjA.s32_548 offset");
_Static_assert(offsetof(R2HoldObjA, s32_54c) == 0x54c, "R2HoldObjA.s32_54c offset");
_Static_assert(offsetof(R2HoldObjA, s8_554) == 0x554, "R2HoldObjA.s8_554 offset");
_Static_assert(offsetof(R2HoldObjA, u32_820) == 0x820, "R2HoldObjA.u32_820 offset");
_Static_assert(offsetof(R2HoldObjA, u8_824) == 0x824, "R2HoldObjA.u8_824 offset");
_Static_assert(sizeof(R2HoldObjA) == 0x825, "R2HoldObjA size");
#endif
/* R2HoldRef2: guest object layout at 0xa66d8; 3 access sites */
typedef struct __attribute__((packed)) R2HoldRef2 {
    GT_PTR32(R2HoldObjB) object; /* +0x0 */
} R2HoldRef2;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2HoldRef2, object) == 0x0, "R2HoldRef2.object offset");
_Static_assert(sizeof(R2HoldRef2) == 0x4, "R2HoldRef2 size");
#endif
/* R2HoldObjB: guest object layout at 0xa66d8; 8 access sites */
typedef struct __attribute__((packed)) R2HoldObjB {
    u8 pad_0[0x8];
    u32 u32_8; /* +0x8 */
    u8 pad_c[0x4];
    u32 u32_10; /* +0x10 */
    u8 pad_14[0x4];
    GT_PTR32(R2HoldObjC) ptr_18; /* +0x18 */
    u8 pad_1c[0x4];
    GT_PTR32(R2HoldObjB) ptr_20; /* +0x20 */
    u8 pad_24[0x8];
    s16 s16_2c; /* +0x2c */
    u8 pad_2e[0x1a];
    GT_PTR32(R2HoldObjB) ptr_48; /* +0x48 */
    GT_PTR32(R2HoldObjB) ptr_4c; /* +0x4c */
    u8 pad_50[0x4];
    GT_PTR32(R2HoldObjB) ptr_54; /* +0x54 */
    u8 tail_pad[0x8];
} R2HoldObjB;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2HoldObjB, u32_8) == 0x8, "R2HoldObjB.u32_8 offset");
_Static_assert(offsetof(R2HoldObjB, u32_10) == 0x10, "R2HoldObjB.u32_10 offset");
_Static_assert(offsetof(R2HoldObjB, ptr_18) == 0x18, "R2HoldObjB.ptr_18 offset");
_Static_assert(offsetof(R2HoldObjB, ptr_20) == 0x20, "R2HoldObjB.ptr_20 offset");
_Static_assert(offsetof(R2HoldObjB, s16_2c) == 0x2c, "R2HoldObjB.s16_2c offset");
_Static_assert(offsetof(R2HoldObjB, ptr_48) == 0x48, "R2HoldObjB.ptr_48 offset");
_Static_assert(offsetof(R2HoldObjB, ptr_4c) == 0x4c, "R2HoldObjB.ptr_4c offset");
_Static_assert(offsetof(R2HoldObjB, ptr_54) == 0x54, "R2HoldObjB.ptr_54 offset");
_Static_assert(sizeof(R2HoldObjB) == 0x60, "R2HoldObjB size");
#endif
/* R2HoldObjC: guest object layout at 0xfa5b4; 1 access sites */
typedef struct __attribute__((packed)) R2HoldObjC {
    u8 pad_0[0x10];
    u16 u16_10; /* +0x10 */
    u8 pad_12[0x16];
    u16 u16_28; /* +0x28 */
    u8 pad_2a[0x6];
    GT_PTR32(R2HoldObjB) ptr_30; /* +0x30 */
    u8 pad_34[0x70];
    GT_PTR32(u32) ptr_a4; /* +0xa4 */
} R2HoldObjC;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2HoldObjC, u16_10) == 0x10, "R2HoldObjC.u16_10 offset");
_Static_assert(offsetof(R2HoldObjC, u16_28) == 0x28, "R2HoldObjC.u16_28 offset");
_Static_assert(offsetof(R2HoldObjC, ptr_30) == 0x30, "R2HoldObjC.ptr_30 offset");
_Static_assert(offsetof(R2HoldObjC, ptr_a4) == 0xa4, "R2HoldObjC.ptr_a4 offset");
_Static_assert(sizeof(R2HoldObjC) == 0xa8, "R2HoldObjC size");
#endif
/* R2HoldObjD: guest object layout at 0xfa5b4; 1 access sites */
typedef struct __attribute__((packed)) R2HoldObjD {
    u32 u32_0; /* +0x0 */
} R2HoldObjD;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2HoldObjD, u32_0) == 0x0, "R2HoldObjD.u32_0 offset");
_Static_assert(sizeof(R2HoldObjD) == 0x4, "R2HoldObjD size");
#endif
/* R2HoldRef3: guest object layout at 0x10d26c; 3 access sites */
typedef struct __attribute__((packed)) R2HoldRef3 {
    GT_PTR32(R2HoldObjE) object; /* +0x0 */
} R2HoldRef3;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2HoldRef3, object) == 0x0, "R2HoldRef3.object offset");
_Static_assert(sizeof(R2HoldRef3) == 0x4, "R2HoldRef3 size");
#endif
/* R2HoldObjE: guest object layout at 0x10d26c; 3 access sites */
typedef struct __attribute__((packed)) R2HoldObjE {
    u8 pad_0[0x2c];
    u8 u8_2c; /* +0x2c */
    u8 u8_2d; /* +0x2d */
    u8 pad_2e[0x1];
    u8 u8_2f; /* +0x2f */
} R2HoldObjE;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R2HoldObjE, u8_2c) == 0x2c, "R2HoldObjE.u8_2c offset");
_Static_assert(offsetof(R2HoldObjE, u8_2d) == 0x2d, "R2HoldObjE.u8_2d offset");
_Static_assert(offsetof(R2HoldObjE, u8_2f) == 0x2f, "R2HoldObjE.u8_2f offset");
_Static_assert(sizeof(R2HoldObjE) == 0x30, "R2HoldObjE size");
#endif

u32 r2_leafh_000a2c54_get_uint_0x30(R2HoldRef1 *self);
u32 r2_leafh_000a347c_get_uint_0x4(R2HoldRef1 *self);
s32 r2_leafh_000a66c8_get_int_0x4c(R2HoldRef1 *self);
u32 r2_leafh_000a66d8_get_int_0x4c(R2HoldRef2 *self);
u32 r2_leafh_000a6758_get_int_0x54(R2HoldRef2 *self);
s32 r2_leafh_000d0db8_get_char_0x54(R2HoldRef1 *self);
void r2_leafh_000d0dc8_store_undefined1_0x54(R2HoldRef1 *self, u32 value_word);
s32 r2_leafh_000d0e08_get_char_0x60(R2HoldRef1 *self);
float r2_leafh_000d0e84_get_byte_0x72(R2HoldRef1 *self, s32 value);
float r2_leafh_000d0f00_get_byte_0x73(R2HoldRef1 *self, s32 value);
float r2_leafh_000d0f64_get_byte_0x74(R2HoldRef1 *self, s32 value);
u32 r2_leafh_000d0fc0_get_undefined1_0x75(R2HoldRef1 *self);
u32 r2_leafh_000d1d34_get_uint_0x20(R2HoldRef1 *self);
u64 r2_leafh_000d1e80_get_uint_0x28(R2HoldRef1 *self);
void r2_leafh_000e0120_store_undefined1_0x524(R2HoldRef1 *self);
void r2_leafh_000e0718_store_undefined4_0x4e0(R2HoldRef1 *self, u32 value, u32 value_b);
u64 r2_leafh_000e072c_get_undefined8_0x468(R2HoldRef1 *self, s32 value);
s32 r2_leafh_000e0744_get_char_0x4a8(R2HoldRef1 *self, u32 offset);
u64 r2_leafh_000e0860_get_undefined8_0x488(R2HoldRef1 *self, s32 value);
u32 r2_leafh_000e08dc_get_undefined1_0x527(R2HoldRef1 *self);
void r2_leafh_000e0910_store_undefined1_0x52c(R2HoldRef1 *self);
u32 r2_leafh_000e09d8_get_undefined1_0x514(R2HoldRef1 *self);
s32 r2_leafh_000e0a20_get_int_0x530(R2HoldRef1 *self);
u32 r2_leafh_000e0a30_get_char_0x554(R2HoldRef1 *self);
void r2_leafh_000e0b08_store_undefined4_0xb0(R2HoldRef1 *self, u32 value, u32 value_b, u32 value_c, u32 value_d, u32 value_e);
void r2_leafh_000e0b34_store_undefined4_0x4f4(R2HoldRef1 *self, u32 value, u32 value_b);
void r2_leafh_000e0bbc_store_undefined1_0x52a(R2HoldRef1 *self, u32 value_word);
void r2_leafh_000e0dd4_store_undefined4_0x1f0(R2HoldRef1 *self, u32 value, u32 value_b);
void r2_leafh_000e0de8_store_undefined4_0x1f8(R2HoldRef1 *self, u32 value, u32 value_b);
s32 r2_leafh_000e10f4_get_int_0x548(R2HoldRef1 *self);
u32 r2_leafh_000e111c_get_int_0x548(R2HoldRef1 *self);
void r2_leafh_000f0a84_store_undefined4_0x820(R2HoldRef1 *self, u32 value);
void r2_leafh_000f0a90_store_undefined1_0x824(R2HoldRef1 *self);
u32 r2_leafh_000fa2fc_get_undefined4_0x34(R2HoldRef1 *self);
u32 r2_leafh_000fa5b4_get_int_0x20(R2HoldRef2 *self, s32 value);
void r2_leafh_00102378_store_undefined1_0x158(R2HoldRef1 *self);
u32 r2_leafh_00102398_get_undefined1_0x158(R2HoldRef1 *self);
void r2_leafh_0010d26c_store_undefined1_0x2c(R2HoldRef3 *self, u32 value_word);
void r2_leafh_0010d278_store_undefined1_0x2f(R2HoldRef3 *self, u32 value_word);
void r2_leafh_0010d284_store_undefined1_0x2d(R2HoldRef3 *self, u32 value_word);
#endif
