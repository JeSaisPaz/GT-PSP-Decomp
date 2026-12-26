/* GT PSP EBOOT 0x001e2160 - MIconBox.setItemTemplate native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_micon_box_set_item_template(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                       u32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *box GT_SLOT_INIT;
    GtAdhocObject *context GT_SLOT_INIT;
    GtAdhocObject *raw GT_SLOT_INIT;
    GtAdhocObject *item_template GT_SLOT_INIT;

    (void)result;
    if (argc != 2u)
        return;
    box = 0;
    adhoc_as_class_001e1e50(&box, self);
    context = 0;
    adhoc_as_class_001a7370(&context, argv);
    raw = GT_LOAD_P(GtAdhocObject, argv[1]);
    item_template = 0;
    gt_holder_copy_00165188(&item_template, &raw);
    if (box == 0)
        gt_assert_fail(s_MIconBox_004a3a10);
    gt_icon_box_set_item_template_001e2050(box, context, item_template);
    gt_holder_release(&item_template);
    gt_holder_release(&context);
    gt_holder_release(&box);
}
