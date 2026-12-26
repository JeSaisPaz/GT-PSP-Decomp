/* GT PSP EBOOT 0x00414e94 - push node onto free list at global 0x005730e8 (next at +0xc). */
#include "c2_containers.h"

C2FreeNode_000c *c2_free_list_push_00414e94(C2FreeNode_000c *node)
{
    if (node != 0) {
        GT_STORE_P(node->next , GT_LOAD_P(C2FreeNode_000c, c2_freelist_head_005730e8));
        GT_STORE_P(c2_freelist_head_005730e8 , node);
    }
    return GT_LOAD_P(C2FreeNode_000c, c2_freelist_head_005730e8);
}
