/* GT PSP EBOOT 0x001e3a00 - MIconBox.setItemWidget native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_micon_box_set_item_widget(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                     u32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *box GT_SLOT_INIT;
    GtAdhocObject *context GT_SLOT_INIT;
    GtAdhocObject *widget GT_SLOT_INIT;
    GtAdhocObject *raw GT_SLOT_INIT;
    GtAdhocObject *arg;
    u32 index;

    (void)result;
    if (argc != 3u)
        return;
    box = 0;
    adhoc_as_class_001e1e50(&box, self);
    raw = GT_LOAD_P(GtAdhocObject, argv[1]);
    context = 0;
    gt_holder_copy_001a7244(&context, &raw);
    raw = GT_LOAD_P(GtAdhocObject, argv[2]);
    widget = 0;
    gt_holder_copy_00165188(&widget, &raw);
    if (box == 0)
        gt_assert_fail(s_MIconBox_004a3a10);
    arg = GT_LOAD_P(GtAdhocObject, argv[0]);
    if (arg == 0)
        gt_assert_fail(s_HObject_004a38d8);
    index = (u32)GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_int, GT_LOAD_P(const GtAdhocValueVtbl, arg->vtbl)->to_int)(arg);
    gt_icon_box_set_item_widget_001e378c(box, index, context, (GT_PTR32(GtAdhocObject) *) &widget);
    gt_holder_release(&widget);
    gt_holder_release(&context);
    gt_holder_release(&box);
}
