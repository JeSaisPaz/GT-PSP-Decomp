#ifndef C2R3_REST_H
#define C2R3_REST_H

/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */

#include "../include/gt_types.h"
#include "../include/gt_fpu.h"

#define r8u_abs(x) ((x) < 0.0f ? -(x) : (x))
typedef u32 __attribute__((__may_alias__)) r8u_u32a;
static __inline__ __attribute__((unused)) u64 r8u_make_u64(u32 hi, u32 lo)
{
    return ((u64)hi << 32) | (u64)lo;
}
static __inline__ __attribute__((unused)) void *r8u_off(void *p, s32 off)
{
    void *volatile q = p;
    return (void *)((u8 *)q + off);
}
static __inline__ __attribute__((unused)) u32 r8u_ptr_word(const void *p)
{
    union { GT_PTR32(const void) p; u32 w; } v;
    GT_STORE_P(v.p , p);
    return v.w;
}
static __inline__ __attribute__((unused)) void *r8u_word_ptr(u32 w)
{
    union { GT_PTR32(void) p; u32 w; } v;
    GT_STORE_P(v.p , 0);
    v.w = w;
    return GT_LOAD_P(void, v.p);
}
static __inline__ __attribute__((unused)) u32 r8u_set_byte(u32 value, u32 index, u32 byte)
{
    u32 shift = index * 8u;
    return (value & ~(0xffu << shift)) | ((byte & 0xffu) << shift);
}
#if defined(__mips__)
static __inline__ __attribute__((unused)) float r8u_sqrt(float x)
{
    float r;
    __asm__("sqrt.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}
#elif defined(__x86_64__)
static __inline__ __attribute__((unused)) float r8u_sqrt(float x)
{
    float r;
    __asm__("sqrtss %1,%0" : "=x"(r) : "x"(x));
    return r;
}
#else
static __inline__ __attribute__((unused)) float r8u_sqrt(float x)
{
    return __builtin_sqrtf(x);
}
#endif

typedef struct R8uV00184264_1 R8uV00184264_1;
typedef struct R8uV00184264_2 R8uV00184264_2;
typedef struct R8uV00184264_3 R8uV00184264_3;
struct R8uV00184264_1 {
    u8 pad_0[12];
    GT_PTR32(R8uV00184264_3) f_c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00184264_2 {
    u32 f_0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00184264_3 {
    u16 f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00184708_1 R8uV00184708_1;
typedef struct R8uV00184708_2 R8uV00184708_2;
typedef struct R8uV00184708_3 R8uV00184708_3;
struct R8uV00184708_1 {
    u8 pad_0[12];
    GT_PTR32(R8uV00184708_3) f_c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00184708_2 {
    u32 f_0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00184708_3 {
    u64 f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00184898_1 R8uV00184898_1;
typedef struct R8uV00184898_2 R8uV00184898_2;
typedef struct R8uV00184898_3 R8uV00184898_3;
struct R8uV00184898_1 {
    u8 pad_0[12];
    GT_PTR32(R8uV00184898_3) f_c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00184898_2 {
    u32 f_0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00184898_3 {
    u64 f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00184bb8_1 R8uV00184bb8_1;
typedef struct R8uV00184bb8_2 R8uV00184bb8_2;
struct R8uV00184bb8_1 {
    u8 pad_0[12];
    GT_PTR32(R8uV00184bb8_2) f_c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00184bb8_2 {
    u32 f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00184f44_0 R8uV00184f44_0;
typedef struct R8uV00184f44_1 R8uV00184f44_1;
typedef struct R8uV00184f44_x R8uV00184f44_x;
struct R8uV00184f44_0 {
    u8 pad_0[484];
    u32 f_1e4;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00184f44_1 {
    u8 pad_0[272];
    GT_PTR32(void) f_110;
    GT_PTR32(void) f_114;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00184f44_x {
    GT_PTR32(R8uV00184f44_1) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R3PmfTarget { u32 pad_00; u32 function_04; u32 adjust_08; } R3PmfTarget;
_Static_assert(offsetof(R3PmfTarget, function_04) == 4, "R3PmfTarget function_04");
_Static_assert(offsetof(R3PmfTarget, adjust_08) == 8, "R3PmfTarget adjust_08");
_Static_assert(sizeof(R3PmfTarget) == 12, "R3PmfTarget size");
typedef struct R3PmfObject { GT_PTR32(const u8) vtable; } __attribute__((packed)) R3PmfObject;
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R3PmfObject, vtable) == 0, "R3PmfObject vtable");
_Static_assert(sizeof(R3PmfObject) == 4, "R3PmfObject size");
#endif
typedef void (*R3PmfDispatchFn)(R3PmfObject *receiver, u32 arg);
typedef struct R3PmfDispatchSlot { GT_FNPTR32(R3PmfDispatchFn) fn; } __attribute__((packed)) R3PmfDispatchSlot;
typedef struct R8uV00185060_0 R8uV00185060_0;
struct R8uV00185060_0 {
    u8 pad_0[304];
    float f_130;
    float f_134;
    u8 pad_138[116];
    float f_1ac;
    float f_1b0;
    u8 f_1b4;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00185264_0 R8uV00185264_0;
typedef struct R8uV00185264_1 R8uV00185264_1;
typedef struct R8uV00185264_2 R8uV00185264_2;
typedef struct R8uV00185264_x R8uV00185264_x;
struct R8uV00185264_0 {
    u8 pad_0[480];
    GT_PTR32(void) f_1e0;
    u32 f_1e4;
    u8 pad_1e8[1];
    u8 f_1e9;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00185264_1 {
    u8 pad_0[480];
    u32 f_1e0;
    u32 f_1e4;
    u8 pad_1e8[1];
    u8 f_1e9;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00185264_2 {
    u8 pad_0[24];
    GT_PTR32(void) f_18;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00185264_x {
    GT_PTR32(R8uV00185264_2) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00185314_0 R8uV00185314_0;
struct R8uV00185314_0 {
    u8 pad_0[228];
    u32 f_e4;
    u8 pad_e8[62];
    s8 f_126;
    u8 pad_127[1];
    s8 f_128;
    u8 pad_129[139];
    u8 f_1b4;
    u8 pad_1b5[52];
    s8 f_1e9;
    u8 pad_1ea[2];
    u32 f_1ec;
    u32 f_1f0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0018591c_0 R8uV0018591c_0;
typedef struct R8uV0018591c_1 R8uV0018591c_1;
struct R8uV0018591c_0 {
    GT_PTR32(R8uV0018591c_1) f_0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0018591c_1 {
    u8 pad_0[60];
    GT_PTR32(void) f_3c;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001859a8_0 R8uV001859a8_0;
struct R8uV001859a8_0 {
    u8 pad_0[16];
    u32 f_10;
    u8 pad_14[252];
    u32 f_110;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001859ec_0 R8uV001859ec_0;
struct R8uV001859ec_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[180];
    GT_PTR32(void) f_f0;
    u8 pad_f4[44];
    GT_PTR32(void) f_120;
    u8 pad_124[152];
    GT_PTR32(void) f_1bc;
    u32 f_1c0;
    u32 f_1c4;
    u8 pad_1c8[12];
    GT_PTR32(void) f_1d4;
    u32 f_1d8;
    u32 f_1dc;
    u8 pad_1e0[20];
    GT_PTR32(void) f_1f4;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00185b34_0 R8uV00185b34_0;
typedef struct R8uV00185b34_1 R8uV00185b34_1;
struct R8uV00185b34_0 {
    GT_PTR32(R8uV00185b34_1) f_0;
    u8 pad_4[52];
    u32 f_38;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00185b34_1 {
    u8 pad_0[264];
    GT_PTR32(void) f_108;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00186220_0 R8uV00186220_0;
typedef struct R8uV00186220_1 R8uV00186220_1;
struct R8uV00186220_0 {
    u8 pad_0[480];
    s32 f_1e0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00186220_1 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00186314_0 R8uV00186314_0;
struct R8uV00186314_0 {
    u8 pad_0[480];
    s32 f_1e0;
    u8 pad_1e4[4];
    u8 f_1e8;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00186428_0 R8uV00186428_0;
struct R8uV00186428_0 {
    u8 pad_0[488];
    u8 f_1e8;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001864ac_0 R8uV001864ac_0;
struct R8uV001864ac_0 {
    u8 pad_0[436];
    u8 f_1b4;
    u8 pad_1b5[19];
    u64 f_1c8;
    u8 pad_1d0[24];
    u8 f_1e8;
    u8 pad_1e9[3];
    u32 f_1ec;
    u32 f_1f0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00186558_0 R8uV00186558_0;
struct R8uV00186558_0 {
    u8 pad_0[488];
    s8 f_1e8;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001865f8_0 R8uV001865f8_0;
typedef struct R8uV001865f8_1 R8uV001865f8_1;
struct R8uV001865f8_0 {
    u8 pad_0[304];
    float f_130;
    float f_134;
    u8 pad_138[116];
    float f_1ac;
    float f_1b0;
    u8 f_1b4;
    u8 pad_1b5[43];
    s32 f_1e0;
    u8 pad_1e4[5];
    s8 f_1e9;
    u8 pad_1ea[2];
    float f_1ec;
    float f_1f0;
    u32 f_1f4;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001865f8_1 {
    u8 pad_0[52];
    u32 f_34;
    u32 f_38;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001867a8_0 R8uV001867a8_0;
typedef struct R8uV001867a8_1 R8uV001867a8_1;
struct R8uV001867a8_0 {
    u8 pad_0[304];
    float f_130;
    float f_134;
    u8 pad_138[116];
    float f_1ac;
    float f_1b0;
    u8 f_1b4;
    u8 pad_1b5[43];
    s32 f_1e0;
    u8 pad_1e4[5];
    s8 f_1e9;
    u8 pad_1ea[2];
    float f_1ec;
    float f_1f0;
    u32 f_1f4;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001867a8_1 {
    u8 pad_0[52];
    u32 f_34;
    u32 f_38;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00186b30_0 R8uV00186b30_0;
typedef struct R8uV00186b30_1 R8uV00186b30_1;
struct R8uV00186b30_0 {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00186b30_1 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00186cf0_0 R8uV00186cf0_0;
typedef struct R8uV00186cf0_1 R8uV00186cf0_1;
struct R8uV00186cf0_0 {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00186cf0_1 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00186f30_0 R8uV00186f30_0;
typedef struct R8uV00186f30_1 R8uV00186f30_1;
struct R8uV00186f30_0 {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00186f30_1 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001870e0_0 R8uV001870e0_0;
typedef struct R8uV001870e0_1 R8uV001870e0_1;
typedef struct R8uV001870e0_4 R8uV001870e0_4;
struct R8uV001870e0_0 {
    u8 pad_0[492];
    u32 f_1ec;
    u32 f_1f0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001870e0_1 {
    GT_PTR32(R8uV001870e0_4) f_0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001870e0_4 {
    u8 pad_0[136];
    GT_PTR32(void) f_88;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00187218_0 R8uV00187218_0;
typedef struct R8uV00187218_1 R8uV00187218_1;
typedef struct R8uV00187218_2 R8uV00187218_2;
struct R8uV00187218_0 {
    u8 pad_0[60];
    GT_PTR32(void) f_3c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00187218_1 {
    u8 pad_0[489];
    s8 f_1e9;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00187218_2 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0018753c_0 R8uV0018753c_0;
typedef struct R8uV0018753c_1 R8uV0018753c_1;
typedef struct R8uV0018753c_2 R8uV0018753c_2;
struct R8uV0018753c_0 {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0018753c_1 {
    u8 pad_0[436];
    u8 f_1b4;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0018753c_2 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00187db4_0 R8uV00187db4_0;
typedef struct R8uV00187db4_1 R8uV00187db4_1;
struct R8uV00187db4_0 {
    u8 pad_0[60];
    GT_PTR32(void) f_3c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00187db4_1 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00187f40_0 R8uV00187f40_0;
typedef struct R8uV00187f40_1 R8uV00187f40_1;
typedef struct R8uV00187f40_2 R8uV00187f40_2;
typedef struct R8uV00187f40_3 R8uV00187f40_3;
struct R8uV00187f40_0 {
    u8 pad_0[60];
    GT_PTR32(void) f_3c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00187f40_1 {
    u8 pad_0[352];
    float f_160;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00187f40_2 {
    u8 pad_0[352];
    u32 f_160;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00187f40_3 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00188440_0 R8uV00188440_0;
typedef struct R8uV00188440_1 R8uV00188440_1;
typedef struct R8uV00188440_2 R8uV00188440_2;
typedef struct R8uV00188440_3 R8uV00188440_3;
struct R8uV00188440_0 {
    u8 pad_0[84];
    GT_PTR32(void) f_54;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00188440_1 {
    u8 pad_0[428];
    u32 f_1ac;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00188440_2 {
    u8 pad_0[304];
    u32 f_130;
    u8 pad_134[120];
    u32 f_1ac;
    u8 pad_1b0[4];
    u8 f_1b4;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00188440_3 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00188538_0 R8uV00188538_0;
typedef struct R8uV00188538_1 R8uV00188538_1;
typedef struct R8uV00188538_2 R8uV00188538_2;
typedef struct R8uV00188538_3 R8uV00188538_3;
struct R8uV00188538_0 {
    u8 pad_0[84];
    GT_PTR32(void) f_54;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00188538_1 {
    u8 pad_0[432];
    u32 f_1b0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00188538_2 {
    u8 pad_0[308];
    u32 f_134;
    u8 pad_138[120];
    u32 f_1b0;
    u8 f_1b4;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00188538_3 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00188c60_0 R8uV00188c60_0;
typedef struct R8uV00188c60_1 R8uV00188c60_1;
struct R8uV00188c60_0 {
    u8 pad_0[84];
    GT_PTR32(void) f_54;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00188c60_1 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001893dc_0 R8uV001893dc_0;
struct R8uV001893dc_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[424];
    u32 f_1e4;
    u8 f_1e8;
    u8 f_1e9;
    u8 f_1ea;
    u8 f_1eb;
    u32 f_1ec;
    u32 f_1f0;
    GT_PTR32(void) f_1f4;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00189484_0 R8uV00189484_0;
struct R8uV00189484_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[424];
    u32 f_1e4;
    u8 f_1e8;
    u8 f_1e9;
    u8 f_1ea;
    u8 f_1eb;
    u32 f_1ec;
    u32 f_1f0;
    GT_PTR32(void) f_1f4;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00189b58_0 R8uV00189b58_0;
struct R8uV00189b58_0 {
    u8 pad_0[36];
    float f_24;
    u8 pad_28[4];
    float f_2c;
    u8 pad_30[40];
    u32 f_58;
    u8 pad_5c[12];
    float f_68;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00189c1c_0 R8uV00189c1c_0;
typedef struct R8uV00189c1c_1 R8uV00189c1c_1;
struct R8uV00189c1c_0 {
    u8 pad_0[544];
    s32 f_220;
    s32 f_224;
    u8 pad_228[640];
    s32 f_4a8;
    u8 pad_4ac[12];
    float f_4b8;
    s32 f_4bc;
    s8 f_4c0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00189c1c_1 {
    u8 pad_0[36];
    float f_24;
    u8 pad_28[64];
    float f_68;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00189db8_0 R8uV00189db8_0;
typedef struct R8uV00189db8_1 R8uV00189db8_1;
struct R8uV00189db8_0 {
    u8 pad_0[544];
    s32 f_220;
    s32 f_224;
    u8 pad_228[640];
    s32 f_4a8;
    s32 f_4ac;
    float f_4b0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00189db8_1 {
    u8 pad_0[36];
    float f_24;
    u8 pad_28[64];
    float f_68;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00189f5c_2 R8uV00189f5c_2;
struct R8uV00189f5c_2 {
    u8 pad_0[544];
    u32 f_220;
    u32 f_224;
    u8 pad_228[512];
    u8 f_428;
    u8 pad_429[127];
    u32 f_4a8;
    u32 f_4ac;
    u32 f_4b0;
    u32 f_4b4;
    u32 f_4b8;
    u32 f_4bc;
    u8 f_4c0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0018a268_0 R8uV0018a268_0;
struct R8uV0018a268_0 {
    s32 f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0018a358_0 R8uV0018a358_0;
typedef struct R8uV0018a358_1 R8uV0018a358_1;
struct R8uV0018a358_0 {
    GT_PTR32(R8uV0018a358_1) f_0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0018a358_1 {
    u8 pad_0[60];
    GT_PTR32(void) f_3c;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0018adc8_0 R8uV0018adc8_0;
typedef struct R8uV0018adc8_1 R8uV0018adc8_1;
struct R8uV0018adc8_0 {
    u8 pad_0[60];
    GT_PTR32(void) f_3c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0018adc8_1 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0018af54_0 R8uV0018af54_0;
typedef struct R8uV0018af54_1 R8uV0018af54_1;
typedef struct R8uV0018af54_2 R8uV0018af54_2;
typedef struct R8uV0018af54_3 R8uV0018af54_3;
struct R8uV0018af54_0 {
    u8 pad_0[60];
    GT_PTR32(void) f_3c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0018af54_1 {
    u8 pad_0[416];
    float f_1a0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0018af54_2 {
    u8 pad_0[416];
    u32 f_1a0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0018af54_3 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0018b454_0 R8uV0018b454_0;
typedef struct R8uV0018b454_1 R8uV0018b454_1;
typedef struct R8uV0018b454_2 R8uV0018b454_2;
typedef struct R8uV0018b454_3 R8uV0018b454_3;
struct R8uV0018b454_0 {
    u8 pad_0[84];
    GT_PTR32(void) f_54;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0018b454_1 {
    u8 pad_0[492];
    u32 f_1ec;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0018b454_2 {
    u8 pad_0[368];
    u32 f_170;
    u8 pad_174[120];
    u32 f_1ec;
    u8 pad_1f0[4];
    u8 f_1f4;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0018b454_3 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0018b54c_0 R8uV0018b54c_0;
typedef struct R8uV0018b54c_1 R8uV0018b54c_1;
typedef struct R8uV0018b54c_2 R8uV0018b54c_2;
typedef struct R8uV0018b54c_3 R8uV0018b54c_3;
struct R8uV0018b54c_0 {
    u8 pad_0[84];
    GT_PTR32(void) f_54;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0018b54c_1 {
    u8 pad_0[496];
    u32 f_1f0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0018b54c_2 {
    u8 pad_0[372];
    u32 f_174;
    u8 pad_178[120];
    u32 f_1f0;
    u8 f_1f4;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0018b54c_3 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0018bc74_0 R8uV0018bc74_0;
typedef struct R8uV0018bc74_1 R8uV0018bc74_1;
struct R8uV0018bc74_0 {
    u8 pad_0[84];
    GT_PTR32(void) f_54;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0018bc74_1 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0018c190_0 R8uV0018c190_0;
typedef struct R8uV0018c190_1 R8uV0018c190_1;
struct R8uV0018c190_0 {
    GT_PTR32(R8uV0018c190_1) f_0;
    u8 pad_4[52];
    u32 f_38;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0018c190_1 {
    u8 pad_0[264];
    GT_PTR32(void) f_108;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0018c720_0 R8uV0018c720_0;
typedef struct R8uV0018c720_1 R8uV0018c720_1;
struct R8uV0018c720_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[244];
    GT_PTR32(void) f_130;
    u8 pad_134[44];
    GT_PTR32(void) f_160;
    u8 pad_164[152];
    GT_PTR32(void) f_1fc;
    u32 f_200;
    u32 f_204;
    u8 pad_208[12];
    GT_PTR32(void) f_214;
    u32 f_218;
    u32 f_21c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0018c720_1 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0018ca1c_0 R8uV0018ca1c_0;
typedef struct R8uV0018ca1c_1 R8uV0018ca1c_1;
typedef struct R8uV0018ca1c_2 R8uV0018ca1c_2;
struct R8uV0018ca1c_0 {
    u8 pad_0[32];
    s32 f_20;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0018ca1c_1 {
    u8 pad_0[300];
    GT_PTR32(R8uV0018ca1c_0) f_12c;
    u8 pad_130[240];
    s32 f_220;
    s32 f_224;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0018ca1c_2 {
    s8 f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0018cd6c_0 R8uV0018cd6c_0;
typedef struct R8uV0018cd6c_1 R8uV0018cd6c_1;
struct R8uV0018cd6c_0 {
    u8 pad_0[544];
    float f_220;
    float f_224;
    u8 pad_228[640];
    s32 f_4a8;
    s32 f_4ac;
    float f_4b0;
    s32 f_4b4;
    float f_4b8;
    s32 f_4bc;
    s8 f_4c0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0018cd6c_1 {
    u8 pad_0[36];
    float f_24;
    u8 pad_28[64];
    float f_68;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0018cf2c_0 R8uV0018cf2c_0;
typedef struct R8uV0018cf2c_1 R8uV0018cf2c_1;
struct R8uV0018cf2c_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[164];
    u32 f_e0;
    u8 pad_e4[60];
    u32 f_120;
    u8 pad_124[66];
    u8 f_166;
    u8 pad_167[1];
    u8 f_168;
    u8 pad_169[3];
    u32 f_16c;
    u8 pad_170[132];
    u8 f_1f4;
    u8 pad_1f5[43];
    u32 f_220;
    u32 f_224;
    u8 pad_228[640];
    u32 f_4a8;
    u32 f_4ac;
    u32 f_4b0;
    u32 f_4b4;
    u32 f_4b8;
    u32 f_4bc;
    u8 f_4c0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0018cf2c_1 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0018cffc_0 R8uV0018cffc_0;
typedef struct R8uV0018cffc_1 R8uV0018cffc_1;
struct R8uV0018cffc_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[164];
    u32 f_e0;
    u8 pad_e4[60];
    u32 f_120;
    u8 pad_124[66];
    u8 f_166;
    u8 pad_167[1];
    u8 f_168;
    u8 pad_169[3];
    u32 f_16c;
    u8 pad_170[132];
    u8 f_1f4;
    u8 pad_1f5[43];
    u32 f_220;
    u32 f_224;
    u8 pad_228[640];
    u32 f_4a8;
    u32 f_4ac;
    u32 f_4b0;
    u32 f_4b4;
    u32 f_4b8;
    u32 f_4bc;
    u8 f_4c0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0018cffc_1 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0018d140_0 R8uV0018d140_0;
typedef struct R8uV0018d140_1 R8uV0018d140_1;
struct R8uV0018d140_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[244];
    GT_PTR32(void) f_130;
    u8 pad_134[44];
    GT_PTR32(void) f_160;
    u8 pad_164[152];
    u32 f_1fc;
    u32 f_200;
    u32 f_204;
    u8 pad_208[12];
    u32 f_214;
    u32 f_218;
    u32 f_21c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0018d140_1 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0018d2e8_0 R8uV0018d2e8_0;
typedef struct R8uV0018d2e8_1 R8uV0018d2e8_1;
struct R8uV0018d2e8_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[244];
    GT_PTR32(void) f_130;
    u8 pad_134[44];
    GT_PTR32(void) f_160;
    u8 pad_164[152];
    u32 f_1fc;
    u32 f_200;
    u32 f_204;
    u8 pad_208[12];
    u32 f_214;
    u32 f_218;
    u32 f_21c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0018d2e8_1 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0018d794_0 R8uV0018d794_0;
typedef struct R8uV0018d794_1 R8uV0018d794_1;
struct R8uV0018d794_0 {
    GT_PTR32(R8uV0018d794_1) f_0;
    u8 pad_4[52];
    s32 f_38;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0018d794_1 {
    u8 pad_0[264];
    GT_PTR32(void) f_108;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0018da80_0 R8uV0018da80_0;
struct R8uV0018da80_0 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0018db10_0 R8uV0018db10_0;
struct R8uV0018db10_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[96];
    u32 f_9c;
    u32 f_a0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0018db54_0 R8uV0018db54_0;
struct R8uV0018db54_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[96];
    u32 f_9c;
    u32 f_a0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0018db98_0 R8uV0018db98_0;
typedef struct R8uV0018db98_1 R8uV0018db98_1;
typedef struct R8uV0018db98_x R8uV0018db98_x;
struct R8uV0018db98_0 {
    u8 pad_0[156];
    GT_PTR32(void) f_9c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0018db98_1 {
    u8 pad_0[440];
    GT_PTR32(void) f_1b8;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0018db98_x {
    GT_PTR32(R8uV0018db98_1) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0018ddec_0 R8uV0018ddec_0;
typedef struct R8uV0018ddec_1 R8uV0018ddec_1;
typedef struct R8uV0018ddec_2 R8uV0018ddec_2;
typedef struct R8uV0018ddec_3 R8uV0018ddec_3;
struct R8uV0018ddec_0 {
    GT_PTR32(R8uV0018ddec_1) f_0;
    u8 pad_4[128];
    GT_PTR32(void) f_84;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0018ddec_1 {
    u8 pad_0[412];
    GT_PTR32(void) f_19c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0018ddec_2 {
    GT_PTR32(R8uV0018ddec_3) f_0;
    u8 pad_4[80];
    GT_PTR32(void) f_54;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0018ddec_3 {
    u8 pad_0[408];
    GT_PTR32(void) f_198;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0018de44_0 R8uV0018de44_0;
typedef struct R8uV0018de44_1 R8uV0018de44_1;
typedef struct R8uV0018de44_2 R8uV0018de44_2;
typedef struct R8uV0018de44_3 R8uV0018de44_3;
struct R8uV0018de44_0 {
    GT_PTR32(R8uV0018de44_1) f_0;
    u8 pad_4[128];
    GT_PTR32(void) f_84;
    GT_PTR32(void) f_88;
    u8 pad_8c[16];
    GT_PTR32(void) f_9c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0018de44_1 {
    u8 pad_0[420];
    GT_PTR32(void) f_1a4;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0018de44_2 {
    GT_PTR32(R8uV0018de44_3) f_0;
    u8 pad_4[80];
    GT_PTR32(void) f_54;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0018de44_3 {
    u8 pad_0[412];
    GT_PTR32(void) f_19c;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0018dec4_0 R8uV0018dec4_0;
typedef struct R8uV0018dec4_1 R8uV0018dec4_1;
typedef struct R8uV0018dec4_2 R8uV0018dec4_2;
typedef struct R8uV0018dec4_3 R8uV0018dec4_3;
typedef struct R8uV0018dec4_4 R8uV0018dec4_4;
struct R8uV0018dec4_0 {
    u8 pad_0[428];
    GT_PTR32(void) f_1ac;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0018dec4_1 {
    GT_PTR32(R8uV0018dec4_2) f_0;
    u8 pad_4[92];
    s32 f_60;
    u8 pad_64[48];
    s32 f_94;
    u8 pad_98[4];
    GT_PTR32(void) f_9c;
    s32 f_a0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0018dec4_2 {
    u8 pad_0[420];
    GT_PTR32(void) f_1a4;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0018dec4_3 {
    GT_PTR32(R8uV0018dec4_4) f_0;
    u8 pad_4[92];
    s32 f_60;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0018dec4_4 {
    u8 pad_0[432];
    GT_PTR32(void) f_1b0;
    GT_PTR32(void) f_1b4;
    GT_PTR32(void) f_1b8;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0018e008_0 R8uV0018e008_0;
typedef struct R8uV0018e008_1 R8uV0018e008_1;
typedef struct R8uV0018e008_2 R8uV0018e008_2;
typedef struct R8uV0018e008_3 R8uV0018e008_3;
struct R8uV0018e008_0 {
    GT_PTR32(R8uV0018e008_1) f_0;
    u8 pad_4[128];
    GT_PTR32(void) f_84;
    GT_PTR32(void) f_88;
    u8 pad_8c[8];
    s32 f_94;
    u8 pad_98[4];
    GT_PTR32(void) f_9c;
    s32 f_a0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0018e008_1 {
    u8 pad_0[420];
    GT_PTR32(void) f_1a4;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0018e008_2 {
    GT_PTR32(R8uV0018e008_3) f_0;
    u8 pad_4[80];
    GT_PTR32(void) f_54;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0018e008_3 {
    u8 pad_0[416];
    GT_PTR32(void) f_1a0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0018e18c_0 R8uV0018e18c_0;
struct R8uV0018e18c_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0018e1a8_0 R8uV0018e1a8_0;
struct R8uV0018e1a8_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0018e320_0 R8uV0018e320_0;
struct R8uV0018e320_0 {
    u8 pad_0[244];
    s32 f_f4;
    u8 pad_f8[40];
    s32 f_120;
    s32 f_124;
    s32 f_128;
    u8 pad_12c[8];
    float f_134;
    float f_138;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0018e61c_0 R8uV0018e61c_0;
struct R8uV0018e61c_0 {
    u8 pad_0[288];
    s32 f_120;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0018e9ec_0 R8uV0018e9ec_0;
typedef struct R8uV0018e9ec_x R8uV0018e9ec_x;
struct R8uV0018e9ec_0 {
    u8 pad_0[364];
    GT_PTR32(void) f_16c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0018e9ec_x {
    GT_PTR32(R8uV0018e9ec_0) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0018eaa4_0 R8uV0018eaa4_0;
struct R8uV0018eaa4_0 {
    u8 pad_0[244];
    s32 f_f4;
    u8 pad_f8[40];
    s32 f_120;
    s32 f_124;
    s32 f_128;
    u8 pad_12c[8];
    float f_134;
    float f_138;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0018efc0_0 R8uV0018efc0_0;
struct R8uV0018efc0_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[228];
    u32 f_120;
    u32 f_124;
    u32 f_128;
    u32 f_12c;
    u32 f_130;
    u32 f_134;
    u32 f_138;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0018f2b4_0 R8uV0018f2b4_0;
struct R8uV0018f2b4_0 {
    u8 pad_0[292];
    u8 f_124;
    u8 pad_125[3];
    u32 f_128;
    u8 pad_12c[8];
    u32 f_134;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0018f4ec_0 R8uV0018f4ec_0;
struct R8uV0018f4ec_0 {
    u8 pad_0[244];
    s32 f_f4;
    u8 pad_f8[64];
    s32 f_138;
    s32 f_13c;
    s32 f_140;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0018f6c4_0 R8uV0018f6c4_0;
typedef struct R8uV0018f6c4_1 R8uV0018f6c4_1;
struct R8uV0018f6c4_0 {
    u8 pad_0[20];
    float f_14;
    float f_18;
    u8 f_1c;
    u8 f_1d;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0018f6c4_1 {
    u8 pad_0[244];
    GT_PTR32(R8uV0018f6c4_0) f_f4;
    u8 pad_f8[60];
    GT_PTR32(void) f_134;
    GT_PTR32(void) f_138;
    GT_PTR32(void) f_13c;
    GT_PTR32(void) f_140;
    u8 pad_144[4];
    float f_148;
    float f_14c;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0018fb3c_0 R8uV0018fb3c_0;
typedef struct R8uV0018fb3c_x R8uV0018fb3c_x;
struct R8uV0018fb3c_0 {
    u8 pad_0[364];
    GT_PTR32(void) f_16c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0018fb3c_x {
    GT_PTR32(R8uV0018fb3c_0) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0018fdec_0 R8uV0018fdec_0;
struct R8uV0018fdec_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[248];
    u32 f_134;
    u32 f_138;
    u32 f_13c;
    u32 f_140;
    u32 f_144;
    u32 f_148;
    u32 f_14c;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0018fe5c_0 R8uV0018fe5c_0;
struct R8uV0018fe5c_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[248];
    u32 f_134;
    u32 f_138;
    u32 f_13c;
    u32 f_140;
    u32 f_144;
    u32 f_148;
    u32 f_14c;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0018ffcc_0 R8uV0018ffcc_0;
typedef struct R8uV0018ffcc_1 R8uV0018ffcc_1;
struct R8uV0018ffcc_0 {
    GT_PTR32(R8uV0018ffcc_1) f_0;
    u8 pad_4[52];
    s32 f_38;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0018ffcc_1 {
    u8 pad_0[264];
    GT_PTR32(void) f_108;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00190660_0 R8uV00190660_0;
struct R8uV00190660_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001906bc_0 R8uV001906bc_0;
struct R8uV001906bc_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00190e6c_0 R8uV00190e6c_0;
typedef struct R8uV00190e6c_1 R8uV00190e6c_1;
struct R8uV00190e6c_0 {
    GT_PTR32(R8uV00190e6c_1) f_0;
    u8 pad_4[52];
    s32 f_38;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00190e6c_1 {
    u8 pad_0[264];
    GT_PTR32(void) f_108;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00190fd4_0 R8uV00190fd4_0;
struct R8uV00190fd4_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[228];
    u32 f_120;
    u32 f_124;
    u32 f_128;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019101c_0 R8uV0019101c_0;
struct R8uV0019101c_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[228];
    u32 f_120;
    u32 f_124;
    u32 f_128;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00191064_0 R8uV00191064_0;
struct R8uV00191064_0 {
    u8 pad_0[288];
    s32 f_120;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00191138_0 R8uV00191138_0;
struct R8uV00191138_0 {
    u8 pad_0[288];
    u32 f_120;
    u32 f_124;
    u32 f_128;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001915d4_0 R8uV001915d4_0;
struct R8uV001915d4_0 {
    s32 f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00191730_0 R8uV00191730_0;
struct R8uV00191730_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019174c_0 R8uV0019174c_0;
struct R8uV0019174c_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00191794_0 R8uV00191794_0;
typedef struct R8uV00191794_1 R8uV00191794_1;
struct R8uV00191794_0 {
    GT_PTR32(R8uV00191794_1) f_0;
    u8 pad_4[52];
    s32 f_38;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00191794_1 {
    u8 pad_0[264];
    GT_PTR32(void) f_108;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00191db0_0 R8uV00191db0_0;
struct R8uV00191db0_0 {
    u8 pad_0[304];
    GT_PTR32(void) f_130;
    u8 pad_134[8];
    u32 f_13c;
    u32 f_140;
    float f_144;
    float f_148;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00191ee4_0 R8uV00191ee4_0;
struct R8uV00191ee4_0 {
    u8 pad_0[288];
    u32 f_120;
    u32 f_124;
    u32 f_128;
    u32 f_12c;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001926dc_0 R8uV001926dc_0;
typedef struct R8uV001926dc_1 R8uV001926dc_1;
struct R8uV001926dc_0 {
    u8 pad_0[300];
    u32 f_12c;
    GT_PTR32(void) f_130;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001926dc_1 {
    float f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00192cbc_0 R8uV00192cbc_0;
struct R8uV00192cbc_0 {
    u8 pad_0[32];
    float f_20;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00192df4_0 R8uV00192df4_0;
typedef struct R8uV00192df4_1 R8uV00192df4_1;
struct R8uV00192df4_0 {
    u8 pad_0[136];
    GT_PTR32(void) f_88;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00192df4_1 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00192f6c_0 R8uV00192f6c_0;
struct R8uV00192f6c_0 {
    u32 f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00193034_0 R8uV00193034_0;
typedef struct R8uV00193034_1 R8uV00193034_1;
typedef struct R8uV00193034_2 R8uV00193034_2;
typedef struct R8uV00193034_3 R8uV00193034_3;
typedef struct R8uV00193034_4 R8uV00193034_4;
typedef struct R8uV00193034_6 R8uV00193034_6;
typedef struct R8uV00193034_7 R8uV00193034_7;
struct R8uV00193034_0 {
    u8 pad_0[84];
    GT_PTR32(void) f_54;
    u8 pad_58[36];
    GT_PTR32(void) f_7c;
    u8 pad_80[4];
    GT_PTR32(void) f_84;
    u8 pad_88[232];
    float f_170;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00193034_1 {
    u8 pad_0[8];
    s32 f_8;
    u32 f_c;
    u32 f_10;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00193034_2 {
    u8 pad_0[300];
    u32 f_12c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00193034_3 {
    s32 f_0;
    s32 f_4;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00193034_4 {
    u32 f_0;
    u32 f_4;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00193034_6 {
    GT_PTR32(R8uV00193034_7) f_0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00193034_7 {
    u8 pad_0[124];
    GT_PTR32(void) f_7c;
    u8 pad_80[4];
    GT_PTR32(void) f_84;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001936ac_0 R8uV001936ac_0;
typedef struct R8uV001936ac_1 R8uV001936ac_1;
typedef struct R8uV001936ac_2 R8uV001936ac_2;
struct R8uV001936ac_0 {
    u8 pad_0[48];
    GT_PTR32(void) f_30;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001936ac_1 {
    u8 pad_0[4];
    GT_PTR32(R8uV001936ac_2) f_4;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001936ac_2 {
    GT_PTR32(R8uV001936ac_0) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00193794_0 R8uV00193794_0;
struct R8uV00193794_0 {
    u32 f_0;
    u8 pad_4[8];
    GT_PTR32(void) f_c;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019396c_0 R8uV0019396c_0;
typedef struct R8uV0019396c_1 R8uV0019396c_1;
struct R8uV0019396c_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[280];
    u32 f_154;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019396c_1 {
    s32 f_0;
    s32 f_4;
    s32 f_8;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00193a4c_0 R8uV00193a4c_0;
typedef struct R8uV00193a4c_1 R8uV00193a4c_1;
struct R8uV00193a4c_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[280];
    u32 f_154;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00193a4c_1 {
    s32 f_0;
    s32 f_4;
    s32 f_8;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00193b2c_0 R8uV00193b2c_0;
typedef struct R8uV00193b2c_1 R8uV00193b2c_1;
struct R8uV00193b2c_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[280];
    u32 f_154;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00193b2c_1 {
    GT_PTR32(void) f_0;
    s32 f_4;
    s32 f_8;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00193c1c_0 R8uV00193c1c_0;
typedef struct R8uV00193c1c_1 R8uV00193c1c_1;
struct R8uV00193c1c_0 {
    u8 pad_0[340];
    GT_PTR32(R8uV00193c1c_1) f_154;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00193c1c_1 {
    u8 pad_0[4];
    s32 f_4;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00193d38_0 R8uV00193d38_0;
typedef struct R8uV00193d38_1 R8uV00193d38_1;
typedef struct R8uV00193d38_2 R8uV00193d38_2;
typedef struct R8uV00193d38_3 R8uV00193d38_3;
struct R8uV00193d38_0 {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    u8 pad_10[296];
    u32 f_138;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00193d38_1 {
    u8 pad_0[288];
    GT_PTR32(void) f_120;
    float f_124;
    float f_128;
    s32 f_12c;
    u32 f_130;
    float f_134;
    float f_138;
    u8 pad_13c[24];
    u32 f_154;
    u8 pad_158[32];
    u32 f_178;
    u8 pad_17c[4];
    s32 f_180;
    GT_PTR32(R8uV00193d38_2) f_184;
    float f_188;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00193d38_2 {
    u8 pad_0[96];
    u32 f_60;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00193d38_3 {
    u8 pad_0[20];
    u32 f_14;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00194560_0 R8uV00194560_0;
typedef struct R8uV00194560_1 R8uV00194560_1;
struct R8uV00194560_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[228];
    u32 f_120;
    u32 f_124;
    u32 f_128;
    u32 f_12c;
    u32 f_130;
    u32 f_134;
    u32 f_138;
    u32 f_13c;
    u32 f_140;
    u32 f_144;
    u32 f_148;
    u32 f_14c;
    u32 f_150;
    u32 f_154;
    u8 pad_158[24];
    u32 f_170;
    u32 f_174;
    u32 f_178;
    u32 f_17c;
    u8 pad_180[8];
    u32 f_188;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00194560_1 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019465c_0 R8uV0019465c_0;
typedef struct R8uV0019465c_1 R8uV0019465c_1;
struct R8uV0019465c_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[228];
    u32 f_120;
    u32 f_124;
    u32 f_128;
    u32 f_12c;
    u32 f_130;
    u32 f_134;
    u32 f_138;
    u32 f_13c;
    u32 f_140;
    u32 f_144;
    u32 f_148;
    u32 f_14c;
    u32 f_150;
    u32 f_154;
    u8 pad_158[24];
    u32 f_170;
    u32 f_174;
    u32 f_178;
    u32 f_17c;
    u8 pad_180[8];
    u32 f_188;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019465c_1 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00194838_0 R8uV00194838_0;
typedef struct R8uV00194838_1 R8uV00194838_1;
typedef struct R8uV00194838_2 R8uV00194838_2;
typedef struct R8uV00194838_3 R8uV00194838_3;
typedef struct R8uV00194838_4 R8uV00194838_4;
struct R8uV00194838_0 {
    u8 pad_0[8];
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u8 pad_14[64];
    GT_PTR32(R8uV00194838_0) f_54;
    u8 pad_58[32];
    GT_PTR32(void) f_78;
    u8 pad_7c[100];
    u32 f_e0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00194838_1 {
    u8 pad_0[144];
    GT_PTR32(R8uV00194838_0) f_90;
    u8 pad_94[152];
    u32 f_12c;
    GT_PTR32(R8uV00194838_0) f_130;
    u8 pad_134[32];
    u32 f_154;
    u8 pad_158[32];
    u32 f_178;
    u32 f_17c;
    u8 pad_180[4];
    GT_PTR32(R8uV00194838_2) f_184;
    s32 f_188;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00194838_2 {
    GT_PTR32(R8uV00194838_3) f_0;
    u8 pad_4[152];
    s32 f_9c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00194838_3 {
    u8 pad_0[408];
    GT_PTR32(void) f_198;
    u8 pad_19c[28];
    GT_PTR32(void) f_1b8;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00194838_4 {
    u32 f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00194b70_0 R8uV00194b70_0;
typedef struct R8uV00194b70_1 R8uV00194b70_1;
struct R8uV00194b70_0 {
    u8 pad_0[8];
    u32 f_8;
    u32 f_c;
    u32 f_10;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00194b70_1 {
    u8 pad_0[300];
    u32 f_12c;
    u32 f_130;
    u8 pad_134[32];
    u32 f_154;
    u8 pad_158[24];
    u32 f_170;
    u8 pad_174[4];
    u32 f_178;
    u32 f_17c;
    u8 pad_180[4];
    u32 f_184;
    u32 f_188;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00194cf4_0 R8uV00194cf4_0;
typedef struct R8uV00194cf4_1 R8uV00194cf4_1;
struct R8uV00194cf4_0 {
    GT_PTR32(R8uV00194cf4_1) f_0;
    u8 pad_4[52];
    u32 f_38;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00194cf4_1 {
    u8 pad_0[264];
    GT_PTR32(void) f_108;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00195214_1 R8uV00195214_1;
typedef struct R8uV00195214_2 R8uV00195214_2;
typedef struct R8uV00195214_x R8uV00195214_x;
struct R8uV00195214_1 {
    u8 pad_0[300];
    u32 f_12c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00195214_2 {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00195214_x {
    GT_PTR32(R8uV00195214_2) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001954e0_1 R8uV001954e0_1;
typedef struct R8uV001954e0_x R8uV001954e0_x;
struct R8uV001954e0_1 {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001954e0_x {
    GT_PTR32(R8uV001954e0_1) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00195744_0 R8uV00195744_0;
struct R8uV00195744_0 {
    u8 pad_0[288];
    u32 f_120;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00195f08_0 R8uV00195f08_0;
typedef struct R8uV00195f08_x R8uV00195f08_x;
struct R8uV00195f08_0 {
    u8 pad_0[364];
    GT_PTR32(void) f_16c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00195f08_x {
    GT_PTR32(R8uV00195f08_0) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00196048_0 R8uV00196048_0;
typedef struct R8uV00196048_1 R8uV00196048_1;
typedef struct R8uV00196048_2 R8uV00196048_2;
typedef struct R8uV00196048_3 R8uV00196048_3;
struct R8uV00196048_0 {
    u8 pad_0[20];
    float f_14;
    float f_18;
    u8 f_1c;
    u8 f_1d;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00196048_1 {
    u8 pad_0[288];
    GT_PTR32(R8uV00196048_0) f_120;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00196048_2 {
    u8 pad_0[224];
    u32 f_e0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00196048_3 {
    u8 pad_0[288];
    s32 f_120;
    GT_PTR32(R8uV00196048_1) f_124;
    GT_PTR32(R8uV00196048_2) f_128;
    GT_PTR32(R8uV00196048_1) f_12c;
    GT_PTR32(void) f_130;
    GT_PTR32(R8uV00196048_1) f_134;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001962a0_0 R8uV001962a0_0;
struct R8uV001962a0_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[228];
    u32 f_120;
    u32 f_124;
    u32 f_128;
    u32 f_12c;
    u32 f_130;
    u32 f_134;
    u32 f_138;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00196300_0 R8uV00196300_0;
struct R8uV00196300_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[228];
    u32 f_120;
    u32 f_124;
    u32 f_128;
    u32 f_12c;
    u32 f_130;
    u32 f_134;
    u32 f_138;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00196540_0 R8uV00196540_0;
typedef struct R8uV00196540_1 R8uV00196540_1;
struct R8uV00196540_0 {
    GT_PTR32(R8uV00196540_1) f_0;
    u8 pad_4[52];
    s32 f_38;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00196540_1 {
    u8 pad_0[264];
    GT_PTR32(void) f_108;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00196660_0 R8uV00196660_0;
struct R8uV00196660_0 {
    u32 f_0;
    u8 pad_4[8];
    GT_PTR32(void) f_c;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00196930_0 R8uV00196930_0;
struct R8uV00196930_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[228];
    u16 f_120;
    u16 f_122;
    u16 f_124;
    u16 f_126;
    u16 f_128;
    u16 f_12a;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00196984_0 R8uV00196984_0;
struct R8uV00196984_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[228];
    u16 f_120;
    u16 f_122;
    u16 f_124;
    u16 f_126;
    u16 f_128;
    u16 f_12a;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00196a68_0 R8uV00196a68_0;
struct R8uV00196a68_0 {
    u8 pad_0[288];
    u16 f_120;
    u16 f_122;
    u16 f_124;
    u16 f_126;
    u16 f_128;
    u16 f_12a;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00196fe8_0 R8uV00196fe8_0;
struct R8uV00196fe8_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00197004_0 R8uV00197004_0;
struct R8uV00197004_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00197224_0 R8uV00197224_0;
typedef struct R8uV00197224_1 R8uV00197224_1;
struct R8uV00197224_0 {
    GT_PTR32(R8uV00197224_1) f_0;
    u8 pad_4[52];
    s32 f_38;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00197224_1 {
    u8 pad_0[264];
    GT_PTR32(void) f_108;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019749c_0 R8uV0019749c_0;
typedef struct R8uV0019749c_x R8uV0019749c_x;
struct R8uV0019749c_0 {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019749c_x {
    GT_PTR32(R8uV0019749c_0) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00197b20_0 R8uV00197b20_0;
struct R8uV00197b20_0 {
    u8 pad_0[44];
    u32 f_2c;
    u32 f_30;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00197bcc_0 R8uV00197bcc_0;
struct R8uV00197bcc_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[36];
    u32 f_28;
    u32 f_2c;
    u32 f_30;
    u32 f_34;
    u8 pad_38[8];
    u32 f_40;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00197c2c_0 R8uV00197c2c_0;
struct R8uV00197c2c_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[36];
    u32 f_28;
    u32 f_2c;
    u32 f_30;
    u32 f_34;
    u8 pad_38[8];
    u32 f_40;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00197d6c_0 R8uV00197d6c_0;
struct R8uV00197d6c_0 {
    u8 pad_0[40];
    u32 f_28;
    u8 pad_2c[4];
    GT_PTR32(void) f_30;
    GT_PTR32(void) f_34;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00197ec0_0 R8uV00197ec0_0;
typedef struct R8uV00197ec0_1 R8uV00197ec0_1;
typedef struct R8uV00197ec0_2 R8uV00197ec0_2;
typedef struct R8uV00197ec0_3 R8uV00197ec0_3;
struct R8uV00197ec0_0 {
    u8 pad_0[204];
    GT_PTR32(void) f_cc;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00197ec0_1 {
    GT_PTR32(R8uV00197ec0_0) f_0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00197ec0_2 {
    u8 pad_0[40];
    u32 f_28;
    GT_PTR32(R8uV00197ec0_0) f_2c;
    GT_PTR32(void) f_30;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00197ec0_3 {
    u32 f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001980c4_0 R8uV001980c4_0;
typedef struct R8uV001980c4_1 R8uV001980c4_1;
struct R8uV001980c4_0 {
    GT_PTR32(R8uV001980c4_1) f_0;
    u8 pad_4[52];
    s32 f_38;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001980c4_1 {
    u8 pad_0[264];
    GT_PTR32(void) f_108;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001982cc_0 R8uV001982cc_0;
typedef struct R8uV001982cc_x R8uV001982cc_x;
struct R8uV001982cc_0 {
    u8 pad_0[276];
    GT_PTR32(void) f_114;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001982cc_x {
    GT_PTR32(R8uV001982cc_0) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00198558_0 R8uV00198558_0;
typedef struct R8uV00198558_1 R8uV00198558_1;
struct R8uV00198558_0 {
    GT_PTR32(R8uV00198558_1) f_0;
    u8 pad_4[52];
    s32 f_38;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00198558_1 {
    u8 pad_0[264];
    GT_PTR32(void) f_108;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001986e0_0 R8uV001986e0_0;
struct R8uV001986e0_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[28];
    u32 f_20;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00198884_0 R8uV00198884_0;
struct R8uV00198884_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[28];
    u32 f_20;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00198900_0 R8uV00198900_0;
struct R8uV00198900_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[28];
    u32 f_20;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00198b44_0 R8uV00198b44_0;
typedef struct R8uV00198b44_1 R8uV00198b44_1;
typedef struct R8uV00198b44_2 R8uV00198b44_2;
typedef struct R8uV00198b44_3 R8uV00198b44_3;
typedef struct R8uV00198b44_4 R8uV00198b44_4;
struct R8uV00198b44_0 {
    u8 pad_0[20];
    GT_PTR32(void) f_14;
    GT_PTR32(void) f_18;
    u8 pad_1c[176];
    GT_PTR32(void) f_cc;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00198b44_1 {
    u32 f_0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00198b44_2 {
    GT_PTR32(R8uV00198b44_3) f_0;
    u8 pad_4[24];
    s32 f_1c;
    u8 pad_20[4];
    GT_PTR32(void) f_24;
    GT_PTR32(R8uV00198b44_0) f_28;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00198b44_3 {
    u8 pad_0[268];
    GT_PTR32(void) f_10c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00198b44_4 {
    GT_PTR32(R8uV00198b44_0) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00198e20_0 R8uV00198e20_0;
typedef struct R8uV00198e20_1 R8uV00198e20_1;
typedef struct R8uV00198e20_2 R8uV00198e20_2;
typedef struct R8uV00198e20_3 R8uV00198e20_3;
struct R8uV00198e20_0 {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00198e20_1 {
    u8 pad_0[28];
    u32 f_1c;
    GT_PTR32(void) f_20;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00198e20_2 {
    u8 pad_0[8];
    GT_PTR32(R8uV00198e20_3) f_8;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00198e20_3 {
    GT_PTR32(R8uV00198e20_0) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00199610_0 R8uV00199610_0;
struct R8uV00199610_0 {
    u8 pad_0[288];
    u32 f_120;
    u32 f_124;
    u32 f_128;
    u8 pad_12c[8];
    u32 f_134;
    u32 f_138;
    u32 f_13c;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001998c4_0 R8uV001998c4_0;
struct R8uV001998c4_0 {
    u8 pad_0[316];
    u32 f_13c;
    u8 pad_140[20];
    u32 f_154;
    u32 f_158;
    u32 f_15c;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00199908_0 R8uV00199908_0;
struct R8uV00199908_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[164];
    u32 f_e0;
    u8 pad_e4[44];
    u32 f_110;
    u8 pad_114[12];
    u32 f_120;
    u32 f_124;
    u32 f_128;
    u32 f_12c;
    u32 f_130;
    u32 f_134;
    u32 f_138;
    u32 f_13c;
    u32 f_140;
    u32 f_144;
    u32 f_148;
    u32 f_14c;
    u32 f_150;
    u32 f_154;
    u32 f_158;
    u32 f_15c;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00199a34_0 R8uV00199a34_0;
struct R8uV00199a34_0 {
    u8 pad_0[288];
    u32 f_120;
    u8 pad_124[24];
    u32 f_13c;
    u8 pad_140[20];
    GT_PTR32(void) f_154;
    GT_PTR32(void) f_158;
    GT_PTR32(void) f_15c;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00199ba8_0 R8uV00199ba8_0;
struct R8uV00199ba8_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[164];
    u32 f_e0;
    u8 pad_e4[44];
    u32 f_110;
    u8 pad_114[12];
    u32 f_120;
    u32 f_124;
    u32 f_128;
    u32 f_12c;
    u32 f_130;
    u32 f_134;
    u32 f_138;
    u32 f_13c;
    u32 f_140;
    u32 f_144;
    u32 f_148;
    u32 f_14c;
    u32 f_150;
    u32 f_154;
    u32 f_158;
    u32 f_15c;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00199da0_0 R8uV00199da0_0;
typedef struct R8uV00199da0_1 R8uV00199da0_1;
struct R8uV00199da0_0 {
    GT_PTR32(R8uV00199da0_1) f_0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00199da0_1 {
    u8 pad_0[84];
    GT_PTR32(void) f_54;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV00199e64_0 R8uV00199e64_0;
typedef struct R8uV00199e64_1 R8uV00199e64_1;
struct R8uV00199e64_0 {
    GT_PTR32(R8uV00199e64_1) f_0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV00199e64_1 {
    u8 pad_0[84];
    GT_PTR32(void) f_54;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019a370_0 R8uV0019a370_0;
typedef struct R8uV0019a370_1 R8uV0019a370_1;
struct R8uV0019a370_0 {
    GT_PTR32(R8uV0019a370_1) f_0;
    u8 pad_4[52];
    u32 f_38;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019a370_1 {
    u8 pad_0[264];
    GT_PTR32(void) f_108;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019a6a8_0 R8uV0019a6a8_0;
typedef struct R8uV0019a6a8_1 R8uV0019a6a8_1;
struct R8uV0019a6a8_0 {
    u8 pad_0[60];
    GT_PTR32(void) f_3c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019a6a8_1 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019a7a8_0 R8uV0019a7a8_0;
typedef struct R8uV0019a7a8_1 R8uV0019a7a8_1;
struct R8uV0019a7a8_0 {
    u8 pad_0[84];
    GT_PTR32(void) f_54;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019a7a8_1 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019a8a8_0 R8uV0019a8a8_0;
typedef struct R8uV0019a8a8_1 R8uV0019a8a8_1;
struct R8uV0019a8a8_0 {
    u8 pad_0[84];
    GT_PTR32(void) f_54;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019a8a8_1 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019a9a8_0 R8uV0019a9a8_0;
typedef struct R8uV0019a9a8_1 R8uV0019a9a8_1;
struct R8uV0019a9a8_0 {
    u8 pad_0[84];
    GT_PTR32(void) f_54;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019a9a8_1 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019ab14_0 R8uV0019ab14_0;
typedef struct R8uV0019ab14_1 R8uV0019ab14_1;
struct R8uV0019ab14_0 {
    u8 pad_0[84];
    GT_PTR32(void) f_54;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019ab14_1 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019ae14_0 R8uV0019ae14_0;
typedef struct R8uV0019ae14_1 R8uV0019ae14_1;
typedef struct R8uV0019ae14_3 R8uV0019ae14_3;
struct R8uV0019ae14_0 {
    u8 pad_0[84];
    GT_PTR32(void) f_54;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019ae14_1 {
    u8 pad_0[300];
    u32 f_12c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019ae14_3 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019af08_0 R8uV0019af08_0;
typedef struct R8uV0019af08_1 R8uV0019af08_1;
typedef struct R8uV0019af08_3 R8uV0019af08_3;
struct R8uV0019af08_0 {
    u8 pad_0[84];
    GT_PTR32(void) f_54;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019af08_1 {
    u8 pad_0[304];
    u32 f_130;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019af08_3 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019affc_0 R8uV0019affc_0;
typedef struct R8uV0019affc_1 R8uV0019affc_1;
typedef struct R8uV0019affc_4 R8uV0019affc_4;
struct R8uV0019affc_0 {
    u8 pad_0[24];
    GT_PTR32(R8uV0019affc_1) f_18;
    GT_PTR32(void) f_1c;
    u8 pad_20[52];
    GT_PTR32(void) f_54;
    u8 pad_58[44];
    GT_PTR32(void) f_84;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019affc_1 {
    u8 pad_0[84];
    GT_PTR32(void) f_54;
    u8 pad_58[44];
    GT_PTR32(void) f_84;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019affc_4 {
    GT_PTR32(R8uV0019affc_0) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019b2d4_0 R8uV0019b2d4_0;
typedef struct R8uV0019b2d4_1 R8uV0019b2d4_1;
struct R8uV0019b2d4_0 {
    u8 pad_0[84];
    GT_PTR32(void) f_54;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019b2d4_1 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019b3d4_0 R8uV0019b3d4_0;
typedef struct R8uV0019b3d4_1 R8uV0019b3d4_1;
struct R8uV0019b3d4_0 {
    u8 pad_0[84];
    GT_PTR32(void) f_54;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019b3d4_1 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019b4c8_0 R8uV0019b4c8_0;
typedef struct R8uV0019b4c8_1 R8uV0019b4c8_1;
struct R8uV0019b4c8_0 {
    u8 pad_0[60];
    GT_PTR32(void) f_3c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019b4c8_1 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019b764_0 R8uV0019b764_0;
typedef struct R8uV0019b764_1 R8uV0019b764_1;
struct R8uV0019b764_0 {
    u8 pad_0[20];
    GT_PTR32(void) f_14;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019b764_1 {
    u8 pad_0[360];
    s32 f_168;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019b82c_0 R8uV0019b82c_0;
typedef struct R8uV0019b82c_1 R8uV0019b82c_1;
struct R8uV0019b82c_0 {
    u8 pad_0[20];
    GT_PTR32(void) f_14;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019b82c_1 {
    u8 pad_0[364];
    s32 f_16c;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019b8f4_0 R8uV0019b8f4_0;
struct R8uV0019b8f4_0 {
    u8 pad_0[288];
    u32 f_120;
    u8 pad_124[8];
    float f_12c;
    float f_130;
    u8 pad_134[8];
    u32 f_13c;
    u8 pad_140[8];
    float f_148;
    u8 pad_14c[12];
    s32 f_158;
    u32 f_15c;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019bab0_0 R8uV0019bab0_0;
typedef struct R8uV0019bab0_1 R8uV0019bab0_1;
typedef struct R8uV0019bab0_2 R8uV0019bab0_2;
struct R8uV0019bab0_0 {
    u8 pad_0[204];
    GT_PTR32(void) f_cc;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019bab0_1 {
    u8 pad_0[288];
    u32 f_120;
    u8 pad_124[24];
    u32 f_13c;
    u8 pad_140[16];
    u32 f_150;
    u32 f_154;
    u32 f_158;
    u8 pad_15c[4];
    GT_PTR32(R8uV0019bab0_2) f_160;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019bab0_2 {
    GT_PTR32(R8uV0019bab0_0) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019bd68_0 R8uV0019bd68_0;
typedef struct R8uV0019bd68_1 R8uV0019bd68_1;
typedef struct R8uV0019bd68_2 R8uV0019bd68_2;
struct R8uV0019bd68_0 {
    u8 pad_0[204];
    GT_PTR32(void) f_cc;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019bd68_1 {
    u8 pad_0[288];
    u32 f_120;
    u8 pad_124[24];
    u32 f_13c;
    u8 pad_140[16];
    u32 f_150;
    u8 pad_154[16];
    GT_PTR32(R8uV0019bd68_2) f_164;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019bd68_2 {
    GT_PTR32(R8uV0019bd68_0) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019c4a0_1 R8uV0019c4a0_1;
typedef struct R8uV0019c4a0_x R8uV0019c4a0_x;
struct R8uV0019c4a0_1 {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019c4a0_x {
    GT_PTR32(R8uV0019c4a0_1) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019c558_1 R8uV0019c558_1;
typedef struct R8uV0019c558_x R8uV0019c558_x;
struct R8uV0019c558_1 {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019c558_x {
    GT_PTR32(R8uV0019c558_1) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019c610_1 R8uV0019c610_1;
typedef struct R8uV0019c610_x R8uV0019c610_x;
struct R8uV0019c610_1 {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019c610_x {
    GT_PTR32(R8uV0019c610_1) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019c980_0 R8uV0019c980_0;
typedef struct R8uV0019c980_1 R8uV0019c980_1;
typedef struct R8uV0019c980_x R8uV0019c980_x;
struct R8uV0019c980_0 {
    u8 pad_0[36];
    GT_PTR32(void) f_24;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019c980_1 {
    u8 pad_0[180];
    u32 f_b4;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019c980_x {
    GT_PTR32(R8uV0019c980_0) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019ca40_0 R8uV0019ca40_0;
typedef struct R8uV0019ca40_1 R8uV0019ca40_1;
struct R8uV0019ca40_0 {
    GT_PTR32(R8uV0019ca40_1) f_0;
    u8 pad_4[164];
    GT_PTR32(void) f_a8;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019ca40_1 {
    u8 pad_0[456];
    GT_PTR32(void) f_1c8;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019cab4_0 R8uV0019cab4_0;
typedef struct R8uV0019cab4_1 R8uV0019cab4_1;
struct R8uV0019cab4_0 {
    GT_PTR32(R8uV0019cab4_1) f_0;
    u8 pad_4[164];
    GT_PTR32(void) f_a8;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019cab4_1 {
    u8 pad_0[456];
    GT_PTR32(void) f_1c8;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019cb28_0 R8uV0019cb28_0;
typedef struct R8uV0019cb28_1 R8uV0019cb28_1;
struct R8uV0019cb28_0 {
    GT_PTR32(R8uV0019cb28_1) f_0;
    u8 pad_4[136];
    s32 f_8c;
    u8 pad_90[20];
    s32 f_a4;
    GT_PTR32(void) f_a8;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019cb28_1 {
    u8 pad_0[456];
    GT_PTR32(void) f_1c8;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019cdb4_0 R8uV0019cdb4_0;
typedef struct R8uV0019cdb4_1 R8uV0019cdb4_1;
struct R8uV0019cdb4_0 {
    GT_PTR32(R8uV0019cdb4_1) f_0;
    u8 pad_4[136];
    s32 f_8c;
    u8 pad_90[20];
    s32 f_a4;
    GT_PTR32(void) f_a8;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019cdb4_1 {
    u8 pad_0[456];
    GT_PTR32(void) f_1c8;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019ce24_0 R8uV0019ce24_0;
typedef struct R8uV0019ce24_1 R8uV0019ce24_1;
typedef struct R8uV0019ce24_4 R8uV0019ce24_4;
typedef struct R8uV0019ce24_5 R8uV0019ce24_5;
typedef struct R8uV0019ce24_x R8uV0019ce24_x;
struct R8uV0019ce24_0 {
    u8 pad_0[124];
    s32 f_7c;
    u8 pad_80[52];
    GT_PTR32(R8uV0019ce24_4) f_b4;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019ce24_1 {
    u8 pad_0[60];
    GT_PTR32(void) f_3c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019ce24_4 {
    GT_PTR32(R8uV0019ce24_5) f_0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019ce24_5 {
    u8 pad_0[56];
    GT_PTR32(void) f_38;
    GT_PTR32(void) f_3c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019ce24_x {
    u8 pad_0[180];
    GT_PTR32(R8uV0019ce24_1) f_b4;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019d180_0 R8uV0019d180_0;
struct R8uV0019d180_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[108];
    GT_PTR32(void) f_a8;
    u32 f_ac;
    u32 f_b0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019d6cc_1 R8uV0019d6cc_1;
typedef struct R8uV0019d6cc_2 R8uV0019d6cc_2;
typedef struct R8uV0019d6cc_3 R8uV0019d6cc_3;
struct R8uV0019d6cc_1 {
    u8 pad_0[12];
    GT_PTR32(R8uV0019d6cc_2) f_c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019d6cc_2 {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019d6cc_3 {
    u32 f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019d990_0 R8uV0019d990_0;
typedef struct R8uV0019d990_2 R8uV0019d990_2;
struct R8uV0019d990_0 {
    u8 pad_0[8];
    s32 f_8;
    u8 pad_c[20];
    u32 f_20;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019d990_2 {
    u8 pad_0[168];
    GT_PTR32(R8uV0019d990_0) f_a8;
    GT_PTR32(void) f_ac;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019da48_0 R8uV0019da48_0;
typedef struct R8uV0019da48_2 R8uV0019da48_2;
struct R8uV0019da48_0 {
    u8 pad_0[8];
    s32 f_8;
    u8 pad_c[24];
    u32 f_24;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019da48_2 {
    u8 pad_0[168];
    GT_PTR32(R8uV0019da48_0) f_a8;
    GT_PTR32(void) f_ac;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019dafc_0 R8uV0019dafc_0;
typedef struct R8uV0019dafc_1 R8uV0019dafc_1;
struct R8uV0019dafc_0 {
    GT_PTR32(R8uV0019dafc_1) f_0;
    u8 pad_4[52];
    s32 f_38;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019dafc_1 {
    u8 pad_0[264];
    GT_PTR32(void) f_108;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019dda4_0 R8uV0019dda4_0;
struct R8uV0019dda4_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[108];
    u32 f_a8;
    u32 f_ac;
    u32 f_b0;
    u32 f_b4;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019df58_0 R8uV0019df58_0;
typedef struct R8uV0019df58_1 R8uV0019df58_1;
typedef struct R8uV0019df58_2 R8uV0019df58_2;
struct R8uV0019df58_0 {
    GT_PTR32(R8uV0019df58_1) f_0;
    u8 pad_4[164];
    s32 f_a8;
    GT_PTR32(void) f_ac;
    GT_PTR32(void) f_b0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019df58_1 {
    u8 pad_0[456];
    GT_PTR32(void) f_1c8;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019df58_2 {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
    u32 f_1c;
    u32 f_20;
    u32 f_24;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019e074_0 R8uV0019e074_0;
typedef struct R8uV0019e074_1 R8uV0019e074_1;
typedef struct R8uV0019e074_2 R8uV0019e074_2;
struct R8uV0019e074_0 {
    GT_PTR32(R8uV0019e074_1) f_0;
    u8 pad_4[164];
    s32 f_a8;
    GT_PTR32(void) f_ac;
    GT_PTR32(void) f_b0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019e074_1 {
    u8 pad_0[456];
    GT_PTR32(void) f_1c8;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019e074_2 {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    u32 f_c;
    u32 f_10;
    u32 f_14;
    u32 f_18;
    u32 f_1c;
    u32 f_20;
    u32 f_24;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019e234_1 R8uV0019e234_1;
typedef struct R8uV0019e234_x R8uV0019e234_x;
struct R8uV0019e234_1 {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019e234_x {
    GT_PTR32(R8uV0019e234_1) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019e2ec_1 R8uV0019e2ec_1;
typedef struct R8uV0019e2ec_x R8uV0019e2ec_x;
struct R8uV0019e2ec_1 {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019e2ec_x {
    GT_PTR32(R8uV0019e2ec_1) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019e528_0 R8uV0019e528_0;
struct R8uV0019e528_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019e564_0 R8uV0019e564_0;
struct R8uV0019e564_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019e5a0_0 R8uV0019e5a0_0;
struct R8uV0019e5a0_0 {
    u8 pad_0[244];
    s32 f_f4;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019e6ac_0 R8uV0019e6ac_0;
struct R8uV0019e6ac_0 {
    u8 pad_0[244];
    s32 f_f4;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019ea00_0 R8uV0019ea00_0;
struct R8uV0019ea00_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019ea1c_0 R8uV0019ea1c_0;
struct R8uV0019ea1c_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019efcc_0 R8uV0019efcc_0;
struct R8uV0019efcc_0 {
    u8 pad_0[8];
    u32 f_8;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019f01c_0 R8uV0019f01c_0;
typedef struct R8uV0019f01c_1 R8uV0019f01c_1;
typedef struct R8uV0019f01c_3 R8uV0019f01c_3;
struct R8uV0019f01c_0 {
    u8 pad_0[4];
    s32 f_4;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019f01c_1 {
    u8 pad_0[324];
    GT_PTR32(R8uV0019f01c_0) f_144;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019f01c_3 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019f24c_0 R8uV0019f24c_0;
typedef struct R8uV0019f24c_1 R8uV0019f24c_1;
struct R8uV0019f24c_0 {
    GT_PTR32(R8uV0019f24c_1) f_0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019f24c_1 {
    u8 pad_0[60];
    GT_PTR32(void) f_3c;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019f61c_0 R8uV0019f61c_0;
typedef struct R8uV0019f61c_1 R8uV0019f61c_1;
typedef struct R8uV0019f61c_x R8uV0019f61c_x;
struct R8uV0019f61c_0 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019f61c_1 {
    u8 pad_0[84];
    GT_PTR32(void) f_54;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019f61c_x {
    GT_PTR32(R8uV0019f61c_1) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019f744_0 R8uV0019f744_0;
typedef struct R8uV0019f744_2 R8uV0019f744_2;
struct R8uV0019f744_0 {
    u8 pad_0[264];
    GT_PTR32(void) f_108;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019f744_2 {
    u8 pad_0[36];
    s32 f_24;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV0019f930_0 R8uV0019f930_0;
typedef struct R8uV0019f930_1 R8uV0019f930_1;
typedef struct R8uV0019f930_2 R8uV0019f930_2;
struct R8uV0019f930_0 {
    GT_PTR32(R8uV0019f930_1) f_0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019f930_1 {
    u8 pad_0[264];
    GT_PTR32(void) f_108;
    u8 pad_10c[28];
    u32 f_128;
    u8 pad_12c[12];
    u32 f_138;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV0019f930_2 {
    u8 pad_0[40];
    u32 f_28;
    u32 f_2c;
    u8 pad_30[4];
    u32 f_34;
    u32 f_38;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a0070_0 R8uV001a0070_0;
typedef struct R8uV001a0070_1 R8uV001a0070_1;
struct R8uV001a0070_0 {
    GT_PTR32(R8uV001a0070_1) f_0;
    u8 pad_4[312];
    GT_PTR32(void) f_13c;
    GT_PTR32(void) f_140;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a0070_1 {
    u8 pad_0[308];
    GT_PTR32(void) f_134;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a01a8_0 R8uV001a01a8_0;
typedef struct R8uV001a01a8_1 R8uV001a01a8_1;
struct R8uV001a01a8_0 {
    u8 pad_0[20];
    GT_PTR32(R8uV001a01a8_1) f_14;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a01a8_1 {
    u8 pad_0[4];
    s32 f_4;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a0284_0 R8uV001a0284_0;
struct R8uV001a0284_0 {
    u8 pad_0[20];
    u32 f_14;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a02e8_0 R8uV001a02e8_0;
struct R8uV001a02e8_0 {
    u8 pad_0[288];
    u32 f_120;
    u32 f_124;
    u8 pad_128[12];
    u32 f_134;
    u32 f_138;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a03e8_0 R8uV001a03e8_0;
typedef struct R8uV001a03e8_1 R8uV001a03e8_1;
struct R8uV001a03e8_0 {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a03e8_1 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a04f0_0 R8uV001a04f0_0;
typedef struct R8uV001a04f0_2 R8uV001a04f0_2;
struct R8uV001a04f0_0 {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a04f0_2 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a0648_0 R8uV001a0648_0;
typedef struct R8uV001a0648_1 R8uV001a0648_1;
struct R8uV001a0648_0 {
    GT_PTR32(R8uV001a0648_1) f_0;
    u8 pad_4[52];
    u32 f_38;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a0648_1 {
    u8 pad_0[264];
    GT_PTR32(void) f_108;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a0ae4_0 R8uV001a0ae4_0;
struct R8uV001a0ae4_0 {
    u32 f_0;
    u8 pad_4[8];
    GT_PTR32(void) f_c;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a0cbc_0 R8uV001a0cbc_0;
typedef struct R8uV001a0cbc_1 R8uV001a0cbc_1;
struct R8uV001a0cbc_0 {
    u8 pad_0[224];
    u32 f_e0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a0cbc_1 {
    u8 pad_0[328];
    u32 f_148;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a0db8_0 R8uV001a0db8_0;
struct R8uV001a0db8_0 {
    u8 pad_0[336];
    GT_PTR32(void) f_150;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a0efc_0 R8uV001a0efc_0;
typedef struct R8uV001a0efc_1 R8uV001a0efc_1;
typedef struct R8uV001a0efc_2 R8uV001a0efc_2;
typedef struct R8uV001a0efc_5 R8uV001a0efc_5;
struct R8uV001a0efc_0 {
    u8 pad_0[16];
    GT_PTR32(void) f_10;
    GT_PTR32(R8uV001a0efc_1) f_14;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a0efc_1 {
    u8 pad_0[4];
    s32 f_4;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a0efc_2 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a0efc_5 {
    u32 f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a10a0_0 R8uV001a10a0_0;
typedef struct R8uV001a10a0_1 R8uV001a10a0_1;
typedef struct R8uV001a10a0_2 R8uV001a10a0_2;
typedef struct R8uV001a10a0_3 R8uV001a10a0_3;
typedef struct R8uV001a10a0_5 R8uV001a10a0_5;
struct R8uV001a10a0_0 {
    u8 pad_0[24];
    GT_PTR32(void) f_18;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a10a0_1 {
    GT_PTR32(R8uV001a10a0_2) f_0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a10a0_2 {
    u8 pad_0[16];
    u8 f_10;
    u8 f_11;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a10a0_3 {
    u8 pad_0[312];
    u32 f_138;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a10a0_5 {
    u32 f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a1360_0 R8uV001a1360_0;
struct R8uV001a1360_0 {
    u8 pad_0[312];
    u32 f_138;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a13fc_0 R8uV001a13fc_0;
struct R8uV001a13fc_0 {
    u8 pad_0[312];
    u32 f_138;
    u8 pad_13c[16];
    u32 f_14c;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a1450_0 R8uV001a1450_0;
struct R8uV001a1450_0 {
    u8 pad_0[312];
    u32 f_138;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a14a0_0 R8uV001a14a0_0;
typedef struct R8uV001a14a0_1 R8uV001a14a0_1;
typedef struct R8uV001a14a0_2 R8uV001a14a0_2;
typedef struct R8uV001a14a0_3 R8uV001a14a0_3;
struct R8uV001a14a0_0 {
    u8 pad_0[16];
    GT_PTR32(void) f_10;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a14a0_1 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a14a0_2 {
    s32 f_0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a14a0_3 {
    u32 f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a1614_0 R8uV001a1614_0;
typedef struct R8uV001a1614_1 R8uV001a1614_1;
struct R8uV001a1614_0 {
    u8 pad_0[24];
    GT_PTR32(void) f_18;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a1614_1 {
    u8 pad_0[312];
    u32 f_138;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a172c_0 R8uV001a172c_0;
struct R8uV001a172c_0 {
    u8 pad_0[312];
    u32 f_138;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a17d0_0 R8uV001a17d0_0;
struct R8uV001a17d0_0 {
    u8 pad_0[312];
    u32 f_138;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a1868_0 R8uV001a1868_0;
struct R8uV001a1868_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[236];
    GT_PTR32(void) f_128;
    GT_PTR32(void) f_12c;
    GT_PTR32(void) f_130;
    u8 pad_134[16];
    u32 f_144;
    u8 pad_148[20];
    u32 f_15c;
    u8 pad_160[20];
    u32 f_174;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a1994_0 R8uV001a1994_0;
struct R8uV001a1994_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[236];
    GT_PTR32(void) f_128;
    GT_PTR32(void) f_12c;
    GT_PTR32(void) f_130;
    u8 pad_134[16];
    u32 f_144;
    u8 pad_148[20];
    u32 f_15c;
    u8 pad_160[20];
    u32 f_174;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a1ab0_0 R8uV001a1ab0_0;
struct R8uV001a1ab0_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[236];
    GT_PTR32(void) f_128;
    GT_PTR32(void) f_12c;
    GT_PTR32(void) f_130;
    u8 pad_134[16];
    u32 f_144;
    u8 pad_148[20];
    u32 f_15c;
    u8 pad_160[20];
    u32 f_174;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a1bcc_0 R8uV001a1bcc_0;
struct R8uV001a1bcc_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[36];
    u32 f_60;
    u8 pad_64[172];
    u32 f_110;
    u8 pad_114[12];
    u32 f_120;
    u32 f_124;
    u8 pad_128[4];
    GT_PTR32(void) f_12c;
    GT_PTR32(void) f_130;
    u32 f_134;
    u32 f_138;
    GT_PTR32(void) f_13c;
    GT_PTR32(void) f_140;
    u32 f_144;
    u32 f_148;
    u32 f_14c;
    u8 pad_150[8];
    u32 f_158;
    u32 f_15c;
    GT_PTR32(void) f_160;
    GT_PTR32(void) f_164;
    u32 f_168;
    u8 pad_16c[4];
    u32 f_170;
    u32 f_174;
    GT_PTR32(void) f_178;
    GT_PTR32(void) f_17c;
    u32 f_180;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a1dd0_0 R8uV001a1dd0_0;
struct R8uV001a1dd0_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
    u8 pad_3c[36];
    u32 f_60;
    u8 pad_64[172];
    u32 f_110;
    u8 pad_114[12];
    u32 f_120;
    u32 f_124;
    u8 pad_128[4];
    GT_PTR32(void) f_12c;
    GT_PTR32(void) f_130;
    u32 f_134;
    u32 f_138;
    GT_PTR32(void) f_13c;
    GT_PTR32(void) f_140;
    u32 f_144;
    u32 f_148;
    u32 f_14c;
    u8 pad_150[8];
    u32 f_158;
    u32 f_15c;
    GT_PTR32(void) f_160;
    GT_PTR32(void) f_164;
    u32 f_168;
    u8 pad_16c[4];
    u32 f_170;
    u32 f_174;
    GT_PTR32(void) f_178;
    GT_PTR32(void) f_17c;
    u32 f_180;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a2cbc_0 R8uV001a2cbc_0;
struct R8uV001a2cbc_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[20];
    u32 f_18;
    u32 f_1c;
    u8 pad_20[24];
    u32 f_38;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a31c8_0 R8uV001a31c8_0;
typedef struct R8uV001a31c8_1 R8uV001a31c8_1;
typedef struct R8uV001a31c8_2 R8uV001a31c8_2;
typedef struct R8uV001a31c8_x R8uV001a31c8_x;
struct R8uV001a31c8_0 {
    u8 pad_0[32];
    GT_PTR32(void) f_20;
    s32 f_24;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a31c8_1 {
    u8 pad_0[352];
    GT_PTR32(void) f_160;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a31c8_2 {
    u8 pad_0[352];
    GT_PTR32(void) f_160;
    u8 pad_164[84];
    GT_PTR32(void) f_1b8;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a31c8_x {
    GT_PTR32(R8uV001a31c8_2) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a33b8_0 R8uV001a33b8_0;
struct R8uV001a33b8_0 {
    u8 pad_0[56];
    s32 f_38;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a3414_0 R8uV001a3414_0;
typedef struct R8uV001a3414_1 R8uV001a3414_1;
typedef struct R8uV001a3414_3 R8uV001a3414_3;
typedef struct R8uV001a3414_x R8uV001a3414_x;
struct R8uV001a3414_0 {
    u8 pad_0[24];
    s32 f_18;
    u32 f_1c;
    GT_PTR32(R8uV001a3414_1) f_20;
    GT_PTR32(R8uV001a3414_1) f_24;
    u8 pad_28[16];
    s32 f_38;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a3414_1 {
    GT_PTR32(R8uV001a3414_3) f_0;
    u8 pad_4[92];
    u32 f_60;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a3414_3 {
    u8 pad_0[432];
    GT_PTR32(void) f_1b0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a3414_x {
    u8 pad_0[32];
    GT_PTR32(R8uV001a3414_3) f_20;
    GT_PTR32(R8uV001a3414_3) f_24;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a36a4_0 R8uV001a36a4_0;
typedef struct R8uV001a36a4_1 R8uV001a36a4_1;
struct R8uV001a36a4_0 {
    GT_PTR32(R8uV001a36a4_1) f_0;
    u8 pad_4[52];
    u32 f_38;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a36a4_1 {
    u8 pad_0[264];
    GT_PTR32(void) f_108;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a3a38_0 R8uV001a3a38_0;
typedef struct R8uV001a3a38_1 R8uV001a3a38_1;
typedef struct R8uV001a3a38_2 R8uV001a3a38_2;
typedef struct R8uV001a3a38_3 R8uV001a3a38_3;
struct R8uV001a3a38_0 {
    u8 pad_0[204];
    GT_PTR32(void) f_cc;
    u8 pad_d0[204];
    GT_PTR32(void) f_19c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a3a38_1 {
    GT_PTR32(R8uV001a3a38_2) f_0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a3a38_2 {
    u8 pad_0[440];
    GT_PTR32(void) f_1b8;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a3a38_3 {
    u8 pad_0[40];
    GT_PTR32(R8uV001a3a38_1) f_28;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a3c80_0 R8uV001a3c80_0;
typedef struct R8uV001a3c80_1 R8uV001a3c80_1;
typedef struct R8uV001a3c80_2 R8uV001a3c80_2;
struct R8uV001a3c80_0 {
    u8 pad_0[204];
    GT_PTR32(void) f_cc;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a3c80_1 {
    u8 pad_0[44];
    GT_PTR32(R8uV001a3c80_2) f_2c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a3c80_2 {
    GT_PTR32(R8uV001a3c80_0) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a3f7c_0 R8uV001a3f7c_0;
typedef struct R8uV001a3f7c_1 R8uV001a3f7c_1;
typedef struct R8uV001a3f7c_2 R8uV001a3f7c_2;
typedef struct R8uV001a3f7c_3 R8uV001a3f7c_3;
struct R8uV001a3f7c_0 {
    u8 pad_0[204];
    GT_PTR32(void) f_cc;
    u8 pad_d0[204];
    GT_PTR32(void) f_19c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a3f7c_1 {
    GT_PTR32(R8uV001a3f7c_2) f_0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a3f7c_2 {
    u8 pad_0[440];
    GT_PTR32(void) f_1b8;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a3f7c_3 {
    u8 pad_0[48];
    GT_PTR32(R8uV001a3f7c_1) f_30;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a41c4_1 R8uV001a41c4_1;
typedef struct R8uV001a41c4_2 R8uV001a41c4_2;
typedef struct R8uV001a41c4_3 R8uV001a41c4_3;
typedef struct R8uV001a41c4_4 R8uV001a41c4_4;
typedef struct R8uV001a41c4_5 R8uV001a41c4_5;
typedef struct R8uV001a41c4_x R8uV001a41c4_x;
struct R8uV001a41c4_1 {
    u8 pad_0[204];
    GT_PTR32(void) f_cc;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a41c4_2 {
    u8 pad_0[32];
    GT_PTR32(R8uV001a41c4_5) f_20;
    GT_PTR32(R8uV001a41c4_5) f_24;
    u8 pad_28[4];
    GT_PTR32(R8uV001a41c4_5) f_2c;
    GT_PTR32(R8uV001a41c4_5) f_30;
    GT_PTR32(R8uV001a41c4_5) f_34;
    u32 f_38;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a41c4_3 {
    u8 pad_0[356];
    GT_PTR32(void) f_164;
    u8 pad_168[80];
    GT_PTR32(void) f_1b8;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a41c4_4 {
    u8 pad_0[356];
    GT_PTR32(void) f_164;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a41c4_5 {
    GT_PTR32(R8uV001a41c4_3) f_0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a41c4_x {
    u8 pad_0[32];
    GT_PTR32(R8uV001a41c4_3) f_20;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a4920_0 R8uV001a4920_0;
struct R8uV001a4920_0 {
    u8 pad_0[264];
    u64 f_108;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a49a0_0 R8uV001a49a0_0;
typedef struct R8uV001a49a0_1 R8uV001a49a0_1;
struct R8uV001a49a0_0 {
    u8 pad_0[280];
    u8 f_118;
    u8 pad_119[3];
    u32 f_11c;
    u8 pad_120[24];
    u8 f_138;
    u8 pad_139[3];
    u32 f_13c;
    u32 f_140;
    u32 f_144;
    u32 f_148;
    u32 f_14c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a49a0_1 {
    u8 pad_0[224];
    u32 f_e0;
    u32 f_e4;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a4a78_0 R8uV001a4a78_0;
typedef struct R8uV001a4a78_2 R8uV001a4a78_2;
struct R8uV001a4a78_0 {
    float f_0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a4a78_2 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a4d6c_0 R8uV001a4d6c_0;
typedef struct R8uV001a4d6c_1 R8uV001a4d6c_1;
struct R8uV001a4d6c_0 {
    u8 pad_0[176];
    GT_PTR32(void) f_b0;
    s32 f_b4;
    u8 pad_b8[132];
    s32 f_13c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a4d6c_1 {
    u8 pad_0[224];
    u32 f_e0;
    u32 f_e4;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a4eb0_0 R8uV001a4eb0_0;
typedef struct R8uV001a4eb0_1 R8uV001a4eb0_1;
struct R8uV001a4eb0_0 {
    GT_PTR32(R8uV001a4eb0_1) f_0;
    u8 pad_4[84];
    GT_PTR32(u8) f_58;
    s32 f_5c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a4eb0_1 {
    u8 pad_0[320];
    GT_PTR32(void) f_140;
    GT_PTR32(void) f_144;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a4f34_0 R8uV001a4f34_0;
typedef struct R8uV001a4f34_1 R8uV001a4f34_1;
typedef struct R8uV001a4f34_2 R8uV001a4f34_2;
struct R8uV001a4f34_0 {
    u8 pad_0[8];
    float f_8;
    float f_c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a4f34_1 {
    GT_PTR32(R8uV001a4f34_2) f_0;
    u8 pad_4[84];
    GT_PTR32(u8) f_58;
    s32 f_5c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a4f34_2 {
    u8 pad_0[316];
    GT_PTR32(void) f_13c;
    GT_PTR32(void) f_140;
    GT_PTR32(void) f_144;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a500c_0 R8uV001a500c_0;
typedef struct R8uV001a500c_1 R8uV001a500c_1;
struct R8uV001a500c_0 {
    float f_0;
    float f_4;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a500c_1 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
    float f_10;
    float f_14;
    float f_18;
    float f_1c;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a5064_0 R8uV001a5064_0;
struct R8uV001a5064_0 {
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
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a50b4_0 R8uV001a50b4_0;
typedef struct R8uV001a50b4_1 R8uV001a50b4_1;
struct R8uV001a50b4_0 {
    u8 pad_0[268];
    GT_PTR32(void) f_10c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a50b4_1 {
    GT_PTR32(R8uV001a50b4_0) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a532c_0 R8uV001a532c_0;
typedef struct R8uV001a532c_1 R8uV001a532c_1;
typedef struct R8uV001a532c_x R8uV001a532c_x;
struct R8uV001a532c_0 {
    u8 pad_0[268];
    GT_PTR32(void) f_10c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a532c_1 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a532c_x {
    GT_PTR32(R8uV001a532c_0) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a5478_0 R8uV001a5478_0;
struct R8uV001a5478_0 {
    u32 f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a55d0_0 R8uV001a55d0_0;
typedef struct R8uV001a55d0_1 R8uV001a55d0_1;
struct R8uV001a55d0_0 {
    GT_PTR32(R8uV001a55d0_1) f_0;
    u8 pad_4[220];
    s32 f_e0;
    u8 pad_e4[16];
    s32 f_f4;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a55d0_1 {
    u8 pad_0[412];
    GT_PTR32(void) f_19c;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a5654_0 R8uV001a5654_0;
typedef struct R8uV001a5654_1 R8uV001a5654_1;
typedef struct R8uV001a5654_3 R8uV001a5654_3;
typedef struct R8uV001a5654_4 R8uV001a5654_4;
typedef struct R8uV001a5654_5 R8uV001a5654_5;
typedef struct R8uV001a5654_6 R8uV001a5654_6;
struct R8uV001a5654_0 {
    GT_PTR32(R8uV001a5654_1) f_0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a5654_1 {
    u8 pad_0[268];
    GT_PTR32(void) f_10c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a5654_3 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
    float f_10;
    float f_14;
    float f_18;
    float f_1c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a5654_4 {
    float f_0;
    float f_4;
    float f_8;
    u8 pad_c[16];
    float f_1c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a5654_5 {
    s32 f_0;
    s32 f_4;
    s32 f_8;
    u8 pad_c[16];
    s32 f_1c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a5654_6 {
    u32 f_0;
    u32 f_4;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a5ddc_0 R8uV001a5ddc_0;
typedef struct R8uV001a5ddc_1 R8uV001a5ddc_1;
struct R8uV001a5ddc_0 {
    u8 pad_0[300];
    GT_PTR32(void) f_12c;
    GT_PTR32(void) f_130;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a5ddc_1 {
    s32 f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a5e58_0 R8uV001a5e58_0;
typedef struct R8uV001a5e58_1 R8uV001a5e58_1;
typedef struct R8uV001a5e58_2 R8uV001a5e58_2;
typedef struct R8uV001a5e58_3 R8uV001a5e58_3;
typedef struct R8uV001a5e58_x R8uV001a5e58_x;
struct R8uV001a5e58_0 {
    u8 pad_0[268];
    GT_PTR32(void) f_10c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a5e58_1 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a5e58_2 {
    float f_0;
    float f_4;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a5e58_3 {
    float f_0;
    float f_4;
    u8 pad_8[8];
    float f_10;
    float f_14;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a5e58_x {
    GT_PTR32(R8uV001a5e58_0) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a6038_0 R8uV001a6038_0;
struct R8uV001a6038_0 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a61c0_0 R8uV001a61c0_0;
typedef struct R8uV001a61c0_1 R8uV001a61c0_1;
typedef struct R8uV001a61c0_2 R8uV001a61c0_2;
typedef struct R8uV001a61c0_3 R8uV001a61c0_3;
struct R8uV001a61c0_0 {
    u8 pad_0[340];
    GT_PTR32(void) f_154;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a61c0_1 {
    GT_PTR32(R8uV001a61c0_2) f_0;
    u8 pad_4[276];
    u8 f_118;
    u8 pad_119[3];
    s32 f_11c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a61c0_2 {
    u8 pad_0[336];
    GT_PTR32(void) f_150;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a61c0_3 {
    s32 f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a6334_0 R8uV001a6334_0;
typedef struct R8uV001a6334_1 R8uV001a6334_1;
typedef struct R8uV001a6334_2 R8uV001a6334_2;
typedef struct R8uV001a6334_3 R8uV001a6334_3;
struct R8uV001a6334_0 {
    u8 pad_0[340];
    GT_PTR32(void) f_154;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a6334_1 {
    GT_PTR32(R8uV001a6334_2) f_0;
    u8 pad_4[276];
    u8 f_118;
    u8 pad_119[3];
    s32 f_11c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a6334_2 {
    u8 pad_0[336];
    GT_PTR32(void) f_150;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a6334_3 {
    s32 f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a6708_0 R8uV001a6708_0;
struct R8uV001a6708_0 {
    u8 pad_0[109];
    s8 f_6d;
    u8 pad_6e[6];
    u32 f_74;
    u32 f_78;
    u32 f_7c;
    u32 f_80;
    u32 f_84;
    u32 f_88;
    u32 f_8c;
    u32 f_90;
    float f_94;
    u8 pad_98[40];
    s32 f_c0;
    u8 pad_c4[32];
    float f_e4;
    u32 f_e8;
    float f_ec;
    u8 pad_f0[10];
    u8 f_fa;
    u8 f_fb;
    s8 f_fc;
    s8 f_fd;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a6b80_0 R8uV001a6b80_0;
struct R8uV001a6b80_0 {
    u8 pad_0[160];
    float f_a0;
    float f_a4;
    float f_a8;
    float f_ac;
    u8 pad_b0[52];
    float f_e4;
    float f_e8;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a6c8c_1 R8uV001a6c8c_1;
struct R8uV001a6c8c_1 {
    u8 pad_0[36];
    GT_PTR32(void) f_24;
    GT_PTR32(void) f_28;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a7bb0_0 R8uV001a7bb0_0;
typedef struct R8uV001a7bb0_1 R8uV001a7bb0_1;
typedef struct R8uV001a7bb0_2 R8uV001a7bb0_2;
typedef struct R8uV001a7bb0_3 R8uV001a7bb0_3;
struct R8uV001a7bb0_0 {
    u8 pad_0[228];
    u32 f_e4;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a7bb0_1 {
    GT_PTR32(R8uV001a7bb0_2) f_0;
    u8 pad_4[296];
    GT_PTR32(void) f_12c;
    GT_PTR32(void) f_130;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a7bb0_2 {
    u8 pad_0[280];
    GT_PTR32(void) f_118;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a7bb0_3 {
    GT_PTR32(R8uV001a7bb0_0) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a7dcc_0 R8uV001a7dcc_0;
typedef struct R8uV001a7dcc_1 R8uV001a7dcc_1;
struct R8uV001a7dcc_0 {
    u8 pad_0[104];
    u32 f_68;
    u8 f_6c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a7dcc_1 {
    s32 f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a80a0_0 R8uV001a80a0_0;
typedef struct R8uV001a80a0_x R8uV001a80a0_x;
struct R8uV001a80a0_0 {
    u8 pad_0[268];
    GT_PTR32(void) f_10c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a80a0_x {
    GT_PTR32(R8uV001a80a0_0) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a8200_0 R8uV001a8200_0;
typedef struct R8uV001a8200_1 R8uV001a8200_1;
struct R8uV001a8200_0 {
    GT_PTR32(R8uV001a8200_1) f_0;
    u8 pad_4[100];
    s32 f_68;
    s32 f_6c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a8200_1 {
    u8 pad_0[264];
    GT_PTR32(void) f_108;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a82a8_0 R8uV001a82a8_0;
typedef struct R8uV001a82a8_1 R8uV001a82a8_1;
typedef struct R8uV001a82a8_2 R8uV001a82a8_2;
typedef struct R8uV001a82a8_4 R8uV001a82a8_4;
typedef struct R8uV001a82a8_5 R8uV001a82a8_5;
struct R8uV001a82a8_0 {
    GT_PTR32(R8uV001a82a8_1) f_0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a82a8_1 {
    u8 pad_0[264];
    GT_PTR32(void) f_108;
    GT_PTR32(void) f_10c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a82a8_2 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a82a8_4 {
    float f_0;
    float f_4;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a82a8_5 {
    u32 f_0;
    u32 f_4;
    u32 f_8;
    u8 pad_c[16];
    u32 f_1c;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a8618_1 R8uV001a8618_1;
typedef struct R8uV001a8618_2 R8uV001a8618_2;
typedef struct R8uV001a8618_3 R8uV001a8618_3;
typedef struct R8uV001a8618_4 R8uV001a8618_4;
struct R8uV001a8618_1 {
    s32 f_0;
    s32 f_4;
    s32 f_8;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a8618_2 {
    GT_PTR32(R8uV001a8618_3) f_0;
    u8 pad_4[276];
    u8 f_118;
    u8 pad_119[3];
    s32 f_11c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a8618_3 {
    u8 pad_0[268];
    GT_PTR32(void) f_10c;
    u8 pad_110[64];
    GT_PTR32(void) f_150;
    GT_PTR32(void) f_154;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a8618_4 {
    float f_0;
    float f_4;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a8ca0_0 R8uV001a8ca0_0;
typedef struct R8uV001a8ca0_2 R8uV001a8ca0_2;
struct R8uV001a8ca0_0 {
    GT_PTR32(float) f_0;
    GT_PTR32(float) f_4;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a8ca0_2 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a8ee8_0 R8uV001a8ee8_0;
typedef struct R8uV001a8ee8_1 R8uV001a8ee8_1;
struct R8uV001a8ee8_0 {
    u8 pad_0[76];
    s32 f_4c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a8ee8_1 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a92f8_0 R8uV001a92f8_0;
typedef struct R8uV001a92f8_1 R8uV001a92f8_1;
typedef struct R8uV001a92f8_2 R8uV001a92f8_2;
typedef struct R8uV001a92f8_3 R8uV001a92f8_3;
typedef struct R8uV001a92f8_4 R8uV001a92f8_4;
struct R8uV001a92f8_0 {
    u8 pad_0[316];
    GT_PTR32(void) f_13c;
    GT_PTR32(void) f_140;
    GT_PTR32(void) f_144;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a92f8_1 {
    u8 pad_0[8];
    float f_8;
    float f_c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a92f8_2 {
    GT_PTR32(R8uV001a92f8_0) f_0;
    u8 pad_4[84];
    GT_PTR32(R8uV001a92f8_4) f_58;
    s32 f_5c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a92f8_3 {
    u8 pad_0[324];
    GT_PTR32(void) f_144;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a92f8_4 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a94b8_0 R8uV001a94b8_0;
struct R8uV001a94b8_0 {
    float f_0;
    float f_4;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a960c_0 R8uV001a960c_0;
struct R8uV001a960c_0 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a96fc_0 R8uV001a96fc_0;
typedef struct R8uV001a96fc_1 R8uV001a96fc_1;
struct R8uV001a96fc_0 {
    u8 pad_0[304];
    GT_PTR32(R8uV001a96fc_1) f_130;
    GT_PTR32(void) f_134;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a96fc_1 {
    u32 f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a988c_0 R8uV001a988c_0;
typedef struct R8uV001a988c_1 R8uV001a988c_1;
typedef struct R8uV001a988c_2 R8uV001a988c_2;
struct R8uV001a988c_0 {
    u8 pad_0[84];
    GT_PTR32(void) f_54;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a988c_1 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a988c_2 {
    GT_PTR32(R8uV001a988c_0) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a9b38_0 R8uV001a9b38_0;
typedef struct R8uV001a9b38_1 R8uV001a9b38_1;
typedef struct R8uV001a9b38_2 R8uV001a9b38_2;
struct R8uV001a9b38_0 {
    u8 pad_0[512];
    u32 f_200;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a9b38_1 {
    GT_PTR32(R8uV001a9b38_2) f_0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a9b38_2 {
    u8 pad_0[60];
    GT_PTR32(void) f_3c;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a9c30_0 R8uV001a9c30_0;
struct R8uV001a9c30_0 {
    s32 f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a9d40_0 R8uV001a9d40_0;
typedef struct R8uV001a9d40_1 R8uV001a9d40_1;
struct R8uV001a9d40_0 {
    GT_PTR32(R8uV001a9d40_1) f_0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a9d40_1 {
    u8 pad_0[84];
    GT_PTR32(void) f_54;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a9e38_0 R8uV001a9e38_0;
typedef struct R8uV001a9e38_1 R8uV001a9e38_1;
typedef struct R8uV001a9e38_2 R8uV001a9e38_2;
struct R8uV001a9e38_0 {
    u8 pad_0[368];
    u32 f_170;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a9e38_1 {
    GT_PTR32(R8uV001a9e38_2) f_0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001a9e38_2 {
    u8 pad_0[84];
    GT_PTR32(void) f_54;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001aa074_0 R8uV001aa074_0;
struct R8uV001aa074_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[20];
    u32 f_18;
    u32 f_1c;
    u32 f_20;
    u32 f_24;
    u32 f_28;
    u32 f_2c;
    u32 f_30;
    u32 f_34;
    u32 f_38;
    u8 pad_3c[4];
    u32 f_40;
    u32 f_44;
    u32 f_48;
    u32 f_4c;
    u32 f_50;
    u32 f_54;
    u32 f_58;
    u8 pad_5c[84];
    u32 f_b0;
    u8 pad_b4[120];
    u32 f_12c;
    u32 f_130;
    u32 f_134;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001aa21c_0 R8uV001aa21c_0;
struct R8uV001aa21c_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[20];
    u32 f_18;
    u32 f_1c;
    u32 f_20;
    u32 f_24;
    u32 f_28;
    u32 f_2c;
    u32 f_30;
    u32 f_34;
    u32 f_38;
    u8 pad_3c[4];
    u32 f_40;
    u32 f_44;
    u32 f_48;
    u32 f_4c;
    u32 f_50;
    u32 f_54;
    u32 f_58;
    u8 pad_5c[84];
    u32 f_b0;
    u8 pad_b4[120];
    u32 f_12c;
    u32 f_130;
    u32 f_134;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001aa3c4_0 R8uV001aa3c4_0;
struct R8uV001aa3c4_0 {
    GT_PTR32(void) f_0;
    u8 pad_4[20];
    GT_PTR32(void) f_18;
    u32 f_1c;
    u32 f_20;
    GT_PTR32(void) f_24;
    u32 f_28;
    u32 f_2c;
    GT_PTR32(void) f_30;
    u32 f_34;
    u32 f_38;
    u8 pad_3c[4];
    GT_PTR32(void) f_40;
    GT_PTR32(void) f_44;
    GT_PTR32(void) f_48;
    GT_PTR32(void) f_4c;
    GT_PTR32(void) f_50;
    u32 f_54;
    GT_PTR32(void) f_58;
    u8 pad_5c[84];
    GT_PTR32(void) f_b0;
    u8 pad_b4[120];
    GT_PTR32(void) f_12c;
    u32 f_130;
    u32 f_134;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001aa57c_0 R8uV001aa57c_0;
typedef struct R8uV001aa57c_1 R8uV001aa57c_1;
struct R8uV001aa57c_0 {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001aa57c_1 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001aa690_0 R8uV001aa690_0;
typedef struct R8uV001aa690_1 R8uV001aa690_1;
typedef struct R8uV001aa690_3 R8uV001aa690_3;
typedef struct R8uV001aa690_x R8uV001aa690_x;
struct R8uV001aa690_0 {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001aa690_1 {
    u8 pad_0[4];
    GT_PTR32(R8uV001aa690_3) f_4;
    GT_PTR32(R8uV001aa690_3) f_8;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001aa690_3 {
    GT_PTR32(R8uV001aa690_0) f_0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001aa690_x {
    u8 pad_0[8];
    GT_PTR32(R8uV001aa690_0) f_8;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001aab0c_0 R8uV001aab0c_0;
typedef struct R8uV001aab0c_1 R8uV001aab0c_1;
typedef struct R8uV001aab0c_2 R8uV001aab0c_2;
struct R8uV001aab0c_0 {
    u8 pad_0[392];
    GT_PTR32(void) f_188;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001aab0c_1 {
    GT_PTR32(R8uV001aab0c_2) f_0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001aab0c_2 {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
    u8 pad_10[376];
    GT_PTR32(void) f_188;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001aabe4_0 R8uV001aabe4_0;
typedef struct R8uV001aabe4_1 R8uV001aabe4_1;
struct R8uV001aabe4_0 {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001aabe4_1 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001aacec_0 R8uV001aacec_0;
typedef struct R8uV001aacec_1 R8uV001aacec_1;
typedef struct R8uV001aacec_2 R8uV001aacec_2;
struct R8uV001aacec_0 {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001aacec_1 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001aacec_2 {
    GT_PTR32(R8uV001aacec_0) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001aaf20_0 R8uV001aaf20_0;
typedef struct R8uV001aaf20_1 R8uV001aaf20_1;
typedef struct R8uV001aaf20_2 R8uV001aaf20_2;
struct R8uV001aaf20_0 {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001aaf20_1 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001aaf20_2 {
    GT_PTR32(R8uV001aaf20_0) f_0;
} __attribute__((packed, aligned(4), may_alias));
/* message built on the stack: a std::map of the values it carries, then the string or object it is about */
typedef struct R8uMapMessage {
    GT_PTR32(void) vtable;
    u8 compare[4];
    u32 color;                /* header node of the map */
    u32 root;
    GT_PTR32(void) leftmost;
    GT_PTR32(void) rightmost;
    u32 count;
    GT_PTR32(void) subject;
} R8uMapMessage;
typedef struct R8uV001ab064_2 R8uV001ab064_2;
typedef struct R8uV001ab064_3 R8uV001ab064_3;
typedef struct R8uV001ab064_4 R8uV001ab064_4;
struct R8uV001ab064_2 {
    u8 pad_0[20];
    u32 f_14;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001ab064_3 {
    u8 pad_0[16];
    u32 f_10;
    GT_PTR32(void) f_14;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001ab064_4 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    u32 f_8;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001ab1cc_2 R8uV001ab1cc_2;
typedef struct R8uV001ab1cc_3 R8uV001ab1cc_3;
typedef struct R8uV001ab1cc_4 R8uV001ab1cc_4;
struct R8uV001ab1cc_2 {
    u8 pad_0[20];
    u32 f_14;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001ab1cc_3 {
    u8 pad_0[16];
    u32 f_10;
    GT_PTR32(void) f_14;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001ab1cc_4 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    u32 f_8;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001ab334_0 R8uV001ab334_0;
typedef struct R8uV001ab334_1 R8uV001ab334_1;
typedef struct R8uV001ab334_2 R8uV001ab334_2;
struct R8uV001ab334_0 {
    u8 pad_0[192];
    s32 f_c0;
    u8 pad_c4[44];
    s32 f_f0;
    s32 f_f4;
    u8 pad_f8[2];
    u8 f_fa;
    u8 f_fb;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001ab334_1 {
    GT_PTR32(void) f_0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001ab334_2 {
    u32 f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001ab6a0_0 R8uV001ab6a0_0;
typedef struct R8uV001ab6a0_1 R8uV001ab6a0_1;
struct R8uV001ab6a0_0 {
    u8 pad_0[244];
    u32 f_f4;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001ab6a0_1 {
    u8 pad_0[184];
    GT_PTR32(void) f_b8;
    GT_PTR32(void) f_bc;
    s32 f_c0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001ab890_0 R8uV001ab890_0;
typedef struct R8uV001ab890_1 R8uV001ab890_1;
typedef struct R8uV001ab890_x R8uV001ab890_x;
struct R8uV001ab890_0 {
    u8 pad_0[112];
    u32 f_70;
    u8 pad_74[72];
    GT_PTR32(void) f_bc;
    u8 pad_c0[72];
    u32 f_108;
    u32 f_10c;
    u8 pad_110[16];
    u8 f_120;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001ab890_1 {
    u8 pad_0[352];
    GT_PTR32(void) f_160;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001ab890_x {
    GT_PTR32(R8uV001ab890_1) f_0;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001aba10_0 R8uV001aba10_0;
typedef struct R8uV001aba10_3 R8uV001aba10_3;
typedef struct R8uV001aba10_4 R8uV001aba10_4;
typedef struct R8uV001aba10_6 R8uV001aba10_6;
typedef struct R8uV001aba10_7 R8uV001aba10_7;
typedef struct R8uV001aba10_8 R8uV001aba10_8;
struct R8uV001aba10_0 {
    u8 pad_0[312];
    u32 f_138;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001aba10_3 {
    u8 pad_0[20];
    u32 f_14;
    u8 pad_18[36];
    u8 f_3c;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001aba10_4 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001aba10_6 {
    GT_PTR32(R8uV001aba10_0) f_0;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001aba10_7 {
    u8 pad_0[16];
    u32 f_10;
    GT_PTR32(void) f_14;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001aba10_8 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    u32 f_8;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001abc78_0 R8uV001abc78_0;
typedef struct R8uV001abc78_3 R8uV001abc78_3;
typedef struct R8uV001abc78_4 R8uV001abc78_4;
typedef struct R8uV001abc78_5 R8uV001abc78_5;
struct R8uV001abc78_0 {
    GT_PTR32(R8uV001abc78_3) f_0;
    u8 pad_4[308];
    s32 f_138;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001abc78_3 {
    u8 pad_0[356];
    GT_PTR32(void) f_164;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001abc78_4 {
    u8 pad_0[16];
    u32 f_10;
    GT_PTR32(void) f_14;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001abc78_5 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    u32 f_8;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001abe84_1 R8uV001abe84_1;
typedef struct R8uV001abe84_2 R8uV001abe84_2;
struct R8uV001abe84_1 {
    u8 pad_0[64];
    GT_PTR32(R8uV001abe84_2) f_40;
    u8 pad_44[12];
    GT_PTR32(void) f_50;
} __attribute__((packed, aligned(4), may_alias));
struct R8uV001abe84_2 {
    u8 pad_0[4];
    s32 f_4;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001abf8c_0 R8uV001abf8c_0;
struct R8uV001abf8c_0 {
    s32 f_0;
} __attribute__((packed, aligned(4), may_alias));

typedef void (*R8uVFn_00184f44_1)(void *, u32);
static __inline__ __attribute__((unused)) void r8u_vcfn_00184f44_1(void *fnptr, void * p0, u32 p1)
{
    R8uVFn_00184f44_1 fn = fnptr;
    fn(p0, p1);
}
typedef void (*R8uVFn_00184f44_2)(void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_00184f44_2(void *fnptr, void * p0)
{
    R8uVFn_00184f44_2 fn = fnptr;
    fn(p0);
}
static __inline__ __attribute__((unused)) R3PmfObject *r3_pmf_adjust(R3PmfObject *object, u32 adjust)
{
    return (R3PmfObject *)((u8 *)object + (u32)((s32)adjust >> 1));
}
static __inline__ __attribute__((unused)) R3PmfDispatchFn r3_pmf_dispatch_fn(const R3PmfObject *object, u32 function, u32 adjust)
{
    if ((adjust & 1u) != 0u)
        return GT_LOAD_FN(R3PmfDispatchFn, ((const R3PmfDispatchSlot *)((const u8 *)GT_LOAD_P(const u8, object->vtable) + function))->fn);
    { union { u32 word; GT_FNPTR32(R3PmfDispatchFn) fn; } u; u.word = function; return GT_LOAD_FN(R3PmfDispatchFn, u.fn); }
}
typedef void (*R8uVFn_00185264_1)(void *, u32);
static __inline__ __attribute__((unused)) void r8u_vcfn_00185264_1(void *fnptr, void * p0, u32 p1)
{
    R8uVFn_00185264_1 fn = fnptr;
    fn(p0, p1);
}
typedef u32 (*R8uVFn_0018591c_1)(void *);
static __inline__ __attribute__((unused)) u32 r8u_vcfn_0018591c_1(void *fnptr, void * p0)
{
    R8uVFn_0018591c_1 fn = fnptr;
    return fn(p0);
}
typedef void (*R8uVFn_00185b34_1)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_00185b34_1(void *fnptr, void * p0, void * p1)
{
    R8uVFn_00185b34_1 fn = fnptr;
    fn(p0, p1);
}
typedef void (*R8uVFn_00186b30_1)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_00186b30_1(void *fnptr, void * p0, void * p1)
{
    R8uVFn_00186b30_1 fn = fnptr;
    fn(p0, p1);
}
typedef void (*R8uVFn_00186cf0_1)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_00186cf0_1(void *fnptr, void * p0, void * p1)
{
    R8uVFn_00186cf0_1 fn = fnptr;
    fn(p0, p1);
}
typedef void (*R8uVFn_00186f30_1)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_00186f30_1(void *fnptr, void * p0, void * p1)
{
    R8uVFn_00186f30_1 fn = fnptr;
    fn(p0, p1);
}
typedef void (*R8uVFn_001870e0_1)(void *, u32, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001870e0_1(void *fnptr, void * p0, u32 p1, void * p2)
{
    R8uVFn_001870e0_1 fn = fnptr;
    fn(p0, p1, p2);
}
typedef void (*R8uVFn_001870e0_2)(void *, u32, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001870e0_2(void *fnptr, void * p0, u32 p1, void * p2)
{
    R8uVFn_001870e0_2 fn = fnptr;
    fn(p0, p1, p2);
}
typedef void * (*R8uVFn_00187218_1)(void *);
static __inline__ __attribute__((unused)) void * r8u_vcfn_00187218_1(void *fnptr, void * p0)
{
    R8uVFn_00187218_1 fn = fnptr;
    return fn(p0);
}
typedef void (*R8uVFn_0018753c_1)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_0018753c_1(void *fnptr, void * p0, void * p1)
{
    R8uVFn_0018753c_1 fn = fnptr;
    fn(p0, p1);
}
typedef u32 (*R8uVFn_00187db4_1)(void *);
static __inline__ __attribute__((unused)) u32 r8u_vcfn_00187db4_1(void *fnptr, void * p0)
{
    R8uVFn_00187db4_1 fn = fnptr;
    return fn(p0);
}
typedef u32 (*R8uVFn_00187f40_1)(void *);
static __inline__ __attribute__((unused)) u32 r8u_vcfn_00187f40_1(void *fnptr, void * p0)
{
    R8uVFn_00187f40_1 fn = fnptr;
    return fn(p0);
}
typedef float (*R8uVFn_00188440_1)(void *);
static __inline__ __attribute__((unused)) float r8u_vcfn_00188440_1(void *fnptr, void * p0)
{
    R8uVFn_00188440_1 fn = fnptr;
    return fn(p0);
}
typedef float (*R8uVFn_00188538_1)(void *);
static __inline__ __attribute__((unused)) float r8u_vcfn_00188538_1(void *fnptr, void * p0)
{
    R8uVFn_00188538_1 fn = fnptr;
    return fn(p0);
}
typedef void (*R8uVFn_00188c60_1)(void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_00188c60_1(void *fnptr, void * p0)
{
    R8uVFn_00188c60_1 fn = fnptr;
    fn(p0);
}
typedef u32 (*R8uVFn_0018a358_1)(void *);
static __inline__ __attribute__((unused)) u32 r8u_vcfn_0018a358_1(void *fnptr, void * p0)
{
    R8uVFn_0018a358_1 fn = fnptr;
    return fn(p0);
}
typedef u32 (*R8uVFn_0018adc8_1)(void *);
static __inline__ __attribute__((unused)) u32 r8u_vcfn_0018adc8_1(void *fnptr, void * p0)
{
    R8uVFn_0018adc8_1 fn = fnptr;
    return fn(p0);
}
typedef u32 (*R8uVFn_0018af54_1)(void *);
static __inline__ __attribute__((unused)) u32 r8u_vcfn_0018af54_1(void *fnptr, void * p0)
{
    R8uVFn_0018af54_1 fn = fnptr;
    return fn(p0);
}
typedef float (*R8uVFn_0018b454_1)(void *);
static __inline__ __attribute__((unused)) float r8u_vcfn_0018b454_1(void *fnptr, void * p0)
{
    R8uVFn_0018b454_1 fn = fnptr;
    return fn(p0);
}
typedef float (*R8uVFn_0018b54c_1)(void *);
static __inline__ __attribute__((unused)) float r8u_vcfn_0018b54c_1(void *fnptr, void * p0)
{
    R8uVFn_0018b54c_1 fn = fnptr;
    return fn(p0);
}
typedef void (*R8uVFn_0018bc74_1)(void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_0018bc74_1(void *fnptr, void * p0)
{
    R8uVFn_0018bc74_1 fn = fnptr;
    fn(p0);
}
typedef void (*R8uVFn_0018c190_1)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_0018c190_1(void *fnptr, void * p0, void * p1)
{
    R8uVFn_0018c190_1 fn = fnptr;
    fn(p0, p1);
}
typedef void (*R8uVFn_0018d794_1)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_0018d794_1(void *fnptr, void * p0, void * p1)
{
    R8uVFn_0018d794_1 fn = fnptr;
    fn(p0, p1);
}
typedef void (*R8uVFn_0018db98_1)(void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_0018db98_1(void *fnptr, void * p0)
{
    R8uVFn_0018db98_1 fn = fnptr;
    fn(p0);
}
typedef void (*R8uVFn_0018ddec_1)(void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_0018ddec_1(void *fnptr, void * p0)
{
    R8uVFn_0018ddec_1 fn = fnptr;
    fn(p0);
}
typedef void (*R8uVFn_0018ddec_2)(void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_0018ddec_2(void *fnptr, void * p0)
{
    R8uVFn_0018ddec_2 fn = fnptr;
    fn(p0);
}
typedef void (*R8uVFn_0018de44_1)(void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_0018de44_1(void *fnptr, void * p0)
{
    R8uVFn_0018de44_1 fn = fnptr;
    fn(p0);
}
typedef u32 (*R8uVFn_0018de44_2)(void *);
static __inline__ __attribute__((unused)) u32 r8u_vcfn_0018de44_2(void *fnptr, void * p0)
{
    R8uVFn_0018de44_2 fn = fnptr;
    return fn(p0);
}
typedef void (*R8uVFn_0018dec4_1)(void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_0018dec4_1(void *fnptr, void * p0)
{
    R8uVFn_0018dec4_1 fn = fnptr;
    fn(p0);
}
typedef void (*R8uVFn_0018dec4_2)(void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_0018dec4_2(void *fnptr, void * p0)
{
    R8uVFn_0018dec4_2 fn = fnptr;
    fn(p0);
}
typedef u32 (*R8uVFn_0018dec4_3)(void *, u32);
static __inline__ __attribute__((unused)) u32 r8u_vcfn_0018dec4_3(void *fnptr, void * p0, u32 p1)
{
    R8uVFn_0018dec4_3 fn = fnptr;
    return fn(p0, p1);
}
typedef void (*R8uVFn_0018dec4_4)(void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_0018dec4_4(void *fnptr, void * p0)
{
    R8uVFn_0018dec4_4 fn = fnptr;
    fn(p0);
}
typedef u32 (*R8uVFn_0018dec4_5)(void *);
static __inline__ __attribute__((unused)) u32 r8u_vcfn_0018dec4_5(void *fnptr, void * p0)
{
    R8uVFn_0018dec4_5 fn = fnptr;
    return fn(p0);
}
typedef void (*R8uVFn_0018e008_1)(void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_0018e008_1(void *fnptr, void * p0)
{
    R8uVFn_0018e008_1 fn = fnptr;
    fn(p0);
}
typedef u32 (*R8uVFn_0018e008_2)(void *);
static __inline__ __attribute__((unused)) u32 r8u_vcfn_0018e008_2(void *fnptr, void * p0)
{
    R8uVFn_0018e008_2 fn = fnptr;
    return fn(p0);
}
typedef u32 (*R8uVFn_0018e9ec_1)(void *);
static __inline__ __attribute__((unused)) u32 r8u_vcfn_0018e9ec_1(void *fnptr, void * p0)
{
    R8uVFn_0018e9ec_1 fn = fnptr;
    return fn(p0);
}
typedef u32 (*R8uVFn_0018fb3c_1)(void *);
static __inline__ __attribute__((unused)) u32 r8u_vcfn_0018fb3c_1(void *fnptr, void * p0)
{
    R8uVFn_0018fb3c_1 fn = fnptr;
    return fn(p0);
}
typedef void (*R8uVFn_0018ffcc_1)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_0018ffcc_1(void *fnptr, void * p0, void * p1)
{
    R8uVFn_0018ffcc_1 fn = fnptr;
    fn(p0, p1);
}
typedef void (*R8uVFn_00190e6c_1)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_00190e6c_1(void *fnptr, void * p0, void * p1)
{
    R8uVFn_00190e6c_1 fn = fnptr;
    fn(p0, p1);
}
typedef void (*R8uVFn_00191794_1)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_00191794_1(void *fnptr, void * p0, void * p1)
{
    R8uVFn_00191794_1 fn = fnptr;
    fn(p0, p1);
}
typedef void (*R8uVFn_00192df4_1)(void *, u32, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_00192df4_1(void *fnptr, void * p0, u32 p1, void * p2)
{
    R8uVFn_00192df4_1 fn = fnptr;
    fn(p0, p1, p2);
}
typedef void (*R8uVFn_00192df4_2)(void *, u32, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_00192df4_2(void *fnptr, void * p0, u32 p1, void * p2)
{
    R8uVFn_00192df4_2 fn = fnptr;
    fn(p0, p1, p2);
}
typedef u32 (*R8uVFn_00193034_1)(void *);
static __inline__ __attribute__((unused)) u32 r8u_vcfn_00193034_1(void *fnptr, void * p0)
{
    R8uVFn_00193034_1 fn = fnptr;
    return fn(p0);
}
typedef u32 (*R8uVFn_00193034_2)(void *);
static __inline__ __attribute__((unused)) u32 r8u_vcfn_00193034_2(void *fnptr, void * p0)
{
    R8uVFn_00193034_2 fn = fnptr;
    return fn(p0);
}
typedef void (*R8uVFn_00193034_3)(void *, void *, u32);
static __inline__ __attribute__((unused)) void r8u_vcfn_00193034_3(void *fnptr, void * p0, void * p1, u32 p2)
{
    R8uVFn_00193034_3 fn = fnptr;
    fn(p0, p1, p2);
}
typedef void (*R8uVFn_00193034_4)(void *, void *, u32);
static __inline__ __attribute__((unused)) void r8u_vcfn_00193034_4(void *fnptr, void * p0, void * p1, u32 p2)
{
    R8uVFn_00193034_4 fn = fnptr;
    fn(p0, p1, p2);
}
typedef float (*R8uVFn_00193034_5)(void *);
static __inline__ __attribute__((unused)) float r8u_vcfn_00193034_5(void *fnptr, void * p0)
{
    R8uVFn_00193034_5 fn = fnptr;
    return fn(p0);
}
typedef void (*R8uVFn_00193034_6)(void *, void *, u32);
static __inline__ __attribute__((unused)) void r8u_vcfn_00193034_6(void *fnptr, void * p0, void * p1, u32 p2)
{
    R8uVFn_00193034_6 fn = fnptr;
    fn(p0, p1, p2);
}
typedef float (*R8uVFn_00193034_7)(void *);
static __inline__ __attribute__((unused)) float r8u_vcfn_00193034_7(void *fnptr, void * p0)
{
    R8uVFn_00193034_7 fn = fnptr;
    return fn(p0);
}
typedef void (*R8uVFn_00193034_8)(void *, void *, u32);
static __inline__ __attribute__((unused)) void r8u_vcfn_00193034_8(void *fnptr, void * p0, void * p1, u32 p2)
{
    R8uVFn_00193034_8 fn = fnptr;
    fn(p0, p1, p2);
}
typedef void (*R8uVFn_00193034_9)(void *, void *, u32);
static __inline__ __attribute__((unused)) void r8u_vcfn_00193034_9(void *fnptr, void * p0, void * p1, u32 p2)
{
    R8uVFn_00193034_9 fn = fnptr;
    fn(p0, p1, p2);
}
typedef float (*R8uVFn_00193034_10)(void *);
static __inline__ __attribute__((unused)) float r8u_vcfn_00193034_10(void *fnptr, void * p0)
{
    R8uVFn_00193034_10 fn = fnptr;
    return fn(p0);
}
typedef void (*R8uVFn_00193034_11)(void *, void *, u32);
static __inline__ __attribute__((unused)) void r8u_vcfn_00193034_11(void *fnptr, void * p0, void * p1, u32 p2)
{
    R8uVFn_00193034_11 fn = fnptr;
    fn(p0, p1, p2);
}
typedef float (*R8uVFn_00193034_12)(void *);
static __inline__ __attribute__((unused)) float r8u_vcfn_00193034_12(void *fnptr, void * p0)
{
    R8uVFn_00193034_12 fn = fnptr;
    return fn(p0);
}
typedef u32 (*R8uVFn_001936ac_1)(void *);
static __inline__ __attribute__((unused)) u32 r8u_vcfn_001936ac_1(void *fnptr, void * p0)
{
    R8uVFn_001936ac_1 fn = fnptr;
    return fn(p0);
}
typedef void (*R8uVFn_00194838_1)(void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_00194838_1(void *fnptr, void * p0)
{
    R8uVFn_00194838_1 fn = fnptr;
    fn(p0);
}
typedef void (*R8uVFn_00194838_2)(void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_00194838_2(void *fnptr, void * p0)
{
    R8uVFn_00194838_2 fn = fnptr;
    fn(p0);
}
typedef void (*R8uVFn_00194cf4_1)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_00194cf4_1(void *fnptr, void * p0, void * p1)
{
    R8uVFn_00194cf4_1 fn = fnptr;
    fn(p0, p1);
}
typedef void (*R8uVFn_00195214_1)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_00195214_1(void *fnptr, void * p0, void * p1)
{
    R8uVFn_00195214_1 fn = fnptr;
    fn(p0, p1);
}
typedef void (*R8uVFn_001954e0_1)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001954e0_1(void *fnptr, void * p0, void * p1)
{
    R8uVFn_001954e0_1 fn = fnptr;
    fn(p0, p1);
}
typedef u32 (*R8uVFn_00195f08_1)(void *);
static __inline__ __attribute__((unused)) u32 r8u_vcfn_00195f08_1(void *fnptr, void * p0)
{
    R8uVFn_00195f08_1 fn = fnptr;
    return fn(p0);
}
typedef void (*R8uVFn_00196540_1)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_00196540_1(void *fnptr, void * p0, void * p1)
{
    R8uVFn_00196540_1 fn = fnptr;
    fn(p0, p1);
}
typedef void (*R8uVFn_00197224_1)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_00197224_1(void *fnptr, void * p0, void * p1)
{
    R8uVFn_00197224_1 fn = fnptr;
    fn(p0, p1);
}
typedef void (*R8uVFn_0019749c_1)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_0019749c_1(void *fnptr, void * p0, void * p1)
{
    R8uVFn_0019749c_1 fn = fnptr;
    fn(p0, p1);
}
typedef void (*R8uVFn_00197ec0_1)(void *, void *, u32, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_00197ec0_1(void *fnptr, void * p0, void * p1, u32 p2, void * p3)
{
    R8uVFn_00197ec0_1 fn = fnptr;
    fn(p0, p1, p2, p3);
}
typedef void (*R8uVFn_001980c4_1)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001980c4_1(void *fnptr, void * p0, void * p1)
{
    R8uVFn_001980c4_1 fn = fnptr;
    fn(p0, p1);
}
typedef u32 (*R8uVFn_001982cc_1)(void *);
static __inline__ __attribute__((unused)) u32 r8u_vcfn_001982cc_1(void *fnptr, void * p0)
{
    R8uVFn_001982cc_1 fn = fnptr;
    return fn(p0);
}
typedef void (*R8uVFn_00198558_1)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_00198558_1(void *fnptr, void * p0, void * p1)
{
    R8uVFn_00198558_1 fn = fnptr;
    fn(p0, p1);
}
typedef u32 (*R8uVFn_00198b44_1)(void *);
static __inline__ __attribute__((unused)) u32 r8u_vcfn_00198b44_1(void *fnptr, void * p0)
{
    R8uVFn_00198b44_1 fn = fnptr;
    return fn(p0);
}
typedef void (*R8uVFn_00198b44_2)(void *, void *, u32, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_00198b44_2(void *fnptr, void * p0, void * p1, u32 p2, void * p3)
{
    R8uVFn_00198b44_2 fn = fnptr;
    fn(p0, p1, p2, p3);
}
typedef void (*R8uVFn_00198e20_1)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_00198e20_1(void *fnptr, void * p0, void * p1)
{
    R8uVFn_00198e20_1 fn = fnptr;
    fn(p0, p1);
}
typedef float (*R8uVFn_00199da0_1)(void *);
static __inline__ __attribute__((unused)) float r8u_vcfn_00199da0_1(void *fnptr, void * p0)
{
    R8uVFn_00199da0_1 fn = fnptr;
    return fn(p0);
}
typedef float (*R8uVFn_00199e64_1)(void *);
static __inline__ __attribute__((unused)) float r8u_vcfn_00199e64_1(void *fnptr, void * p0)
{
    R8uVFn_00199e64_1 fn = fnptr;
    return fn(p0);
}
typedef void (*R8uVFn_0019a370_1)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_0019a370_1(void *fnptr, void * p0, void * p1)
{
    R8uVFn_0019a370_1 fn = fnptr;
    fn(p0, p1);
}
typedef u32 (*R8uVFn_0019a6a8_1)(void *);
static __inline__ __attribute__((unused)) u32 r8u_vcfn_0019a6a8_1(void *fnptr, void * p0)
{
    R8uVFn_0019a6a8_1 fn = fnptr;
    return fn(p0);
}
typedef float (*R8uVFn_0019a7a8_1)(void *);
static __inline__ __attribute__((unused)) float r8u_vcfn_0019a7a8_1(void *fnptr, void * p0)
{
    R8uVFn_0019a7a8_1 fn = fnptr;
    return fn(p0);
}
typedef float (*R8uVFn_0019a8a8_1)(void *);
static __inline__ __attribute__((unused)) float r8u_vcfn_0019a8a8_1(void *fnptr, void * p0)
{
    R8uVFn_0019a8a8_1 fn = fnptr;
    return fn(p0);
}
typedef float (*R8uVFn_0019a9a8_1)(void *);
static __inline__ __attribute__((unused)) float r8u_vcfn_0019a9a8_1(void *fnptr, void * p0)
{
    R8uVFn_0019a9a8_1 fn = fnptr;
    return fn(p0);
}
typedef float (*R8uVFn_0019ab14_1)(void *);
static __inline__ __attribute__((unused)) float r8u_vcfn_0019ab14_1(void *fnptr, void * p0)
{
    R8uVFn_0019ab14_1 fn = fnptr;
    return fn(p0);
}
typedef float (*R8uVFn_0019ae14_1)(void *);
static __inline__ __attribute__((unused)) float r8u_vcfn_0019ae14_1(void *fnptr, void * p0)
{
    R8uVFn_0019ae14_1 fn = fnptr;
    return fn(p0);
}
typedef float (*R8uVFn_0019af08_1)(void *);
static __inline__ __attribute__((unused)) float r8u_vcfn_0019af08_1(void *fnptr, void * p0)
{
    R8uVFn_0019af08_1 fn = fnptr;
    return fn(p0);
}
typedef void (*R8uVFn_0019affc_1)(void *, void *, u32);
static __inline__ __attribute__((unused)) void r8u_vcfn_0019affc_1(void *fnptr, void * p0, void * p1, u32 p2)
{
    R8uVFn_0019affc_1 fn = fnptr;
    fn(p0, p1, p2);
}
typedef float (*R8uVFn_0019affc_2)(void *);
static __inline__ __attribute__((unused)) float r8u_vcfn_0019affc_2(void *fnptr, void * p0)
{
    R8uVFn_0019affc_2 fn = fnptr;
    return fn(p0);
}
typedef void (*R8uVFn_0019affc_3)(void *, void *, u32);
static __inline__ __attribute__((unused)) void r8u_vcfn_0019affc_3(void *fnptr, void * p0, void * p1, u32 p2)
{
    R8uVFn_0019affc_3 fn = fnptr;
    fn(p0, p1, p2);
}
typedef float (*R8uVFn_0019affc_4)(void *);
static __inline__ __attribute__((unused)) float r8u_vcfn_0019affc_4(void *fnptr, void * p0)
{
    R8uVFn_0019affc_4 fn = fnptr;
    return fn(p0);
}
typedef float (*R8uVFn_0019b2d4_1)(void *);
static __inline__ __attribute__((unused)) float r8u_vcfn_0019b2d4_1(void *fnptr, void * p0)
{
    R8uVFn_0019b2d4_1 fn = fnptr;
    return fn(p0);
}
typedef float (*R8uVFn_0019b3d4_1)(void *);
static __inline__ __attribute__((unused)) float r8u_vcfn_0019b3d4_1(void *fnptr, void * p0)
{
    R8uVFn_0019b3d4_1 fn = fnptr;
    return fn(p0);
}
typedef u32 (*R8uVFn_0019b4c8_1)(void *);
static __inline__ __attribute__((unused)) u32 r8u_vcfn_0019b4c8_1(void *fnptr, void * p0)
{
    R8uVFn_0019b4c8_1 fn = fnptr;
    return fn(p0);
}
typedef void (*R8uVFn_0019bab0_1)(void *, void *, u32, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_0019bab0_1(void *fnptr, void * p0, void * p1, u32 p2, void * p3)
{
    R8uVFn_0019bab0_1 fn = fnptr;
    fn(p0, p1, p2, p3);
}
typedef void (*R8uVFn_0019bd68_1)(void *, void *, u32, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_0019bd68_1(void *fnptr, void * p0, void * p1, u32 p2, void * p3)
{
    R8uVFn_0019bd68_1 fn = fnptr;
    fn(p0, p1, p2, p3);
}
typedef void (*R8uVFn_0019c4a0_1)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_0019c4a0_1(void *fnptr, void * p0, void * p1)
{
    R8uVFn_0019c4a0_1 fn = fnptr;
    fn(p0, p1);
}
typedef void (*R8uVFn_0019c558_1)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_0019c558_1(void *fnptr, void * p0, void * p1)
{
    R8uVFn_0019c558_1 fn = fnptr;
    fn(p0, p1);
}
typedef void (*R8uVFn_0019c610_1)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_0019c610_1(void *fnptr, void * p0, void * p1)
{
    R8uVFn_0019c610_1 fn = fnptr;
    fn(p0, p1);
}
typedef u32 (*R8uVFn_0019c980_1)(void *);
static __inline__ __attribute__((unused)) u32 r8u_vcfn_0019c980_1(void *fnptr, void * p0)
{
    R8uVFn_0019c980_1 fn = fnptr;
    return fn(p0);
}
typedef u32 (*R8uVFn_0019c980_2)(void *);
static __inline__ __attribute__((unused)) u32 r8u_vcfn_0019c980_2(void *fnptr, void * p0)
{
    R8uVFn_0019c980_2 fn = fnptr;
    return fn(p0);
}
typedef u32 (*R8uVFn_0019ca40_1)(void *);
static __inline__ __attribute__((unused)) u32 r8u_vcfn_0019ca40_1(void *fnptr, void * p0)
{
    R8uVFn_0019ca40_1 fn = fnptr;
    return fn(p0);
}
typedef u32 (*R8uVFn_0019cab4_1)(void *);
static __inline__ __attribute__((unused)) u32 r8u_vcfn_0019cab4_1(void *fnptr, void * p0)
{
    R8uVFn_0019cab4_1 fn = fnptr;
    return fn(p0);
}
typedef u32 (*R8uVFn_0019cb28_1)(void *);
static __inline__ __attribute__((unused)) u32 r8u_vcfn_0019cb28_1(void *fnptr, void * p0)
{
    R8uVFn_0019cb28_1 fn = fnptr;
    return fn(p0);
}
typedef u32 (*R8uVFn_0019cdb4_1)(void *);
static __inline__ __attribute__((unused)) u32 r8u_vcfn_0019cdb4_1(void *fnptr, void * p0)
{
    R8uVFn_0019cdb4_1 fn = fnptr;
    return fn(p0);
}
typedef float (*R8uVFn_0019ce24_1)(void *, u32);
static __inline__ __attribute__((unused)) float r8u_vcfn_0019ce24_1(void *fnptr, void * p0, u32 p1)
{
    R8uVFn_0019ce24_1 fn = fnptr;
    return fn(p0, p1);
}
typedef void (*R8uVFn_0019ce24_2)(float, void *, u32);
static __inline__ __attribute__((unused)) void r8u_vcfn_0019ce24_2(void *fnptr, float p0, void * p1, u32 p2)
{
    R8uVFn_0019ce24_2 fn = fnptr;
    fn(p0, p1, p2);
}
typedef float (*R8uVFn_0019ce24_3)(void *, u32);
static __inline__ __attribute__((unused)) float r8u_vcfn_0019ce24_3(void *fnptr, void * p0, u32 p1)
{
    R8uVFn_0019ce24_3 fn = fnptr;
    return fn(p0, p1);
}
typedef void (*R8uVFn_0019ce24_4)(float, void *, u32);
static __inline__ __attribute__((unused)) void r8u_vcfn_0019ce24_4(void *fnptr, float p0, void * p1, u32 p2)
{
    R8uVFn_0019ce24_4 fn = fnptr;
    fn(p0, p1, p2);
}
typedef void (*R8uVFn_0019ce24_5)(float, void *, u32);
static __inline__ __attribute__((unused)) void r8u_vcfn_0019ce24_5(void *fnptr, float p0, void * p1, u32 p2)
{
    R8uVFn_0019ce24_5 fn = fnptr;
    fn(p0, p1, p2);
}
typedef u32 (*R8uVFn_0019d6cc_1)(void *, u32, void *);
static __inline__ __attribute__((unused)) u32 r8u_vcfn_0019d6cc_1(void *fnptr, void * p0, u32 p1, void * p2)
{
    R8uVFn_0019d6cc_1 fn = fnptr;
    return fn(p0, p1, p2);
}
typedef void (*R8uVFn_0019dafc_1)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_0019dafc_1(void *fnptr, void * p0, void * p1)
{
    R8uVFn_0019dafc_1 fn = fnptr;
    fn(p0, p1);
}
typedef u32 (*R8uVFn_0019df58_1)(void);
static __inline__ __attribute__((unused)) u32 r8u_vcfn_0019df58_1(void *fnptr)
{
    R8uVFn_0019df58_1 fn = fnptr;
    return fn();
}
typedef u32 (*R8uVFn_0019e074_1)(void);
static __inline__ __attribute__((unused)) u32 r8u_vcfn_0019e074_1(void *fnptr)
{
    R8uVFn_0019e074_1 fn = fnptr;
    return fn();
}
typedef void (*R8uVFn_0019e234_1)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_0019e234_1(void *fnptr, void * p0, void * p1)
{
    R8uVFn_0019e234_1 fn = fnptr;
    fn(p0, p1);
}
typedef void (*R8uVFn_0019e2ec_1)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_0019e2ec_1(void *fnptr, void * p0, void * p1)
{
    R8uVFn_0019e2ec_1 fn = fnptr;
    fn(p0, p1);
}
typedef u32 (*R8uVFn_0019f24c_1)(void *);
static __inline__ __attribute__((unused)) u32 r8u_vcfn_0019f24c_1(void *fnptr, void * p0)
{
    R8uVFn_0019f24c_1 fn = fnptr;
    return fn(p0);
}
typedef float (*R8uVFn_0019f61c_1)(void *);
static __inline__ __attribute__((unused)) float r8u_vcfn_0019f61c_1(void *fnptr, void * p0)
{
    R8uVFn_0019f61c_1 fn = fnptr;
    return fn(p0);
}
typedef float (*R8uVFn_0019f61c_2)(void *);
static __inline__ __attribute__((unused)) float r8u_vcfn_0019f61c_2(void *fnptr, void * p0)
{
    R8uVFn_0019f61c_2 fn = fnptr;
    return fn(p0);
}
typedef u32 (*R8uVFn_0019f744_1)(void *);
static __inline__ __attribute__((unused)) u32 r8u_vcfn_0019f744_1(void *fnptr, void * p0)
{
    R8uVFn_0019f744_1 fn = fnptr;
    return fn(p0);
}
typedef u32 (*R8uVFn_0019f744_2)(void *);
static __inline__ __attribute__((unused)) u32 r8u_vcfn_0019f744_2(void *fnptr, void * p0)
{
    R8uVFn_0019f744_2 fn = fnptr;
    return fn(p0);
}
typedef u32 (*R8uVFn_0019f930_1)(void *);
static __inline__ __attribute__((unused)) u32 r8u_vcfn_0019f930_1(void *fnptr, void * p0)
{
    R8uVFn_0019f930_1 fn = fnptr;
    return fn(p0);
}
typedef void (*R8uVFn_001a0070_1)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a0070_1(void *fnptr, void * p0, void * p1)
{
    R8uVFn_001a0070_1 fn = fnptr;
    fn(p0, p1);
}
typedef void (*R8uVFn_001a03e8_1)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a03e8_1(void *fnptr, void * p0, void * p1)
{
    R8uVFn_001a03e8_1 fn = fnptr;
    fn(p0, p1);
}
typedef void (*R8uVFn_001a04f0_1)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a04f0_1(void *fnptr, void * p0, void * p1)
{
    R8uVFn_001a04f0_1 fn = fnptr;
    fn(p0, p1);
}
typedef void (*R8uVFn_001a0648_1)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a0648_1(void *fnptr, void * p0, void * p1)
{
    R8uVFn_001a0648_1 fn = fnptr;
    fn(p0, p1);
}
typedef u32 (*R8uVFn_001a10a0_1)(void *, void *);
static __inline__ __attribute__((unused)) u32 r8u_vcfn_001a10a0_1(void *fnptr, void * p0, void * p1)
{
    R8uVFn_001a10a0_1 fn = fnptr;
    return fn(p0, p1);
}
typedef u32 (*R8uVFn_001a1614_1)(void *, u32);
static __inline__ __attribute__((unused)) u32 r8u_vcfn_001a1614_1(void *fnptr, void * p0, u32 p1)
{
    R8uVFn_001a1614_1 fn = fnptr;
    return fn(p0, p1);
}
typedef void (*R8uVFn_001a31c8_1)(void *, u32);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a31c8_1(void *fnptr, void * p0, u32 p1)
{
    R8uVFn_001a31c8_1 fn = fnptr;
    fn(p0, p1);
}
typedef void (*R8uVFn_001a31c8_2)(void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a31c8_2(void *fnptr, void * p0)
{
    R8uVFn_001a31c8_2 fn = fnptr;
    fn(p0);
}
typedef void (*R8uVFn_001a31c8_3)(void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a31c8_3(void *fnptr, void * p0)
{
    R8uVFn_001a31c8_3 fn = fnptr;
    fn(p0);
}
typedef void (*R8uVFn_001a3414_1)(void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a3414_1(void *fnptr, void * p0)
{
    R8uVFn_001a3414_1 fn = fnptr;
    fn(p0);
}
typedef void (*R8uVFn_001a3414_2)(void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a3414_2(void *fnptr, void * p0)
{
    R8uVFn_001a3414_2 fn = fnptr;
    fn(p0);
}
typedef void (*R8uVFn_001a36a4_1)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a36a4_1(void *fnptr, void * p0, void * p1)
{
    R8uVFn_001a36a4_1 fn = fnptr;
    fn(p0, p1);
}
typedef void (*R8uVFn_001a3a38_1)(void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a3a38_1(void *fnptr, void * p0)
{
    R8uVFn_001a3a38_1 fn = fnptr;
    fn(p0);
}
typedef void (*R8uVFn_001a3a38_2)(void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a3a38_2(void *fnptr, void * p0)
{
    R8uVFn_001a3a38_2 fn = fnptr;
    fn(p0);
}
typedef void (*R8uVFn_001a3a38_3)(void *, void *, u32, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a3a38_3(void *fnptr, void * p0, void * p1, u32 p2, void * p3)
{
    R8uVFn_001a3a38_3 fn = fnptr;
    fn(p0, p1, p2, p3);
}
typedef void (*R8uVFn_001a3c80_1)(void *, void *, u32, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a3c80_1(void *fnptr, void * p0, void * p1, u32 p2, void * p3)
{
    R8uVFn_001a3c80_1 fn = fnptr;
    fn(p0, p1, p2, p3);
}
typedef void (*R8uVFn_001a3f7c_1)(void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a3f7c_1(void *fnptr, void * p0)
{
    R8uVFn_001a3f7c_1 fn = fnptr;
    fn(p0);
}
typedef void (*R8uVFn_001a3f7c_2)(void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a3f7c_2(void *fnptr, void * p0)
{
    R8uVFn_001a3f7c_2 fn = fnptr;
    fn(p0);
}
typedef void (*R8uVFn_001a3f7c_3)(void *, void *, u32, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a3f7c_3(void *fnptr, void * p0, void * p1, u32 p2, void * p3)
{
    R8uVFn_001a3f7c_3 fn = fnptr;
    fn(p0, p1, p2, p3);
}
typedef void (*R8uVFn_001a41c4_1)(void *, void *, u32, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a41c4_1(void *fnptr, void * p0, void * p1, u32 p2, void * p3)
{
    R8uVFn_001a41c4_1 fn = fnptr;
    fn(p0, p1, p2, p3);
}
typedef void (*R8uVFn_001a41c4_2)(void *, void *, u32, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a41c4_2(void *fnptr, void * p0, void * p1, u32 p2, void * p3)
{
    R8uVFn_001a41c4_2 fn = fnptr;
    fn(p0, p1, p2, p3);
}
typedef void (*R8uVFn_001a41c4_3)(void *, void *, u32, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a41c4_3(void *fnptr, void * p0, void * p1, u32 p2, void * p3)
{
    R8uVFn_001a41c4_3 fn = fnptr;
    fn(p0, p1, p2, p3);
}
typedef void (*R8uVFn_001a41c4_4)(void *, void *, u32, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a41c4_4(void *fnptr, void * p0, void * p1, u32 p2, void * p3)
{
    R8uVFn_001a41c4_4 fn = fnptr;
    fn(p0, p1, p2, p3);
}
typedef void (*R8uVFn_001a41c4_5)(void *, void *, u32, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a41c4_5(void *fnptr, void * p0, void * p1, u32 p2, void * p3)
{
    R8uVFn_001a41c4_5 fn = fnptr;
    fn(p0, p1, p2, p3);
}
typedef void (*R8uVFn_001a41c4_6)(void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a41c4_6(void *fnptr, void * p0)
{
    R8uVFn_001a41c4_6 fn = fnptr;
    fn(p0);
}
typedef void (*R8uVFn_001a41c4_7)(void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a41c4_7(void *fnptr, void * p0)
{
    R8uVFn_001a41c4_7 fn = fnptr;
    fn(p0);
}
typedef void (*R8uVFn_001a41c4_8)(void *, u32);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a41c4_8(void *fnptr, void * p0, u32 p1)
{
    R8uVFn_001a41c4_8 fn = fnptr;
    fn(p0, p1);
}
typedef void (*R8uVFn_001a4eb0_1)(void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a4eb0_1(void *fnptr, void * p0)
{
    R8uVFn_001a4eb0_1 fn = fnptr;
    fn(p0);
}
typedef void (*R8uVFn_001a4eb0_2)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a4eb0_2(void *fnptr, void * p0, void * p1)
{
    R8uVFn_001a4eb0_2 fn = fnptr;
    fn(p0, p1);
}
typedef void (*R8uVFn_001a4f34_1)(void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a4f34_1(void *fnptr, void * p0)
{
    R8uVFn_001a4f34_1 fn = fnptr;
    fn(p0);
}
typedef void (*R8uVFn_001a4f34_2)(void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a4f34_2(void *fnptr, void * p0)
{
    R8uVFn_001a4f34_2 fn = fnptr;
    fn(p0);
}
typedef void (*R8uVFn_001a4f34_3)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a4f34_3(void *fnptr, void * p0, void * p1)
{
    R8uVFn_001a4f34_3 fn = fnptr;
    fn(p0, p1);
}
typedef void (*R8uVFn_001a50b4_1)(void *, u32, u32, void *, u32, u32);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a50b4_1(void *fnptr, void * p0, u32 p1, u32 p2, void * p3, u32 p4, u32 p5)
{
    R8uVFn_001a50b4_1 fn = fnptr;
    fn(p0, p1, p2, p3, p4, p5);
}
typedef void (*R8uVFn_001a532c_1)(void *, u32, u32, void *, void *, u32);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a532c_1(void *fnptr, void * p0, u32 p1, u32 p2, void * p3, void * p4, u32 p5)
{
    R8uVFn_001a532c_1 fn = fnptr;
    fn(p0, p1, p2, p3, p4, p5);
}
typedef void (*R8uVFn_001a532c_2)(void *, u32, u32, void *, void *, u32);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a532c_2(void *fnptr, void * p0, u32 p1, u32 p2, void * p3, void * p4, u32 p5)
{
    R8uVFn_001a532c_2 fn = fnptr;
    fn(p0, p1, p2, p3, p4, p5);
}
typedef u32 (*R8uVFn_001a55d0_1)(void *);
static __inline__ __attribute__((unused)) u32 r8u_vcfn_001a55d0_1(void *fnptr, void * p0)
{
    R8uVFn_001a55d0_1 fn = fnptr;
    return fn(p0);
}
typedef void (*R8uVFn_001a5654_1)(void *, u32, u32, void *, u32, u32);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a5654_1(void *fnptr, void * p0, u32 p1, u32 p2, void * p3, u32 p4, u32 p5)
{
    R8uVFn_001a5654_1 fn = fnptr;
    fn(p0, p1, p2, p3, p4, p5);
}
typedef void (*R8uVFn_001a5654_2)(void *, u32, u32, void *, void *, u32);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a5654_2(void *fnptr, void * p0, u32 p1, u32 p2, void * p3, void * p4, u32 p5)
{
    R8uVFn_001a5654_2 fn = fnptr;
    fn(p0, p1, p2, p3, p4, p5);
}
typedef void (*R8uVFn_001a5654_3)(void *, u32, u32, void *, void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a5654_3(void *fnptr, void * p0, u32 p1, u32 p2, void * p3, void * p4, void * p5)
{
    R8uVFn_001a5654_3 fn = fnptr;
    fn(p0, p1, p2, p3, p4, p5);
}
typedef void (*R8uVFn_001a5654_4)(void *, u32, u32, void *, void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a5654_4(void *fnptr, void * p0, u32 p1, u32 p2, void * p3, void * p4, void * p5)
{
    R8uVFn_001a5654_4 fn = fnptr;
    fn(p0, p1, p2, p3, p4, p5);
}
typedef void (*R8uVFn_001a5654_5)(void *, u32, u32, void *, void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a5654_5(void *fnptr, void * p0, u32 p1, u32 p2, void * p3, void * p4, void * p5)
{
    R8uVFn_001a5654_5 fn = fnptr;
    fn(p0, p1, p2, p3, p4, p5);
}
typedef void (*R8uVFn_001a5e58_1)(void *, u32, u32, void *, void *, u32);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a5e58_1(void *fnptr, void * p0, u32 p1, u32 p2, void * p3, void * p4, u32 p5)
{
    R8uVFn_001a5e58_1 fn = fnptr;
    fn(p0, p1, p2, p3, p4, p5);
}
typedef void (*R8uVFn_001a5e58_2)(void *, u32, u32, void *, void *, u32);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a5e58_2(void *fnptr, void * p0, u32 p1, u32 p2, void * p3, void * p4, u32 p5)
{
    R8uVFn_001a5e58_2 fn = fnptr;
    fn(p0, p1, p2, p3, p4, p5);
}
typedef void (*R8uVFn_001a61c0_1)(void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a61c0_1(void *fnptr, void * p0)
{
    R8uVFn_001a61c0_1 fn = fnptr;
    fn(p0);
}
typedef void (*R8uVFn_001a61c0_2)(void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a61c0_2(void *fnptr, void * p0)
{
    R8uVFn_001a61c0_2 fn = fnptr;
    fn(p0);
}
typedef void (*R8uVFn_001a6334_1)(void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a6334_1(void *fnptr, void * p0)
{
    R8uVFn_001a6334_1 fn = fnptr;
    fn(p0);
}
typedef void (*R8uVFn_001a6334_2)(void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a6334_2(void *fnptr, void * p0)
{
    R8uVFn_001a6334_2 fn = fnptr;
    fn(p0);
}
typedef void (*R8uVFn_001a7bb0_1)(void *, void *, u32);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a7bb0_1(void *fnptr, void * p0, void * p1, u32 p2)
{
    R8uVFn_001a7bb0_1 fn = fnptr;
    fn(p0, p1, p2);
}
typedef void (*R8uVFn_001a7bb0_2)(void *, void *, u32);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a7bb0_2(void *fnptr, void * p0, void * p1, u32 p2)
{
    R8uVFn_001a7bb0_2 fn = fnptr;
    fn(p0, p1, p2);
}
typedef void (*R8uVFn_001a80a0_1)(void *, u32, u32, void *, u32, u32);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a80a0_1(void *fnptr, void * p0, u32 p1, u32 p2, void * p3, u32 p4, u32 p5)
{
    R8uVFn_001a80a0_1 fn = fnptr;
    fn(p0, p1, p2, p3, p4, p5);
}
typedef void (*R8uVFn_001a8200_1)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a8200_1(void *fnptr, void * p0, void * p1)
{
    R8uVFn_001a8200_1 fn = fnptr;
    fn(p0, p1);
}
typedef void (*R8uVFn_001a82a8_1)(void *, u32, u32, void *, void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a82a8_1(void *fnptr, void * p0, u32 p1, u32 p2, void * p3, void * p4, void * p5)
{
    R8uVFn_001a82a8_1 fn = fnptr;
    fn(p0, p1, p2, p3, p4, p5);
}
typedef void (*R8uVFn_001a82a8_3)(void *, u32);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a82a8_3(void *fnptr, void * p0, u32 p1)
{
    R8uVFn_001a82a8_3 fn = fnptr;
    fn(p0, p1);
}
typedef void (*R8uVFn_001a82a8_2)(void *, u32, u32, void *, void *, u32);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a82a8_2(void *fnptr, void * p0, u32 p1, u32 p2, void * p3, void * p4, u32 p5)
{
    R8uVFn_001a82a8_2 fn = fnptr;
    fn(p0, p1, p2, p3, p4, p5);
}
typedef void (*R8uVFn_001a8618_1)(void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a8618_1(void *fnptr, void * p0)
{
    R8uVFn_001a8618_1 fn = fnptr;
    fn(p0);
}
typedef void (*R8uVFn_001a8618_2)(void *, u32, u32, void *, void *, u32);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a8618_2(void *fnptr, void * p0, u32 p1, u32 p2, void * p3, void * p4, u32 p5)
{
    R8uVFn_001a8618_2 fn = fnptr;
    fn(p0, p1, p2, p3, p4, p5);
}
typedef void (*R8uVFn_001a8618_3)(void *, u32, u32, void *, void *, u32);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a8618_3(void *fnptr, void * p0, u32 p1, u32 p2, void * p3, void * p4, u32 p5)
{
    R8uVFn_001a8618_3 fn = fnptr;
    fn(p0, p1, p2, p3, p4, p5);
}
typedef void (*R8uVFn_001a8618_4)(void *, u32, u32, void *, void *, u32);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a8618_4(void *fnptr, void * p0, u32 p1, u32 p2, void * p3, void * p4, u32 p5)
{
    R8uVFn_001a8618_4 fn = fnptr;
    fn(p0, p1, p2, p3, p4, p5);
}
typedef void (*R8uVFn_001a8618_5)(void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a8618_5(void *fnptr, void * p0)
{
    R8uVFn_001a8618_5 fn = fnptr;
    fn(p0);
}
typedef void (*R8uVFn_001a92f8_1)(void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a92f8_1(void *fnptr, void * p0)
{
    R8uVFn_001a92f8_1 fn = fnptr;
    fn(p0);
}
typedef void (*R8uVFn_001a92f8_2)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a92f8_2(void *fnptr, void * p0, void * p1)
{
    R8uVFn_001a92f8_2 fn = fnptr;
    fn(p0, p1);
}
typedef float (*R8uVFn_001a988c_1)(void *);
static __inline__ __attribute__((unused)) float r8u_vcfn_001a988c_1(void *fnptr, void * p0)
{
    R8uVFn_001a988c_1 fn = fnptr;
    return fn(p0);
}
typedef float (*R8uVFn_001a988c_2)(void *);
static __inline__ __attribute__((unused)) float r8u_vcfn_001a988c_2(void *fnptr, void * p0)
{
    R8uVFn_001a988c_2 fn = fnptr;
    return fn(p0);
}
typedef float (*R8uVFn_001a988c_3)(void *);
static __inline__ __attribute__((unused)) float r8u_vcfn_001a988c_3(void *fnptr, void * p0)
{
    R8uVFn_001a988c_3 fn = fnptr;
    return fn(p0);
}
typedef float (*R8uVFn_001a988c_4)(void *);
static __inline__ __attribute__((unused)) float r8u_vcfn_001a988c_4(void *fnptr, void * p0)
{
    R8uVFn_001a988c_4 fn = fnptr;
    return fn(p0);
}
typedef u32 (*R8uVFn_001a9b38_1)(void *);
static __inline__ __attribute__((unused)) u32 r8u_vcfn_001a9b38_1(void *fnptr, void * p0)
{
    R8uVFn_001a9b38_1 fn = fnptr;
    return fn(p0);
}
typedef float (*R8uVFn_001a9d40_1)(void *);
static __inline__ __attribute__((unused)) float r8u_vcfn_001a9d40_1(void *fnptr, void * p0)
{
    R8uVFn_001a9d40_1 fn = fnptr;
    return fn(p0);
}
typedef float (*R8uVFn_001a9e38_1)(void *);
static __inline__ __attribute__((unused)) float r8u_vcfn_001a9e38_1(void *fnptr, void * p0)
{
    R8uVFn_001a9e38_1 fn = fnptr;
    return fn(p0);
}
typedef void (*R8uVFn_001aa57c_1)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001aa57c_1(void *fnptr, void * p0, void * p1)
{
    R8uVFn_001aa57c_1 fn = fnptr;
    fn(p0, p1);
}
typedef void (*R8uVFn_001aa690_1)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001aa690_1(void *fnptr, void * p0, void * p1)
{
    R8uVFn_001aa690_1 fn = fnptr;
    fn(p0, p1);
}
typedef void (*R8uVFn_001aa690_2)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001aa690_2(void *fnptr, void * p0, void * p1)
{
    R8uVFn_001aa690_2 fn = fnptr;
    fn(p0, p1);
}
typedef void (*R8uVFn_001aab0c_1)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001aab0c_1(void *fnptr, void * p0, void * p1)
{
    R8uVFn_001aab0c_1 fn = fnptr;
    fn(p0, p1);
}
typedef void (*R8uVFn_001aab0c_2)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001aab0c_2(void *fnptr, void * p0, void * p1)
{
    R8uVFn_001aab0c_2 fn = fnptr;
    fn(p0, p1);
}
typedef void (*R8uVFn_001aabe4_1)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001aabe4_1(void *fnptr, void * p0, void * p1)
{
    R8uVFn_001aabe4_1 fn = fnptr;
    fn(p0, p1);
}
typedef void (*R8uVFn_001aacec_1)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001aacec_1(void *fnptr, void * p0, void * p1)
{
    R8uVFn_001aacec_1 fn = fnptr;
    fn(p0, p1);
}
typedef void (*R8uVFn_001aacec_2)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001aacec_2(void *fnptr, void * p0, void * p1)
{
    R8uVFn_001aacec_2 fn = fnptr;
    fn(p0, p1);
}
typedef void (*R8uVFn_001aacec_3)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001aacec_3(void *fnptr, void * p0, void * p1)
{
    R8uVFn_001aacec_3 fn = fnptr;
    fn(p0, p1);
}
typedef void (*R8uVFn_001aaf20_1)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001aaf20_1(void *fnptr, void * p0, void * p1)
{
    R8uVFn_001aaf20_1 fn = fnptr;
    fn(p0, p1);
}
typedef void (*R8uVFn_001aaf20_2)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001aaf20_2(void *fnptr, void * p0, void * p1)
{
    R8uVFn_001aaf20_2 fn = fnptr;
    fn(p0, p1);
}
typedef void (*R8uVFn_001ab890_1)(void *, void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001ab890_1(void *fnptr, void * p0, void * p1)
{
    R8uVFn_001ab890_1 fn = fnptr;
    fn(p0, p1);
}
typedef void (*R8uVFn_001abc78_1)(void *, u32);
static __inline__ __attribute__((unused)) void r8u_vcfn_001abc78_1(void *fnptr, void * p0, u32 p1)
{
    R8uVFn_001abc78_1 fn = fnptr;
    fn(p0, p1);
}

void r8u_fn_00184264(R8uV00184264_1 * value, u32 value2);
void r8u_fn_00184708(R8uV00184708_1 * value, u32 value2);
void r8u_fn_00184898(R8uV00184898_1 * value, u32 value2);
void r8u_fn_00184bb8(R8uV00184bb8_1 * value, u32 value2);
void r8u_fn_00184f44(R8uV00184f44_0 * value, R8uV00184f44_x * other, u32 value3);
void r8u_fn_00184fbc(R3PmfObject *self, const R3PmfTarget *target, u32 arg);
u32 r8u_fn_00184ff8(s32 value, u32 value2, u32 value3, u32 value4);
void r8u_fn_00185060(float value, float value2, R8uV00185060_0 * value3);
void r8u_fn_00185264(R8uV00185264_0 * value, R8uV00185264_1 * value2);
void r8u_fn_00185314(R8uV00185314_0 * value);
void r8u_fn_0018570c(u8 * self, u8 * other);
void r8u_fn_00185764(u32 value, u32 value2, u32 value3, u32 value4);
void r8u_fn_001857d0(u8 * self, u8 * other);
void r8u_fn_00185824(u32 value, u32 value2, u32 value3, u32 value4);
void r8u_fn_0018591c(u32 value, u32 value2, s32 value3, R8uV0018591c_0 * fourth);
void r8u_fn_001859a8(R8uV001859a8_0 * value, R8uV001859a8_0 * value2);
void r8u_fn_001859ec(R8uV001859ec_0 * self);
void r8u_fn_00185b34(R8uV00185b34_0 * self);
void r8u_fn_00186220(R8uV00186220_0 * value, R8uV00186220_1 * other);
void r8u_fn_00186314(R8uV00186314_0 * value);
void r8u_fn_00186428(R8uV00186428_0 * value);
void r8u_fn_001864ac(R8uV001864ac_0 * value, u8 * other);
void r8u_fn_00186558(R8uV00186558_0 * value, u8 * other);
void r8u_fn_001865f8(R8uV001865f8_0 * value, u32 value2);
void r8u_fn_001867a8(R8uV001867a8_0 * value, u32 value2);
void r8u_fn_00186b30(u32 * self, u32 value2, s32 value3, R8uV00186b30_1 * fourth);
void r8u_fn_00186cf0(u32 * self, u32 value2, s32 value3, R8uV00186cf0_1 * fourth);
void r8u_fn_00186ea8(void * self, u8 * other);
void r8u_fn_00186f30(u32 * self, u32 value2, s32 value3, R8uV00186f30_1 * fourth);
void r8u_fn_001870e0(R8uV001870e0_1 * self, u8 * other);
void r8u_fn_00187218(u32 * self, u32 value2, s32 value3, R8uV00187218_2 * fourth);
void r8u_fn_0018753c(u32 * self, u32 value2, s32 value3, R8uV0018753c_2 * fourth);
void r8u_fn_00187db4(u32 * self, u32 value2, s32 value3, R8uV00187db4_1 * fourth);
void r8u_fn_00187f40(u32 * self, u32 value2, s32 value3, R8uV00187f40_3 * fourth);
void r8u_fn_00188440(u32 * self, u32 value2, s32 value3, R8uV00188440_3 * fourth);
void r8u_fn_00188538(u32 * self, u32 value2, s32 value3, R8uV00188538_3 * fourth);
void r8u_fn_00188c60(u32 * self, u32 value2, s32 value3, R8uV00188c60_1 * fourth);
void r8u_fn_001893dc(R8uV001893dc_0 * self);
void r8u_fn_00189484(R8uV00189484_0 * self);
void r8u_fn_00189a18(R3PmfObject *self, const R3PmfTarget *target, u32 arg);
u32 r8u_fn_00189a54(s32 value, u32 value2, u32 value3);
s32 r8u_fn_00189b58(void * value, s32 value2);
void r8u_fn_00189c1c(float value, R8uV00189c1c_0 * value2);
void r8u_fn_00189db8(R8uV00189db8_0 * value);
void r8u_fn_00189f5c(R8uV00189f5c_2 * value, R8uV00189f5c_2 * value2);
void r8u_fn_0018a210(u8 * self, u8 * other);
void r8u_fn_0018a268(void * value, R8uV0018a268_0 * other);
void r8u_fn_0018a2f4(u32 value, u32 value2, s32 value3, u32 value4);
void r8u_fn_0018a358(void * self, u32 value2, u32 value3, R8uV0018a358_0 * fourth);
void r8u_fn_0018a41c(void * value, u8 * other);
void r8u_fn_0018adc8(u32 * self, u32 value2, s32 value3, R8uV0018adc8_1 * fourth);
void r8u_fn_0018af54(u32 * self, u32 value2, s32 value3, R8uV0018af54_3 * fourth);
void r8u_fn_0018b454(u32 * self, u32 value2, s32 value3, R8uV0018b454_3 * fourth);
void r8u_fn_0018b54c(u32 * self, u32 value2, s32 value3, R8uV0018b54c_3 * fourth);
void r8u_fn_0018bc74(u32 * self, u32 value2, s32 value3, R8uV0018bc74_1 * fourth);
void r8u_fn_0018c190(R8uV0018c190_0 * self);
void r8u_fn_0018c720(R8uV0018c720_0 * self);
s32 r8u_fn_0018ca1c(R8uV0018ca1c_1 * value);
void r8u_fn_0018cd6c(R8uV0018cd6c_0 * value, u32 value2);
void r8u_fn_0018cf2c(R8uV0018cf2c_0 * self);
void r8u_fn_0018cffc(R8uV0018cffc_0 * self);
u32 r8u_fn_0018d140(R8uV0018d140_0 * self);
u32 r8u_fn_0018d2e8(R8uV0018d2e8_0 * self);
void r8u_fn_0018d794(R8uV0018d794_0 * self);
void r8u_fn_0018da80(R8uV0018da80_0 * self);
void r8u_fn_0018db10(R8uV0018db10_0 * self);
void r8u_fn_0018db54(R8uV0018db54_0 * self);
void r8u_fn_0018db98(R8uV0018db98_0 * value, u32 value2, float fvalue3);
void r8u_fn_0018ddec(R8uV0018ddec_0 * self);
void r8u_fn_0018de44(R8uV0018de44_0 * self);
u32 r8u_fn_0018dec4(R8uV0018dec4_1 * self, u32 value2);
void r8u_fn_0018e008(R8uV0018e008_0 * self);
void r8u_fn_0018e18c(R8uV0018e18c_0 * self);
void r8u_fn_0018e1a8(R8uV0018e1a8_0 * self);
void r8u_fn_0018e320(R8uV0018e320_0 * value, u32 value2);
void r8u_fn_0018e61c(R8uV0018e61c_0 * value, s32 value2);
void r8u_fn_0018e9ec(u32 value, R8uV0018e9ec_x * other);
void r8u_fn_0018eaa4(R8uV0018eaa4_0 * value, u32 value2);
void r8u_fn_0018efc0(R8uV0018efc0_0 * self);
void r8u_fn_0018f278(R3PmfObject *self, const R3PmfTarget *target, u32 arg);
void r8u_fn_0018f2b4(R8uV0018f2b4_0 * value, R8uV0018f2b4_0 * value2);
void r8u_fn_0018f4ec(R8uV0018f4ec_0 * value, u8 * other);
void r8u_fn_0018f6c4(R8uV0018f6c4_1 * value, u32 value2);
void r8u_fn_0018fb3c(u32 value, R8uV0018fb3c_x * other);
void r8u_fn_0018fdec(R8uV0018fdec_0 * self, u32 value2);
void r8u_fn_0018fe5c(R8uV0018fe5c_0 * self, u32 value2);
void r8u_fn_0018ffcc(R8uV0018ffcc_0 * self);
void r8u_fn_00190660(R8uV00190660_0 * self);
void r8u_fn_001906bc(R8uV001906bc_0 * self);
void r8u_fn_00190994(u32 * self, u32 value2, s32 value3, u32 value4);
void r8u_fn_00190b6c(void * value, u32 value2);
void r8u_fn_00190c80(u32 * self, u32 value2, s32 value3, u32 value4);
void r8u_fn_00190e6c(R8uV00190e6c_0 * self);
void r8u_fn_00190fd4(R8uV00190fd4_0 * self);
void r8u_fn_0019101c(R8uV0019101c_0 * self);
void r8u_fn_00191064(float value_f, float value2_f, float value3_f, float value4_f, R8uV00191064_0 * value5);
void r8u_fn_001910fc(R3PmfObject *self, const R3PmfTarget *target, u32 arg);
void r8u_fn_00191138(R8uV00191138_0 * value, R8uV00191138_0 * value2);
void r8u_fn_001915d4(u32 * self, u32 value2, s32 value3, R8uV001915d4_0 * fourth);
void r8u_fn_00191730(R8uV00191730_0 * self);
void r8u_fn_0019174c(R8uV0019174c_0 * self);
void r8u_fn_00191794(R8uV00191794_0 * self);
void r8u_fn_00191db0(R8uV00191db0_0 * value, u32 value2);
void r8u_fn_00191ea0(R3PmfObject *self, const R3PmfTarget *target, u32 arg);
void r8u_fn_00191ee4(R8uV00191ee4_0 * value, R8uV00191ee4_0 * value2);
void r8u_fn_001926dc(R8uV001926dc_0 * value, void * value2, R8uV001926dc_1 * third, R8uV001926dc_1 * fourth);
void r8u_fn_00192cbc(R8uV00192cbc_0 * value);
void r8u_fn_00192df4(R8uV00192df4_1 * self, u32 value2, s32 value3, u32 value4);
void r8u_fn_00192f6c(R8uV00192f6c_0 * self, u32 value2, s32 value3, u32 value4);
void r8u_fn_00193034(R8uV00193034_2 * value, R8uV00193034_6 * other, u32 value3_word);
void r8u_fn_001936ac(u32 value, u32 value2, s32 value3, R8uV001936ac_1 * value4);
void r8u_fn_00193794(u32 value);
void r8u_fn_0019396c(R8uV0019396c_0 * self);
void r8u_fn_00193a4c(R8uV00193a4c_0 * self);
void r8u_fn_00193b2c(R8uV00193b2c_0 * self);
u32 r8u_fn_00193c1c(R8uV00193c1c_0 * value, u32 value2, u32 value3);
void r8u_fn_00193d38(R8uV00193d38_1 * value, R8uV00193d38_3 * value2);
void r8u_fn_00194560(R8uV00194560_0 * self);
void r8u_fn_0019465c(R8uV0019465c_0 * self);
void r8u_fn_00194838(R8uV00194838_1 * value, void *object2);
void r8u_fn_00194b70(R8uV00194b70_1 * value, u32 value2);
void r8u_fn_00194cf4(R8uV00194cf4_0 * self);
void r8u_fn_00195214(R8uV00195214_1 * value, R8uV00195214_x * other, float fvalue3);
void r8u_fn_001954e0(u32 value, R8uV001954e0_x * other, float fvalue3);
void r8u_fn_00195708(R3PmfObject *self, const R3PmfTarget *target, u32 arg);
void r8u_fn_00195744(R8uV00195744_0 * value, R8uV00195744_0 * value2);
void r8u_fn_00195f08(u32 value, R8uV00195f08_x * other);
void r8u_fn_00195fc0(u32 * self, u8 * other);
void r8u_fn_00196048(R8uV00196048_3 * value, u32 value2);
void r8u_fn_001962a0(R8uV001962a0_0 * self);
void r8u_fn_00196300(R8uV00196300_0 * self);
void r8u_fn_00196540(R8uV00196540_0 * self);
void r8u_fn_00196660(u32 value);
void r8u_fn_00196930(R8uV00196930_0 * self);
void r8u_fn_00196984(R8uV00196984_0 * self);
void r8u_fn_00196a2c(R3PmfObject *self, const R3PmfTarget *target, u32 arg);
void r8u_fn_00196a68(R8uV00196a68_0 * value, R8uV00196a68_0 * value2);
void r8u_fn_00196d34(float value, float value2, u32 value3, u8 * fourth, u8 * arg_ptr_4);
void r8u_fn_00196fe8(R8uV00196fe8_0 * self);
void r8u_fn_00197004(R8uV00197004_0 * self);
void r8u_fn_00197224(R8uV00197224_0 * self);
void r8u_fn_0019749c(s32 value, R8uV0019749c_x * other, float fvalue3);
void r8u_fn_00197b20(R8uV00197b20_0 * value);
void r8u_fn_00197bcc(R8uV00197bcc_0 * self);
void r8u_fn_00197c2c(R8uV00197c2c_0 * self);
void r8u_fn_00197d6c(u32 value, u32 value2, s32 value3, s32 value4);
u32 r8u_fn_00197ec0(R8uV00197ec0_2 * value);
void r8u_fn_001980c4(R8uV001980c4_0 * self);
void r8u_fn_001982cc(R8uV001982cc_x * self, u32 value2);
void r8u_fn_00198558(R8uV00198558_0 * self);
void r8u_fn_001986e0(R8uV001986e0_0 * self, u32 value2, s32 value3, u32 value4, u32 value5);
void r8u_fn_00198884(R8uV00198884_0 * self, u32 value2, s32 value3, u32 value4, u32 value5);
void r8u_fn_00198900(R8uV00198900_0 * self, u32 value2, s32 value3, u32 value4, u32 value5);
u32 r8u_fn_00198b44(R8uV00198b44_2 * self, u32 value2, u32 value3);
void r8u_fn_00198e20(u32 value, u32 value2, s32 value3, R8uV00198e20_2 * value4);
void r8u_fn_001992b4(s32 value);
void r8u_fn_001995d4(R3PmfObject *self, const R3PmfTarget *target, u32 arg);
void r8u_fn_00199610(R8uV00199610_0 * value, R8uV00199610_0 * value2);
void r8u_fn_001998c4(R8uV001998c4_0 * value, u32 value2);
void r8u_fn_00199908(R8uV00199908_0 * self);
void r8u_fn_00199a34(R8uV00199a34_0 * value, void *object2);
void r8u_fn_00199ba8(R8uV00199ba8_0 * self);
void r8u_fn_00199da0(u32 value, u32 value2, s32 value3, R8uV00199da0_0 * fourth);
void r8u_fn_00199e64(u32 value, u32 value2, s32 value3, R8uV00199e64_0 * fourth);
void r8u_fn_0019a370(R8uV0019a370_0 * self);
void r8u_fn_0019a6a8(void * self, u32 value2, s32 value3, R8uV0019a6a8_1 * fourth);
void r8u_fn_0019a7a8(void * self, u32 value2, s32 value3, R8uV0019a7a8_1 * fourth);
void r8u_fn_0019a8a8(void * self, u32 value2, s32 value3, R8uV0019a8a8_1 * fourth);
void r8u_fn_0019a9a8(u32 * self, u32 value2, s32 value3, R8uV0019a9a8_1 * fourth);
void r8u_fn_0019ab14(void * self, u32 value2, s32 value3, R8uV0019ab14_1 * fourth);
void r8u_fn_0019ae14(u32 * self, u32 value2, s32 value3, R8uV0019ae14_3 * fourth);
void r8u_fn_0019af08(u32 * self, u32 value2, s32 value3, R8uV0019af08_3 * fourth);
void r8u_fn_0019affc(s32 * self, u32 value2, s32 value3, u32 value4);
void r8u_fn_0019b2d4(void * self, u32 value2, s32 value3, R8uV0019b2d4_1 * fourth);
void r8u_fn_0019b3d4(void * self, u32 value2, s32 value3, R8uV0019b3d4_1 * fourth);
void r8u_fn_0019b4c8(void * self, u32 value2, s32 value3, R8uV0019b4c8_1 * fourth);
void r8u_fn_0019b5cc(void * self, u32 value2, s32 value3);
void r8u_fn_0019b658(void * value);
void r8u_fn_0019b764(R8uV0019b764_1 * value, u32 value2);
void r8u_fn_0019b82c(R8uV0019b82c_1 * value, u32 value2);
void r8u_fn_0019b8f4(R8uV0019b8f4_0 * value, u32 value2);
void r8u_fn_0019bab0(R8uV0019bab0_1 * value, u32 value2);
void r8u_fn_0019bd68(R8uV0019bd68_1 * value, u32 value2);
u32 r8u_fn_0019c4a0(u32 value, R8uV0019c4a0_x * other, float fvalue3);
u32 r8u_fn_0019c558(u32 value, R8uV0019c558_x * other, float fvalue3);
void r8u_fn_0019c610(u32 value, R8uV0019c610_x * other, float fvalue3);
void r8u_fn_0019c738(R3PmfObject *self, const R3PmfTarget *target, u32 arg);
void r8u_fn_0019c980(R8uV0019c980_1 * value, u32 value2);
void r8u_fn_0019ca40(float value, R8uV0019ca40_0 * other);
void r8u_fn_0019cab4(float value, R8uV0019cab4_0 * other);
float r8u_fn_0019cb28(R8uV0019cb28_0 * self);
float r8u_fn_0019cdb4(R8uV0019cdb4_0 * self);
void r8u_fn_0019ce24(R8uV0019ce24_0 * value);
void r8u_fn_0019d180(R8uV0019d180_0 * self);
void r8u_fn_0019d6cc(R8uV0019d6cc_1 * value, u32 value2);
void r8u_fn_0019d934(s32 value, s32 value2);
void r8u_fn_0019d990(float value, R8uV0019d990_2 * value2, s32 value3);
void r8u_fn_0019da48(float value, R8uV0019da48_2 * value2, s32 value3);
void r8u_fn_0019dafc(R8uV0019dafc_0 * self);
void r8u_fn_0019dda4(R8uV0019dda4_0 * self);
void r8u_fn_0019df58(R8uV0019df58_0 * self, s32 value2, u32 value3);
void r8u_fn_0019e074(R8uV0019e074_0 * self, s32 value2, u32 value3);
void r8u_fn_0019e234(u32 value, R8uV0019e234_x * other, float fvalue3);
void r8u_fn_0019e2ec(u32 value, R8uV0019e2ec_x * other, float fvalue3);
void r8u_fn_0019e528(R8uV0019e528_0 * self);
void r8u_fn_0019e564(R8uV0019e564_0 * self);
void r8u_fn_0019e5a0(R8uV0019e5a0_0 * value, u32 value2);
void r8u_fn_0019e6ac(R8uV0019e6ac_0 * value, u8 * other);
void r8u_fn_0019ea00(R8uV0019ea00_0 * self);
void r8u_fn_0019ea1c(R8uV0019ea1c_0 * self);
void r8u_fn_0019ebac(R3PmfObject *self, const R3PmfTarget *target, u32 arg);
void r8u_fn_0019ebf0(u8 * self, u8 * other);
void r8u_fn_0019efcc(s32 value, u32 value2);
void r8u_fn_0019f01c(R8uV0019f01c_1 * value, void * value2);
s32 r8u_fn_0019f18c(u8 * self);
void r8u_fn_0019f24c(u32 value, s32 value2, R8uV0019f24c_0 * third);
void r8u_fn_0019f61c(u32 value, u32 value2, s32 value3, R8uV0019f61c_0 * fourth);
void * r8u_fn_0019f744(void * value, u32 value2, R8uV0019f744_2 * value3);
u32 r8u_fn_0019f868(float x, float y, u32 value, u8 * other);
s32 r8u_fn_0019f930(R8uV0019f930_1 * value, u32 value2, R8uV0019f930_2 * value3);
void r8u_fn_0019ffec(void * self, u8 * other);
void r8u_fn_001a0070(R8uV001a0070_0 * self);
u32 r8u_fn_001a01a8(void * value, u32 * other, u32 value3);
u32 r8u_fn_001a0284(void * value, void * value2, u32 value3);
void r8u_fn_001a02e8(R8uV001a02e8_0 * value, R8uV001a02e8_0 * value2);
void r8u_fn_001a03e8(u32 * self, u32 value2, s32 value3, R8uV001a03e8_1 * fourth);
void r8u_fn_001a04f0(u32 * self, u32 value2, s32 value3, R8uV001a04f0_2 * fourth);
void r8u_fn_001a0648(R8uV001a0648_0 * self);
void r8u_fn_001a0ae4(u32 value);
void r8u_fn_001a0cbc(R8uV001a0cbc_1 * value);
void r8u_fn_001a0db8(R8uV001a0db8_0 * value);
void r8u_fn_001a0efc(void * value, R8uV001a0efc_2 * other, R8uV001a0efc_2 * third);
void * r8u_fn_001a10a0(R8uV001a10a0_1 * self, R8uV001a10a0_3 * value2, R8uV001a10a0_1 * third, u8 value4, u8 value5, s8 value6);
void r8u_fn_001a1360(R8uV001a1360_0 * value);
void r8u_fn_001a13b0(u8 * self, u8 * other);
void r8u_fn_001a13fc(R8uV001a13fc_0 * value, u32 value2);
void r8u_fn_001a1450(R8uV001a1450_0 * value, void *object2);
void r8u_fn_001a14a0(void * value, R8uV001a14a0_1 * other, R8uV001a14a0_2 * third);
void r8u_fn_001a1614(R8uV001a1614_1 * value, u32 value2, s8 value3, s8 value4, s8 value5);
void r8u_fn_001a172c(R8uV001a172c_0 * value);
void r8u_fn_001a17d0(R8uV001a17d0_0 * value);
void r8u_fn_001a1868(R8uV001a1868_0 * self);
void r8u_fn_001a1994(R8uV001a1994_0 * self);
void r8u_fn_001a1ab0(R8uV001a1ab0_0 * self);
void r8u_fn_001a1bcc(R8uV001a1bcc_0 * self);
void r8u_fn_001a1dd0(R8uV001a1dd0_0 * self);
void r8u_fn_001a2cbc(R8uV001a2cbc_0 * self, u32 value2);
u32 r8u_fn_001a3120(u32 value);
void r8u_fn_001a31c8(R8uV001a31c8_0 * value, u32 value2);
void r8u_fn_001a33b8(R8uV001a33b8_0 * value, u32 value2);
void r8u_fn_001a3414(R8uV001a3414_0 * value, u32 value2);
void r8u_fn_001a36a4(R8uV001a36a4_0 * self);
void r8u_fn_001a3a38(R8uV001a3a38_3 * value, u32 value2);
void r8u_fn_001a3c80(R8uV001a3c80_1 * value, u32 value2);
void r8u_fn_001a3e14(u32 value, u32 value2);
void r8u_fn_001a3f7c(R8uV001a3f7c_3 * value, u32 value2);
void r8u_fn_001a41c4(R8uV001a41c4_2 * value, u32 value2);
void r8u_fn_001a4920(float value, R8uV001a4920_0 * value2);
void r8u_fn_001a49a0(R8uV001a49a0_0 * value, R8uV001a49a0_1 * value2);
void r8u_fn_001a4a78(u32 value, R8uV001a4a78_0 * other, R8uV001a4a78_0 * third);
void r8u_fn_001a4d6c(R8uV001a4d6c_0 * value, R8uV001a4d6c_1 * value2);
void r8u_fn_001a4eb0(R8uV001a4eb0_0 * self);
void r8u_fn_001a4f34(R8uV001a4f34_1 * self);
void r8u_fn_001a500c(float value, float value2, R8uV001a500c_0 * third, R8uV001a500c_1 * fourth);
void r8u_fn_001a5064(float value, float value2, R8uV001a5064_0 * third, R8uV001a5064_0 * fourth);
void r8u_fn_001a50b4(R8uV001a50b4_1 * self, s32 value2, s32 value3, u32 value4);
void r8u_fn_001a532c(R8uV001a532c_x * self, R8uV001a532c_1 * other, R8uV001a532c_1 * third);
void r8u_fn_001a5478(u32 value, R8uV001a5478_0 * other);
void * r8u_fn_001a55d0(R8uV001a55d0_0 * self);
void r8u_fn_001a5654(float value, float value2, float value3, R8uV001a5654_0 * fourth, R8uV001a5654_3 * arg_ptr_4, s32 value6);
void r8u_fn_001a5ddc(R8uV001a5ddc_0 * value, s32 value2);
void r8u_fn_001a5e58(float value, R8uV001a5e58_x * other, R8uV001a5e58_1 * third, R8uV001a5e58_3 * fourth);
u32 r8u_fn_001a6038(u32 value, R8uV001a6038_0 * other);
void r8u_fn_001a61c0(float value_f, R8uV001a61c0_1 * other, s32 value3, s32 value4, u32 value5, R8uV001a61c0_3 * arg_ptr_5);
void r8u_fn_001a6334(float value_f, R8uV001a6334_1 * other, s32 value3, s32 value4, u32 value5, R8uV001a6334_3 * arg_ptr_5);
void r8u_fn_001a6708(float value, R8uV001a6708_0 * value2);
void r8u_fn_001a6b80(R8uV001a6b80_0 * value, s32 value2);
u32 r8u_fn_001a6c8c(R8uV001a6c8c_1 * value);
void r8u_fn_001a73b0(u8 * self, u8 * other);
void r8u_fn_001a73ec(u8 * self, u8 * other);
void r8u_fn_001a75d8(u32 value, u32 value2, s32 value3);
u32 r8u_fn_001a76d8(u32 value, u8 * other);
void r8u_fn_001a79fc(u32 value, u32 value2, s32 value3, u32 value4);
void r8u_fn_001a7bb0(R8uV001a7bb0_1 * self);
void r8u_fn_001a7dcc(R8uV001a7dcc_0 * value, R8uV001a7dcc_1 * other);
void r8u_fn_001a8020(u32 value, u32 value2, s32 value3, u32 value4);
void r8u_fn_001a80a0(float value, float value2, float value3, float value4, R8uV001a80a0_x * arg_ptr_4);
void r8u_fn_001a8110(float value, float value2, float value3, float value4, u32 value5);
void r8u_fn_001a8200(R8uV001a8200_0 * self);
void r8u_fn_001a82a8(float value, float value2, R8uV001a82a8_0 * third, R8uV001a82a8_2 * fourth, u32 value5, s32 value6);
void r8u_fn_001a8618(float value, float value2, float value3, float value4, float value5, float value6, R8uV001a8618_2 * arg_ptr_6, void * value8, u32 value9, R8uV001a8618_1 * arg_ptr_9);
void r8u_fn_001a8ca0(float value, float value2, u32 value3, R8uV001a8ca0_0 * fourth, R8uV001a8ca0_0 * arg_ptr_4, R8uV001a8ca0_2 * arg_ptr_5, u32 value7);
void r8u_fn_001a8ee8(R8uV001a8ee8_0 * value, s32 value2);
void r8u_fn_001a92f8(R8uV001a92f8_2 * self, R8uV001a92f8_4 * other);
void r8u_fn_001a94b8(u32 value);
u32 r8u_fn_001a960c(u32 value);
void r8u_fn_001a96fc(R8uV001a96fc_0 * value, u32 value2);
void r8u_fn_001a988c(void * self, u32 value2, s32 value3, R8uV001a988c_1 * fourth);
void r8u_fn_001a99fc(u32 * self, u32 value2, s32 value3);
void r8u_fn_001a9a98(u32 * self, u8 * other);
void r8u_fn_001a9b38(void * self, u32 value2, s32 value3, R8uV001a9b38_1 * fourth);
void r8u_fn_001a9c30(void * self, u32 value2, s32 value3, R8uV001a9c30_0 * fourth);
void r8u_fn_001a9d40(void * self, u32 value2, s32 value3, R8uV001a9d40_0 * fourth);
void r8u_fn_001a9e38(void * self, u32 value2, s32 value3, R8uV001a9e38_1 * fourth);
u32 r8u_fn_001a9f70(s32 * self, u8 * other);
void r8u_fn_001aa074(R8uV001aa074_0 * self);
void r8u_fn_001aa21c(R8uV001aa21c_0 * self);
void r8u_fn_001aa3c4(R8uV001aa3c4_0 * self);
void r8u_fn_001aa57c(u32 * self, u32 value2, s32 value3, R8uV001aa57c_1 * fourth);
void r8u_fn_001aa690(s32 * self, u32 value2, s32 value3, R8uV001aa690_1 * value4);
void r8u_fn_001aab0c(u32 value, u32 value2, s32 value3, R8uV001aab0c_1 * fourth);
void r8u_fn_001aabe4(u32 * self, u32 value2, s32 value3, R8uV001aabe4_1 * fourth);
void r8u_fn_001aacec(u32 value, u32 value2, s32 value3, R8uV001aacec_1 * fourth);
void r8u_fn_001aaf20(u32 value, u32 value2, s32 value3, R8uV001aaf20_1 * fourth);
void r8u_fn_001ab064(u32 value, u32 value2, s32 value3, u32 value4);
void r8u_fn_001ab1cc(u32 value, u32 value2, s32 value3, u32 value4);
void r8u_fn_001ab334(R8uV001ab334_0 * value, R8uV001ab334_1 * other);
void r8u_fn_001ab6a0(R8uV001ab6a0_1 * value);
void r8u_fn_001ab890(R8uV001ab890_0 * value);
void r8u_fn_001aba10(R8uV001aba10_3 * value, R8uV001aba10_4 * other, R8uV001aba10_4 * third);
void r8u_fn_001abc78(s32 value, R8uV001abc78_0 * other);
void r8u_fn_001abe84(R8uV001abe84_1 * value, s32 value2);
void r8u_fn_001abf8c(u32 value, u32 value2, s32 value3, R8uV001abf8c_0 * fourth);

typedef struct R8uV001a90e0_Vt R8uV001a90e0_Vt;
struct R8uV001a90e0_Vt {
    u8 pad_0[292];
    GT_PTR32(void) f_124;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a90e0_Entry R8uV001a90e0_Entry;
struct R8uV001a90e0_Entry {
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
    u8 pad_38[8];
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a90e0_Car R8uV001a90e0_Car;
struct R8uV001a90e0_Car {
    u8 pad_0[112];
    float f_70;
    float f_74;
    float f_78;
    float f_7c;
    u8 pad_80[96];
    u32 f_e0;
    u32 f_e4;
} __attribute__((packed, aligned(4), may_alias));
typedef struct R8uV001a90e0_Self R8uV001a90e0_Self;
struct R8uV001a90e0_Self {
    GT_PTR32(R8uV001a90e0_Vt) f_0;
    u8 pad_4[172];
    GT_PTR32(R8uV001a90e0_Entry) f_b0;
    u32 f_b4;
    u8 pad_b8[64];
    u8 f_f8;
    u8 f_f9;
    u8 pad_fa[2];
    u8 f_fc;
    u8 pad_fd[63];
    u32 f_13c;
} __attribute__((packed, aligned(4), may_alias));
void r8u_fn_001a90e0(R8uV001a90e0_Self * self, R8uV001a90e0_Car * car);

#endif
