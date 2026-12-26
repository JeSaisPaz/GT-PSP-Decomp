/* GT PSP EBOOT 0x00135f10 - Read a GTST v2 record by key. */
#include "specdb.h"

u32 gtst_v2_read_row_by_key(GtSpecTbiTable *table, u32 key, void *out)
{
    s32 index = gtst_v2_find_key_index(table, key);
    return gtst_v2_read_row(table, (u32)index, out);
}
