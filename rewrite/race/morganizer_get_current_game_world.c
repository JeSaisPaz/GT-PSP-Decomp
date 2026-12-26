/* GT PSP EBOOT 0x0002CA78 - morganizer_get_current_game_world. */
#include "race.h"

u32 morganizer_get_current_game_world(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue result;
    void *root;
    GtNetworkGameInfo *info;
    u32 size;
    void *buffer;

    (void)argc;
    (void)argv;
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    gt_hvalue_release(&self);
    root = network_game_info_root_00305314();
    info = network_game_info_shift_0030580c(root);
    size = network_game_info_size_003049d4(info);
    buffer = network_alloc_003275e0(size);
    network_buffer_fill_00332018(buffer, 0, size);
    if (GT_LOAD_P(void, info->field_00) == 0) {
        network_buffer_free_00331254(buffer, 0, size);
        gt_holder_copy_00272aac(&result, &DAT_004f2ed8);
        if (out != &result)
            gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
        return gt_hvalue_release(&result);
    }
    else {
        gt_guest_memcpy_00375a88(buffer, GT_LOAD_P(void, info->field_00), size);
        gt_hvalue_new_mblob_00240d9c(&result, buffer, size, 1);
        if (out != &result)
            gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
        return gt_hvalue_release(&result);
    }
}
