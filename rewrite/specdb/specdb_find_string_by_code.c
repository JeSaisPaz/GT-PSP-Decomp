/* GT PSP EBOOT 0x001325f8 - Return the GTID name string for a 64-bit code. */
#include "specdb.h"

const char *specdb_find_string_by_code(GtSpecDb *db, u64 code)
{
    u32 table = specdb_code_table(db, code);
    u32 row = specdb_code_row(db, code);
    return specdb_find_string_by_key(db, row, table);
}
