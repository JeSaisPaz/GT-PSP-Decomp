/* GT PSP EBOOT 0x00447014 - fills a pair16 range from *value */
#include "r8u_ranges.h"

void r8u_range_00447014(R8uPair16 *first, R8uPair16 *last, const R8uPair16 *value)
{
    R8uPair16 fill = *value;
    for (; first != last; ++first)
        *first = fill;
}
