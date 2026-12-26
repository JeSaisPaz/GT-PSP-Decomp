/* GT PSP EBOOT 0x003619b4 - build a printf conversion specification from format flags */
#include "r7_cxxrt.h"

void cxxrt_format_conversion_spec_003619b4(const CxxFormatSpec *format, u8 *out, s8 precision)
{
    u32 flags;
    u8 *cursor;
    u8 precision_byte;

    flags = format->flags;
    precision_byte = (u8)precision;
    cursor = out;
    *cursor = '%';
    cursor++;
    if ((flags & 0x800u) != 0) {
        *cursor = '+';
        cursor++;
    }
    if ((flags & 0x400u) != 0) {
        *cursor = '#';
        cursor++;
    }
    *cursor = '.';
    cursor++;
    *cursor = '*';
    cursor++;
    if (precision_byte != 0) {
        *cursor = precision_byte;
        cursor++;
    }
    if ((flags & 0x104u) == 4u) {
        *cursor = 'f';
        cursor[1] = 0;
        return;
    }
    if ((flags & 0x104u) == 0x100u) {
        *cursor = ((flags & 0x4000u) != 0) ? 'E' : 'e';
        cursor[1] = 0;
        return;
    }
    *cursor = ((flags & 0x4000u) != 0) ? 'G' : 'g';
    cursor[1] = 0;
}
