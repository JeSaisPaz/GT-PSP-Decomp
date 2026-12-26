/* GT PSP EBOOT 0x0013369c - Allocate and load the GTDB data table for a table slot, using
 * the language-suffixed .dbt for the lazy-language table (CAR_NAME_). */
#include "specdb.h"

u32 specdb_load_gtdb_table(GtSpecDb *db, u32 table)
{
    char path[256];
    GtSpecDataTable *data;
    u32 result;

    gt_strcpy(path, db->path);
    gt_strcat(path, GT_LOAD_P(const char, specdb_table_names_004d9e40[table]));
    data = gt_malloc(100);
    gtdb_ctor2(data);
    GT_STORE_P(db->data_tables[table] , data);
    if (!specdb_is_lazy_language(db, (s32)table)) {
        gt_strcat(path, ".dbt");
        result = gtdb_load_path(data, path);
    } else {
        u32 max_size = specdb_max_language_file_size(db, path, ".dbt");
        void *buffer = specdb_alloc_align_thunk(0x10, max_size);
        gt_strcat(path, GT_LOAD_P(const char, specdb_language_names_004d9e0c[db->language]));
        gt_strcat(path, ".dbt");
        result = gtdb_load_buffer(data, path, buffer, max_size);
    }
    return result;
}
