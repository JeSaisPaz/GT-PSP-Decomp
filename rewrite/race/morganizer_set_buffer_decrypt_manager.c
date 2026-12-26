/* GT PSP EBOOT 0x000258E8 - morganizer_set_buffer_decrypt_manager. */
#include "race.h"

void morganizer_set_buffer_decrypt_manager(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    OrganizerHandle *h;

    (void)out;
    (void)argv;
    if (argc < 1)
        return;
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    organizer_set_buffer_decrypt_manager_0005a18c(h, 0);
}
