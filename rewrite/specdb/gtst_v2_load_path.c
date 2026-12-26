/* GT PSP EBOOT 0x00135d50 - Load a GTST v2 .tbi file by path into a newly allocated buffer. */
/* gt-byte-format: gtdb */
#include "specdb.h"

u32 gtst_v2_load_path(GtSpecTbiTable *table, const char *path)
{
    if (GT_LOAD_P(const u8, table->file) == NULL) {
        u8 *buffer = gtst_v2_alloc_file_buffer(table, path);
        GT_STORE_P(table->file , buffer);
        if (buffer != NULL && spec_rd32(buffer) == GT_MAGIC_GTST) {
            gtst_v2_init_layout(table);
            gtst_v2_init_cache(table);
            return 1;
        }
    }
    return 0;
}
