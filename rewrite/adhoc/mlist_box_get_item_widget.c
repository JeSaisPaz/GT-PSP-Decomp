/* GT PSP EBOOT 0x001ccf94 - MListBox.getItemWidget native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_mlist_box_get_item_widget(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                     u32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *box GT_SLOT_INIT;
    GtAdhocObject *arg;
    GtAdhocObject *raw GT_SLOT_INIT;
    GtAdhocObject *item_template GT_SLOT_INIT;
    GtAdhocObject *value GT_SLOT_INIT;
    u32 index;

    if (argc != 1u && argc != 2u)
        return;
    if (argc == 1u) {
        box = 0;
        adhoc_as_class_001c962c(&box, self);
        if (box == 0)
            gt_assert_fail(s_MListBox_004a29b8);
        arg = GT_LOAD_P(GtAdhocObject, argv[0]);
        if (arg == 0)
            gt_assert_fail(s_HObject_004a297c);
        index = (u32)GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_int, GT_LOAD_P(const GtAdhocValueVtbl, arg->vtbl)->to_int)(arg);
        value = 0;
        gt_list_box_item_widget_001cb584((GT_PTR32(GtAdhocObject) *) &value, box, index, 0);
        if (result != (GT_PTR32(GtAdhocObject) *) &value)
            gt_holder_assign(result, value);
        gt_holder_release(&value);
        gt_holder_release(&box);
    } else {
        box = 0;
        adhoc_as_class_001c962c(&box, self);
        raw = GT_LOAD_P(GtAdhocObject, argv[1]);
        item_template = 0;
        gt_holder_copy_001a7244(&item_template, &raw);
        if (box == 0)
            gt_assert_fail(s_MListBox_004a29b8);
        arg = GT_LOAD_P(GtAdhocObject, argv[0]);
        if (arg == 0)
            gt_assert_fail(s_HObject_004a297c);
        index = (u32)GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_int, GT_LOAD_P(const GtAdhocValueVtbl, arg->vtbl)->to_int)(arg);
        value = 0;
        gt_list_box_item_widget_001cb584((GT_PTR32(GtAdhocObject) *) &value, box, index, item_template);
        if (result != (GT_PTR32(GtAdhocObject) *) &value)
            gt_holder_assign(result, value);
        gt_holder_release(&value);
        gt_holder_release(&item_template);
        gt_holder_release(&box);
    }
}
