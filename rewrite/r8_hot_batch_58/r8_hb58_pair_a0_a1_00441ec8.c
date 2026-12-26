/* GT PSP EBOOT 0x00441ec8 - returns the pair (a0, a1) in v0/v1 */
#include "r8_hot_batch_58.h"

u64 r8_hb58_pair_a0_a1_00441ec8(u32 a, u32 b)
{
    return ((u64)b << 32) | a;
}
