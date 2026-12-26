/* GT PSP EBOOT 0x0002684C - morganizer_apply_replay_buffer_to_car_as_ghost. */
#include "race.h"

void morganizer_apply_replay_buffer_to_car_as_ghost(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    OrganizerHandle *h;
    s32 entry;
    const void *data;
    u32 size;

    (void)ctx;
    (void)out;
    if (argc <= 1)
        return;
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    if (GT_LOAD_P(GtHObject, argv[0]) == 0)
        gt_hvalue_throw(s_HObject_004962b4);
    entry = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[0])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[0]));
    if (GT_LOAD_P(GtHObject, argv[1]) == 0)
        gt_hvalue_throw(s_HObject_004962b4);
    data = GT_LOAD_FN(GtFn_GtHObjectVtbl_binary_data, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[1])->vtbl)->binary_data)(GT_LOAD_P(GtHObject, argv[1]), 0);
    size = GT_LOAD_FN(GtFn_GtHObjectVtbl_binary_size, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[1])->vtbl)->binary_size)(GT_LOAD_P(GtHObject, argv[1]));
    organizer_replay_buffer_apply_ghost_0005a68c(h, entry, data, size);
}
