/* GT PSP EBOOT 0x004459c0 - copies u16 elements in [first,last) to dest, skipping a null dest */
#include "r8u_ranges.h"

u16 *r8u_range_004459c0(u16 *first, u16 *last, u16 *dest)
{
    for (; first != last; ++first) {
        if (dest != 0)
            *dest = *first;
        ++dest;
    }
    return dest;
}
