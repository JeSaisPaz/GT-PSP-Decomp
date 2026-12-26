/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
/* GT PSP EBOOT 0x00188050..0x0018ba50 - MTextFace / MTextBoxFace property row readers/writers. */
#ifndef C2R3_ROWUPDATE_H
#define C2R3_ROWUPDATE_H
#include "../include/gt_types.h"

typedef struct R3RowOwner R3RowOwner;
typedef struct R3RowScriptObject R3RowScriptObject;
typedef struct R3RowScriptVtable R3RowScriptVtable;
typedef struct R3RowTextFace R3RowTextFace;
typedef struct R3RowTextBoxFace R3RowTextBoxFace;
typedef struct R3RowText R3RowText;
typedef struct R3RowTextSource R3RowTextSource;
typedef struct R3RowTextSlot R3RowTextSlot;

typedef struct R3RowSlot { GT_PTR32(R3RowScriptObject) value_00; } R3RowSlot;

struct R3RowScriptObject { GT_PTR32(const R3RowScriptVtable) vtable_000; };
typedef float (*GtFn_R3RowScriptVtable_float_value)(R3RowScriptObject *);
struct R3RowScriptVtable {
    u8 pad_000[0x54];
    GT_FNPTR32(GtFn_R3RowScriptVtable_float_value) float_value;
};

struct R3RowText {
    u32 words[4];
    u32 extra;
};
struct R3RowTextSource {
    u8 pad_000[0x20];
    R3RowText row_020;
};
struct R3RowTextSlot { GT_PTR32(R3RowTextSource) source_00; };

/* MTextFace: float fields at +0x130/+0x134, string at +0x140 or +0x170. */
struct R3RowTextFace {
    u8 pad_000[0x130];
    float f_130;
    float f_134;
    u8 pad_138[8];
    R3RowText text_140;
    u8 pad_154[0x1c];
    R3RowText text_170;
    u8 pad_184[0x28];
    float f_1ac;
    float f_1b0;
    u8 flag_1b4;
};
/* MTextBoxFace: float fields at +0x170/+0x174, string at +0x180 or +0x1b0. */
struct R3RowTextBoxFace {
    u8 pad_000[0x170];
    float f_170;
    float f_174;
    u8 pad_178[8];
    R3RowText text_180;
    u8 pad_194[0x1c];
    R3RowText text_1b0;
    u8 pad_1c4[0x28];
    float f_1ec;
    float f_1f0;
    u8 flag_1f4;
};

extern void r3_row_fill_textface_001856cc(GT_PTR32(R3RowTextFace) *out, R3RowOwner *owner);
extern void r3_row_fill_textboxface_0018a170(GT_PTR32(R3RowTextBoxFace) *out, R3RowOwner *owner);
extern void r3_row_assert_00257b7c(const char *message);
extern void r3_row_assign_smart_00257ad8(R3RowSlot *out, void *value);
extern u32 r3_row_release_slot_002579ec(void *slot);
extern void r3_row_holder_text_001ffe58(R3RowTextSlot *out, const R3RowSlot *holder);
extern void r3_row_string_field_make_002002f4(R3RowSlot *out, R3RowText *field);
extern void r3_row_make_float_00283eec(R3RowSlot *out, float value);
extern void r3_row_copy_text_001601c4(R3RowText *dst, const R3RowText *src);

extern const char r3_row_msg_mtextface_0049f9f0[];
extern const char r3_row_msg_mtextboxface_0049fcb8[];
extern const char r3_row_msg_mcolorobject_0049fc54[];
extern const char r3_row_msg_mcolorobject_0049fcf4[];
extern const char r3_row_msg_hobject_0049f9e8[];
extern const char r3_row_msg_hobject_0049fc7c[];

static __inline__ __attribute__((unused)) float r3_row_float_bits(u32 bits)
{
    union {
        u32 bits;
        float value;
    } view;
    view.bits = bits;
    return view.value;
}

#if GT_GUEST_LAYOUT
_Static_assert(offsetof(R3RowTextFace, f_130) == 0x130, "R3RowTextFace f_130");
_Static_assert(offsetof(R3RowTextFace, f_134) == 0x134, "R3RowTextFace f_134");
_Static_assert(offsetof(R3RowTextFace, text_140) == 0x140, "R3RowTextFace text_140");
_Static_assert(offsetof(R3RowTextFace, text_170) == 0x170, "R3RowTextFace text_170");
_Static_assert(offsetof(R3RowTextFace, f_1ac) == 0x1ac, "R3RowTextFace f_1ac");
_Static_assert(offsetof(R3RowTextFace, f_1b0) == 0x1b0, "R3RowTextFace f_1b0");
_Static_assert(offsetof(R3RowTextFace, flag_1b4) == 0x1b4, "R3RowTextFace flag_1b4");
_Static_assert(offsetof(R3RowTextBoxFace, f_170) == 0x170, "R3RowTextBoxFace f_170");
_Static_assert(offsetof(R3RowTextBoxFace, f_174) == 0x174, "R3RowTextBoxFace f_174");
_Static_assert(offsetof(R3RowTextBoxFace, text_180) == 0x180, "R3RowTextBoxFace text_180");
_Static_assert(offsetof(R3RowTextBoxFace, text_1b0) == 0x1b0, "R3RowTextBoxFace text_1b0");
_Static_assert(offsetof(R3RowTextBoxFace, f_1ec) == 0x1ec, "R3RowTextBoxFace f_1ec");
_Static_assert(offsetof(R3RowTextBoxFace, f_1f0) == 0x1f0, "R3RowTextBoxFace f_1f0");
_Static_assert(offsetof(R3RowTextBoxFace, flag_1f4) == 0x1f4, "R3RowTextBoxFace flag_1f4");
#endif

static __inline__ __attribute__((unused)) void
r3_row_float_write_textface(R3RowSlot *result, R3RowOwner *owner, s32 mode,
                            R3RowSlot *holder, u32 read_offset, u32 const_bits)
{
    R3RowTextFace *face = 0;
    if (mode == 0) {
        R3RowSlot temp;
        float value;
        r3_row_fill_textface_001856cc((GT_PTR32(R3RowTextFace) *) &face, owner);
        if (face == 0) {
            r3_row_assert_00257b7c(r3_row_msg_mtextface_0049f9f0);
            value = r3_row_float_bits(const_bits);
        } else if (read_offset == 0x130) {
            value = face->f_130;
        } else {
            value = face->f_134;
        }
        r3_row_make_float_00283eec(&temp, value);
        if (result != &temp)
            r3_row_assign_smart_00257ad8(result, GT_LOAD_P(R3RowScriptObject, temp.value_00));
        (void)r3_row_release_slot_002579ec(&temp);
        (void)r3_row_release_slot_002579ec(&face);
        return;
    }
    if (mode != 1)
        return;
    {
        R3RowScriptObject *member;
        float value;
        r3_row_fill_textface_001856cc((GT_PTR32(R3RowTextFace) *) &face, owner);
        if (face == 0)
            r3_row_assert_00257b7c(r3_row_msg_mtextface_0049f9f0);
        member = GT_LOAD_P(R3RowScriptObject, holder->value_00);
        if (member == 0)
            r3_row_assert_00257b7c(r3_row_msg_hobject_0049f9e8);
        value = GT_LOAD_FN(GtFn_R3RowScriptVtable_float_value, GT_LOAD_P(const R3RowScriptVtable, member->vtable_000)->float_value)(member);
        face->flag_1b4 = 1;
        if (read_offset == 0x130) {
            face->f_1ac = value;
            face->f_130 = value;
        } else {
            face->f_1b0 = value;
            face->f_134 = value;
        }
        (void)r3_row_release_slot_002579ec(&face);
    }
}

static __inline__ __attribute__((unused)) void
r3_row_float_write_textboxface(R3RowSlot *result, R3RowOwner *owner, s32 mode,
                               R3RowSlot *holder, u32 read_offset, u32 const_bits)
{
    R3RowTextBoxFace *face = 0;
    if (mode == 0) {
        R3RowSlot temp;
        float value;
        r3_row_fill_textboxface_0018a170((GT_PTR32(R3RowTextBoxFace) *) &face, owner);
        if (face == 0) {
            r3_row_assert_00257b7c(r3_row_msg_mtextboxface_0049fcb8);
            value = r3_row_float_bits(const_bits);
        } else if (read_offset == 0x170) {
            value = face->f_170;
        } else {
            value = face->f_174;
        }
        r3_row_make_float_00283eec(&temp, value);
        if (result != &temp)
            r3_row_assign_smart_00257ad8(result, GT_LOAD_P(R3RowScriptObject, temp.value_00));
        (void)r3_row_release_slot_002579ec(&temp);
        (void)r3_row_release_slot_002579ec(&face);
        return;
    }
    if (mode != 1)
        return;
    {
        R3RowScriptObject *member;
        float value;
        r3_row_fill_textboxface_0018a170((GT_PTR32(R3RowTextBoxFace) *) &face, owner);
        if (face == 0)
            r3_row_assert_00257b7c(r3_row_msg_mtextboxface_0049fcb8);
        member = GT_LOAD_P(R3RowScriptObject, holder->value_00);
        if (member == 0)
            r3_row_assert_00257b7c(r3_row_msg_hobject_0049fc7c);
        value = GT_LOAD_FN(GtFn_R3RowScriptVtable_float_value, GT_LOAD_P(const R3RowScriptVtable, member->vtable_000)->float_value)(member);
        face->flag_1f4 = 1;
        if (read_offset == 0x170) {
            face->f_1ec = value;
            face->f_170 = value;
        } else {
            face->f_1f0 = value;
            face->f_174 = value;
        }
        (void)r3_row_release_slot_002579ec(&face);
    }
}

static __inline__ __attribute__((unused)) void
r3_row_string_write_textface(R3RowSlot *result, R3RowOwner *owner, s32 mode,
                             R3RowSlot *holder, u32 field_offset)
{
    R3RowTextFace *face = 0;
    if (mode == 0) {
        R3RowSlot temp;
        r3_row_fill_textface_001856cc((GT_PTR32(R3RowTextFace) *) &face, owner);
        if (face == 0)
            r3_row_assert_00257b7c(r3_row_msg_mtextface_0049f9f0);
        r3_row_string_field_make_002002f4(&temp, field_offset == 0x140 ? &face->text_140 : &face->text_170);
        if (result != &temp)
            r3_row_assign_smart_00257ad8(result, GT_LOAD_P(R3RowScriptObject, temp.value_00));
        (void)r3_row_release_slot_002579ec(&temp);
        (void)r3_row_release_slot_002579ec(&face);
        return;
    }
    if (mode != 1)
        return;
    {
        R3RowTextSlot text;
        R3RowText *dest;
        r3_row_holder_text_001ffe58(&text, holder);
        r3_row_fill_textface_001856cc((GT_PTR32(R3RowTextFace) *) &face, owner);
        if (face == 0)
            r3_row_assert_00257b7c(r3_row_msg_mtextface_0049f9f0);
        if (GT_LOAD_P(R3RowTextSource, text.source_00) == 0)
            r3_row_assert_00257b7c(r3_row_msg_mcolorobject_0049fc54);
        dest = field_offset == 0x140 ? &face->text_140 : &face->text_170;
        if (&GT_LOAD_P(R3RowTextSource, text.source_00)->row_020 != dest) {
            r3_row_copy_text_001601c4(dest, &GT_LOAD_P(R3RowTextSource, text.source_00)->row_020);
            dest->extra = GT_LOAD_P(R3RowTextSource, text.source_00)->row_020.extra;
        }
        (void)r3_row_release_slot_002579ec(&face);
        (void)r3_row_release_slot_002579ec(&text);
    }
}

static __inline__ __attribute__((unused)) void
r3_row_string_write_textboxface(R3RowSlot *result, R3RowOwner *owner, s32 mode,
                                R3RowSlot *holder, u32 field_offset)
{
    R3RowTextBoxFace *face = 0;
    if (mode == 0) {
        R3RowSlot temp;
        r3_row_fill_textboxface_0018a170((GT_PTR32(R3RowTextBoxFace) *) &face, owner);
        if (face == 0)
            r3_row_assert_00257b7c(r3_row_msg_mtextboxface_0049fcb8);
        r3_row_string_field_make_002002f4(&temp, field_offset == 0x180 ? &face->text_180 : &face->text_1b0);
        if (result != &temp)
            r3_row_assign_smart_00257ad8(result, GT_LOAD_P(R3RowScriptObject, temp.value_00));
        (void)r3_row_release_slot_002579ec(&temp);
        (void)r3_row_release_slot_002579ec(&face);
        return;
    }
    if (mode != 1)
        return;
    {
        R3RowTextSlot text;
        R3RowText *dest;
        r3_row_holder_text_001ffe58(&text, holder);
        r3_row_fill_textboxface_0018a170((GT_PTR32(R3RowTextBoxFace) *) &face, owner);
        if (face == 0)
            r3_row_assert_00257b7c(r3_row_msg_mtextboxface_0049fcb8);
        if (GT_LOAD_P(R3RowTextSource, text.source_00) == 0)
            r3_row_assert_00257b7c(r3_row_msg_mcolorobject_0049fcf4);
        dest = field_offset == 0x180 ? &face->text_180 : &face->text_1b0;
        if (&GT_LOAD_P(R3RowTextSource, text.source_00)->row_020 != dest) {
            r3_row_copy_text_001601c4(dest, &GT_LOAD_P(R3RowTextSource, text.source_00)->row_020);
            dest->extra = GT_LOAD_P(R3RowTextSource, text.source_00)->row_020.extra;
        }
        (void)r3_row_release_slot_002579ec(&face);
        (void)r3_row_release_slot_002579ec(&text);
    }
}

extern void r3ru_00188050_mtextface_float_130(R3RowSlot *result, R3RowOwner *owner, s32 mode, R3RowSlot *holder);
extern void r3ru_00188154_mtextface_float_134(R3RowSlot *result, R3RowOwner *owner, s32 mode, R3RowSlot *holder);
extern void r3ru_00188724_mtextface_string_140(R3RowSlot *result, R3RowOwner *owner, s32 mode, R3RowSlot *holder);
extern void r3ru_00188a3c_mtextface_string_170(R3RowSlot *result, R3RowOwner *owner, s32 mode, R3RowSlot *holder);
extern void r3ru_0018b064_mtextboxface_float_170(R3RowSlot *result, R3RowOwner *owner, s32 mode, R3RowSlot *holder);
extern void r3ru_0018b168_mtextboxface_float_174(R3RowSlot *result, R3RowOwner *owner, s32 mode, R3RowSlot *holder);
extern void r3ru_0018b738_mtextboxface_string_180(R3RowSlot *result, R3RowOwner *owner, s32 mode, R3RowSlot *holder);
extern void r3ru_0018ba50_mtextboxface_string_1b0(R3RowSlot *result, R3RowOwner *owner, s32 mode, R3RowSlot *holder);
#endif
