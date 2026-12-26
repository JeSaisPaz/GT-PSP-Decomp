/* GT PSP EBOOT 0x00441e00 - returns a0 in v0 and the float bits in v1 */
#include "r8_hot_batch_170.h"

u64 r8_hb170_pair_a0_float_00441e00(u32 a, float f)
{
    union { float f; u32 u; } bits;
    bits.f = f;
    return ((u64)bits.u << 32) | a;
}
