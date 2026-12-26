/* GT PSP EBOOT 0x0002F65C - morganizer_get_replay_buffer. */
#include "race.h"

void morganizer_get_replay_buffer(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue result;
    OrganizerHandle *h;
    void *buffer;
    void *data;
    void *copy;
    u32 size;

    (void)argc;
    (void)argv;
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    buffer = organizer_replay_buffer_0005ae70(h);
    if (organizer_replay_buffer_prepare_0008d608(buffer) != 0) {
        organizer_replay_buffer_release_0008d5f0(buffer);
        organizer_replay_buffer_release2_0008d600(buffer);
        size = organizer_replay_buffer_id_0008e138(buffer);
        copy = network_alloc_003275e0(size);
        data = organizer_replay_buffer_data_0008d5e0(buffer);
        gt_guest_memcpy_00375a88(copy, data, size);
        gt_hvalue_new_mblob_00240d9c(&result, copy, size, 1);
        if (out != &result)
            gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
        gt_hvalue_release(&result);
    }
}
