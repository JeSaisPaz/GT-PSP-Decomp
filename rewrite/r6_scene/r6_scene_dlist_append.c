/* GT PSP EBOOT 0x0031bbec - append a node to a doubly linked list. */
#include "r6_scene.h"

void r6_scene_dlist_append(R6SceneDList *list, R6SceneDListNode *node)
{
    R6SceneDListNode *tail = GT_LOAD_P(R6SceneDListNode, list->tail);

    GT_STORE_P(node->next , 0);
    GT_STORE_P(node->prev , tail);
    if (tail == 0)
        GT_STORE_P(list->head , node);
    else
        GT_STORE_P(tail->next , node);
    GT_STORE_P(list->tail , node);
}
