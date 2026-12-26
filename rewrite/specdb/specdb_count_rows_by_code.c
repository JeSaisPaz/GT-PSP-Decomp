/* GT PSP EBOOT 0x0013265c - Number of GTDB rows matching the row key of a code, -1 if no table. */
#include "specdb.h"

s32 specdb_count_rows_by_code(GtSpecDb *db, u64 code)
{
    u32 table = specdb_code_table(db, code);
    u32 row = specdb_code_row(db, code);
    GtSpecDataTable *t = GT_LOAD_P(GtSpecDataTable, db->data_tables[(s32) table]);
    if (t == NULL)
        return -1;
    return (s32)gtdb_count_key(t, row);
}
