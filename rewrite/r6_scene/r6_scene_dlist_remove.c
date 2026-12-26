/* GT PSP EBOOT 0x0031bc48 - unlink a node from a doubly linked list. */
#include "r6_scene.h"

void r6_scene_dlist_remove(R6SceneDList *list, R6SceneDListNode *node)
{
    R6SceneDListNode *prev = GT_LOAD_P(struct R6SceneDListNode, node->prev);
    R6SceneDListNode *next = GT_LOAD_P(struct R6SceneDListNode, node->next);

    if (prev == 0)
        GT_STORE_P(list->head , next);
    else
        GT_STORE_P(prev->next , next);
    if (next == 0)
        GT_STORE_P(list->tail , prev);
    else
        GT_STORE_P(next->prev , prev);
    GT_STORE_P(node->next , 0);
    GT_STORE_P(node->prev , 0);
}
