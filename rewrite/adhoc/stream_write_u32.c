/* GT PSP EBOOT 0x002a1de4 - write one little-endian u32 to the stream. */
#include "adhoc.h"

void *adhoc_stream_write_u32(GtAdhocReader *self, u32 value)
{
    u8 b[4];
    u32 i;

    for (i = 0; i < 4; i++)
        b[i] = (u8)((value >> ((i & 3u) * 8u)) & 0xFF);
    return adhoc_stream_write(self, b, 4);
}
