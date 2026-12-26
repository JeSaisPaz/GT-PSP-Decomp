/* GT PSP EBOOT 0x0004339C - mrace_parameter_set_boost_params. */
#include "race.h"

void mrace_parameter_set_boost_params(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    RaceParameterHandle *h;
    u32 values[6];
    s32 i;

    (void)out;
    if (argc <= 5)
        return;
    adhoc_as_class_00043008(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MRaceParameter_00498bbc);
    h = core_accessors_00042e50((MRaceParameter *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    for (i = 0; i < 6; i++) {
        if (GT_LOAD_P(GtHObject, argv[i]) == 0)
            gt_hvalue_throw(s_HObject_00498b80);
        values[i] = (u32)GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[i])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[i]));
    }
    race_parameter_set_boost_param0(h, 0, values[0]);
    race_parameter_set_boost_param0(h, 1, values[1]);
    race_parameter_set_boost_param1(h, 0, values[2]);
    race_parameter_set_boost_param1(h, 1, values[3]);
    race_parameter_set_boost_param2(h, 0, values[4]);
    race_parameter_set_boost_param2(h, 1, values[5]);
}
