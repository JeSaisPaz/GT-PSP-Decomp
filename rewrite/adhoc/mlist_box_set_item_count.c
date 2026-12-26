/* GT PSP EBOOT 0x001cc2b8 - MListBox.setItemCount native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_mlist_box_set_item_count(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                    u32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *box GT_SLOT_INIT;
    GtAdhocObject *arg;
    s32 count;

    (void)result;
    if (argc != 1u)
        return;
    box = 0;
    adhoc_as_class_001c962c(&box, self);
    if (box == 0)
        gt_assert_fail(s_MListBox_004a29b8);
    arg = GT_LOAD_P(GtAdhocObject, argv[0]);
    if (arg == 0)
        gt_assert_fail(s_HObject_004a297c);
    count = GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_int, GT_LOAD_P(const GtAdhocValueVtbl, arg->vtbl)->to_int)(arg);
    gt_list_box_set_item_count_001cc27c(box, (u32)count);
    gt_holder_release(&box);
}
