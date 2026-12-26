/* GT PSP EBOOT 0x00259934 - load halfword at +24. */
#include "r4_leaf.h"

u32 r4_leaf_get16_00259934(void *self)
{
    const R4LeafAt24 *view = self;
    return (u32)view->f_24.h;
}
