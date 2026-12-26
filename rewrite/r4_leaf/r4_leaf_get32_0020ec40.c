/* GT PSP EBOOT 0x0020ec40 - load word at +128. */
#include "r4_leaf.h"

u32 r4_leaf_get32_0020ec40(void *self)
{
    const R4LeafAt128 *view = self;
    return view->f_128.w;
}
