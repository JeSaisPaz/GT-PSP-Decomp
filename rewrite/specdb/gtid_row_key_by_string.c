/* GT PSP EBOOT 0x00134188 - Binary search GTID names and return the associated GTDB row key. */
/* gt-byte-format: gtdb */
#include "specdb.h"

u32 gtid_row_key_by_string(GtSpecIdTable *table, const char *key)
{
    u32 key_len = gt_strlen(key);
    const u8 *buf = GT_LOAD_P(const u8, table->buffer);
    s32 count = (s32)spec_rd32(buf + 4);
    s32 low, high, mid, cmp;

    if (count <= 0)
        return 0xFFFFFFFFu;
    low = -1;
    high = count;
    for (;;) {
        mid = (low + high) >> 1;
        cmp = gtid_compare_key_at(table, key, (u32)mid, key_len);
        if (cmp == 0) {
            if (mid < 0 || mid >= count)
                return 0xFFFFFFFFu;
            return spec_rd32(buf + 0x14 + (u32)mid * 8);
        }
        if (cmp <= 0)
            high = mid;
        else
            low = mid;
        if (high == low + 1)
            break;
    }
    return 0xFFFFFFFFu;
}
