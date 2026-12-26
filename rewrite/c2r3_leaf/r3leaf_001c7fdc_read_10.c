/* GT PSP EBOOT 0x001c7fdc - tail forward member address +0x10. */
#include "c2r3_leaf.h"
u32 r3leaf_001c7fdc_read_10(R3HLeafStringObj *obj, void *object2)
{
    return fn_003815e0(&obj->member_010, object2);
}
