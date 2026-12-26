/* GT PSP EBOOT 0x0013523c - Decode a GTST v2 mode 1 Huffman codebook symbol (widths 9..32). */
/* gt-byte-format: gtdb */
#include "specdb.h"

u32 gtst_v2_decode_symbol(GtSpecTbiTable *table, u32 bits, u8 *out_symbol)
{
    u32 count = spec_rd32(GT_LOAD_P(const u8, table->entries_end) + 4);
    const u8 *codebook = (const u8 *)GT_LOAD_P(const u8, table->code_list);
    u32 width;

    for (width = 9; width <= 32; width++) {
        u32 mask = (width == 32) ? 0xFFFFFFFFu : ((1u << width) - 1u);
        u32 value = bits & mask;
        u32 i;
        for (i = 0; i < count; i++) {
            const u8 *entry = codebook + i * 8;
            if (spec_rd32(entry + 4) == value && entry[0] == width) {
                *out_symbol = entry[1];
                return width;
            }
        }
    }
    return 0;
}
