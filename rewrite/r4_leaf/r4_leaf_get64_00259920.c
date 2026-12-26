/* GT PSP EBOOT 0x00259920 - load 64-bit word at +24. */
#include "r4_leaf.h"

u64 r4_leaf_get64_00259920(void *self)
{
    const R4LeafPair24 *view = self;
    return ((u64)view->f_28 << 32) | view->f_24;
}
