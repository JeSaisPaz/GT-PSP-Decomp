/* GT PSP EBOOT 0x000247C4 - mrace_operator_race_build_parameter. */
#include "race.h"

void mrace_operator_race_build_parameter(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue result;
    GtHValue param;
    RaceOperatorHandle *h;
    const u32 *build_param;

    adhoc_as_class_000208e4(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MRaceOperator_00495b4c);
    h = GT_LOAD_P(RaceOperatorHandle, ((MRaceOperator *)GT_LOAD_P(GtHObject, self.object))->handle);
    gt_hvalue_release(&self);
    if (argc < 1) {
        build_param = race_operator_race_build_parameter(h);
        gt_hvalue_new_race_build_parameter_00040530(&result, build_param);
        if (out != &result)
            gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
        gt_hvalue_release(&result);
    } else if (GT_LOAD_P(GtHObject, argv[0]) == 0) {
        race_operator_set_race_build_parameter(h, 0);
    } else {
        mrace_build_parameter_from_arg_0003f5a8(&param, argv);
        if (GT_LOAD_P(GtHObject, param.object) == 0)
            gt_hvalue_throw(s_MRaceBuildParameter_004961e8);
        build_param = mrace_build_parameter_data_0003f404(GT_LOAD_P(GtHObject, param.object));
        gt_hvalue_release(&param);
        race_operator_set_race_build_parameter(h, build_param);
    }
}
