/* GT PSP EBOOT 0x001e58b4 - MIconBox.getItemCount native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_micon_box_get_item_count(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                    u32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *box GT_SLOT_INIT;
    s32 count;

    (void)argv;
    if (argc != 0u)
        return;
    box = 0;
    adhoc_as_class_001e1e50(&box, self);
    if (box == 0)
        gt_assert_fail(s_MIconBox_004a3a10);
    count = gt_icon_box_count_001e2b00(box);
    gt_ad_hoc_return_int(result, (u32)count);
    gt_holder_release(&box);
}
