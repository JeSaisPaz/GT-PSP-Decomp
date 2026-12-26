/* GT PSP EBOOT 0x00350810 - take a node from a pool free list or allocate the next slot */
#include "r7_stream.h"

R7StreamTreeNode *stream_pool_alloc_00350810(R7StreamPool *pool)
{
    R7StreamTreeNode *node;
    s32 index;

    node = GT_LOAD_P(R7StreamTreeNode, pool->free_head);
    if (node == 0) {
        index = pool->count;
        if (index < 0x200) {
            pool->count = index + 1;
            node = pool->nodes + index;
        }
    } else {
        GT_STORE_P(pool->free_head , GT_LOAD_P(struct R7StreamTreeNode, node->link_14));
    }
    return node;
}
