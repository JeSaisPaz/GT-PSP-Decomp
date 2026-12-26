/* GT PSP EBOOT 0x0019ff54 - MRootWindow.getFocusedWidget native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

u32 adhoc_mroot_window_get_focused_widget(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self)
{
    GtAdhocObject *root GT_SLOT_INIT;
    GtAdhocObject *raw GT_SLOT_INIT;
    GtAdhocObject *value GT_SLOT_INIT;

    root = 0;
    adhoc_as_class_0019f54c(&root, self);
    if (root == 0)
        gt_assert_fail(s_MRootWindow_004a0d28);
    raw = (GtAdhocObject *)gt_root_window_focused_0019f130(root);
    value = 0;
    gt_holder_copy_00165188(&value, &raw);
    if (result != (GT_PTR32(GtAdhocObject) *) &value)
        gt_holder_assign(result, value);
    gt_holder_release(&value);
    return gt_holder_release(&root);
}
