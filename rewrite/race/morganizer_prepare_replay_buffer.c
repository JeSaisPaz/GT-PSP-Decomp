/* GT PSP EBOOT 0x0002F850 - morganizer_prepare_replay_buffer. */
#include "race.h"

void morganizer_prepare_replay_buffer(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue result;
    OrganizerHandle *h;
    const void *data;
    u32 size;
    u32 prepared;

    (void)argc;
    if (argc <= 0)
        return;
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    if (GT_LOAD_P(GtHObject, argv[0]) == 0)
        gt_hvalue_throw(s_HObject_004962b4);
    data = GT_LOAD_FN(GtFn_GtHObjectVtbl_binary_data, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[0])->vtbl)->binary_data)(GT_LOAD_P(GtHObject, argv[0]), 0);
    if (GT_LOAD_P(GtHObject, argv[0]) == 0)
        gt_hvalue_throw(s_HObject_004962b4);
    size = GT_LOAD_FN(GtFn_GtHObjectVtbl_binary_size, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[0])->vtbl)->binary_size)(GT_LOAD_P(GtHObject, argv[0]));
    prepared = organizer_prepare_replay_buffer_00060ac8(h, data, size);
    gt_hvalue_new_bool_00293a6c(&result, (u8)prepared);
    if (out != &result)
        gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
    gt_hvalue_release(&result);
}
