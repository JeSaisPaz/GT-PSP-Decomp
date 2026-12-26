/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
/* GT PSP EBOOT 0x0018779c..0x0018be70 - read or write a flagged byte member of a face object.
 * Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef C2R3_FLAGGED_H
#define C2R3_FLAGGED_H
#include "../include/gt_types.h"

typedef struct R3FlagByteObject R3FlagByteObject;
typedef struct R3FlagPropertyOwner R3FlagPropertyOwner;
typedef struct R3ScriptObject R3ScriptObject;
typedef struct R3ScriptVtable R3ScriptVtable;
typedef struct R3ScriptValueSlot { GT_PTR32(R3ScriptObject) value_00; } R3ScriptValueSlot;
struct R3ScriptObject { GT_PTR32(const R3ScriptVtable) vtable; };
typedef u32 (*GtFn_R3ScriptVtable_truth)(R3ScriptObject *);
struct R3ScriptVtable {
    u8 pad_000[0x3c];
    GT_FNPTR32(GtFn_R3ScriptVtable_truth) truth;
};
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(R3ScriptValueSlot) == 4, "R3ScriptValueSlot size");
_Static_assert(sizeof(R3ScriptObject) == 4, "R3ScriptObject size");
_Static_assert(offsetof(R3ScriptVtable, truth) == 0x3c, "R3ScriptVtable truth");
#endif

typedef struct R3FlagByteObject {
    u8 pad_000[292];
    u8 byte_124;
    u8 byte_125;
    u8 byte_126;
    u8 byte_127;
    u8 byte_128;
    u8 byte_129;
    u8 pad_12a[58];
    u8 byte_164;
    u8 byte_165;
    u8 byte_166;
    u8 byte_167;
    u8 byte_168;
    u8 byte_169;
    u8 pad_16a[46];
    u8 byte_198;
    u8 byte_199;
    u8 pad_19a[26];
    u8 byte_1b4;
    u8 pad_1b5[35];
    u8 byte_1d8;
    u8 byte_1d9;
    u8 pad_1da[26];
    u8 byte_1f4;
} R3FlagByteObject;
_Static_assert(offsetof(R3FlagByteObject, byte_124) == 0x124, "byte_124");
_Static_assert(offsetof(R3FlagByteObject, byte_125) == 0x125, "byte_125");
_Static_assert(offsetof(R3FlagByteObject, byte_126) == 0x126, "byte_126");
_Static_assert(offsetof(R3FlagByteObject, byte_127) == 0x127, "byte_127");
_Static_assert(offsetof(R3FlagByteObject, byte_128) == 0x128, "byte_128");
_Static_assert(offsetof(R3FlagByteObject, byte_129) == 0x129, "byte_129");
_Static_assert(offsetof(R3FlagByteObject, byte_164) == 0x164, "byte_164");
_Static_assert(offsetof(R3FlagByteObject, byte_165) == 0x165, "byte_165");
_Static_assert(offsetof(R3FlagByteObject, byte_166) == 0x166, "byte_166");
_Static_assert(offsetof(R3FlagByteObject, byte_167) == 0x167, "byte_167");
_Static_assert(offsetof(R3FlagByteObject, byte_168) == 0x168, "byte_168");
_Static_assert(offsetof(R3FlagByteObject, byte_169) == 0x169, "byte_169");
_Static_assert(offsetof(R3FlagByteObject, byte_198) == 0x198, "byte_198");
_Static_assert(offsetof(R3FlagByteObject, byte_199) == 0x199, "byte_199");
_Static_assert(offsetof(R3FlagByteObject, byte_1b4) == 0x1b4, "byte_1b4");
_Static_assert(offsetof(R3FlagByteObject, byte_1d8) == 0x1d8, "byte_1d8");
_Static_assert(offsetof(R3FlagByteObject, byte_1d9) == 0x1d9, "byte_1d9");
_Static_assert(offsetof(R3FlagByteObject, byte_1f4) == 0x1f4, "byte_1f4");

extern void r3_flag_assert_00257b7c(const char *message);
extern void r3_flag_bool_make_00281b1c(R3ScriptValueSlot *out, u32 truth);
extern void r3_flag_value_assign_00257ad8(R3ScriptValueSlot *out, R3ScriptObject *value);
extern u32 r3_flag_value_release_002579ec(R3ScriptValueSlot *slot);
extern u32 r3_flag_object_release_002579ec(GT_PTR32(R3FlagByteObject) *slot);
extern void r3_flag_maker_001856cc(GT_PTR32(R3FlagByteObject) *out, R3FlagPropertyOwner *owner);
extern void r3_flag_maker_0018a170(GT_PTR32(R3FlagByteObject) *out, R3FlagPropertyOwner *owner);
extern const char r3_flag_text_0049f9e8[];
extern const char r3_flag_text_0049f9f0[];
extern const char r3_flag_text_0049fc7c[];
extern const char r3_flag_text_0049fcb8[];
u32 r3fl_0018779c_flagged_byte(R3ScriptValueSlot *result, R3FlagPropertyOwner *owner, s32 mode, const R3ScriptValueSlot *value_holder);
u32 r3fl_001878a4_flagged_byte(R3ScriptValueSlot *result, R3FlagPropertyOwner *owner, s32 mode, const R3ScriptValueSlot *value_holder);
u32 r3fl_001879ac_flagged_byte(R3ScriptValueSlot *result, R3FlagPropertyOwner *owner, s32 mode, const R3ScriptValueSlot *value_holder);
u32 r3fl_00187ab4_flagged_byte(R3ScriptValueSlot *result, R3FlagPropertyOwner *owner, s32 mode, const R3ScriptValueSlot *value_holder);
u32 r3fl_00188d54_flagged_byte(R3ScriptValueSlot *result, R3FlagPropertyOwner *owner, s32 mode, const R3ScriptValueSlot *value_holder);
u32 r3fl_00188e5c_flagged_byte(R3ScriptValueSlot *result, R3FlagPropertyOwner *owner, s32 mode, const R3ScriptValueSlot *value_holder);
u32 r3fl_0018a7b0_flagged_byte(R3ScriptValueSlot *result, R3FlagPropertyOwner *owner, s32 mode, const R3ScriptValueSlot *value_holder);
u32 r3fl_0018a8b8_flagged_byte(R3ScriptValueSlot *result, R3FlagPropertyOwner *owner, s32 mode, const R3ScriptValueSlot *value_holder);
u32 r3fl_0018a9c0_flagged_byte(R3ScriptValueSlot *result, R3FlagPropertyOwner *owner, s32 mode, const R3ScriptValueSlot *value_holder);
u32 r3fl_0018aac8_flagged_byte(R3ScriptValueSlot *result, R3FlagPropertyOwner *owner, s32 mode, const R3ScriptValueSlot *value_holder);
u32 r3fl_0018bd68_flagged_byte(R3ScriptValueSlot *result, R3FlagPropertyOwner *owner, s32 mode, const R3ScriptValueSlot *value_holder);
u32 r3fl_0018be70_flagged_byte(R3ScriptValueSlot *result, R3FlagPropertyOwner *owner, s32 mode, const R3ScriptValueSlot *value_holder);
u32 r3fl_00187bbc_flag_setter(R3ScriptValueSlot *result, R3FlagPropertyOwner *owner, s32 mode, const R3ScriptValueSlot *value_holder);
u32 r3fl_00187cb8_flag_setter(R3ScriptValueSlot *result, R3FlagPropertyOwner *owner, s32 mode, const R3ScriptValueSlot *value_holder);
u32 r3fl_0018abd0_flag_setter(R3ScriptValueSlot *result, R3FlagPropertyOwner *owner, s32 mode, const R3ScriptValueSlot *value_holder);
u32 r3fl_0018accc_flag_setter(R3ScriptValueSlot *result, R3FlagPropertyOwner *owner, s32 mode, const R3ScriptValueSlot *value_holder);
#endif
