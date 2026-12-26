/* GT PSP EBOOT 0x0019cf88 - read or write a float property of the scalar interpolator. */
#include "c2r3_props.h"
void r3pr_0019cf88_float_property(R3PropsSlot *result, R3PropsOwner *owner, s32 mode, const R3PropsSlot *holder)
{
    R3PropsFloatObject *object = 0;
    if (mode == 0) {
        R3PropsSlot temp;
        float value;
        r3_props_make_float_container_0019cd48((GT_PTR32(R3PropsFloatObject) *) &object, owner);
        if (object == 0)
            r3_props_assert_00257b7c(r3_props_msg_mscalar_004a0ae0);
        value = r3_props_get_0019cb98(object, 0u);
        r3_props_make_float_slot_003885ac(&temp, value);
        if (result != &temp)
            r3_props_assign_smart_00257ad8(result, GT_LOAD_P(R3PropsScriptObject, temp.value_00));
        (void)r3_props_release_slot_002579ec(&temp);
        (void)r3_props_release_slot_002579ec(&object);
        return;
    }
    if (mode != 1)
        return;
    {
        float value;
        value = r3_props_holder_float_003885d4(holder);
        r3_props_make_float_container_0019cd48((GT_PTR32(R3PropsFloatObject) *) &object, owner);
        if (object == 0)
            r3_props_assert_00257b7c(r3_props_msg_mscalar_004a0ae0);
        r3_props_set_0019ca40(object, value);
        (void)r3_props_release_slot_002579ec(&object);
    }
}
