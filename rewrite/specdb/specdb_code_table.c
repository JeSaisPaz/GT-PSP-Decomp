/* GT PSP EBOOT 0x0013256c - High 32 bits (table index) of a 64-bit SpecDB code. */
#include "specdb.h"

u32 specdb_code_table(GtSpecDb *db, u64 code)
{
    (void)db;
    return specdb_code_split_hi((u32)code, (u32)(code >> 32));
}
