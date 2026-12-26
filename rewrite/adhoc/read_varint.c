/* GT PSP EBOOT 0x002a25e4 - decode one Adhoc varint (big-endian prefix form). */
#include "adhoc.h"

u32 adhoc_read_varint(GtAdhocReader *reader)
{
    u32 first;
    u32 value;
    u32 next;
    u32 mask;

    mask = 0x7Fu;
    first = adhoc_read_u8_raw(reader);
    value = first & 0x7Fu;
    if ((first & 0x80u) != 0) {
        value = first;
        do {
            next = adhoc_read_u8_raw(reader);
            first = first << 1;
            value = (value << 8) | next;
            mask = ((mask >> 1) << 8) | 0xFFu;
        } while ((first & 0x80u) != 0);
        value &= mask;
    }
    return value;
}
