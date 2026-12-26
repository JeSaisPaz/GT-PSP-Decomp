/* GT PSP EBOOT 0x00358078 - insert a node before another in a circular doubly linked list */
#include "r7_cxxrt.h"

void cxxrt_list_insert_before_00358078(CxxListNode *node, CxxListNode *pos)
{
    CxxListNode *prev;

    prev = GT_LOAD_P(struct CxxListNode, pos->prev);
    GT_STORE_P(node->next , pos);
    GT_STORE_P(node->prev , prev);
    GT_STORE_P(pos->prev , node);
    GT_STORE_P(prev->next , node);
}
