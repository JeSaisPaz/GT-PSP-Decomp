/* GT PSP EBOOT 0x002a223c - read one little-endian u64. */
#include "adhoc.h"

u64 adhoc_read_u64(GtAdhocReader *reader)
{
    u8 b[8];
    u64 v;
    u32 i;

    adhoc_stream_read(reader, b, 8);
    v = 0;
    for (i = 8; i > 0; i--)
        v = (v << 8) | (u64)b[(s32) (i - 1)];
    return v;
}
