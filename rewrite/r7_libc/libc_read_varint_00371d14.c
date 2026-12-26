/* GT PSP EBOOT 0x00371d14 - decode a base-128 varint */
#include "r7_libc.h"

u8 *libc_read_varint_00371d14(u8 *cursor, u32 *out)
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
    *out = value;
    return cursor;
}
