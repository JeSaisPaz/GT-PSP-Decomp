/* GT PSP EBOOT 0x00358094 - unlink a node from a circular doubly linked list */
#include "r7_cxxrt.h"

void cxxrt_list_unlink_00358094(CxxListNode *node)
{
    CxxListNode *next;
    CxxListNode *prev;

    prev = GT_LOAD_P(struct CxxListNode, node->prev);
    next = GT_LOAD_P(struct CxxListNode, node->next);
    GT_STORE_P(next->prev , prev);
    GT_STORE_P(prev->next , next);
}
