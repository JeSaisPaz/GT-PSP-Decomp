/* GT PSP EBOOT 0x001353b4 - Decode the descriptor byte stream of a mode 1 GTST v2 record. */
#include "specdb.h"

u32 gtst_v2_decode_descriptor(GtSpecTbiTable *table, const u8 *stream, u8 *out)
{
    u32 count = stream[0];
    u32 i;
    u32 bitpos = 0;

    for (i = 0; i < count; i++) {
        const u8 *p = stream + 1 + (bitpos >> 3);
        u32 window = (u32)p[0] | ((u32)p[1] << 8) | ((u32)p[2] << 16) | ((u32)p[3] << 24);
        u32 width;

        window >>= (bitpos & 7u);
        width = gtst_v2_decode_symbol_byte(table, window, out + i);
        bitpos += width;
    }
    return count;
}
