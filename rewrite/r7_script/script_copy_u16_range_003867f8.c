/* GT PSP EBOOT 0x003867f8 - copy halfwords from one range end to another */
#include "r7_script.h"

u16 *script_copy_u16_range_003867f8(u16 *first, u16 *end, u16 *dest)
{
    while (first != end) {
        if (dest != 0)
            *dest = *first;
        dest++;
        first++;
    }
    return dest;
}
