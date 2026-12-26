/* GT PSP EBOOT 0x00023200 - mrace_operator_set_target_driver_parameter. */
#include "race.h"

void mrace_operator_set_target_driver_parameter(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue result;
    GtHValue driver_param;
    RaceOperatorHandle *h;
    CarDriverParameterHandle *driver;
    s32 remaining;
    s32 driver_index;
    s32 slot;

    if (argc <= 2)
        return;
    adhoc_as_class_000208e4(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MRaceOperator_00495b4c);
    h = GT_LOAD_P(RaceOperatorHandle, ((MRaceOperator *)GT_LOAD_P(GtHObject, self.object))->handle);
    gt_hvalue_release(&self);
    if (GT_LOAD_P(GtHObject, argv[0]) == 0)
        gt_hvalue_throw(s_HObject_00495b24);
    remaining = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[0])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[0]));
    slot = race_operator_get_target_slot(h, remaining);
    if (slot >= 0) {
        if (GT_LOAD_P(GtHObject, argv[1]) == 0)
            gt_hvalue_throw(s_HObject_00495b24);
        driver_index = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[1])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[1]));
        mcar_driver_parameter_from_arg_00049660(&driver_param, argv + 2);
        if (GT_LOAD_P(GtHObject, driver_param.object) == 0)
            gt_hvalue_throw(s_MCarDriverParameter_00496194);
        driver = mcar_driver_parameter_handle_000493d8(GT_LOAD_P(GtHObject, driver_param.object));
        gt_hvalue_release(&driver_param);
        race_operator_set_slot_driver_parameter_000581d0(h, slot, driver_index, driver);
    }
    gt_hvalue_new_bool_00293a6c(&result, (u8)(slot >= 0));
    if (out != &result)
        gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
    gt_hvalue_release(&result);
}
