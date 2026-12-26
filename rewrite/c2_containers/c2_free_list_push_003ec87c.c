/* GT PSP EBOOT 0x003ec87c - push node onto free list at global 0x00572b38 (next at +0xc). */
#include "c2_containers.h"

C2FreeNode_000c *c2_free_list_push_003ec87c(C2FreeNode_000c *node)
{
    if (node != 0) {
        GT_STORE_P(node->next , GT_LOAD_P(C2FreeNode_000c, c2_freelist_head_00572b38));
        GT_STORE_P(c2_freelist_head_00572b38 , node);
    }
    return GT_LOAD_P(C2FreeNode_000c, c2_freelist_head_00572b38);
}
