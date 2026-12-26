/* GT PSP EBOOT 0x00025CC4 - morganizer_set_event_callback. */
#include "race.h"

void morganizer_set_event_callback(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue first;
    GtHValue second;
    GtHValue self;
    OrganizerHandle *h;

    (void)out;
    if (argc <= 1)
        return;
    adhoc_as_class_001a7370(&first, argv);
    organizer_register_listener_a_00025598(GT_LOAD_P(GtHObject, first.object));
    adhoc_as_class_00165244(&second, argv + 1);
    organizer_register_listener_b_00025604(GT_LOAD_P(GtHObject, second.object));
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    organizer_set_event_callback_0005a758(h, fn_str_onpitout_0002d648, 0);
    gt_hvalue_release(&second);
    gt_hvalue_release(&first);
}
