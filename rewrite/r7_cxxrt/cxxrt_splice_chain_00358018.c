/* GT PSP EBOOT 0x00358018 - splice a list segment next to another node */
#include "r7_cxxrt.h"

void cxxrt_splice_chain_00358018(CxxListNode *first, CxxListNode *other, CxxListNode *last)
{
    CxxListNode *last_prev;
    CxxListNode *other_prev;
    CxxListNode *first_prev;
    CxxListNode *other_prev_live;

    if (first != last) {
        last_prev = GT_LOAD_P(struct CxxListNode, last->prev);
        other_prev = GT_LOAD_P(struct CxxListNode, other->prev);
        first_prev = GT_LOAD_P(struct CxxListNode, first->prev);
        GT_STORE_P(first->prev , last_prev);
        other_prev_live = GT_LOAD_P(struct CxxListNode, other->prev);
        GT_STORE_P(last_prev->next , first);
        GT_STORE_P(last->prev , other_prev_live);
        GT_STORE_P(other_prev->next , last);
        GT_STORE_P(other->prev , first_prev);
        GT_STORE_P(first_prev->next , other);
    }
}
