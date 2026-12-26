/* GT PSP EBOOT 0x0038a4e0 - fill a byte range with one byte */
#include "r7_script.h"

void script_fill_u8_range_0038a4e0(u8 *first, u8 *end, const u8 *value)
{
    u8 fill;

    fill = *value;
    while (first != end) {
        *first = fill;
        first++;
    }
}
