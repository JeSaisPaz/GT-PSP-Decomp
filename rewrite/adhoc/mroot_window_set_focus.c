/* GT PSP EBOOT 0x0019f58c - MRootWindow.setFocus native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_mroot_window_set_focus(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                  u32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *root GT_SLOT_INIT;
    GtAdhocObject *raw GT_SLOT_INIT;
    GtAdhocObject *widget GT_SLOT_INIT;

    (void)result;
    if ((s32)argc <= 0)
        return;
    root = 0;
    adhoc_as_class_0019f54c(&root, self);
    raw = GT_LOAD_P(GtAdhocObject, argv[0]);
    widget = 0;
    gt_holder_copy_00165188(&widget, &raw);
    if (root == 0)
        gt_assert_fail(s_MRootWindow_004a0d28);
    gt_root_window_set_focus_0019f01c(root, widget);
    gt_holder_release(&widget);
    gt_holder_release(&root);
}
