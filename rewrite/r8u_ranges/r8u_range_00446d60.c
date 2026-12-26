/* GT PSP EBOOT 0x00446d60 - copies pairs of u16 fields to dest */
#include "r8u_ranges.h"

R8uPair16 *r8u_range_00446d60(R8uPair16 *first, R8uPair16 *last, R8uPair16 *dest)
{
    for (; first != last; ++first) {
        if (dest != 0)
            *dest = *first;
        ++dest;
    }
    return dest;
}
