/* GT PSP EBOOT 0x0004387C - mrace_parameter_set_delay_start_second. */
#include "race.h"

void mrace_parameter_set_delay_start_second(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    RaceParameterHandle *h;
    s32 index;
    s32 value;

    (void)out;
    if (argc <= 1)
        return;
    adhoc_as_class_00043008(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MRaceParameter_00498bbc);
    h = core_accessors_00042e50((MRaceParameter *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    if (GT_LOAD_P(GtHObject, argv[0]) == 0)
        gt_hvalue_throw(s_HObject_00498b80);
    index = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[0])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[0]));
    if (GT_LOAD_P(GtHObject, argv[1]) == 0)
        gt_hvalue_throw(s_HObject_00498b80);
    value = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[1])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[1]));
    race_parameter_set_delay_start_second(h, (u32)index, (u32)value);
}
