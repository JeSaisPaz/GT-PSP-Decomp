/* GT PSP EBOOT 0x0025b554 - load halfword at +20. */
#include "r4_leaf.h"

u32 r4_leaf_get16_0025b554(void *self)
{
    const R4LeafAt20 *view = self;
    return (u32)view->f_20.h;
}
