/* GT PSP EBOOT 0x00350858 - clear a pool node and push it onto the free list */
#include "r7_stream.h"

void stream_pool_push_node_00350858(R7StreamPool *pool, R7StreamTreeNode *node)
{
    GT_STORE_P(node->link_14 , 0);
    node->word_c = 0;
    node->key = 0;
    node->word_4 = 0;
    node->word_0 = 0;
    GT_STORE_P(node->link_10 , 0);
    GT_STORE_P(node->back_slot_18 , 0);
    GT_STORE_P(node->link_14 , GT_LOAD_P(R7StreamTreeNode, pool->free_head));
    GT_STORE_P(pool->free_head , node);
}
