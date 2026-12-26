/* GT PSP EBOOT 0x00132544 - Read a decoded GTDB row by key from a table slot. */
#include "specdb.h"

u32 specdb_read_row_by_key(GtSpecDb *db, u32 row_key, u32 table, void *out)
{
    /* signed: a part that is not fitted has code -1, and table -1 is the word before the array */
    GtSpecDataTable *t = GT_LOAD_P(GtSpecDataTable, db->data_tables[(s32) table]);
    if (t == NULL)
        return 0;
    return gtdb_read_row_by_key(t, row_key, out);
}
