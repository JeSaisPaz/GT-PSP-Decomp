/* GT PSP EBOOT 0x002a1e24 - write one little-endian u64 to the stream. */
#include "adhoc.h"

void *adhoc_stream_write_u64(GtAdhocReader *self, u64 value)
{
    u32 lo = (u32)value;
    u32 hi = (u32)(value >> 32);
    u8 b[8];
    u32 i;
    u32 shift;
    u32 byte;

    for (i = 0; i < 8; i++) {
        shift = i << 3;
        if (shift & 0x20u)
            byte = hi >> (shift & 0x1Fu);
        else
            byte = (lo >> (shift & 0x1Fu)) | ((hi << 1) << ((~shift) & 0x1Fu));
        b[i] = (u8)(byte & 0xFF);
    }
    return adhoc_stream_write(self, b, 8);
}
