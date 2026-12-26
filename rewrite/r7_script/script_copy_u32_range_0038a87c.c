/* GT PSP EBOOT 0x0038a87c - copy words across a range skipping a null destination */
#include "r7_script.h"

void script_copy_u32_range_0038a87c(u32 *first, u32 *end, u32 *dest)
{
    while (first != end) {
        if (dest != 0)
            *dest = *first;
        dest++;
        first++;
    }
}
