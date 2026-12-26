/* GT PSP EBOOT 0x0035f648 - decode a signed base-128 varint */
#include "r7_cxxrt.h"

u8 *cxxrt_read_svarint_0035f648(u8 *cursor, u32 *out)
{
    u8 byte;
    u32 value;
    u32 shift;

    value = 0;
    shift = 0;
    do {
        byte = *cursor;
        cursor++;
        value |= (u32)(byte & 0x7fu) << (shift & 31u);
        shift += 7;
    } while ((s8)byte < 0);
    if (shift < 0x20u && (byte & 0x40u) != 0)
        value |= 0xffffffffu << (shift & 31u);
    *out = value;
    return cursor;
}
