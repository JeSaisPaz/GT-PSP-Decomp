/* GT PSP EBOOT 0x004390a4 - fills [u32 range with *value */
#include "r8u_ranges.h"

void r8u_range_004390a4(u32 *first, u32 *last, const u32 *value)
{
    u32 fill = *value;
    for (; first != last; ++first)
        *first = fill;
}
