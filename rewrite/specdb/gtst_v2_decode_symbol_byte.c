/* GT PSP EBOOT 0x00135370 - Decode one GTST v2 descriptor symbol via direct table/codebook. */
#include "specdb.h"

u32 gtst_v2_decode_symbol_byte(GtSpecTbiTable *table, u32 value, u8 *out_symbol)
{
    const u8 *entry = (const u8 *)GT_LOAD_P(const u8, table->lookup_table) + (value & 0xFFu) * 2;
    u32 width = entry[1];

    if (width == 0)
        width = gtst_v2_decode_symbol(table, value, out_symbol);
    else
        *out_symbol = entry[0];
    return width;
}
