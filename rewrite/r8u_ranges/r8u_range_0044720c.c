/* GT PSP EBOOT 0x0044720c - copies count pairs of u16 fields to dest */
#include "r8u_ranges.h"

void r8u_range_0044720c(R8uPair16 *dest, u32 count, const R8uPair16 *src)
{
    u32 i;
    for (i = 0; i < count; ++i) {
        if (dest != 0)
            *dest = *src;
        ++dest;
    }
}
