/* GT PSP EBOOT 0x00134cb4 - Read a GTDB row by key (with 3-slot LRU row cache). */
/* gt-byte-format: gtdb */
#include "specdb.h"

u32 gtdb_read_row_by_key(GtSpecDataTable *table, u32 key, void *out)
{
    const u8 *buf = (const u8 *)GT_LOAD_P(u8, table->file);
    u32 result = 0;

    gt_lwmutex_lock(table->cache.lock);
    if (!gtst_cache_get_by_key(&table->cache, key, out)) {
        u32 index = (u32)gtdb_find_key_index(table, key);
        u32 row_count = spec_rd32(buf + 8);
        result = 0;
        if (index < row_count) {
            const u8 *row = (const u8 *)GT_LOAD_P(const u8, table->row_base) + spec_rd32(buf + 0x14 + index * 8);
            u32 row_size = spec_rd32(buf + 0xc);
            result = row_size;
            if ((spec_rd16(buf + 4) & 1u) == 0)
                gt_memcpy(out, row, row_size);
            else
                gtdb_decode_row(table, row, (u8 *)out);
            gtst_cache_put(&table->cache, key, index, out);
        }
    } else {
        result = table->cache.item_size;
    }
    gt_lwmutex_unlock(table->cache.lock);
    return result;
}
