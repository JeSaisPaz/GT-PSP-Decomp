/* GT PSP EBOOT 0x00004948 - allocate a ref-counted list node and register it with its owner. */
#include "r1_core.h"

void fn_str_mdomnodelist_callee(GtObjectPrefix *owner, GT_PTR32(GtObjectPrefix) *first,
                                GT_PTR32(GtObjectPrefix) *second)
{
    GtRefNode *node = (GtRefNode *)core_alloc_00257c20(0x1cu, 4u);

    core_base_ctor_00272acc(&node->header);
    GT_STORE_P(node->header.vtbl , core_vtable_004b4bd8);
    core_ref_store_0027cfa4(&node->first, first);
    core_ref_store_002943e8(&node->second, second);
    core_insert_00272ab4(owner, &node);
}
