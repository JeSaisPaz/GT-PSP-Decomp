/* GT PSP EBOOT 0x00132578 - Low 32 bits (row key) of a 64-bit SpecDB code. */
#include "specdb.h"

u32 specdb_code_row(GtSpecDb *db, u64 code)
{
    (void)db;
    return specdb_code_split_lo((u32)code, (u32)(code >> 32));
}
