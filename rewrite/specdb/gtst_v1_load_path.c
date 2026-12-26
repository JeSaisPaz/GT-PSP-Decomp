/* GT PSP EBOOT 0x00133bfc - Load a GTST v1 .sdb file by path into a freshly allocated buffer. */
#include "specdb.h"

u32 gtst_v1_load_path(GtSpecStrTable *table, const char *path)
{
    GtSpecFileDesc desc;

    gtdb_file_desc_path(&desc, path);
    GT_STORE_P(table->buffer , GT_LOAD_P(u8, desc.buffer));
    table->size = desc.size;
    return gtst_v1_valid_magic(table) ? desc.size : 0xFFFFFFFFu;
}
