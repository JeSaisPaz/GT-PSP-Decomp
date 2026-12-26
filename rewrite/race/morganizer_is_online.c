/* GT PSP EBOOT 0x0002FCAC - morganizer_is_online. */
#include "race.h"

u32 morganizer_is_online(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue result;
    OrganizerHandle *h;
    RaceState *state;
    u8 online;

    (void)argc;
    (void)argv;
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    state = core_accessors_0005adf8(h);
    online = race_state_is_online_000da9cc(state);
    gt_hvalue_new_bool_00293a6c(&result, online);
    if (out != &result)
        gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
    gt_hvalue_release(&result);
    return gt_hvalue_release(&self);
}
