/* GT PSP EBOOT 0x00022328 - mrace_operator_get_current_series_race_number. */
#include "race.h"

u32 mrace_operator_get_current_series_race_number(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue result;
    RaceOperatorHandle *h;

    (void)argc;
    (void)argv;
    adhoc_as_class_000208e4(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MRaceOperator_00495b4c);
    h = GT_LOAD_P(RaceOperatorHandle, ((MRaceOperator *)GT_LOAD_P(GtHObject, self.object))->handle);
    gt_hvalue_release(&self);
    gt_hvalue_new_int(&result, (s32)race_operator_get_current_series_race_number(h));
    if (out != &result)
        gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
    return gt_hvalue_release(&result);
}
