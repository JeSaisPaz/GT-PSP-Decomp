/* GT PSP EBOOT 0x001326ec - GTID index object for a table slot. */
#include "specdb.h"

GtSpecIdTable *specdb_id_table(GtSpecDb *db, u32 table)
{
    return GT_LOAD_P(GtSpecIdTable, db->id_tables[table]);
}
