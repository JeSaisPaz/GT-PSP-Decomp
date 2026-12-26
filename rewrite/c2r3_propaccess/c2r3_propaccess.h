/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
/* GT PSP EBOOT 0x00188848..0x0018bb74 - read a float field into a script value or store the holder's virtual value.
 * Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef C2R3_PROPACCESS_H
#define C2R3_PROPACCESS_H
#include "../include/gt_types.h"

typedef struct R3PropOwner R3PropOwner;
typedef struct R3PropObject R3PropObject;
typedef struct R3PropScript R3PropScript;
typedef struct R3PropVtable R3PropVtable;
typedef struct R3PropValueSlot { GT_PTR32(R3PropScript) value_00; } R3PropValueSlot;
struct R3PropScript { GT_PTR32(const R3PropVtable) vtable; };
typedef float (*GtFn_R3PropVtable_read_value)(R3PropScript *);
struct R3PropVtable {
    u8 pad_000[0x54];
    GT_FNPTR32(GtFn_R3PropVtable_read_value) read_value;
};
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(R3PropValueSlot) == 4, "R3PropValueSlot size");
_Static_assert(sizeof(R3PropScript) == 4, "R3PropScript size");
_Static_assert(offsetof(R3PropVtable, read_value) == 0x54, "R3PropVtable read_value");
#endif

typedef struct R3PropObject {
    u8 pad_000[0x14c];
    float value_14c;
    u32 sentinel_150;
    u8 pad_154[0x38];
    float value_18c;
    union { float value_190; s32 sentinel_190; } at_190;
    u8 pad_194[0x20];
    u8 flag_1b4;
    u8 pad_1b5[0x1b];
    float value_1d0;
    u8 pad_1d4[0x20];
    u8 flag_1f4;
} R3PropObject;
_Static_assert(offsetof(R3PropObject, value_14c) == 0x14c, "value_14c");
_Static_assert(offsetof(R3PropObject, sentinel_150) == 0x150, "sentinel_150");
_Static_assert(offsetof(R3PropObject, value_18c) == 0x18c, "value_18c");
_Static_assert(offsetof(R3PropObject, at_190) == 0x190, "at_190");
_Static_assert(offsetof(R3PropObject, flag_1b4) == 0x1b4, "flag_1b4");
_Static_assert(offsetof(R3PropObject, value_1d0) == 0x1d0, "value_1d0");
_Static_assert(offsetof(R3PropObject, flag_1f4) == 0x1f4, "flag_1f4");

extern void r3_prop_assert_00257b7c(const char *message);
extern void r3_prop_make_float_00283eec(R3PropValueSlot *out, float value);
extern void r3_prop_value_assign_00257ad8(R3PropValueSlot *out, R3PropScript *value);
extern u32 r3_prop_value_release_002579ec(R3PropValueSlot *slot);
extern u32 r3_prop_object_release_002579ec(GT_PTR32(R3PropObject) *slot);
extern void r3_prop_maker_001856cc(GT_PTR32(R3PropObject) *out, R3PropOwner *owner);
extern const char r3_prop_text_0049f9f0[];
extern const char r3_prop_text_0049f9e8[];
u32 r3pa_00188848_property_accessor(R3PropValueSlot *result, R3PropOwner *owner, s32 mode, const R3PropValueSlot *value_holder);
extern void r3_prop_maker_001856cc(GT_PTR32(R3PropObject) *out, R3PropOwner *owner);
extern const char r3_prop_text_0049f9f0[];
extern const char r3_prop_text_0049f9e8[];
u32 r3pa_00188b60_property_accessor(R3PropValueSlot *result, R3PropOwner *owner, s32 mode, const R3PropValueSlot *value_holder);
extern void r3_prop_maker_0018a170(GT_PTR32(R3PropObject) *out, R3PropOwner *owner);
extern const char r3_prop_text_0049fcb8[];
extern const char r3_prop_text_0049fc7c[];
u32 r3pa_0018b85c_property_accessor(R3PropValueSlot *result, R3PropOwner *owner, s32 mode, const R3PropValueSlot *value_holder);
extern void r3_prop_maker_0018a170(GT_PTR32(R3PropObject) *out, R3PropOwner *owner);
extern const char r3_prop_text_0049fcb8[];
extern const char r3_prop_text_0049fc7c[];
u32 r3pa_0018bb74_property_accessor(R3PropValueSlot *result, R3PropOwner *owner, s32 mode, const R3PropValueSlot *value_holder);
#endif
