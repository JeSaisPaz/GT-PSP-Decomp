/* GT PSP EBOOT 0x002a1e90 - write an Adhoc varint (big-endian prefix form). */
#include "adhoc.h"

void adhoc_stream_write_varint(GtAdhocReader *self, u32 value)
{
    u8 b[4];
    u8 lo;
    u8 mid;
    u8 high;

    lo = (u8)(value & 0xFF);
    b[0] = (u8)(lo & 0x7F);
    if (value < 0x80u) {
        adhoc_stream_write(self, b, 1);
        return;
    }
    mid = (u8)((value >> 8) & 0xFF);
    b[0] = (u8)((mid & 0x3F) | 0x80);
    if (value < 0x4000u) {
        b[1] = lo;
        adhoc_stream_write(self, b, 2);
        return;
    }
    high = (u8)((value >> 16) & 0xFF);
    b[0] = (u8)((high & 0x1F) | 0xC0);
    if (value < 0x200000u) {
        b[1] = mid;
        b[2] = lo;
        adhoc_stream_write(self, b, 3);
        return;
    }
    b[0] = (u8)(((value >> 24) & 0x0F) | 0xE0);
    if (value < 0x10000000u) {
        b[1] = high;
        b[2] = mid;
        b[3] = lo;
        adhoc_stream_write(self, b, 4);
    }
}
