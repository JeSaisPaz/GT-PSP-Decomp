/* GT PSP EBOOT 0x00187ab4 - read or write the flagged byte at +0x127 of the game object. */
#include "c2r3_flagged.h"

u32 r3fl_00187ab4_flagged_byte(R3ScriptValueSlot *result, R3FlagPropertyOwner *owner, s32 mode, const R3ScriptValueSlot *value_holder)
{
    R3FlagByteObject *object GT_SLOT_INIT;

    if (mode == 0) {
        R3ScriptValueSlot temp;
        u8 byte;
        r3_flag_maker_001856cc((GT_PTR32(R3FlagByteObject) *) &object, owner);
        if (object == 0)
            r3_flag_assert_00257b7c(r3_flag_text_0049f9f0);
        byte = object->byte_127;
        r3_flag_bool_make_00281b1c(&temp, byte != 0 ? 1u : 0u);
        if (result != &temp)
            r3_flag_value_assign_00257ad8(result, GT_LOAD_P(R3ScriptObject, temp.value_00));
        (void)r3_flag_value_release_002579ec(&temp);
        return r3_flag_object_release_002579ec((GT_PTR32(R3FlagByteObject) *) &object);
    }
    if (mode == 1) {
        R3ScriptObject *value;
        u32 truth;
        r3_flag_maker_001856cc((GT_PTR32(R3FlagByteObject) *) &object, owner);
        if (object == 0)
            r3_flag_assert_00257b7c(r3_flag_text_0049f9f0);
        value = GT_LOAD_P(R3ScriptObject, value_holder->value_00);
        if (value == 0)
            r3_flag_assert_00257b7c(r3_flag_text_0049f9e8);
        truth = GT_LOAD_FN(GtFn_R3ScriptVtable_truth, GT_LOAD_P(const R3ScriptVtable, value->vtable)->truth)(value);
        object->byte_1b4 = (u8)mode;
        object->byte_127 = (u8)(truth != 0 ? 1 : 0);
        return r3_flag_object_release_002579ec((GT_PTR32(R3FlagByteObject) *) &object);
    }
    return 1u;
}
