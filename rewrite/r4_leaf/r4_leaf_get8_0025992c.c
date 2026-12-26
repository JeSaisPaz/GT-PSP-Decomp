/* GT PSP EBOOT 0x0025992c - load byte at +24. */
#include "r4_leaf.h"

u32 r4_leaf_get8_0025992c(void *self)
{
    const R4LeafAt24 *view = self;
    return (u32)view->f_24.b;
}
