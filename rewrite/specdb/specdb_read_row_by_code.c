/* GT PSP EBOOT 0x00132584 - Read a decoded GTDB row identified by a 64-bit code. */
#include "specdb.h"

u32 specdb_read_row_by_code(GtSpecDb *db, u64 code, void *out)
{
    u32 table = specdb_code_table(db, code);
    u32 row = specdb_code_row(db, code);
    return specdb_read_row_by_key(db, row, table, out);
}
