/* GT PSP EBOOT 0x0002F954 - morganizer_get_prepared_replay_buffer. */
#include "race.h"

u32 morganizer_get_prepared_replay_buffer(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue result;
    OrganizerHandle *h;
    void *buffer;
    u32 size = 0;

    (void)argc;
    (void)argv;
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    buffer = organizer_take_prepared_replay_buffer_0005ae7c(h, &size);
    if (buffer != 0) {
        gt_hvalue_new_mblob_00240d9c(&result, buffer, size, 0);
        if (out != &result)
            gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
        return gt_hvalue_release(&result);
    }
  return gt_u32_from_ptr(buffer);
}
