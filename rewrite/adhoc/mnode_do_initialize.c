/* GT PSP EBOOT 0x001b7440 - MNode.doInitialize native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_mnode_do_initialize(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                               u32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *node GT_SLOT_INIT;
    GtAdhocObject *context GT_SLOT_INIT;

    (void)result;
    if ((s32)argc <= 0)
        return;
    node = 0;
    adhoc_as_class_001b73a8(&node, self);
    context = 0;
    adhoc_as_class_001a7370(&context, argv);
    if (node == 0)
        gt_assert_fail(s_MNode_004a1cb0);
    GT_LOAD_FN(GtFn_GtAdhocValueVtbl_initialize, GT_LOAD_P(const GtAdhocValueVtbl, node->vtbl)->initialize)(node, context);
    gt_holder_release(&context);
    gt_holder_release(&node);
}
