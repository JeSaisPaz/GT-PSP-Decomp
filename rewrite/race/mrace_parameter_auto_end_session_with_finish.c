/* GT PSP EBOOT 0x0004607C - mrace_parameter_auto_end_session_with_finish. */
#include "race.h"

void mrace_parameter_auto_end_session_with_finish(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue result;
    RaceParameterHandle *h;
    s32 value;

    if (argc < 1) {
        adhoc_as_class_00043008(&self, ctx);
        if (GT_LOAD_P(GtHObject, self.object) == 0)
            gt_hvalue_throw(s_MRaceParameter_00498bbc);
        h = core_accessors_00042e50((MRaceParameter *)GT_LOAD_P(GtHObject, self.object));
        gt_hvalue_release(&self);
        gt_hvalue_new_int(&result, (s32)race_parameter_auto_end_session_with_finish(h));
        if (out != &result)
            gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
        gt_hvalue_release(&result);
    } else {
        adhoc_as_class_00043008(&self, ctx);
        if (GT_LOAD_P(GtHObject, self.object) == 0)
            gt_hvalue_throw(s_MRaceParameter_00498bbc);
        h = core_accessors_00042e50((MRaceParameter *)GT_LOAD_P(GtHObject, self.object));
        gt_hvalue_release(&self);
        if (GT_LOAD_P(GtHObject, argv[0]) == 0)
            gt_hvalue_throw(s_HObject_00498b80);
        value = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[0])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[0]));
        race_parameter_set_auto_end_session_with_finish(h, ((value != 0) ? 1u : 0u));
    }
}
