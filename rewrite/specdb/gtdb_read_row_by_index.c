/* GT PSP EBOOT 0x00134984 - Read a GTDB row by index (with 3-slot LRU row cache). */
/* gt-byte-format: gtdb */
#include "specdb.h"

u32 gtdb_read_row_by_index(GtSpecDataTable *table, u32 index, void *out)
{
    const u8 *buf = (const u8 *)GT_LOAD_P(u8, table->file);
    u32 row_count = spec_rd32(buf + 8);
    u32 row_size = 0;
    u32 key;

    if (index >= row_count)
        return 0;
    row_size = spec_rd32(buf + 0xc);
    if ((s32)index < 0 || (s32)index >= (s32)row_count)
        key = 0xffffffffu;
    else
        key = spec_rd32(buf + 0x10 + index * 8);
    gt_lwmutex_lock(table->cache.lock);
    if (!gtst_cache_get_by_pair(&table->cache, key, index, out)) {
        const u8 *row = (const u8 *)GT_LOAD_P(const u8, table->row_base) +
                        spec_rd32(buf + 0x14 + index * 8);
        if ((spec_rd16(buf + 4) & 1u) == 0)
            gt_memcpy(out, row, row_size);
        else
            gtdb_decode_row(table, row, (u8 *)out);
        gtst_cache_put(&table->cache, key, index, out);
    }
    gt_lwmutex_unlock(table->cache.lock);
    return row_size;
}
