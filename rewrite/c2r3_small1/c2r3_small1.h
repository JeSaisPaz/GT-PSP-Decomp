/* GT PSP EBOOT 0x001852ec..0x001a4c24 - small leaf wrappers: tail calls, vtable stores and field clears.
 */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef C2R3_SMALL1_H
#define C2R3_SMALL1_H
#include "../include/gt_types.h"

typedef struct R3BranchFieldObj { u8 pad_000[0x120]; u32 handle_120; } R3BranchFieldObj;
typedef struct R3VtableCarrierObj {
    GT_PTR32(const u8) vtable_00;
    u8 pad_004[0x34];
    GT_PTR32(const u8) vtable_38;
} R3VtableCarrierObj;
typedef struct R3ClearFieldsObj {
    u8 pad_000[0x118];
    u8 byte_118;
    u8 pad_119[0x37];
    u8 byte_150;
    u8 byte_151;
    u8 byte_152;
    u8 pad_153[0x1d];
    u32 word_170;
    u32 word_174;
} R3ClearFieldsObj;
typedef struct R3FlagBytePairObj {
    u8 pad_000[0x1b4];
    u8 flag_1b4;
    u8 pad_1b5[0x34];
    u8 field_1e9;
} R3FlagBytePairObj;
typedef struct R3SoundFlagsObj { u8 pad_000[0x13c]; u32 flags_13c; } R3SoundFlagsObj;
typedef struct R3DeactivateObj { u8 pad_000[0xa0]; u32 cleared_a0; } R3DeactivateObj;
typedef struct R3ClearB4Obj { u8 pad_000[0xb4]; u32 cleared_b4; } R3ClearB4Obj;
typedef struct R3EventObject R3EventObject;
typedef struct R3GeoObject {
    u8 pad_000[0x4a8];
    s32 int_4a8;
    s32 int_4ac;
    u8 pad_4b0[8];
    float value_4b8;
} R3GeoObject;
_Static_assert(offsetof(R3BranchFieldObj, handle_120) == 0x120, "handle_120");
_Static_assert(offsetof(R3ClearFieldsObj, byte_118) == 0x118, "byte_118");
_Static_assert(offsetof(R3ClearFieldsObj, byte_150) == 0x150, "byte_150");
_Static_assert(offsetof(R3ClearFieldsObj, byte_151) == 0x151, "byte_151");
_Static_assert(offsetof(R3ClearFieldsObj, byte_152) == 0x152, "byte_152");
_Static_assert(offsetof(R3ClearFieldsObj, word_170) == 0x170, "word_170");
_Static_assert(offsetof(R3ClearFieldsObj, word_174) == 0x174, "word_174");
_Static_assert(offsetof(R3FlagBytePairObj, flag_1b4) == 0x1b4, "flag_1b4");
_Static_assert(offsetof(R3FlagBytePairObj, field_1e9) == 0x1e9, "field_1e9");
_Static_assert(offsetof(R3SoundFlagsObj, flags_13c) == 0x13c, "flags_13c");
_Static_assert(offsetof(R3DeactivateObj, cleared_a0) == 0xa0, "cleared_a0");
_Static_assert(offsetof(R3ClearB4Obj, cleared_b4) == 0xb4, "cleared_b4");
_Static_assert(offsetof(R3GeoObject, int_4a8) == 0x4a8, "int_4a8");
_Static_assert(offsetof(R3GeoObject, int_4ac) == 0x4ac, "int_4ac");
_Static_assert(offsetof(R3GeoObject, value_4b8) == 0x4b8, "value_4b8");
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R3VtableCarrierObj, vtable_00) == 0, "vtable_00");
_Static_assert(offsetof(R3VtableCarrierObj, vtable_38) == 0x38, "vtable_38");
#endif
extern const u8 r3_small_vtable_004c5ae8[];
extern const u8 r3_small_vtable_004c5d40[];
extern const u8 r3_small_vtable_004c5138[];
extern const u8 r3_small_vtable_004c5390[];
extern const u8 r3_small_vtable_004b6aa8[];
extern const u8 r3_small_vtable_004b6d00[];
extern u32 r3_small_locked_00190810(R3BranchFieldObj *obj);
extern u32 r3_small_locked_001908a8(R3BranchFieldObj *obj);
extern u32 r3_small_ctor_00190d78(R3VtableCarrierObj *obj);
extern u32 r3_small_ctor_00209d40(R3VtableCarrierObj *obj);
extern void r3_small_base_0018de44(R3DeactivateObj *obj);
extern void r3_small_base_0020c5b8(R3ClearB4Obj *obj);
extern void r3_small_setup_001fc9bc(R3EventObject *obj);
extern void r3_small_setup_001fe218(R3EventObject *obj, void *);
extern void r3_small_apply_0018e8a0(R3EventObject *obj, u32 flag);
extern void r3_small_apply_0018f9d4(R3EventObject *obj, u32 flag);
extern void r3_small_sound_0019bab0(R3SoundFlagsObj *obj, u32);
extern void r3_small_geo_00191064(R3GeoObject *obj, float a, float b, float c, float d);
u32 r3sm_001912d8_select_locked_read(R3BranchFieldObj *obj);
extern void r3_small_locked_00190c00(R3BranchFieldObj *obj, u32);
extern void r3_small_locked_00190574(R3BranchFieldObj *obj, u32);
void r3sm_001912f4_select_locked_writer(R3BranchFieldObj *obj, u32 value2);
u32 r3sm_00191714_ctor(R3VtableCarrierObj *obj);
u32 r3sm_00196fcc_ctor(R3VtableCarrierObj *obj);
u32 r3sm_0019e9e4_ctor(R3VtableCarrierObj *obj);
void r3sm_001a4c24_clear_fields(R3ClearFieldsObj *obj);
void r3sm_001852ec_set_flag_byte(R3FlagBytePairObj *obj, u32 value_word);
void r3sm_0019bcc8_enter_sound(R3SoundFlagsObj *obj, u32 value2);
void r3sm_001899c0_update_pose(R3GeoObject *obj);
void r3sm_0018dfe0_clear_a0(R3DeactivateObj *obj);
void r3sm_0019c710_clear_b4(R3ClearB4Obj *obj);
void r3sm_0018ea4c_setup_apply(R3EventObject *obj);
void r3sm_0018ea78_setup_apply(R3EventObject *obj, void *object2);
void r3sm_0018fb9c_setup_arrow(R3EventObject *obj);
void r3sm_0018fbc8_setup_arrow(R3EventObject *obj, void *object2);
#endif
