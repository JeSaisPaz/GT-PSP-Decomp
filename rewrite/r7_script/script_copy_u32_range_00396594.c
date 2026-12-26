/* GT PSP EBOOT 0x00396594 - copy words across a range skipping a null destination */
#include "r7_script.h"

u32 *script_copy_u32_range_00396594(u32 *first, u32 *end, u32 *dest)
{
    while (first != end) {
        if (dest != 0)
            *dest = *first;
        dest++;
        first++;
    }
    return dest;
}
