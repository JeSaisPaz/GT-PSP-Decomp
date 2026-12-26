/* GT PSP EBOOT 0x001b7e38 - MNode.doCopy native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

u32 adhoc_mnode_do_copy(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                         u32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *node GT_SLOT_INIT;
    GtAdhocObject *copy GT_SLOT_INIT;

    node = 0;
    adhoc_as_class_001b73a8(&node, self);
    if (node == 0)
        gt_assert_fail(s_MNode_004a1cb0);
    copy = 0;
    (void)gt_node_copy_001b76c0((GT_PTR32(GtAdhocObject) *) &copy, node, argc, argv);
    if (result != (GT_PTR32(GtAdhocObject) *) &copy)
        gt_holder_assign(result, copy);
    gt_holder_release(&copy);
    return gt_holder_release(&node);
}
