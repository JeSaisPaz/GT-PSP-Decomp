/* GT PSP EBOOT 0x002a1db4 - write one little-endian u16 to the stream. */
#include "adhoc.h"

void *adhoc_stream_write_u16(GtAdhocReader *self, u16 value)
{
    u8 b[2];

    b[0] = (u8)(value & 0xFF);
    b[1] = (u8)((value >> 8) & 0xFF);
    return adhoc_stream_write(self, b, 2);
}
