/* GT PSP EBOOT 0x00202fb0 - return argument plus 244. */
#include "r4_leaf.h"

u32 r4_leaf_add_offset_00202fb0(u32 self)
{
    return self + 0x000000f4u;
}
