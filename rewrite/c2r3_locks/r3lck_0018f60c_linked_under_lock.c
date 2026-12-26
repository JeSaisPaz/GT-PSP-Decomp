/* GT PSP EBOOT 0x0018f60c - return the linked node at +0x144 when it has an active +4 word, under the heap lock. */
#include "c2r3_locks.h"

R3LinkedNode *r3lck_0018f60c_linked_under_lock(R3LockedObject *owner)
{
    R3LinkedNode *link;
    r3_mutex_lock_003304e0(r3_lock_mutex_004f042c);
    link = GT_LOAD_P(R3LinkedNode, owner->link_144);
    if (link == 0 || link->active_04 == 0)
        link = 0;
    r3_mutex_unlock_0033057c(r3_lock_mutex_004f042c);
    return link;
}
