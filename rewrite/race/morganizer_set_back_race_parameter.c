/* GT PSP EBOOT 0x00025A78 - morganizer_set_back_race_parameter. */
#include "race.h"

void morganizer_set_back_race_parameter(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue param;
    OrganizerHandle *h;
    RaceState *state;
    RaceParameterHandle *source;

    (void)out;
    if (argc < 1)
        return;
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    state = core_accessors_0005adf8(h);
    adhoc_as_class_00043008(&param, argv);
    if (GT_LOAD_P(GtHObject, param.object) == 0)
        gt_hvalue_throw(s_MRaceParameter_0049630c);
    source = core_accessors_00042e50((MRaceParameter *)GT_LOAD_P(GtHObject, param.object));
    race_parameter_deep_copy(&state->back_race_parameter, source);
    gt_hvalue_release(&param);
}
