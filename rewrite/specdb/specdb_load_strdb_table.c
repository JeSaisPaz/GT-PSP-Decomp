/* GT PSP EBOOT 0x00133460 - Load UnistrDB.sdb and the language StrDB.sdb string tables;
 * returns their combined sizes. */
#include "specdb.h"

u32 specdb_load_strdb_table(GtSpecDb *db)
{
    char path[256];
    GtSpecStrTable *str;
    u32 unistr_size;
    u32 strdb_size;
    u32 max_size;

    str = gt_malloc(0xc);
    gtst_v1_ctor(str);
    GT_STORE_P(db->unistr , str);
    gt_strcpy(path, db->path);
    gt_strcat(path, "UnistrDB.sdb");
    unistr_size = gtst_v1_load_path(str, path);

    gt_strcpy(path, db->path);
    gt_strcat(path, GT_LOAD_P(const char, specdb_language_names_004d9e0c[db->language]));
    str = gt_malloc(0xc);
    gtst_v1_ctor(str);
    GT_STORE_P(db->strdb , str);
    gt_strcat(path, "_StrDB.sdb");
    max_size = specdb_max_language_file_size(db, db->path, "_StrDB.sdb");
    {
        void *buffer = specdb_alloc_align_thunk(0x10, max_size);
        strdb_size = gtst_v1_load_buffer(str, path, buffer, max_size);
    }
    return unistr_size + strdb_size;
}
