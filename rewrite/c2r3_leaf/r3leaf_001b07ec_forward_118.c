/* GT PSP EBOOT 0x001b07ec - tail forward member at +0x118. */
#include "c2r3_leaf.h"
u32 r3leaf_001b07ec_forward_118(R3HLeafTailObj *obj, void *object2)
{
    return fn_003815e0(&obj->member_118, object2);
}
