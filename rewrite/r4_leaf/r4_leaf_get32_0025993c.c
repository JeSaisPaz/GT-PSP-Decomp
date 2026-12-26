/* GT PSP EBOOT 0x0025993c - load word at +24. */
#include "r4_leaf.h"

u32 r4_leaf_get32_0025993c(void *self)
{
    const R4LeafAt24 *view = self;
    return view->f_24.w;
}
