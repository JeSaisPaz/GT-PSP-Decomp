/* GT PSP EBOOT 0x00134684 - Binary search the sorted GTDB row index; returns entry index or -1. */
/* gt-byte-format: gtdb */
#include "specdb.h"

s32 gtdb_find_key_index(GtSpecDataTable *table, u32 key)
{
    const u8 *buf = (const u8 *)GT_LOAD_P(u8, table->file);
    s32 count = (s32)spec_rd32(buf + 8);
    s32 candidate, mid, high, low;

    if (count <= 0)
        return -1;
    candidate = count - 1;
    low = -1;
    high = count;
    for (;;) {
        mid = candidate >> 1;
        {
            u32 probe_key = spec_rd32(buf + 0x10 + (s32) ((u32)mid * 8));
            if (probe_key == key)
                return mid;
            if (key <= probe_key) {
                high = mid;
                mid = low;
            }
        }
        if (high <= mid + 1)
            break;
        candidate = mid + high;
        low = mid;
    }
    return -1;
}
