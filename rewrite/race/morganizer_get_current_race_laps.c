/* GT PSP EBOOT 0x0002D5AC - morganizer_get_current_race_laps. */
#include "race.h"

u32 morganizer_get_current_race_laps(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue result;
    OrganizerHandle *h;
    RaceState *state;
    u32 laps;

    (void)argc;
    (void)argv;
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    state = organizer_state_0005adec(h);
    laps = race_parameter_race_limit_laps(&state->race_parameter);
    gt_hvalue_new_int(&result, (s32)laps);
    if (out != &result)
        gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
    return gt_hvalue_release(&result);
}
