/* GT PSP EBOOT 0x001324ac - Resolve a string key in a GTID index to a 64-bit code
 * (low 32 bits = row key, high 32 bits = table index), or all-ones on failure. */
#include "specdb.h"

u64 specdb_code_from_key(GtSpecDb *db, const char *key, u32 table)
{
    GtSpecIdTable *ids = GT_LOAD_P(GtSpecIdTable, db->id_tables[table]);
    u32 row_key;

    if (ids == NULL)
        return 0xFFFFFFFFFFFFFFFFull;
    row_key = gtid_row_key_by_string(ids, key);
    if (row_key == 0xFFFFFFFFu)
        return 0xFFFFFFFFFFFFFFFFull;
    return ((u64)table << 32) | row_key;
}
