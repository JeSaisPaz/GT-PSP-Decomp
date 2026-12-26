/* GT PSP EBOOT 0x00134ef0 - Pointer to a GTST v2 mode 2 entry (16-byte stride). */
#include "specdb.h"

const u8 *gtst_v2_entry_ptr(GtSpecTbiTable *table, u32 index)
{
    return GT_LOAD_P(const u8, table->entries) + index * 0x10;
}
