/* GT PSP EBOOT 0x00025D98 - morganizer_clear_course_gadget. */
#include "race.h"

void morganizer_clear_course_gadget(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    OrganizerHandle *h;
    RaceState *state;

    (void)out;
    (void)argc;
    (void)argv;
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    state = core_accessors_0005adf8(h);
    race_state_clear_course_gadget_000dcc50(state);
}
