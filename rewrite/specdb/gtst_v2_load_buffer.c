/* GT PSP EBOOT 0x00135bf4 - Load a GTST v2 .tbi file into a caller-provided buffer and set it up. */
/* gt-byte-format: gtdb */
#include "specdb.h"

u32 gtst_v2_load_buffer(GtSpecTbiTable *table, const char *path, u8 *buffer, u32 size)
{
    if (GT_LOAD_P(const u8, table->file) == NULL) {
        GtSpecFileDesc desc;
        GtSpecFileDesc tmp;
        void *loaded;

        gt_file_desc_init(&desc);
        gt_file_desc_stat(&tmp, path);
        loaded = spec_file_load_checked(table, path, buffer, size);
        GT_STORE_P(table->file , loaded);
        if (loaded != NULL && spec_rd32(GT_LOAD_P(const u8, table->file)) == GT_MAGIC_GTST) {
            gtst_v2_init_layout(table);
            gtst_v2_init_cache(table);
            return 1;
        }
    }
    return 0;
}
