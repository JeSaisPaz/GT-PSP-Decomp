/* GT PSP EBOOT 0x00025DF8 - morganizer_kill_all_ghosts. */
#include "race.h"

void morganizer_kill_all_ghosts(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    OrganizerHandle *h;

    (void)out;
    (void)argc;
    (void)argv;
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    replay_buffer_kill_all_ghosts_0008d574(organizer_replay_buffer_0005ae70(h));
}
