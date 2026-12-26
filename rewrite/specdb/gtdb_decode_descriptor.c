/* GT PSP EBOOT 0x00134428 - Decode the descriptor byte stream of a compressed GTDB row. */
#include "specdb.h"

u32 gtdb_decode_descriptor(GtSpecDataTable *table, const u8 *stream, u8 *out)
{
    u32 count = stream[0];
    u32 i;
    u32 bitpos = 0;

    for (i = 0; i < count; i++) {
        const u8 *p = stream + 1 + (bitpos >> 3);
        u32 window = (u32)p[0] | ((u32)p[1] << 8) | ((u32)p[2] << 16) | ((u32)p[3] << 24);
        u32 width;

        window >>= (bitpos & 7u);
        width = gtdb_decode_symbol_byte(table, window, out + i);
        bitpos += width;
    }
    return count;
}
