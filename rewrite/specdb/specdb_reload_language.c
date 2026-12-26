/* GT PSP EBOOT 0x00132a00 - Switch the active language and reload every language-suffixed
 * table, the per-language GTID slices, and the StrDB string table. */
#include "specdb.h"

void specdb_reload_language(GtSpecDb *db, const char *name)
{
    s32 lang;
    s32 i;
    const char *candidate;
    char path[256];

    lang = 0;
    for (;;) {
        candidate = GT_LOAD_P(const char, specdb_language_names_004d9e0c[lang]);
        if (gt_strcmp(name, candidate) == 0)
            break;
        lang++;
        if (lang == GT_SPECDB_PLATFORMS) {
            lang = 0;
            break;
        }
    }
    if (lang == db->language)
        return;
    db->language = lang;

    for (i = 0; i < GT_SPECDB_TABLES; i++) {
        if (!specdb_is_lazy_language(db, i))
            continue;
        gt_strcpy(path, db->path);
        gt_strcat(path, GT_LOAD_P(const char, specdb_table_names_004d9e40[i]));
        gt_strcat(path, GT_LOAD_P(const char, specdb_language_names_004d9e0c[db->language]));
        gt_strcat(path, s_dbt_0049e1c8);
        {
            GtSpecDataTable *t = GT_LOAD_P(GtSpecDataTable, db->data_tables[i]);
            gtdb_load_buffer(t, path, GT_LOAD_P(u8, t->file), t->size);
        }
    }

    for (i = 0; specdb_id_tables_004d9ef0[i] != 0x2c; i++) {
        u32 table = specdb_id_tables_004d9ef0[i];
        if (specdb_is_lazy_language(db, (s32)table)) {
            GtSpecIdTable *t;
            gt_strcpy(path, db->path);
            gt_strcat(path, GT_LOAD_P(const char, specdb_table_names_004d9e40[table]));
            gt_strcat(path, GT_LOAD_P(const char, specdb_language_names_004d9e0c[db->language]));
            gt_strcat(path, s_idi_0049e1d0);
            t = GT_LOAD_P(GtSpecIdTable, db->id_tables[table]);
            gtid_load_buffer(t, path, GT_LOAD_P(const u8, t->buffer), t->size);
        }
    }

    gt_strcpy(path, db->path);
    gt_strcat(path, GT_LOAD_P(const char, specdb_language_names_004d9e0c[db->language]));
    gt_strcat(path, s_StrDB_sdb_0049e1d8);
    {
        GtSpecStrTable *t = GT_LOAD_P(GtSpecStrTable, db->strdb);
        gtst_v1_load_buffer(t, path, GT_LOAD_P(const u8, t->buffer), t->size);
    }
}
