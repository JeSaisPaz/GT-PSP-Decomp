/* Shared primitives for the Range 1 readable rewrites. */
#ifndef GT_R1_COMMON_H
#define GT_R1_COMMON_H

#include "../include/gt_types.h"

#ifdef __SIZEOF_POINTER__
#if __SIZEOF_POINTER__ == 4
#define GT_R1_32BIT_LAYOUT 1
#endif
#endif

/* Byte-exact guest memory access helpers (copy through memcpy avoids alignment
 * and aliasing assumptions; psp-gcc folds fixed-size copies to lw/sw/ld/sd). */
static __inline__ __attribute__((unused)) u32 r1_ld32(u32 addr)
{
    u32 v;
    __builtin_memcpy(&v, (const void *)(uintptr_t)addr, 4);
    return v;
}
static __inline__ __attribute__((unused)) u16 r1_ld16(u32 addr)
{
    u16 v;
    __builtin_memcpy(&v, (const void *)(uintptr_t)addr, 2);
    return v;
}
static __inline__ __attribute__((unused)) s16 r1_ld_s16(u32 addr)
{
    s16 v;
    __builtin_memcpy(&v, (const void *)(uintptr_t)addr, 2);
    return v;
}
static __inline__ __attribute__((unused)) u8 r1_ld8(u32 addr)
{
    u8 v;
    __builtin_memcpy(&v, (const void *)(uintptr_t)addr, 1);
    return v;
}
static __inline__ __attribute__((unused)) s8 r1_ld_s8(u32 addr)
{
    s8 v;
    __builtin_memcpy(&v, (const void *)(uintptr_t)addr, 1);
    return v;
}
static __inline__ __attribute__((unused)) float r1_ldf32(u32 addr)
{
    float v;
    __builtin_memcpy(&v, (const void *)(uintptr_t)addr, 4);
    return v;
}
static __inline__ __attribute__((unused)) void r1_st32(u32 addr, u32 v)
{
    __builtin_memcpy((void *)(uintptr_t)addr, &v, 4);
}
static __inline__ __attribute__((unused)) void r1_st16(u32 addr, u16 v)
{
    __builtin_memcpy((void *)(uintptr_t)addr, &v, 2);
}
static __inline__ __attribute__((unused)) void r1_st8(u32 addr, u8 v)
{
    __builtin_memcpy((void *)(uintptr_t)addr, &v, 1);
}
static __inline__ __attribute__((unused)) void r1_stf32(u32 addr, float v)
{
    __builtin_memcpy((void *)(uintptr_t)addr, &v, 4);
}
static __inline__ __attribute__((unused)) u32 r1_bits_f(float v)
{
    u32 b;
    __builtin_memcpy(&b, &v, 4);
    return b;
}
static __inline__ __attribute__((unused)) float r1_f_bits(u32 b)
{
    float v;
    __builtin_memcpy(&v, &b, 4);
    return v;
}
static __inline__ __attribute__((unused)) u32 r1_bswap32(u32 v)
{
    return ((v & 0x000000ffu) << 24) | ((v & 0x0000ff00u) << 8) |
           ((v & 0x00ff0000u) >> 8) | ((v & 0xff000000u) >> 24);
}

/* Common reference-counted object prefix (HObject/HValue): 0x14 bytes. */
typedef struct GtObjectPrefix {
    GT_PTR32(const u8) vtbl;     /* +0x00 */
    u32 strong_refs;    /* +0x04 */
    u32 weak_refs;      /* +0x08 */
    u32 field_0c;       /* +0x0c */
    u32 field_10;       /* +0x10 */
} GtObjectPrefix;

#ifdef GT_R1_32BIT_LAYOUT
_Static_assert(sizeof(GtObjectPrefix) == 0x14, "GtObjectPrefix size");
_Static_assert(offsetof(GtObjectPrefix, strong_refs) == 0x04, "strong_refs");
_Static_assert(offsetof(GtObjectPrefix, vtbl) == 0x00, "vtbl");
#endif

typedef struct GtAdhocClass GtAdhocClass;

/* Adhoc class-instance constructor used by the static registration callbacks. */
extern GtAdhocClass *r1_core_class_instance_0028e12c(void);

#endif
