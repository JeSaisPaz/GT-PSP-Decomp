/* GT PSP EBOOT 0x00202fb8 - return argument plus 256. */
#include "r4_leaf.h"

u32 r4_leaf_add_offset_00202fb8(u32 self)
{
    return self + 0x00000100u;
}
