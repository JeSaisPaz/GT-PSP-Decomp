/* GT PSP EBOOT 0x000435D8 - mrace_parameter_set_penalty_parameter. */
#include "race.h"

void mrace_parameter_set_penalty_parameter(GtHValue *out, GtAdhocContext *ctx, s32 argc,
                                           GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    RaceParameterHandle *h;
    s32 kind;
    s32 value;

    (void)out;
    if (argc <= 1)
        return;
    if (GT_LOAD_P(GtHObject, argv[0]) == 0)
        gt_hvalue_throw(s_HObject_00498b80);
    kind = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[0])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[0]));
    if (GT_LOAD_P(GtHObject, argv[1]) == 0)
        gt_hvalue_throw(s_HObject_00498b80);
    value = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[1])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[1]));
    adhoc_as_class_00043008(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MRaceParameter_00498bbc);
    h = core_accessors_00042e50((MRaceParameter *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    race_parameter_handle_penalty_time_000d0fd8(h, (u32)kind, value);
}
