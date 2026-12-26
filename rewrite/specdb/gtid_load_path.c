/* GT PSP EBOOT 0x00133ebc - Load a GTID .idi index by path into a freshly allocated buffer. */
#include "specdb.h"

u32 gtid_load_path(GtSpecIdTable *table, const char *path)
{
    GtSpecFileDesc desc;

    gtdb_file_desc_path(&desc, path);
    GT_STORE_P(table->buffer , GT_LOAD_P(u8, desc.buffer));
    table->size = desc.size;
    return gtid_valid_magic(table) ? desc.size : 0xFFFFFFFFu;
}
