/* GT PSP EBOOT 0x00132894 - True when a GTDB table slot contains the row key. */
#include "specdb.h"

u32 specdb_row_exists(GtSpecDb *db, u32 row_key, u32 table)
{
    GtSpecDataTable *t;
    if (table >= GT_SPECDB_TABLES)
        return 0;
    t = GT_LOAD_P(GtSpecDataTable, db->data_tables[(s32) table]);
    if (t == NULL)
        return 0;
    return gtdb_find_key_index(t, row_key) != -1;
}
