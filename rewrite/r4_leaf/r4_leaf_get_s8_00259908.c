/* GT PSP EBOOT 0x00259908 - load signed byte at +24. */
#include "r4_leaf.h"

u32 r4_leaf_get_s8_00259908(void *self)
{
    const R4LeafAt24 *view = self;
    return (u32)(s32)view->f_24.sb;
}
