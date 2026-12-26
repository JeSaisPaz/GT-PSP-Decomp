/* GT PSP EBOOT 0x00433704 - r8_construct_node_00433704 */
#include "r8_construct_node.h"

u32 r8_construct_node_00433704(R8CnOwner *owner, const char *name, const R8CnPair *first, const R8CnPair *second)
{
    R8CnNode *node = r8_cn_alloc_00257c20(0x24u, 4u);
    R8CnNode *wrapped GT_SLOT_INIT;
    R8CnPair first_copy = *first;
    R8CnPair second_copy = *second;
    r8_cn_base_0027c214(node, name);
    GT_STORE_P(node->vtable , r8_cn_vt_004d16d8);
    node->first_lo = first_copy.first;
    node->first_hi = first_copy.second;
    node->second_lo = second_copy.first;
    node->second_hi = second_copy.second;
    r8_cn_wrap_00259414((GT_PTR32(R8CnNode) *) &wrapped, (GT_PTR32(R8CnNode) *) &node);
    r8_cn_add_002785c8(owner, (GT_PTR32(R8CnNode) *) &wrapped);
    return r8_cn_release_002579ec((GT_PTR32(R8CnNode) *) &wrapped);
}
