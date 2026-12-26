/* GT PSP EBOOT 0x001b66cc - link a node into the owner's pair at +0x48/+0x4c. */
#include "c2r3_leaf.h"
void r3leaf_001b66cc_link(R3ListLinkOwner *owner, R3ListLinkNode *node)
{
    GT_STORE_P(owner->node_48 , node);
    if (node == 0) {
        owner->field_4c = 0u;
        return;
    }
    owner->field_4c = node->field_04;
}
