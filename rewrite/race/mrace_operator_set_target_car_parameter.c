/* GT PSP EBOOT 0x00022A4C - mrace_operator_set_target_car_parameter. */
#include "race.h"

void mrace_operator_set_target_car_parameter(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue result;
    GtHValue car_param;
    RaceOperatorHandle *h;
    CarParameterHandle *car;
    s32 remaining;
    s32 slot;

    if (argc <= 1)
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
        mcar_parameter_from_arg_000507c4(&car_param, argv + 1);
        if (GT_LOAD_P(GtHObject, car_param.object) == 0)
            gt_hvalue_throw(s_MCarParameter_00496184);
        car = mcar_parameter_handle_00050678(GT_LOAD_P(GtHObject, car_param.object));
        gt_hvalue_release(&car_param);
        race_operator_set_slot_car_parameter_00058978(h, slot, car);
    }
    gt_hvalue_new_bool_00293a6c(&result, (u8)(slot >= 0));
    if (out != &result)
        gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
    gt_hvalue_release(&result);
}
