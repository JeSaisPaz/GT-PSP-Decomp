/* GT PSP EBOOT 0x001342b0 - Decode a Huffman codebook symbol (widths 9..32) for a descriptor. */
/* gt-byte-format: gtdb */
#include "specdb.h"

u32 gtdb_decode_symbol(GtSpecDataTable *table, u32 bits, u8 *out_symbol)
{
    const u8 *codebook = (const u8 *)GT_LOAD_P(const u8, table->codebook);
    s32 count = (s32)spec_rd32(GT_LOAD_P(const u8, table->symbol_header) + 4);
    u32 width;

    for (width = 9; width != 33; width++) {
        u32 target = bits & ((1u << (width & 31u)) - 1u);
        s32 low = -1;
        s32 high = count;
        for (;;) {
            s32 mid = (low + high) >> 1;
            const u8 *entry = codebook + (u32)mid * 8u;
            u32 ew = entry[0];
            u32 ev = spec_rd32(entry + 4);
            if (ev == target && ew == width) {
                *out_symbol = entry[1];
                return width;
            }
            if (ew < width)
                low = mid;
            else if (ew == width) {
                if (ev < target)
                    low = mid;
                else
                    high = mid;
            } else {
                high = mid;
            }
            if (high == low + 1)
                break;
        }
    }
    return 0;
}
