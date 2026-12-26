/* GT PSP EBOOT 0x00441fa4 - returns the pair (a0, a1) in v0/v1 */
#include "r8_hot_batch_57.h"

u64 r8_hb57_pair_a0_a1_00441fa4(u32 a, u32 b)
{
    return ((u64)b << 32) | a;
}
