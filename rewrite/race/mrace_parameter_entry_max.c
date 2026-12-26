/* GT PSP EBOOT 0x00045848 - mrace_parameter_entry_max. */
#include "race.h"

void mrace_parameter_entry_max(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue result;
    RaceParameterHandle *h;
    s32 value;

    adhoc_as_class_00043008(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MRaceParameter_00498bbc);
    h = core_accessors_00042e50((MRaceParameter *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    if (argc < 1) {
        gt_hvalue_new_int(&result, (s32)race_parameter_over_entry_max(h));
        if (out != &result)
            gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
        gt_hvalue_release(&result);
    } else {
        if (GT_LOAD_P(GtHObject, argv[0]) == 0)
            gt_hvalue_throw(s_HObject_00498b80);
        value = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[0])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[0]));
        race_parameter_set_racers_max(h, (u32)value);
        race_parameter_set_over_entry_max(h, race_parameter_racers_max(h));
    }
}
