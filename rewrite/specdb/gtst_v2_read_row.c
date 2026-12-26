/* GT PSP EBOOT 0x00135db8 - Read a GTST v2 record by entry index (mode 2 raw slice or mode 1
 * decompressed with the 10-slot row cache). Returns the record size, 0 if index is absent. */
/* gt-byte-format: gtdb */
#include "specdb.h"

u32 gtst_v2_read_row(GtSpecTbiTable *table, u32 index, void *out)
{
    const u8 *file = GT_LOAD_P(const u8, table->file);
    u32 result = 0;

    if (index < spec_rd32(file + 0x14)) {
        u32 offset = gtst_v2_entry_offset(table, (s32)index);
        const u8 *data = GT_LOAD_P(u8, table->data_blob) + offset;
        u32 row_size = spec_rd32(file + 0x18);

        result = row_size;
        if ((spec_rd32(file + 0xc) & 0xFu) != 1) {
            if (spec_rd32(file + 8) == 2) {
                const u8 *entry = gtst_v2_entry_ptr(table, index);
                result = spec_rd32(entry + 8);
            }
            gt_memcpy(out, data, result);
            return result;
        }
        {
            u32 key = gtst_v2_entry_key(table, (s32)index);
            if (spec_rd32(file + 8) != 1 ||
                !gtst_cache_get_by_pair(&table->cache, key, index, out)) {
                gtst_v2_decode_row(table, data, (u8 *)out);
                if (spec_rd32(GT_LOAD_P(const u8, table->file) + 8) != 1)
                    return result;
                if ((spec_rd32(GT_LOAD_P(const u8, table->file) + 0xc) & 0xFu) == 1)
                    gtst_cache_put(&table->cache, key, index, out);
            }
        }
    }
    return result;
}
