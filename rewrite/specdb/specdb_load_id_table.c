/* GT PSP EBOOT 0x00133574 - Allocate and load the GTID index for a table slot, using the
 * language-specific .idi for the lazy-language table. Returns the loaded size. */
#include "specdb.h"

u32 specdb_load_id_table(GtSpecDb *db, u32 table)
{
    char path[256];
    GtSpecIdTable *ids;
    u32 result;

    gt_strcpy(path, db->path);
    gt_strcat(path, GT_LOAD_P(const char, specdb_table_names_004d9e40[table]));
    ids = gt_malloc(0xc);
    gtid_ctor(ids);
    GT_STORE_P(db->id_tables[table] , ids);
    if (!specdb_is_lazy_language(db, (s32)table)) {
        gt_strcat(path, ".idi");
        result = gtid_load_path(ids, path);
    } else {
        u32 max_size = specdb_max_language_file_size(db, path, ".idi");
        void *buffer = specdb_alloc_align_thunk(0x10, max_size);
        gt_strcat(path, GT_LOAD_P(const char, specdb_language_names_004d9e0c[db->language]));
        gt_strcat(path, ".idi");
        result = gtid_load_buffer(ids, path, buffer, max_size);
    }
    return result;
}
