/* GT PSP EBOOT 0x001343e4 - Decode one descriptor symbol: direct byte table for codes <= 8
 * bits, otherwise the GTDB codebook. */
#include "specdb.h"

u32 gtdb_decode_symbol_byte(GtSpecDataTable *table, u32 value, u8 *out_symbol)
{
    const u8 *entry = (const u8 *)GT_LOAD_P(const u8, table->direct_table) + (value & 0xFFu) * 2;
    u32 width = entry[1];

    if (width == 0)
        width = gtdb_decode_symbol(table, value, out_symbol);
    else
        *out_symbol = entry[0];
    return width;
}
