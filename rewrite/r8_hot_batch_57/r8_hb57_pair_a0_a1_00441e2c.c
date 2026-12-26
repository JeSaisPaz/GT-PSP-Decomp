/* GT PSP EBOOT 0x00441e2c - returns the pair (a0, a1) in v0/v1 */
#include "r8_hot_batch_57.h"

u64 r8_hb57_pair_a0_a1_00441e2c(u32 a, u32 b)
{
    return ((u64)b << 32) | a;
}
