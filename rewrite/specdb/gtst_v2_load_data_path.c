/* GT PSP EBOOT 0x001351f4 - Load the external GTST v2 data blob from a path if not present. */
#include "specdb.h"

u32 gtst_v2_load_data_path(GtSpecTbiTable *table, const char *path)
{
    if (GT_LOAD_P(u8, table->data_blob) == NULL) {
        u8 *buffer = gtst_v2_alloc_file_buffer(table, path);
        GT_STORE_P(table->data_blob , buffer);
        table->data_path[0] = '\0';
        if (buffer != NULL)
            return 1;
    }
    return 0;
}
