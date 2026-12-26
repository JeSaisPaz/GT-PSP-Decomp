/* GT PSP EBOOT 0x00134bec - Load a GTDB .dbt file by path and set up its layout/cache. */
/* gt-byte-format: gtdb */
#include "specdb.h"

u32 gtdb_load_path(GtSpecDataTable *table, const char *path)
{
    GtSpecFileDesc desc;

    gtdb_file_desc_path(&desc, path);
    GT_STORE_P(table->file , GT_LOAD_P(u8, desc.buffer));
    table->size = desc.size;
    if (spec_rd32(GT_LOAD_P(u8, desc.buffer)) == GT_MAGIC_GTDB) {
        gtdb_init_layout(table, GT_LOAD_P(u8, desc.buffer));
        gtst_cache_init(&table->cache, spec_rd32(GT_LOAD_P(u8, desc.buffer) + 0xc), GT_SPECDB_CACHE_SLOTS);
        return desc.size;
    }
    return 0xFFFFFFFFu;
}
