/* GT PSP EBOOT 0x00446e20 - copies count u16 values to dest */
#include "r8u_ranges.h"

void r8u_range_00446e20(u16 *dest, u32 count, const u16 *src)
{
    u32 i;
    for (i = 0; i < count; ++i) {
        if (dest != 0)
            *dest = *src;
        ++dest;
    }
}
