/* GT PSP EBOOT 0x0025b55c - load word at +20. */
#include "r4_leaf.h"

u32 r4_leaf_get32_0025b55c(void *self)
{
    const R4LeafAt20 *view = self;
    return view->f_20.w;
}
