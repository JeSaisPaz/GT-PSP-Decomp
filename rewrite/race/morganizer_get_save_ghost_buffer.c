/* GT PSP EBOOT 0x0002F574 - morganizer_get_save_ghost_buffer. */
#include "race.h"

u32 morganizer_get_save_ghost_buffer(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue result;
    OrganizerHandle *h;
    void *buffer;
    void *ghost;
    void *data;
    void *copy;
    s32 size;

    (void)argc;
    (void)argv;
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    buffer = organizer_replay_buffer_0005ae70(h);
    ghost = organizer_replay_buffer_ghost_0008d644(buffer);
    size = (s32)organizer_ghost_size_0008e0a0(ghost);
    if (size > 0) {
        copy = network_alloc_003275e0((u32)size);
        data = organizer_ghost_data_0008d4a0(ghost);
        gt_guest_memcpy_00375a88(copy, data, (u32)size);
        gt_hvalue_new_mblob_00240d9c(&result, copy, (u32)size, 1);
        if (out != &result)
            gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
        return gt_hvalue_release(&result);
    }
  return size;
}
