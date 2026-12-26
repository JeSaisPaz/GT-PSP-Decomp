/* GT PSP EBOOT 0x00202ec0 - return argument plus 268. */
#include "r4_leaf.h"

u32 r4_leaf_add_offset_00202ec0(u32 self)
{
    return self + 0x0000010cu;
}
