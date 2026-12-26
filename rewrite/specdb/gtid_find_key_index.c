/* GT PSP EBOOT 0x001340d8 - Binary search GTID names for an exact string; returns index or -1. */
/* gt-byte-format: gtdb */
#include "specdb.h"

s32 gtid_find_key_index(GtSpecIdTable *table, const char *key)
{
    u32 key_len = gt_strlen(key);
    s32 count = (s32)spec_rd32(GT_LOAD_P(const u8, table->buffer) + 4);
    s32 low, high, mid, cmp;

    if (count <= 0)
        return -1;
    low = -1;
    high = count;
    for (;;) {
        mid = (low + high) >> 1;
        cmp = gtid_compare_key_at(table, key, (u32)mid, key_len);
        if (cmp == 0)
            return mid;
        if (cmp <= 0)
            high = mid;
        else
            low = mid;
        if (high == low + 1)
            break;
    }
    return -1;
}
