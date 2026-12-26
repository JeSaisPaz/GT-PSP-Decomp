/* GT PSP EBOOT 0x001c7fd4 - tail forward member address +0x0c. */
#include "c2r3_leaf.h"
u32 r3leaf_001c7fd4_read_c(R3HLeafStringObj *obj, void *object2)
{
    return fn_003815e0(&obj->member_00c, object2);
}
