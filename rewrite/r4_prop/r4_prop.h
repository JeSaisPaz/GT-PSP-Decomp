/*
 * GT PSP EBOOT (EU UCES01245 v2.00) - Range 4 property/visitor helpers.
 * Property descriptors and the small visitor-call wrappers used by the M* UI classes.
 */
#ifndef GT_R4_PROP_H
#define GT_R4_PROP_H

#include "../r4_core/r4_core.h"

typedef struct R4PropDescriptor {
    u32 vtable; /* guest offset +0x00 */
    u32 text;   /* guest offset +0x04 */
    u32 tag;    /* guest offset +0x08 */
    u32 field;  /* guest offset +0x0C */
} R4PropDescriptor;

typedef struct R4PropVtable R4PropVtable;
typedef struct R4PropByteDescriptor R4PropByteDescriptor;

typedef struct R4PropVisitor {
    GT_PTR32(const R4PropVtable) vtable; /* guest offset +0x00 */
} R4PropVisitor;
_Static_assert(offsetof(R4PropVisitor, vtable) == 0, "R4PropVisitor vtable");

typedef struct R4PropByteDescriptor {
    GT_PTR32(const void) vtable; /* guest offset +0x00 */
    GT_PTR32(u8) text;           /* guest offset +0x04 */
    u32 tag;            /* guest offset +0x08 */
    GT_PTR32(u8) value;          /* guest offset +0x0C */
} R4PropByteDescriptor;

typedef u32 (*GtFn_R4PropVtable_apply)(R4PropVisitor *, R4PropByteDescriptor *, const void *, void *);
struct R4PropVtable {
    u8 pad_00[8];
    GT_FNPTR32(GtFn_R4PropVtable_apply) apply; /* guest offset +0x08 */
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4PropByteDescriptor, text) == 0x04, "R4PropByteDescriptor text");
_Static_assert(offsetof(R4PropByteDescriptor, tag) == 0x08, "R4PropByteDescriptor tag");
_Static_assert(offsetof(R4PropByteDescriptor, value) == 0x0C, "R4PropByteDescriptor value");
_Static_assert(sizeof(R4PropByteDescriptor) == 16, "R4PropByteDescriptor size");
#endif

typedef u32 (*R4IndirectFn)(u32 a0, u32 a1, u32 a2, u32 a3);

static __inline__ __attribute__((unused)) u32 r4p_ld32a(u32 addr)
{
    return r4_ld32((const void *)(uintptr_t)addr);
}

static __inline__ __attribute__((unused)) u32 r4_ld32a(u32 addr)
{
    return r4_ld32((const void *)(uintptr_t)addr);
}

static __inline__ __attribute__((unused)) void r4_st32a(u32 addr, u32 v)
{
    r4_st32((void *)(uintptr_t)addr, v);
}

static __inline__ __attribute__((unused)) void r4p_st32a(u32 addr, u32 v)
{
    r4_st32((void *)(uintptr_t)addr, v);
}

static __inline__ __attribute__((unused)) u32 r4p_call_indirect(u32 target, u32 a0, u32 a1, u32 a2, u32 a3)
{
    union { uintptr_t raw; GT_FNPTR32(R4IndirectFn) fn; } c;
    c.raw = (uintptr_t)target;
    return GT_LOAD_FN(R4IndirectFn, c.fn)(a0, a1, a2, a3);
}

extern u8 r4_data_004c9978[];
extern u8 r4_data_004c9990[];
extern u8 r4_data_004c99a8[];
extern u8 r4_data_004c99c0[];
extern u8 r4_data_004c99d8[];
extern u8 r4_data_004c99f0[];
extern u8 r4_data_004ca178[];
extern u8 r4_data_004ca190[];
extern u8 r4_data_004cbcb0[];
extern u8 r4_data_004cbcc8[];
extern u8 r4_data_004cbdc0[];
extern u8 r4_data_004cbfa8[];
extern u8 r4_data_004cc068[];
extern u8 r4_data_004f2ed8[];
extern u8 r4_data_00570fd0[];
extern u8 r4_data_00570fdc[];
u32 r4_callee_001d3530(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001d3580(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001dc08c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001dc4f8(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001dc5c8(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001f8a70(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00203468(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00205530(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00209024(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002094b0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002094d4(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002094f8(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0020b800(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0020b938(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0035c804(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0038142c(u32 a0, u32 a1, u32 a2, u32 a3);

#define R4P_EMPTY_STRING  ((u32)(uintptr_t)r4_data_00570fdc)
#define R4P_EMPTY_REP     ((u32)(uintptr_t)r4_data_00570fd0)
#define R4P_PROPERTY_BASE ((u32)(uintptr_t)r4_data_004c9990)
#define R4P_PROPERTY_VTBL ((u32)(uintptr_t)r4_data_004c99d8)

static __inline__ __attribute__((unused)) void r4p_release_string(u32 text, u32 a2, u32 a3)
{
    u32 rep = text - 12u;
    s32 rc;
    if (rep == R4P_EMPTY_REP)
        return;
    rc = (s32)r4_callee_0035c804(text - 4u, 0xFFFFFFFFu, a2, a3);
    if (rc <= 0) {
        u32 slot;
        (void)r4_callee_0038142c(rep, (u32)(uintptr_t)&slot, a2, a3);
    }
}

static __inline__ __attribute__((unused)) void r4p_visit_string(u32 text, R4PropDescriptor *d, u32 visitor, u32 a3_in,
                                                               int vtable_in_a3, u32 *out_a2, u32 *out_a3)
{
    u32 cur_a2, cur_a3, vt, target;
    u32 descriptor = (u32)(uintptr_t)d;
    d->tag = 0xFFFFFFFFu;
    d->text = R4P_EMPTY_STRING;
    r4p_st32a(text, R4P_EMPTY_STRING);
    d->vtable = R4P_PROPERTY_VTBL;
    d->field = text;
    vt = r4p_ld32a(visitor);
    if (vtable_in_a3) {
        cur_a2 = R4P_EMPTY_STRING;
        cur_a3 = vt;
    } else {
        cur_a2 = vt;
        cur_a3 = a3_in;
    }
    target = r4p_ld32a(vt + 8u);
    (void)r4p_call_indirect(target, visitor, descriptor, cur_a2, cur_a3);
    d->vtable = R4P_PROPERTY_BASE;
    r4p_release_string(d->text, cur_a2, cur_a3);
    *out_a2 = cur_a2;
    *out_a3 = cur_a3;
}

static __inline__ __attribute__((unused)) u32 r4p_read_property(u32 vtable, int byte_value, u32 visitor, u32 a3_in)
{
    R4PropDescriptor desc;
    u8 byte_slot = 0;
    u32 word_slot = 0;
    u32 value_ptr, cur_a2, cur_a3, vt, target, value;
    desc.text = R4P_EMPTY_STRING;
    desc.tag = 0xFFFFFFFFu;
    desc.vtable = vtable;
    if (byte_value) {
        value_ptr = (u32)(uintptr_t)&byte_slot;
        desc.field = value_ptr;
        cur_a2 = r4p_ld32a(visitor);
        cur_a3 = a3_in;
        target = r4p_ld32a(cur_a2 + 8u);
        (void)r4p_call_indirect(target, visitor, (u32)(uintptr_t)&desc, cur_a2, cur_a3);
        desc.vtable = R4P_PROPERTY_BASE;
        r4p_release_string(desc.text, cur_a2, cur_a3);
        return (u32)byte_slot;
    }
    value_ptr = (u32)(uintptr_t)&word_slot;
    desc.field = value_ptr;
    vt = r4p_ld32a(visitor);
    cur_a2 = vt;
    cur_a3 = a3_in;
    target = r4p_ld32a(cur_a2 + 8u);
    (void)r4p_call_indirect(target, visitor, (u32)(uintptr_t)&desc, cur_a2, cur_a3);
    desc.vtable = R4P_PROPERTY_BASE;
    r4p_release_string(desc.text, cur_a2, cur_a3);
    value = word_slot;
    return value;
}

static __inline__ __attribute__((unused)) u32 r4p_call_apply_byte(R4PropVisitor *v, R4PropByteDescriptor *desc, void *a3)
{
    u32 vis = (u32)(uintptr_t)v;
    u32 vt = r4p_ld32a(vis);
    u32 target = r4p_ld32a(vt + 8u);
    return r4p_call_indirect(target, vis, (u32)(uintptr_t)desc, vt, (u32)(uintptr_t)a3);
}

static __inline__ __attribute__((unused)) void r4p_visit_property(u32 self, u32 visitor, u32 vtable, u32 offset)
{
    R4PropDescriptor desc;
    u32 vt = r4p_ld32a(visitor);
    u32 target = r4p_ld32a(vt + 8u);
    desc.vtable = vtable;
    desc.text = R4P_EMPTY_STRING;
    desc.tag = 0xFFFFFFFFu;
    desc.field = self + offset;
    (void)r4p_call_indirect(target, visitor, (u32)(uintptr_t)&desc, self + offset, vt);
    desc.vtable = R4P_PROPERTY_BASE;
    r4p_release_string(desc.text, self + offset, vt);
}

/* Native-pointer entry points for rewritten wrappers. */
static __inline__ __attribute__((unused)) void r4p_visit_property_t(void *self, void *visitor, const void *vtable, u32 offset)
{
    r4p_visit_property((u32)(uintptr_t)self, (u32)(uintptr_t)visitor, (u32)(uintptr_t)vtable, offset);
}

static __inline__ __attribute__((unused)) u32 r4p_read_property_t(const void *vtable, int byte_value, void *visitor, void *a3_in)
{
    return r4p_read_property((u32)(uintptr_t)vtable, byte_value, (u32)(uintptr_t)visitor, (u32)(uintptr_t)a3_in);
}

static __inline__ __attribute__((unused)) void r4p_visit_string_t(u32 *text, R4PropDescriptor *d, void *visitor, void *a3_in,
                                                                 int vtable_in_a3, u32 *out_a2, u32 *out_a3)
{
    r4p_visit_string((u32)(uintptr_t)text, d, (u32)(uintptr_t)visitor, (u32)(uintptr_t)a3_in,
                     vtable_in_a3, out_a2, out_a3);
}

/* Bitfield-bearing property object views: flags word with named bit positions. */
typedef struct R4PropFlags60 {
    u8 pad[0x60];
    u32 flags;
} R4PropFlags60;
_Static_assert(offsetof(R4PropFlags60, flags) == 0x60, "prop flags at 0x60");

typedef struct R4PropFlags140 {
    u8 pad[0x140];
    u32 flags;
} R4PropFlags140;
_Static_assert(offsetof(R4PropFlags140, flags) == 0x140, "prop flags at 0x140");

typedef struct R4PropFlags1b0 {
    u8 pad[0x1b0];
    u32 flags;
} R4PropFlags1b0;
_Static_assert(offsetof(R4PropFlags1b0, flags) == 0x1b0, "prop flags at 0x1b0");

/* Function prototypes. */
void r4_visit_property_001d3db8(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_001d3e58(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_001d3ef8(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_001d3f98(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_001d4038(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_read_string_then_001d40d8(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_read_string_then_001d41cc(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_001d5670(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_001d5710(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_001d57b0(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_001d5944(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_001d59e4(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_001db118(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_001db1b8(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_001db258(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_001db2f8(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_read_property_bits_001db398(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_001db888(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_read_string_then_001df6f0(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_read_string_then_001df7e4(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_read_string_then_001df8d8(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_read_string_then_001df9cc(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_read_property_bits_001e0270(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_read_property_bits_001e032c(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_read_property_bits_001e03e8(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_read_string_then_001e06c0(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_001e07b4(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_001e7ed8(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_001e8278(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_001e8318(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_001e83b8(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_001e8458(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_001e84f8(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_001e8598(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_001e8638(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_001e86d8(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_001ef9d0(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_001f0830(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_001f30b8(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_001f3158(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_001f31f8(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_001f35e0(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_001f3680(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_001f3720(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_001f37c0(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_001f5194(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_001f53dc(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_001f547c(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_read_string_then_001f9498(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_001facbc(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_001fad5c(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_001fc274(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_001fc314(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_00202a7c(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_00202cd4(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_00202d74(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_002061b8(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_00206258(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_002062f8(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_00206654(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_read_property_then_002066f4(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_0020686c(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_0020690c(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_read_string_then_00206b1c(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_00206cd0(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_read_property_then_0020a564(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_read_property_then_0020a61c(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_read_property_then_0020a6d4(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_read_property_then_0020a78c(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_read_string_then_0020cca8(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_read_string_then_0020cd9c(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_read_property_bits_0020ce90(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_read_property_bits_0020d008(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_002160ac(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_0021614c(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_002161ec(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_00216340(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_002163e0(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_00216480(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_00216520(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_002165c0(void *self, void *visitor, void *a2, void *a3, float fvalue5);
void r4_visit_property_00216660(void *self, void *visitor, void *a2, void *a3, float fvalue5);

#endif
