/* GT PSP EBOOT 0x003508e4 - unlink a node from a stream tree and splice its chain */
#include "r7_stream.h"

void stream_tree_unlink_003508e4(u32 unused, R7StreamTreeNode *node)
{
    GT_PTR32(R7StreamTreeNode) *slot;
    R7StreamTreeNode *link;

    (void)unused;
    if (node != 0) {
        slot = (GT_PTR32(R7StreamTreeNode) *)GT_LOAD_P(GT_PTR32(struct R7StreamTreeNode), node->back_slot_18);
        link = GT_LOAD_P(struct R7StreamTreeNode, node->link_10);
        GT_STORE_P(*slot, link);
        if (link != 0)
            GT_STORE_P(link->back_slot_18 , slot);
        link = GT_LOAD_P(R7StreamTreeNode, *slot);
        if (link == 0) {
            link = GT_LOAD_P(struct R7StreamTreeNode, node->link_14);
        } else {
            do {
                slot = &link->link_14;
                link = GT_LOAD_P(struct R7StreamTreeNode, link->link_14);
            } while (link != 0);
            link = GT_LOAD_P(struct R7StreamTreeNode, node->link_14);
        }
        GT_STORE_P(*slot, link);
        if (link != 0)
            GT_STORE_P(link->back_slot_18 , slot);
        GT_STORE_P(node->back_slot_18 , 0);
        GT_STORE_P(node->link_14 , 0);
        GT_STORE_P(node->link_10 , 0);
    }
}
