/* GT PSP EBOOT 0x003277d8 - pop the head of a singly linked free list. */
#include "r6_scene.h"

void *r6_scene_freelist_pop(R6SceneFreeList *list)
{
    R6SceneFreeNode *head = GT_LOAD_P(R6SceneFreeNode, list->head);

    GT_STORE_P(list->head , GT_LOAD_P(struct R6SceneFreeNode, head->next));
    list->used += 1;
    list->free -= 1;
    return head;
}
