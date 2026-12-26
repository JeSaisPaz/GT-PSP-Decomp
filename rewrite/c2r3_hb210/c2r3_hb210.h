/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
/* GT PSP EBOOT 0x00189328..0x001a9750 - property value readers and range-owning object helpers. */
#ifndef C2R3_HB210_H
#define C2R3_HB210_H
#include "../include/gt_types.h"

typedef struct R3Hb210PropVtable R3Hb210PropVtable;
typedef struct R3Hb210Descriptor R3Hb210Descriptor;
typedef struct R3Hb210ExtractVisitor R3Hb210ExtractVisitor;
typedef struct R3Hb210ExtractVisitorVtable R3Hb210ExtractVisitorVtable;
typedef struct R3Hb210FieldVisitor R3Hb210FieldVisitor;
typedef struct R3Hb210FieldVisitorVtable R3Hb210FieldVisitorVtable;
typedef struct R3Hb210Ref R3Hb210Ref;
typedef struct R3Hb210Vtable R3Hb210Vtable;
typedef struct R3Hb210Slot R3Hb210Slot;
typedef struct R3Hb210WordOwner1e4 R3Hb210WordOwner1e4;
typedef struct R3Hb210WordOwner120 R3Hb210WordOwner120;
typedef struct R3Hb210HalfOwner R3Hb210HalfOwner;
typedef struct R3Hb210Field128Owner R3Hb210Field128Owner;
typedef struct R3Hb210Field124Owner R3Hb210Field124Owner;
typedef struct R3Hb210CtorObject R3Hb210CtorObject;
typedef struct R3Hb210RangeOwner R3Hb210RangeOwner;

struct R3Hb210Descriptor {
    GT_PTR32(const R3Hb210PropVtable) vtable;
    GT_PTR32(u8) text;
    s32 tag;
    GT_PTR32(void) field;
};
struct R3Hb210Ref {
    GT_PTR32(const void) vtable_000;
    u32 refcount_004;
};
struct R3Hb210Slot { GT_PTR32(R3Hb210Ref) value_00; };

struct R3Hb210ExtractVisitor { GT_PTR32(const R3Hb210ExtractVisitorVtable) vtable_000; };
typedef void (*GtFn_R3Hb210ExtractVisitorVtable_read)(R3Hb210ExtractVisitor *, R3Hb210Descriptor *, const R3Hb210ExtractVisitorVtable *);
struct R3Hb210ExtractVisitorVtable {
    u8 pad_000[8];
    GT_FNPTR32(GtFn_R3Hb210ExtractVisitorVtable_read) read;
};
struct R3Hb210FieldVisitor { GT_PTR32(const R3Hb210FieldVisitorVtable) vtable_000; };
typedef void (*GtFn_R3Hb210FieldVisitorVtable_visit)(R3Hb210FieldVisitor *, R3Hb210Descriptor *, void *, const R3Hb210FieldVisitorVtable *, float);
struct R3Hb210FieldVisitorVtable {
    u8 pad_000[8];
    GT_FNPTR32(GtFn_R3Hb210FieldVisitorVtable_visit) visit;
};

struct R3Hb210WordOwner1e4 {
    u8 pad_000[0x1e4];
    u32 field_1e4;
};
struct R3Hb210WordOwner120 {
    u8 pad_000[0x120];
    u32 field_120;
};
struct R3Hb210HalfOwner {
    u8 pad_000[0x120];
    u16 half_120;
    u16 half_122;
    u16 half_124;
    u16 half_126;
    u8 pad_128[4];
};
struct R3Hb210Field128Owner {
    u8 pad_000[0x128];
    float f_128;
    float f_12c;
    float f_130;
    float f_134;
    u8 pad_138[4];
};
struct R3Hb210Field124Owner {
    u8 pad_000[0x124];
    float f_124;
    float f_128;
    float f_12c;
    float f_130;
    u8 pad_134[8];
};
struct R3Hb210CtorObject {
    GT_PTR32(const R3Hb210Vtable) vtable_000;
    u8 pad_004[0x10];
    R3Hb210Slot slot_014;
    u32 word_018;
    u32 word_01c;
    R3Hb210Slot slot_020;
    R3Hb210Slot slot_024;
    R3Hb210Slot slot_028;
    R3Hb210Slot slot_02c;
    R3Hb210Slot slot_030;
    R3Hb210Slot slot_034;
    u32 word_038;
};
struct R3Hb210RangeOwner {
    u8 pad_000[0xb8];
    R3Hb210Slot slot_0b8;
    u8 pad_0bc[0x70];
    GT_PTR32(u8) begin_12c;
    GT_PTR32(u8) middle_130;
    GT_PTR32(u8) end_134;
};

extern u8 r3_hb210_empty_string_00570fdc[];
extern u8 r3_hb210_empty_rep_00570fd0[];
extern const R3Hb210PropVtable r3_hb210_prop_vtable_004c9978;
extern const R3Hb210PropVtable r3_hb210_prop_vtable_004c99f0;
extern const R3Hb210PropVtable r3_hb210_prop_base_004c9990;
extern const R3Hb210Vtable r3_hb210_vtable_004b6f98;
extern GT_PTR32(R3Hb210Ref) const r3_hb210_empty_tag_004f2ed8;

extern s32 r3_hb210_string_decrement_0035c804(u8 *text, s32 decrement);
extern void r3_hb210_string_dispose_0038142c(u8 *rep, u8 *scratch);
extern u32 r3_hb210_flag_001993cc(const void *self);
extern void r3_hb210_base_ctor_00272acc(R3Hb210CtorObject *self);
extern void r3_hb210_assign_0019f2b4(R3Hb210Slot *slot, GT_PTR32(R3Hb210Ref) const *source_word);
extern void r3_hb210_assign_0020bd28(R3Hb210Slot *slot, GT_PTR32(R3Hb210Ref) const *source_word);
extern void r3_hb210_assign_00272aac(R3Hb210Slot *slot, GT_PTR32(R3Hb210Ref) const *source_word);
extern void r3_hb210_assign_slot_00257ad8(R3Hb210Slot *dst, R3Hb210Ref *value);
extern u32 r3_hb210_release_002579ec(void *slot);
extern void r3_hb210_walk_003f519c(u8 *begin, u8 *middle, u8 *scratch);
extern void r3_hb210_free_00257c54(void *begin, u32 bytes, u32 align);
extern void r3_hb210_make_tag_001af95c(R3Hb210Slot *slot, GT_PTR32(R3Hb210Ref) const *source_word);

#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R3Hb210WordOwner1e4, field_1e4) == 0x1e4, "R3Hb210WordOwner1e4 field_1e4");
_Static_assert(offsetof(R3Hb210WordOwner120, field_120) == 0x120, "R3Hb210WordOwner120 field_120");
_Static_assert(offsetof(R3Hb210HalfOwner, half_120) == 0x120, "R3Hb210HalfOwner half_120");
_Static_assert(offsetof(R3Hb210HalfOwner, half_122) == 0x122, "R3Hb210HalfOwner half_122");
_Static_assert(offsetof(R3Hb210HalfOwner, half_124) == 0x124, "R3Hb210HalfOwner half_124");
_Static_assert(offsetof(R3Hb210HalfOwner, half_126) == 0x126, "R3Hb210HalfOwner half_126");
_Static_assert(offsetof(R3Hb210Field128Owner, f_128) == 0x128, "R3Hb210Field128Owner f_128");
_Static_assert(offsetof(R3Hb210Field128Owner, f_130) == 0x130, "R3Hb210Field128Owner f_130");
_Static_assert(offsetof(R3Hb210Field124Owner, f_124) == 0x124, "R3Hb210Field124Owner f_124");
_Static_assert(offsetof(R3Hb210Field124Owner, f_12c) == 0x12c, "R3Hb210Field124Owner f_12c");
_Static_assert(offsetof(R3Hb210CtorObject, slot_014) == 0x14, "R3Hb210CtorObject slot_014");
_Static_assert(offsetof(R3Hb210CtorObject, word_018) == 0x18, "R3Hb210CtorObject word_018");
_Static_assert(offsetof(R3Hb210CtorObject, slot_020) == 0x20, "R3Hb210CtorObject slot_020");
_Static_assert(offsetof(R3Hb210CtorObject, slot_034) == 0x34, "R3Hb210CtorObject slot_034");
_Static_assert(offsetof(R3Hb210CtorObject, word_038) == 0x38, "R3Hb210CtorObject word_038");
_Static_assert(offsetof(R3Hb210RangeOwner, slot_0b8) == 0xb8, "R3Hb210RangeOwner slot_0b8");
_Static_assert(offsetof(R3Hb210RangeOwner, begin_12c) == 0x12c, "R3Hb210RangeOwner begin_12c");
_Static_assert(offsetof(R3Hb210RangeOwner, end_134) == 0x134, "R3Hb210RangeOwner end_134");
#endif

static __inline__ __attribute__((unused)) u32
r3_hb210_extract_value(R3Hb210ExtractVisitor *stream, const R3Hb210PropVtable *vtable)
{
    R3Hb210Descriptor descriptor;
    u8 scratch[4];
    u32 raw;
    u8 *name;

    GT_STORE_P(descriptor.vtable , vtable);
    GT_STORE_P(descriptor.text , r3_hb210_empty_string_00570fdc);
    descriptor.tag = -1;
    GT_STORE_P(descriptor.field , &raw);
    GT_LOAD_FN(GtFn_R3Hb210ExtractVisitorVtable_read, GT_LOAD_P(const R3Hb210ExtractVisitorVtable, stream->vtable_000)->read)(stream, &descriptor, GT_LOAD_P(const R3Hb210ExtractVisitorVtable, stream->vtable_000));
    name = GT_LOAD_P(u8, descriptor.text);
    GT_STORE_P(descriptor.vtable , &r3_hb210_prop_base_004c9990);
    if (name - 12 != r3_hb210_empty_rep_00570fd0) {
        if (r3_hb210_string_decrement_0035c804(name - 4, -1) <= 0)
            r3_hb210_string_dispose_0038142c(name - 12, scratch);
    }
    return raw;
}

/* wrapper declarations */
u32 r3h210_00189328_read_word_1e4(R3Hb210WordOwner1e4 *self, R3Hb210ExtractVisitor *stream, float fvalue3);
u32 r3h210_0019542c_read_word_120(R3Hb210WordOwner120 *self, R3Hb210ExtractVisitor *stream, float fvalue3);
u32 r3h210_00196838_read_word_120(R3Hb210WordOwner120 *self, R3Hb210ExtractVisitor *stream, float fvalue3);
u32 r3h210_001975dc_read_half_124(R3Hb210HalfOwner *self, R3Hb210ExtractVisitor *stream, float fvalue3);
u32 r3h210_00197690_read_half_122(R3Hb210HalfOwner *self, R3Hb210ExtractVisitor *stream, float fvalue3);
u32 r3h210_00197744_read_half_120(R3Hb210HalfOwner *self, R3Hb210ExtractVisitor *stream, float fvalue3);
u32 r3h210_001977f8_read_half_126(R3Hb210HalfOwner *self, R3Hb210ExtractVisitor *stream, float fvalue3);
u32 r3h210_001993d8_flag_pred_a(const void *self, s32 value);
u32 r3h210_0019948c_flag_pred_b(const void *self, s32 value);
void r3h210_0019c1f8_read_float_128_to_130(R3Hb210Field128Owner *self, R3Hb210FieldVisitor *visitor, float fvalue3);
void r3h210_0019c2ac_read_float_124_to_12c(R3Hb210Field124Owner *self, R3Hb210FieldVisitor *visitor, float fvalue3);
void r3h210_001a2d70_construct(R3Hb210CtorObject *self, R3Hb210Ref *argument);
void r3h210_001a9750_release_range(R3Hb210RangeOwner *self);
#endif
