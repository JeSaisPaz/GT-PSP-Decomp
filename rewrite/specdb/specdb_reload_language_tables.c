/* GT PSP EBOOT 0x001337c4 - Append a version directory to the SpecDB path and reload all
 * tables, language-specific GTID slices, string tables and both GTST v2 index files. */
#include "specdb.h"

void specdb_reload_language_tables(GtSpecDb *db, const char *dir)
{
    s32 i;

    if (dir == NULL)
        dir = s_GT_PSP_JP2817_0049e1a8;
    gt_strcat(db->path, dir);
    gt_strcat(db->path, s_slash_0049e21c);
    db->total_size = 0;
    for (i = 0; i < GT_SPECDB_TABLES; i++)
        db->total_size += specdb_load_gtdb_table(db, (u32)i);
    for (i = 0; specdb_id_tables_004d9ef0[i] != 0x2c; i++)
        db->total_size += specdb_load_id_table(db, specdb_id_tables_004d9ef0[i]);
    db->total_size += specdb_load_strdb_table(db);
    db->total_size += specdb_load_parts_info_index(db);
    db->total_size += specdb_load_race_info_index(db);
}
