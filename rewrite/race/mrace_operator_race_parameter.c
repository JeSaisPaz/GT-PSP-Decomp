/* GT PSP EBOOT 0x00024494 - mrace_operator_race_parameter. */
#include "race.h"

void mrace_operator_race_parameter(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue result;
    GtHValue param;
    RaceOperatorHandle *h;
    RaceParameterHandle *source;

    adhoc_as_class_000208e4(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MRaceOperator_00495b4c);
    h = GT_LOAD_P(RaceOperatorHandle, ((MRaceOperator *)GT_LOAD_P(GtHObject, self.object))->handle);
    gt_hvalue_release(&self);
    if (argc < 1) {
        source = race_operator_race_parameter(h);
        gt_hvalue_new_mrace_parameter_00044db8(&result, source);
        if (out != &result)
            gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
        gt_hvalue_release(&result);
    } else if (GT_LOAD_P(GtHObject, argv[0]) == 0) {
        race_operator_set_race_parameter(h, 0);
    } else {
        adhoc_as_class_00043008(&param, argv);
        if (GT_LOAD_P(GtHObject, param.object) == 0)
            gt_hvalue_throw(s_MRaceParameter_004961b4);
        source = core_accessors_00042e50((MRaceParameter *)GT_LOAD_P(GtHObject, param.object));
        gt_hvalue_release(&param);
        race_operator_set_race_parameter(h, source);
    }
}
