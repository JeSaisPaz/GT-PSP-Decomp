/* GT PSP EBOOT 0x00133ca0 - Load a GTST v1 .sdb file into a caller-provided buffer. */
#include "specdb.h"

u32 gtst_v1_load_buffer(GtSpecStrTable *table, const char *path, const u8 *buffer, u32 size)
{
    GtSpecFileDesc desc;

    gt_file_desc_load_range(&desc, path, (u8 *)buffer, size, 1);
    GT_STORE_P(table->buffer , buffer);
    table->size = size;
    return gtst_v1_valid_magic(table) ? size : 0xFFFFFFFFu;
}
