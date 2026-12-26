/* GT PSP EBOOT 0x001332c8 - Largest file size across the nine language variants of
 * prefix + <language> + suffix; 0 if none exist. */
#include "specdb.h"

u32 specdb_max_language_file_size(GtSpecDb *db, const char *prefix, const char *suffix)
{
    u32 max_size = 0;
    s32 i;

    (void)db;
    for (i = 0; i < GT_SPECDB_PLATFORMS; i++) {
        char path[256];
        GtSpecFileDesc desc;

        gt_strcpy(path, prefix);
        gt_strcat(path, GT_LOAD_P(const char, specdb_language_names_004d9e0c[i]));
        gt_strcat(path, suffix);
        gt_file_desc_init(&desc);
        gt_file_desc_stat(&desc, path);
        if (desc.field_14 != 0 || max_size < desc.size)
            max_size = desc.size;
    }
    return max_size;
}
