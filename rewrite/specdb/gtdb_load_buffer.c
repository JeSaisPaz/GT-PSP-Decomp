/* GT PSP EBOOT 0x00134b0c - Initialize a GTDB table from a caller-provided buffer filled by
 * loading the .dbt path. Returns loaded size or -1 when the magic is absent. */
/* gt-byte-format: gtdb */
#include "specdb.h"

u32 gtdb_load_buffer(GtSpecDataTable *table, const char *path, u8 *buffer, u32 size)
{
    GtSpecFileDesc desc;

    gt_file_desc_load_range(&desc, path, buffer, size, 1);
    table->size = size;
    GT_STORE_P(table->file , buffer);
    if (spec_rd32(buffer) == GT_MAGIC_GTDB) {
        gtdb_init_layout(table, buffer);
        gtst_cache_init(&table->cache, spec_rd32(buffer + 0xc), GT_SPECDB_CACHE_SLOTS);
        return size;
    }
    return 0xFFFFFFFFu;
}
