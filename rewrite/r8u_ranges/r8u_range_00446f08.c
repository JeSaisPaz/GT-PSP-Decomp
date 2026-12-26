/* GT PSP EBOOT 0x00446f08 - fills [u16 range with *value */
#include "r8u_ranges.h"

void r8u_range_00446f08(u16 *first, u16 *last, const u16 *value)
{
    u16 fill = *value;
    for (; first != last; ++first)
        *first = fill;
}
