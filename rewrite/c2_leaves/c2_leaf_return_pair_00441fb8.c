/* GT PSP EBOOT 0x00441fb8 - return (v0, v1) = (a0, a1). */
#include "c2_leaves.h"

u64 c2_leaf_return_pair_00441fb8(u32 first, u32 second)
{
    return ((u64)second << 32) | first;
}
