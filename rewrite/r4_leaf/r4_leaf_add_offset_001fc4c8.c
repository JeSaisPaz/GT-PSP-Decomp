/* GT PSP EBOOT 0x001fc4c8 - return argument plus 260. */
#include "r4_leaf.h"

u32 r4_leaf_add_offset_001fc4c8(u32 self)
{
    return self + 0x00000104u;
}
