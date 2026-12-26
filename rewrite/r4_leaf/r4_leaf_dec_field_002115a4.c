/* GT PSP EBOOT 0x002115a4 - decrement word at +0x40 by 16, store and return the new value. */
#include "r4_leaf.h"

u32 r4_leaf_dec_field_002115a4(void *self)
{
    R4LeafAt40 *view = self;
    u32 value = view->f_40 - 0x10u;
    view->f_40 = value;
    return value;
}
