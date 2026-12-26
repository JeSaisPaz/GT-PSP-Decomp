/* GT PSP EBOOT 0x003866d8 - fill a halfword range with one value */
#include "r7_script.h"

void script_fill_u16_range_003866d8(u16 *first, u16 *end, const u16 *value)
{
    u16 fill;

    fill = *value;
    while (first != end) {
        *first = fill;
        first++;
    }
}
