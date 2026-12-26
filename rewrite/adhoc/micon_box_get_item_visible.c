/* GT PSP EBOOT 0x001e5ac8 - MIconBox.getItemVisible native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_micon_box_get_item_visible(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                      u32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *box GT_SLOT_INIT;
    GtAdhocObject *arg;
    s32 index;
    u32 visible;

    if (argc != 1u)
        return;
    box = 0;
    adhoc_as_class_001e1e50(&box, self);
    if (box == 0)
        gt_assert_fail(s_MIconBox_004a3a10);
    arg = GT_LOAD_P(GtAdhocObject, argv[0]);
    if (arg == 0)
        gt_assert_fail(s_HObject_004a38d8);
    index = GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_int, GT_LOAD_P(const GtAdhocValueVtbl, arg->vtbl)->to_int)(arg);
    visible = gt_icon_box_item_visible_001e3700(box, index);
    gt_ad_hoc_return_bool(result, visible);
    gt_holder_release(&box);
}
