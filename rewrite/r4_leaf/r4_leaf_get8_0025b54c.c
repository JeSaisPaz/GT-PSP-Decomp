/* GT PSP EBOOT 0x0025b54c - load byte at +20. */
#include "r4_leaf.h"

u32 r4_leaf_get8_0025b54c(void *self)
{
    const R4LeafAt20 *view = self;
    return (u32)view->f_20.b;
}
