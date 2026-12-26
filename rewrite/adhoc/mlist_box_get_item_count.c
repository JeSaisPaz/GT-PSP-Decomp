/* GT PSP EBOOT 0x001ccf04 - MListBox.getItemCount native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_mlist_box_get_item_count(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                    u32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *box GT_SLOT_INIT;
    u32 count;

    (void)argv;
    if (argc != 0u)
        return;
    box = 0;
    adhoc_as_class_001c962c(&box, self);
    if (box == 0)
        gt_assert_fail(s_MListBox_004a29b8);
    count = gt_list_box_item_count_001c9ff0(box);
    gt_ad_hoc_return_int(result, count);
    gt_holder_release(&box);
}
