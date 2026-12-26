/* GT PSP EBOOT 0x0020eb58 - load byte at +505. */
#include "r4_leaf.h"

u32 r4_leaf_get8_0020eb58(void *self)
{
    const R4LeafAt505 *view = self;
    return (u32)view->f_505;
}
