/* GT PSP EBOOT 0x00187690 - read or write the bool property at +0x124. */
#include "c2r3_props.h"
void r3pr_00187690_bool_property(R3PropsSlot *result, R3PropsOwner *owner, s32 mode, const R3PropsSlot *holder)
{
    R3PropsFaceObject *object = 0;
    if (mode == 0) {
        R3PropsSlot temp;
        u8 flag;
        r3_props_fill_face_001856cc((GT_PTR32(R3PropsFaceObject) *) &object, owner);
        if (object == 0)
            r3_props_assert_00257b7c(r3_props_msg_mtextface_0049f9f0);
        flag = object->byte_124 != 0 ? 1 : 0;
        r3_props_make_bool_00281b1c(&temp, flag);
        if (result != &temp)
            r3_props_assign_smart_00257ad8(result, GT_LOAD_P(R3PropsScriptObject, temp.value_00));
        (void)r3_props_release_slot_002579ec(&temp);
        (void)r3_props_release_slot_002579ec(&object);
        return;
    }
    if (mode != 1)
        return;
    {
        R3PropsScriptObject *member;
        u32 truth;
        r3_props_fill_face_001856cc((GT_PTR32(R3PropsFaceObject) *) &object, owner);
        if (object == 0)
            r3_props_assert_00257b7c(r3_props_msg_mtextface_0049f9f0);
        member = GT_LOAD_P(R3PropsScriptObject, holder->value_00);
        if (member == 0)
            r3_props_assert_00257b7c(r3_props_msg_hobject_0049f9e8);
        truth = GT_LOAD_FN(GtFn_R3PropsScriptVtable_truth, GT_LOAD_P(const R3PropsScriptVtable, member->vtable_000)->truth)(member) != 0 ? 1u : 0u;
        object->byte_1b4 = (u8)mode;
        object->byte_124 = (u8)truth;
        object->byte_125 = (u8)truth;
        (void)r3_props_release_slot_002579ec(&object);
    }
}
