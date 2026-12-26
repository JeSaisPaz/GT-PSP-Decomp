/* GT PSP EBOOT 0x00441fe0 - returns the float bits in v0 and a0 in v1 */
#include "r8_hot_batch_57.h"

u64 r8_hb57_pair_float_a0_00441fe0(u32 a, float f)
{
    union { float f; u32 u; } bits;
    bits.f = f;
    return ((u64)a << 32) | bits.u;
}
