/* GT PSP EBOOT 0x00026220 - morganizer_build_race_complete_sync. */
#include "race.h"

u32 morganizer_build_race_complete_sync(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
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
    return (u8) (organizer_request_loading_course_0005a7dc(h));
}
