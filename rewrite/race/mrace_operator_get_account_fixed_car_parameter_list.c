/* GT PSP EBOOT 0x00022C50 - mrace_operator_get_account_fixed_car_parameter_list. */
#include "race.h"

u32 mrace_operator_get_account_fixed_car_parameter_list(GtHValue *out, GtAdhocContext *ctx,
                                                         s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue result;
    GtHValue value;
    GtHValue scratch;
    RaceOperatorHandle *h;
    CarParameterHandle *car;
    GtHValueArray *array;
    s32 count;
    s32 i;

    (void)argc;
    (void)argv;
    adhoc_as_class_000208e4(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MRaceOperator_00495b4c);
    h = GT_LOAD_P(RaceOperatorHandle, ((MRaceOperator *)GT_LOAD_P(GtHObject, self.object))->handle);
    gt_hvalue_release(&self);
    count = race_operator_slot_count_000582b4(h);
    gt_harray_new_sized(&result, (u32)count);
    array = (GtHValueArray *)GT_LOAD_P(GtHObject, result.object);
    for (i = 0; i < count && i < 4; i++) {
        car = race_operator_slot_car_parameter_000581ac(h, i);
        gt_harray_new_sized(&scratch, 2);
        gt_hvalue_new_car_parameter_00053ee4(&value, car, 0);
        if (&GT_LOAD_P(GtHValue, array->begin)[i] != &value)
            gt_hvalue_assign(&GT_LOAD_P(GtHValue, array->begin)[i], GT_LOAD_P(GtHObject, value.object));
        gt_hvalue_release(&value);
        gt_hvalue_release(&scratch);
    }
    if (out != &result)
        gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
    return gt_hvalue_release(&result);
}
