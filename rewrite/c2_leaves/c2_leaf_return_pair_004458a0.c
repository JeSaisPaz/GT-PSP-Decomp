/* GT PSP EBOOT 0x004458a0 - return (v0, v1) = (a0, a1). */
#include "c2_leaves.h"

u64 c2_leaf_return_pair_004458a0(u32 first, u32 second)
{
    return ((u64)second << 32) | first;
}
