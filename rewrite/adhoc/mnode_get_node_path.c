/* GT PSP EBOOT 0x001b9080 - MNode.getNodePath native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

u32 adhoc_mnode_get_node_path(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self)
{
    GtAdhocObject *node GT_SLOT_INIT;
    GtAdhocObject *value GT_SLOT_INIT;
    GtAdhocString *path GT_SLOT_INIT;
    u8 tmp[16];

    node = 0;
    adhoc_as_class_001b73a8(&node, self);
    if (node == 0)
        gt_assert_fail(s_MNode_004a1cb0);
    path = 0;
    gt_node_path_001b8e20((GT_PTR32(GtAdhocString) *) &path, node, 0, s_node_path_separator_004a1da8);
    value = 0;
    gt_new_string_object_002692d4((GT_PTR32(GtAdhocObject) *) &value, (GT_PTR32(GtAdhocString) *) &path);
    if (result != (GT_PTR32(GtAdhocObject) *) &value)
        gt_holder_assign(result, value);
    gt_holder_release(&value);
    gt_string_drop_cow(path, tmp);
    return gt_holder_release(&node);
}
