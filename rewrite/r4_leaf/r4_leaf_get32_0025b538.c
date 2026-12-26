/* GT PSP EBOOT 0x0025b538 - load word at +20. */
#include "r4_leaf.h"

u32 r4_leaf_get32_0025b538(void *self)
{
    const R4LeafAt20 *view = self;
    return view->f_20.w;
}
