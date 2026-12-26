/* GT PSP EBOOT 0x00327800 - push a node on a singly linked free list. */
#include "r6_scene.h"

void r6_scene_freelist_push(R6SceneFreeList *list, R6SceneFreeNode *node)
{
    GT_STORE_P(node->next , GT_LOAD_P(R6SceneFreeNode, list->head));
    GT_STORE_P(list->head , node);
    list->free += 1;
    list->used -= 1;
}
