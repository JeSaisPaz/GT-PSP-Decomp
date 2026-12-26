/* GT PSP EBOOT 0x000afd20 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
s32 r2_leafp_000afd20_op(s32 value)
{
    return (value + (((value + 0x1fU) >> 5) * 4)) + 6;
}
