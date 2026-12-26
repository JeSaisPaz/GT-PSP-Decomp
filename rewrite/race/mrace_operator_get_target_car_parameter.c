/* GT PSP EBOOT 0x00022968 - mrace_operator_get_target_car_parameter. */
#include "race.h"

void mrace_operator_get_target_car_parameter(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue result;
    RaceOperatorHandle *h;
    CarParameterHandle *car;
    s32 remaining;
    s32 slot;

    if (argc < 1)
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
        car = race_operator_get_account_car_parameter(h, slot);
        if (car != 0) {
            gt_hvalue_new_car_parameter_00053ee4(&result, car, 0);
            if (out != &result)
                gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
            gt_hvalue_release(&result);
        }
    }
}
