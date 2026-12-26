/* GT PSP EBOOT 0x00388fa8 - copy two-byte elements across a range */
#include "r7_script.h"

u8 *script_copy_u16_span_00388fa8(u8 *first, u8 *end, u8 *dest)
{
    while (first != end) {
        if (dest != 0) {
            *dest = *first;
            dest[1] = first[1];
        }
        dest += 2;
        first += 2;
    }
    return dest;
}
