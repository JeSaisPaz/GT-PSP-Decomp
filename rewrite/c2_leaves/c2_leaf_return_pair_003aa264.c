/* GT PSP EBOOT 0x003aa264 - return (v0, v1) = (a0, a1). */
#include "c2_leaves.h"

u64 c2_leaf_return_pair_003aa264(u32 first, u32 second)
{
    return ((u64)second << 32) | first;
}
