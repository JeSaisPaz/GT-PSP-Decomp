/* GT PSP EBOOT 0x0013251c - Return the name string of a GTDB row key in a GTID index. */
#include "specdb.h"

const char *specdb_find_string_by_key(GtSpecDb *db, u32 row_key, u32 table)
{
    GtSpecIdTable *ids = GT_LOAD_P(GtSpecIdTable, db->id_tables[table]);
    if (ids == NULL)
        return NULL;
    return gtid_string_by_row_key(ids, row_key);
}
