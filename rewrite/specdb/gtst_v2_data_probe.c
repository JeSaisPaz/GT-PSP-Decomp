/* GT PSP EBOOT 0x001355c0 - Record a data path when no .tbd file exists, so it can be loaded lazily. */
#include "specdb.h"

u32 gtst_v2_data_probe(GtSpecTbiTable *table, const char *path)
{
    GtSpecFileDesc desc;

    gt_file_desc_init(&desc);
    gt_file_desc_stat(&desc, path);
    if (desc.field_00 == 0) {
        GT_STORE_P(table->data_blob , NULL);
        gt_strcpy(table->data_path, path);
    }
    return desc.field_00 == 0;
}
