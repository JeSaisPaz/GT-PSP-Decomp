/* GT PSP EBOOT 0x00043580 - mrace_parameter_set_default. */
#include "race.h"
extern void race_parameter_release_000d1afc(RaceParameterHandle *param);

void mrace_parameter_set_default(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    RaceParameterHandle *h;

    (void)out;
    (void)argc;
    (void)argv;
    adhoc_as_class_00043008(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MRaceParameter_00498bbc);
    h = core_accessors_00042e50((MRaceParameter *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    race_parameter_release_000d1afc(h);
}
