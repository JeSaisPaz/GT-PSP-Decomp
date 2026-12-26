/* GT PSP EBOOT 0x001328dc - True when a GTDB table contains the row of a 64-bit code. */
#include "specdb.h"

u32 specdb_row_exists_by_code(GtSpecDb *db, u64 code)
{
    u32 table = specdb_code_table(db, code);
    u32 row = specdb_code_row(db, code);
    return specdb_row_exists(db, row, table);
}
