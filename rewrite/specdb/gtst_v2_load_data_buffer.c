/* GT PSP EBOOT 0x00135484 - Load the external GTST v2 data blob into a provided buffer if not loaded. */
#include "specdb.h"

u32 gtst_v2_load_data_buffer(GtSpecTbiTable *table, const char *path, u8 *buffer, u32 size)
{
    if (GT_LOAD_P(u8, table->data_blob) == NULL) {
        GtSpecFileDesc desc;
        GtSpecFileDesc tmp;
        void *blob;

        gt_file_desc_init(&desc);
        gt_file_desc_stat(&tmp, path);
        blob = spec_file_load_checked(table, path, buffer, size);
        GT_STORE_P(table->data_blob , blob);
        table->data_path[0] = '\0';
        return 1;
    }
    return 0;
}
