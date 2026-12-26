/* GT PSP EBOOT 0x001e4894 - MIconBox.setItemCount native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_micon_box_set_item_count(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                    u32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *box GT_SLOT_INIT;
    GtAdhocObject *arg;
    s32 columns;
    s32 rows;

    (void)result;
    if (argc != 2u)
        return;
    box = 0;
    adhoc_as_class_001e1e50(&box, self);
    if (box == 0)
        gt_assert_fail(s_MIconBox_004a3a10);
    arg = GT_LOAD_P(GtAdhocObject, argv[0]);
    if (arg == 0)
        gt_assert_fail(s_HObject_004a38d8);
    columns = GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_int, GT_LOAD_P(const GtAdhocValueVtbl, arg->vtbl)->to_int)(arg);
    arg = GT_LOAD_P(GtAdhocObject, argv[1]);
    if (arg == 0)
        gt_assert_fail(s_HObject_004a38d8);
    rows = GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_int, GT_LOAD_P(const GtAdhocValueVtbl, arg->vtbl)->to_int)(arg);
    gt_icon_box_set_item_count_001e4848(box, (u32)columns, (u32)rows);
    gt_holder_release(&box);
}
