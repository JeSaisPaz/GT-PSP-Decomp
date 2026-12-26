/* GT PSP EBOOT 0x0025b530 - load signed halfword at +20. */
#include "r4_leaf.h"

u32 r4_leaf_get_s16_0025b530(void *self)
{
    const R4LeafAt20 *view = self;
    return (u32)(s32)view->f_20.sh;
}
