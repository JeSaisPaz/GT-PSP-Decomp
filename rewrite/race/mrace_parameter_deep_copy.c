/* GT PSP EBOOT 0x00043088 - mrace_parameter_deep_copy. */
#include "race.h"

void mrace_parameter_deep_copy(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue source;
    RaceParameterHandle *dst;
    RaceParameterHandle *src;

    (void)out;
    if (argc <= 0)
        return;
    adhoc_as_class_00043008(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MRaceParameter_00498bbc);
    dst = core_accessors_00042e50((MRaceParameter *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    adhoc_as_class_00043008(&source, argv);
    if (GT_LOAD_P(GtHObject, source.object) == 0)
        gt_hvalue_throw(s_MRaceParameter_00498bbc);
    src = core_accessors_00042e50((MRaceParameter *)GT_LOAD_P(GtHObject, source.object));
    gt_hvalue_release(&source);
    race_parameter_deep_copy(dst, src);
}
