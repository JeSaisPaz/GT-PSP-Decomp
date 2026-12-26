/* GT PSP EBOOT 0x00047224 - mrace_parameter_get_boost_params. */
#include "race.h"

u32 mrace_parameter_get_boost_params(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue result;
    GtHValue value;
    RaceParameterHandle *h;
    GtHValueArray *array;
    u32 values[6];
    s32 i;

    (void)argc;
    (void)argv;
    adhoc_as_class_00043008(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MRaceParameter_00498bbc);
    h = core_accessors_00042e50((MRaceParameter *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    values[0] = race_parameter_boost_param0(h, 0);
    values[1] = race_parameter_boost_param0(h, 1);
    values[2] = race_parameter_boost_param1(h, 0);
    values[3] = race_parameter_boost_param1(h, 1);
    values[4] = race_parameter_boost_param2(h, 0);
    values[5] = race_parameter_boost_param2(h, 1);
    gt_harray_new_sized(&result, 6);
    array = (GtHValueArray *)GT_LOAD_P(GtHObject, result.object);
    for (i = 0; i < 6; i++) {
        gt_hvalue_new_int(&value, (s32)values[i]);
        if (&GT_LOAD_P(GtHValue, array->begin)[i] != &value)
            gt_hvalue_assign(&GT_LOAD_P(GtHValue, array->begin)[i], GT_LOAD_P(GtHObject, value.object));
        gt_hvalue_release(&value);
    }
    if (out != &result)
        gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
    return gt_hvalue_release(&result);
}
