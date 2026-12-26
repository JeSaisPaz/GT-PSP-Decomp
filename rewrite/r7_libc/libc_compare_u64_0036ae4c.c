/* GT PSP EBOOT 0x0036ae4c - compare two 64-bit values split into words */
#include "r7_libc.h"

u32 libc_compare_u64_0036ae4c(u32 low_a, s32 high_a, u32 low_b, s32 high_b)
{
    u32 result;

    result = 0;
    if (high_b <= high_a && (high_b < high_a || (low_b <= low_a && (result = 1, low_b < low_a))))
        result = 2;
    return result;
}
