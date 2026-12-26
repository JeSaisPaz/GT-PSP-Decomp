/* GT PSP EBOOT 0x001b6b0c - return the linked peer when active, else self. */
#include "c2r3_ops.h"
void *r3ops_001b6b0c_owner_or_link(R3LinkOwner *obj)
{
    R3LinkNode *link = GT_LOAD_P(R3LinkNode, obj->link);
    if (link != 0 && link->active != 0u)
        return link;
    return obj;
}
