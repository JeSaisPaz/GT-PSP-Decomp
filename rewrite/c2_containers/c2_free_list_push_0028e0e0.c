/* GT PSP EBOOT 0x0028e0e0 - push node onto free list at global 0x004fb610 (next at +0x10). */
#include "c2_containers.h"

C2FreeNode_0010 *c2_free_list_push_0028e0e0(C2FreeNode_0010 *node)
{
    if (node != 0) {
        GT_STORE_P(node->next , GT_LOAD_P(C2FreeNode_0010, c2_freelist_head_004fb610));
        GT_STORE_P(c2_freelist_head_004fb610 , node);
    }
    return GT_LOAD_P(C2FreeNode_0010, c2_freelist_head_004fb610);
}
