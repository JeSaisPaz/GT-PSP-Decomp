/* GT PSP EBOOT 0x0019ad14 - read or write a float setting of the options object. */
#include "c2r3_props.h"
void r3pr_0019ad14_float_setting(R3PropsSlot *result, R3PropsOwner *owner, s32 mode, const R3PropsSlot *holder)
{
    R3PropsFloatObject *options = 0;
    if (mode == 0) {
        R3PropsSlot temp;
        float value;
        r3_props_make_options_00199d60((GT_PTR32(R3PropsFloatObject) *) &options, owner, mode, holder);
        if (options == 0)
            r3_props_assert_00257b7c(r3_props_msg_mscalebar_004a096c);
        value = r3_props_get_setting_00199144(options);
        r3_props_make_float_00283eec(&temp, value);
        if (result != &temp)
            r3_props_assign_smart_00257ad8(result, GT_LOAD_P(R3PropsScriptObject, temp.value_00));
        (void)r3_props_release_slot_002579ec(&temp);
        (void)r3_props_release_slot_002579ec(&options);
        return;
    }
    if (mode != 1)
        return;
    {
        R3PropsScriptObject *held;
        float value;
        r3_props_make_options_00199d60((GT_PTR32(R3PropsFloatObject) *) &options, owner, mode, holder);
        if (options == 0)
            r3_props_assert_00257b7c(r3_props_msg_mscalebar_004a096c);
        held = GT_LOAD_P(R3PropsScriptObject, holder->value_00);
        if (held == 0)
            r3_props_assert_00257b7c(r3_props_msg_hobject2_004a085c);
        value = GT_LOAD_FN(GtFn_R3PropsScriptVtable_float_value, GT_LOAD_P(const R3PropsScriptVtable, held->vtable_000)->float_value)(held);
        r3_props_set_setting_0019914c(options, value);
        (void)r3_props_release_slot_002579ec(&options);
    }
}
