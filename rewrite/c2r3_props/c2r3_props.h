/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
/* GT PSP EBOOT 0x001840d8..0x001a1f94 - property parser, property value slots and visitor accessors. */
#ifndef C2R3_PROPS_H
#define C2R3_PROPS_H
#include "../include/gt_types.h"

typedef struct R3PropsOwner R3PropsOwner;
typedef struct R3PropsParser R3PropsParser;
typedef struct R3PropsScriptObject R3PropsScriptObject;
typedef struct R3PropsScriptVtable R3PropsScriptVtable;
typedef struct R3PropsFaceObject R3PropsFaceObject;
typedef struct R3PropsFaceVtable R3PropsFaceVtable;
typedef struct R3PropsFloatObject R3PropsFloatObject;
typedef struct R3PropsPropVtable R3PropsPropVtable;
typedef struct R3PropsVisitor R3PropsVisitor;
typedef struct R3PropsVisitorVtable R3PropsVisitorVtable;

typedef struct R3PropsSlot { GT_PTR32(R3PropsScriptObject) value_00; } R3PropsSlot;
typedef struct R3PropsTextSlot { GT_PTR32(u8) text_00; } R3PropsTextSlot;
typedef struct R3PropsStringRep { u32 length_00; u8 pad_004[8]; } R3PropsStringRep;

struct R3PropsScriptObject { GT_PTR32(const R3PropsScriptVtable) vtable_000; };
typedef u32 (*GtFn_R3PropsScriptVtable_truth)(R3PropsScriptObject *);
typedef float (*GtFn_R3PropsScriptVtable_float_value)(R3PropsScriptObject *);
typedef struct R3PropsScriptVtable {
    u8 pad_000[0x3c];
    GT_FNPTR32(GtFn_R3PropsScriptVtable_truth) truth;
    u8 pad_040[0x14];
    GT_FNPTR32(GtFn_R3PropsScriptVtable_float_value) float_value;
} R3PropsScriptVtable;

typedef float (*GtFn_R3PropsFaceVtable_read_float)(R3PropsFaceObject *);
typedef void (*GtFn_R3PropsFaceVtable_write_float)(R3PropsFaceObject *, float);
typedef void (*GtFn_R3PropsFaceVtable_write_text)(R3PropsFaceObject *, u8 *);
typedef struct R3PropsFaceVtable {
    u8 pad_000[0x1ac];
    GT_FNPTR32(GtFn_R3PropsFaceVtable_read_float) read_float;
    u8 pad_1b0[4];
    GT_FNPTR32(GtFn_R3PropsFaceVtable_write_float) write_float;
    u8 pad_1b8[4];
    GT_FNPTR32(GtFn_R3PropsFaceVtable_write_text) write_text;
} R3PropsFaceVtable;
struct R3PropsFaceObject {
    GT_PTR32(const R3PropsFaceVtable) vtable_000;
    u8 pad_004[0xfc];
    GT_PTR32(u8) text_100;
    u8 pad_104[0x20];
    u8 byte_124;
    u8 byte_125;
    u8 pad_126[0x1a];
    GT_PTR32(u8) text_140;
    u8 pad_144[0x20];
    u8 byte_164;
    u8 byte_165;
    u8 pad_166[0x4e];
    u8 byte_1b4;
    u8 pad_1b5[0x3f];
    u8 byte_1f4;
};

typedef struct R3PropsKeywordHalfOwner {
    u8 pad_000[4];
    GT_PTR32(u8) name_004;
    u8 pad_008[4];
    GT_PTR32(u16) target_00c;
} R3PropsKeywordHalfOwner;
typedef struct R3PropsKeywordWordOwner {
    u8 pad_000[4];
    GT_PTR32(u8) name_004;
    u8 pad_008[4];
    GT_PTR32(u32) target_00c;
} R3PropsKeywordWordOwner;
typedef struct R3PropsKeywordByteOwner {
    u8 pad_000[4];
    GT_PTR32(u8) name_004;
    u8 pad_008[4];
    GT_PTR32(u8) target_00c;
} R3PropsKeywordByteOwner;
typedef struct R3PropsKeywordTextOwner {
    u8 pad_000[4];
    GT_PTR32(u8) name_004;
    u8 pad_008[4];
    GT_PTR32(R3PropsTextSlot) target_00c;
} R3PropsKeywordTextOwner;

typedef struct R3PropsPropDescriptor {
    GT_PTR32(const R3PropsPropVtable) vtable;
    GT_PTR32(u8) text;
    s32 tag;
    GT_PTR32(void) field;
} R3PropsPropDescriptor;
struct R3PropsVisitor { GT_PTR32(const R3PropsVisitorVtable) vtable; };
typedef void (*GtFn_R3PropsVisitorVtable_read)(R3PropsVisitor *, R3PropsPropDescriptor *, const R3PropsVisitorVtable *, float);
typedef struct R3PropsVisitorVtable {
    u8 pad_000[8];
    GT_FNPTR32(GtFn_R3PropsVisitorVtable_read) read;
} R3PropsVisitorVtable;
typedef struct R3PropsTextVisitor R3PropsTextVisitor;
typedef struct R3PropsTextVisitorVtable R3PropsTextVisitorVtable;
typedef void (*GtFn_R3PropsTextVisitorVtable_read)(R3PropsTextVisitor *, R3PropsPropDescriptor *, u8 *, const R3PropsTextVisitorVtable *, float);
struct R3PropsTextVisitorVtable {
    u8 pad_000[8];
    GT_FNPTR32(GtFn_R3PropsTextVisitorVtable_read) read;
};
struct R3PropsTextVisitor { GT_PTR32(const R3PropsTextVisitorVtable) vtable; };

typedef struct R3PropsLookupContext { GT_PTR32(const void) table_00; GT_PTR32(void) state_04; } R3PropsLookupContext;

typedef struct R3PropsIntOwner {
    u8 pad_000[0x120];
    u32 value_120;
    u8 pad_124[0x10];
    u32 value_134;
} R3PropsIntOwner;
typedef struct R3PropsLookupOwner {
    u8 pad_000[0x120];
    GT_PTR32(R3PropsScriptObject) object_120;
} R3PropsLookupOwner;

#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(R3PropsSlot) == 4, "R3PropsSlot size");
_Static_assert(sizeof(R3PropsTextSlot) == 4, "R3PropsTextSlot size");
_Static_assert(offsetof(R3PropsScriptVtable, truth) == 0x3c, "R3PropsScriptVtable truth");
_Static_assert(offsetof(R3PropsScriptVtable, float_value) == 0x54, "R3PropsScriptVtable float_value");
_Static_assert(offsetof(R3PropsFaceVtable, read_float) == 0x1ac, "R3PropsFaceVtable read_float");
_Static_assert(offsetof(R3PropsFaceVtable, write_float) == 0x1b4, "R3PropsFaceVtable write_float");
_Static_assert(offsetof(R3PropsFaceVtable, write_text) == 0x1bc, "R3PropsFaceVtable write_text");
_Static_assert(offsetof(R3PropsFaceObject, text_100) == 0x100, "R3PropsFaceObject text_100");
_Static_assert(offsetof(R3PropsFaceObject, text_140) == 0x140, "R3PropsFaceObject text_140");
_Static_assert(offsetof(R3PropsFaceObject, byte_124) == 0x124, "R3PropsFaceObject byte_124");
_Static_assert(offsetof(R3PropsFaceObject, byte_164) == 0x164, "R3PropsFaceObject byte_164");
_Static_assert(offsetof(R3PropsFaceObject, byte_1b4) == 0x1b4, "R3PropsFaceObject byte_1b4");
_Static_assert(offsetof(R3PropsFaceObject, byte_1f4) == 0x1f4, "R3PropsFaceObject byte_1f4");
_Static_assert(offsetof(R3PropsKeywordHalfOwner, target_00c) == 0x0c, "R3PropsKeywordHalfOwner target");
_Static_assert(offsetof(R3PropsKeywordTextOwner, target_00c) == 0x0c, "R3PropsKeywordTextOwner target");
_Static_assert(offsetof(R3PropsPropDescriptor, text) == 0x04, "R3PropsPropDescriptor text");
_Static_assert(offsetof(R3PropsPropDescriptor, tag) == 0x08, "R3PropsPropDescriptor tag");
_Static_assert(offsetof(R3PropsPropDescriptor, field) == 0x0c, "R3PropsPropDescriptor field");
_Static_assert(sizeof(R3PropsPropDescriptor) == 16, "R3PropsPropDescriptor size");
_Static_assert(offsetof(R3PropsVisitorVtable, read) == 0x08, "R3PropsVisitorVtable read");
_Static_assert(sizeof(R3PropsLookupContext) == 8, "R3PropsLookupContext size");
_Static_assert(offsetof(R3PropsIntOwner, value_134) == 0x134, "R3PropsIntOwner value_134");
_Static_assert(offsetof(R3PropsLookupOwner, object_120) == 0x120, "R3PropsLookupOwner object_120");
#endif

extern u8 r3_props_empty_string_00570fdc[];
extern u8 r3_props_empty_rep_00570fd0[];
extern const u8 r3_props_keyword_digit_0049f960[];
extern const u8 r3_props_keyword_text_0049f968[];
extern const u8 r3_props_keyword_string_0049f968[];
extern const char r3_props_msg_mtextface_0049f9f0[];
extern const char r3_props_msg_hobject_0049f9e8[];
extern const char r3_props_msg_mcolor_0049fcf4[];
extern const char r3_props_msg_mtextboxface_0049fcb8[];
extern const char r3_props_msg_mtextboxface2_0049fc7c[];
extern const char r3_props_msg_mcolorobject_0049fc54[];
extern const char r3_props_msg_mscalar_004a0ae0[];
extern const char r3_props_msg_mscalebar_004a096c[];
extern const char r3_props_msg_hobject2_004a085c[];
extern const u8 r3_props_string_table_0048855c[];
extern const R3PropsPropVtable r3_props_prop_int_vtable_004c9978;
extern const R3PropsPropVtable r3_props_prop_base_vtable_004c9990;
extern const R3PropsPropVtable r3_props_prop_string_vtable_004c99d8;

extern void r3_props_string_copy_00384f44(GT_PTR32(u8) *out, GT_PTR32(u8) *source);
extern void r3_props_string_construct_00381eb8(GT_PTR32(u8) *out, const u8 *text, u8 *scratch);
extern s32 r3_props_memcmp_00332170(u8 *a, u8 *b, u32 length);
extern s32 r3_props_string_decrement_0035c804(u8 *text, s32 decrement);
extern void r3_props_string_dispose_0038142c(u8 *rep, u8 *scratch);
extern u32 r3_props_parser_step_00183a74(R3PropsParser *parser, GT_PTR32(u8) *slot);
extern void r3_props_parser_close_0018282c(R3PropsParser *parser, u32 depth);
extern s32 r3_props_parse_00181d5c(u8 *text);
extern u32 r3_props_parse_00181da4(u8 *text);
extern u32 r3_props_parse_00181db0(u8 *text);
extern u32 r3_props_bool_00373bfc(u8 *text);
extern GT_PTR32(u8) *r3_props_string_assign_003815e0(GT_PTR32(u8) *target, GT_PTR32(u8) *source);
extern void r3_props_assert_00257b7c(const char *message);
extern void r3_props_assign_smart_00257ad8(R3PropsSlot *out, R3PropsScriptObject *value);
extern u32 r3_props_release_slot_002579ec(void *slot);
extern void r3_props_fill_face_001856cc(GT_PTR32(R3PropsFaceObject) *out, R3PropsOwner *owner);
extern void r3_props_fill_face_0018a170(GT_PTR32(R3PropsFaceObject) *out, R3PropsOwner *owner);
extern void r3_props_make_bool_00281b1c(R3PropsSlot *out, u32 truth);
extern void r3_props_make_float_00283eec(R3PropsSlot *out, float value);
extern void r3_props_make_float_slot_003885ac(R3PropsSlot *out, float value);
extern void r3_props_string_field_make_002002f4(R3PropsSlot *out, GT_PTR32(u8) *field);
extern float r3_props_get_setting_001990a8(R3PropsFloatObject *options);
extern void r3_props_set_setting_001990b0(R3PropsFloatObject *options, float value);
extern float r3_props_get_setting_00199144(R3PropsFloatObject *options);
extern void r3_props_set_setting_0019914c(R3PropsFloatObject *options, float value);
extern void r3_props_holder_text_001ffe58(R3PropsTextSlot *out, const R3PropsSlot *holder);
extern float r3_props_holder_float_003885d4(const R3PropsSlot *holder);
extern void r3_props_make_float_container_0019cd48(GT_PTR32(R3PropsFloatObject) *out, R3PropsOwner *owner);
extern void r3_props_make_options_00199d60(GT_PTR32(R3PropsFloatObject) *out, R3PropsOwner *owner, s32 mode, const R3PropsSlot *holder);
extern float r3_props_get_0019cb98(R3PropsFloatObject *object, u32 index);
extern float r3_props_get_0019cbb4(R3PropsFloatObject *object, u32 index);
extern void r3_props_set_0019ca40(R3PropsFloatObject *object, float value);
extern void r3_props_set_0019cab4(R3PropsFloatObject *object, float value);
extern void r3_props_lookup_init_0031c920(R3PropsLookupContext *map, const u8 *table);
extern R3PropsScriptObject *r3_props_lookup_find_0031ca54(R3PropsLookupContext *map, u8 *text, u32 flags);

static __inline__ __attribute__((unused)) u32 r3_props_text_length(const u8 *text)
{
    union {
        GT_PTR32(const u8) text;
        GT_PTR32(const R3PropsStringRep) rep;
    } view;
    GT_STORE_P(view.text , text - 12);
    return GT_LOAD_P(const R3PropsStringRep, view.rep)->length_00;
}

static __inline__ __attribute__((unused)) void r3_props_release_text(u8 *text, u8 *scratch)
{
    if (text - 12 == r3_props_empty_rep_00570fd0)
        return;
    if (r3_props_string_decrement_0035c804(text - 4, -1) <= 0)
        r3_props_string_dispose_0038142c(text - 12, scratch);
}

#define R3_PROPS_KEYWORD_PROLOG(owner_type, owner, keyword) \
    GT_PTR32(u8) mine = 0; \
    u8 *theirs = 0; \
    u8 scratch_construct[4]; \
    u8 scratch_release_a[4]; \
    u8 scratch_release_b[4]; \
    u8 scratch_release_c[4]; \
    u32 mine_length; \
    u32 their_length; \
    u32 shorter; \
    u32 order; \
    s32 compared; \
    u8 *text; \
    u32 token; \
    (void)(owner_type)(owner); \
    r3_props_string_copy_00384f44(&mine, &(owner)->name_004); \
    r3_props_string_construct_00381eb8((GT_PTR32(u8) *) &theirs, keyword, scratch_construct); \
    mine_length = r3_props_text_length(GT_LOAD_P(u8, mine)); \
    their_length = r3_props_text_length(theirs); \
    shorter = their_length < mine_length ? their_length : mine_length; \
    order = mine_length - their_length; \
    compared = r3_props_memcmp_00332170(GT_LOAD_P(u8, mine), theirs, shorter); \
    if (compared != 0) \
        order = (u32)compared; \
    r3_props_release_text(theirs, scratch_release_a); \
    r3_props_release_text(GT_LOAD_P(u8, mine), scratch_release_b); \
    if (order != 0) \
        return; \
    text = r3_props_empty_string_00570fdc; \
    (void)r3_props_parser_step_00183a74(parser, (GT_PTR32(u8) *) &text); \
    token = r3_props_parser_step_00183a74(parser, (GT_PTR32(u8) *) &text); \
    (void)token;

#define R3_PROPS_KEYWORD_EPILOG \
    r3_props_parser_close_0018282c(parser, 1u); \
    r3_props_release_text(text, scratch_release_c);

static __inline__ __attribute__((unused)) void r3_props_keyword_half(R3PropsKeywordHalfOwner *owner, R3PropsParser *parser)
{
    R3_PROPS_KEYWORD_PROLOG(R3PropsKeywordHalfOwner *, owner, r3_props_keyword_digit_0049f960)
    if (token == 257u) {
        *GT_LOAD_P(u16, owner->target_00c) = (u16)r3_props_parse_00181d5c(text);
    }
    R3_PROPS_KEYWORD_EPILOG
}
static __inline__ __attribute__((unused)) void r3_props_keyword_word_00181da4(R3PropsKeywordWordOwner *owner, R3PropsParser *parser)
{
    R3_PROPS_KEYWORD_PROLOG(R3PropsKeywordWordOwner *, owner, r3_props_keyword_digit_0049f960)
    if (token == 257u) {
        *GT_LOAD_P(u32, owner->target_00c) = r3_props_parse_00181da4(text);
    }
    R3_PROPS_KEYWORD_EPILOG
}
static __inline__ __attribute__((unused)) void r3_props_keyword_word_00181db0(R3PropsKeywordWordOwner *owner, R3PropsParser *parser)
{
    R3_PROPS_KEYWORD_PROLOG(R3PropsKeywordWordOwner *, owner, r3_props_keyword_digit_0049f960)
    if (token == 257u) {
        *GT_LOAD_P(u32, owner->target_00c) = r3_props_parse_00181db0(text);
    }
    R3_PROPS_KEYWORD_EPILOG
}
static __inline__ __attribute__((unused)) void r3_props_keyword_byte(R3PropsKeywordByteOwner *owner, R3PropsParser *parser)
{
    R3_PROPS_KEYWORD_PROLOG(R3PropsKeywordByteOwner *, owner, r3_props_keyword_digit_0049f960)
    if (token == 257u) {
        *GT_LOAD_P(u8, owner->target_00c) = r3_props_bool_00373bfc(text) != 0 ? 1 : 0;
    }
    R3_PROPS_KEYWORD_EPILOG
}
static __inline__ __attribute__((unused)) void r3_props_keyword_text(R3PropsKeywordTextOwner *owner, R3PropsParser *parser)
{
    R3_PROPS_KEYWORD_PROLOG(R3PropsKeywordTextOwner *, owner, r3_props_keyword_text_0049f968)
    if (token == 258u) {
        (void)r3_props_string_assign_003815e0(&GT_LOAD_P(R3PropsTextSlot, owner->target_00c)->text_00, (GT_PTR32(u8) *) &text);
    }
    R3_PROPS_KEYWORD_EPILOG
}

#define R3_PROPS_KEYWORD_DECL(name) \
    void r3pr_##name(R3PropsKeywordOwner *owner, R3PropsParser *parser)

void r3pr_001840d8_keyword_half(R3PropsKeywordHalfOwner *owner, R3PropsParser *parser);
void r3pr_001843f0_keyword_word_a(R3PropsKeywordWordOwner *owner, R3PropsParser *parser);
void r3pr_0018457c_keyword_word_b(R3PropsKeywordWordOwner *owner, R3PropsParser *parser);
void r3pr_00184a28_keyword_byte(R3PropsKeywordByteOwner *owner, R3PropsParser *parser);
void r3pr_00184d50_keyword_text(R3PropsKeywordTextOwner *owner, R3PropsParser *parser);
void r3pr_00187318_string_property(R3PropsSlot *result, R3PropsOwner *owner, s32 mode, const R3PropsSlot *holder);
void r3pr_0018742c_virtual_float_property(R3PropsSlot *result, R3PropsOwner *owner, s32 mode, const R3PropsSlot *holder);
void r3pr_00187690_bool_property(R3PropsSlot *result, R3PropsOwner *owner, s32 mode, const R3PropsSlot *holder);
void r3pr_0018a480_string_property(R3PropsSlot *result, R3PropsOwner *owner, s32 mode, const R3PropsSlot *holder);
void r3pr_0018a594_virtual_float_property(R3PropsSlot *result, R3PropsOwner *owner, s32 mode, const R3PropsSlot *holder);
void r3pr_0018a6a4_bool_property(R3PropsSlot *result, R3PropsOwner *owner, s32 mode, const R3PropsSlot *holder);
void r3pr_00190294_int_property(R3PropsIntOwner *self, R3PropsVisitor *visitor, float fvalue3);
void r3pr_00191bb8_int_property(R3PropsIntOwner *self, R3PropsVisitor *visitor, float fvalue3);
void r3pr_0019ac14_float_setting(R3PropsSlot *result, R3PropsOwner *owner, s32 mode, const R3PropsSlot *holder);
void r3pr_0019ad14_float_setting(R3PropsSlot *result, R3PropsOwner *owner, s32 mode, const R3PropsSlot *holder);
void r3pr_0019cf88_float_property(R3PropsSlot *result, R3PropsOwner *owner, s32 mode, const R3PropsSlot *holder);
void r3pr_0019d084_float_property(R3PropsSlot *result, R3PropsOwner *owner, s32 mode, const R3PropsSlot *holder);
void r3pr_001a1f94_visit_string(R3PropsLookupOwner *self, R3PropsTextVisitor *visitor, float fvalue3);
#endif
