/* GT PSP EBOOT 0x00188b60 - read the float field at +0x190 or store the holder's virtual float. */
#include "c2r3_propaccess.h"

u32 r3pa_00188b60_property_accessor(R3PropValueSlot *result, R3PropOwner *owner, s32 mode, const R3PropValueSlot *value_holder)
{
    R3PropObject *object GT_SLOT_INIT;

    if (mode == 0) {
        R3PropValueSlot temp;
        r3_prop_maker_001856cc((GT_PTR32(R3PropObject) *) &object, owner);
        if (object == 0)
            r3_prop_assert_00257b7c(r3_prop_text_0049f9f0);
        r3_prop_make_float_00283eec(&temp, object->at_190.value_190);
        if (result != &temp)
            r3_prop_value_assign_00257ad8(result, GT_LOAD_P(R3PropScript, temp.value_00));
        (void)r3_prop_value_release_002579ec(&temp);
        return r3_prop_object_release_002579ec((GT_PTR32(R3PropObject) *) &object);
    }
    if (mode == 1) {
        R3PropScript *value;
        float produced;
        r3_prop_maker_001856cc((GT_PTR32(R3PropObject) *) &object, owner);
        if (object == 0)
            r3_prop_assert_00257b7c(r3_prop_text_0049f9f0);
        value = GT_LOAD_P(R3PropScript, value_holder->value_00);
        if (value == 0)
            r3_prop_assert_00257b7c(r3_prop_text_0049f9e8);
        produced = GT_LOAD_FN(GtFn_R3PropVtable_read_value, GT_LOAD_P(const R3PropVtable, value->vtable)->read_value)(value);
        object->flag_1b4 = (u8)mode;
        object->at_190.value_190 = produced;
        return r3_prop_object_release_002579ec((GT_PTR32(R3PropObject) *) &object);
    }
    return 1u;
}
