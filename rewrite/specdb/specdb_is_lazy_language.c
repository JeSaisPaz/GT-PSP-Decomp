/* GT PSP EBOOT 0x00132498 - True when this table slot is the language-name table (39). */
#include "specdb.h"

u32 specdb_is_lazy_language(GtSpecDb *db, s32 table)
{
    (void)db;
    return specdb_lazy_table_004d9e34 == (u32)table;
}
