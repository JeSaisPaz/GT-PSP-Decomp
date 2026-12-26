/* GT PSP EBOOT 0x00446f2c - copies u16 elements in [first,last) to dest, skipping a null dest */
#include "r8u_ranges.h"

u16 *r8u_range_00446f2c(u16 *first, u16 *last, u16 *dest)
{
    for (; first != last; ++first) {
        if (dest != 0)
            *dest = *first;
        ++dest;
    }
    return dest;
}
