/* GT PSP EBOOT 0x0002FE1C - morganizer_is_host. */
#include "race.h"

u32 morganizer_is_host(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue result;
    OrganizerHandle *h;
    RaceState *state;
    s32 is_host;

    (void)argc;
    (void)argv;
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    state = core_accessors_0005adf8(h);
    gt_hvalue_release(&self);
    is_host = race_state_is_host_000d5ef8(state);
    gt_hvalue_new_bool_00293a6c(&result, (u8)is_host);
    if (out != &result)
        gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
    return gt_hvalue_release(&result);
}
