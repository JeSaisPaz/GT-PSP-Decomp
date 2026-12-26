/* GT PSP EBOOT 0x00427f34 - copies u32 elements in [first,last) to dest, skipping a null dest */
#include "r8u_ranges.h"

u32 *r8u_range_00427f34(u32 *first, u32 *last, u32 *dest)
{
    for (; first != last; ++first) {
        if (dest != 0)
            *dest = *first;
        ++dest;
    }
    return dest;
}
