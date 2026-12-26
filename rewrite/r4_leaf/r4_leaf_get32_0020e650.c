/* GT PSP EBOOT 0x0020e650 - load word at +32. */
#include "r4_leaf.h"

u32 r4_leaf_get32_0020e650(void *self)
{
    const R4LeafAt32 *view = self;
    return view->f_32.w;
}
