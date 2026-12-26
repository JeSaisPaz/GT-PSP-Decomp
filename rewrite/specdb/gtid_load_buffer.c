/* GT PSP EBOOT 0x00133f60 - Load a GTID .idi index into a caller-provided buffer. */
#include "specdb.h"

u32 gtid_load_buffer(GtSpecIdTable *table, const char *path, const u8 *buffer, u32 size)
{
    GtSpecFileDesc desc;

    gt_file_desc_load_range(&desc, path, (u8 *)buffer, size, 1);
    GT_STORE_P(table->buffer , buffer);
    table->size = size;
    return gtid_valid_magic(table) ? size : 0xFFFFFFFFu;
}
