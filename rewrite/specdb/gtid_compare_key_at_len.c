/* GT PSP EBOOT 0x00134260 - Compare a query string with a GTID entry using its strlen. */
#include "specdb.h"

s32 gtid_compare_key_at_len(GtSpecIdTable *table, const char *key, u32 index)
{
    return gtid_compare_key_at(table, key, index, gt_strlen(key));
}
