/* GT PSP EBOOT 0x00025C4C - morganizer_clear_event_callback. */
#include "race.h"

void morganizer_clear_event_callback(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    OrganizerHandle *h;

    (void)out;
    (void)argc;
    (void)argv;
    organizer_register_listener_a_00025598((void *)0);
    organizer_register_listener_b_00025604((void *)0);
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    organizer_set_event_callback_0005a758(h, 0, 0);
}
