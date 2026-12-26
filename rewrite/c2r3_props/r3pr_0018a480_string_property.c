/* GT PSP EBOOT 0x0018a480 - read or write the string property at +0x140. */
#include "c2r3_props.h"
void r3pr_0018a480_string_property(R3PropsSlot *result, R3PropsOwner *owner, s32 mode, const R3PropsSlot *holder)
{
    R3PropsFaceObject *object = 0;
    if (mode == 0) {
        R3PropsSlot temp;
        r3_props_fill_face_0018a170((GT_PTR32(R3PropsFaceObject) *) &object, owner);
        if (object == 0)
            r3_props_assert_00257b7c(r3_props_msg_mtextboxface_0049fcb8);
        r3_props_string_field_make_002002f4(&temp, &object->text_140);
        if (result != &temp)
            r3_props_assign_smart_00257ad8(result, GT_LOAD_P(R3PropsScriptObject, temp.value_00));
        (void)r3_props_release_slot_002579ec(&temp);
        (void)r3_props_release_slot_002579ec(&object);
        return;
    }
    if (mode != 1)
        return;
    {
        R3PropsTextSlot text_slot;
        u8 *text;
        r3_props_holder_text_001ffe58(&text_slot, holder);
        r3_props_fill_face_0018a170((GT_PTR32(R3PropsFaceObject) *) &object, owner);
        if (object == 0)
            r3_props_assert_00257b7c(r3_props_msg_mtextboxface_0049fcb8);
        text = GT_LOAD_P(u8, text_slot.text_00);
        if (text == 0)
            r3_props_assert_00257b7c(r3_props_msg_mcolor_0049fcf4);
        GT_LOAD_FN(GtFn_R3PropsFaceVtable_write_text, GT_LOAD_P(const R3PropsFaceVtable, object->vtable_000)->write_text)(object, text + 0x20);
        (void)r3_props_release_slot_002579ec(&object);
        (void)r3_props_release_slot_002579ec(&text_slot);
    }
}
