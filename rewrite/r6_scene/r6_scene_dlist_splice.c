/* GT PSP EBOOT 0x0031bc78 - splice the two outer neighbours of a and b. */
#include "r6_scene.h"

void r6_scene_dlist_splice(R6SceneDList *list, R6SceneDListNode *a, R6SceneDListNode *b)
{
    R6SceneDListNode *a_prev = GT_LOAD_P(struct R6SceneDListNode, a->prev);
    R6SceneDListNode *b_next = GT_LOAD_P(struct R6SceneDListNode, b->next);
    R6SceneDListNode *before = a_prev != 0 ? GT_LOAD_P(struct R6SceneDListNode, a_prev->prev) : 0;
    R6SceneDListNode *after = b_next != 0 ? GT_LOAD_P(struct R6SceneDListNode, b_next->next) : 0;

    if (a_prev == 0)
        GT_STORE_P(list->head , after);
    else if (before != 0)
        GT_STORE_P(before->next , after);
    if (b_next == 0)
        GT_STORE_P(list->tail , before);
    else if (after != 0)
        GT_STORE_P(after->prev , before);
    GT_STORE_P(a->prev , 0);
    GT_STORE_P(b->next , 0);
}
