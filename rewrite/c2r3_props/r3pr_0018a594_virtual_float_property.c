/* GT PSP EBOOT 0x0018a594 - read or write the virtual float property. */
#include "c2r3_props.h"
void r3pr_0018a594_virtual_float_property(R3PropsSlot *result, R3PropsOwner *owner, s32 mode, const R3PropsSlot *holder)
{
    R3PropsFaceObject *object = 0;
    if (mode == 0) {
        R3PropsSlot temp;
        float value;
        r3_props_fill_face_0018a170((GT_PTR32(R3PropsFaceObject) *) &object, owner);
        if (object == 0)
            r3_props_assert_00257b7c(r3_props_msg_mtextboxface_0049fcb8);
        value = GT_LOAD_FN(GtFn_R3PropsFaceVtable_read_float, GT_LOAD_P(const R3PropsFaceVtable, object->vtable_000)->read_float)(object);
        r3_props_make_float_00283eec(&temp, value);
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
        float value;
        r3_props_fill_face_0018a170((GT_PTR32(R3PropsFaceObject) *) &object, owner);
        if (object == 0)
            r3_props_assert_00257b7c(r3_props_msg_mtextboxface_0049fcb8);
        member = GT_LOAD_P(R3PropsScriptObject, holder->value_00);
        if (member == 0)
            r3_props_assert_00257b7c(r3_props_msg_mtextboxface2_0049fc7c);
        value = GT_LOAD_FN(GtFn_R3PropsScriptVtable_float_value, GT_LOAD_P(const R3PropsScriptVtable, member->vtable_000)->float_value)(member);
        GT_LOAD_FN(GtFn_R3PropsFaceVtable_write_float, GT_LOAD_P(const R3PropsFaceVtable, object->vtable_000)->write_float)(object, value);
        (void)r3_props_release_slot_002579ec(&object);
    }
}
