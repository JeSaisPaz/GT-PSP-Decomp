/* GT PSP EBOOT 0x00135920 - Binary search GTST v2 entry keys; returns entry index or -1. */
/* gt-byte-format: gtdb */
#include "specdb.h"

s32 gtst_v2_find_key_index(GtSpecTbiTable *table, u32 key)
{
    s32 count = (s32)spec_rd32(GT_LOAD_P(const u8, table->file) + 0x14);
    s32 candidate, mid, high, low;
    u32 probe_key;

    high = count;
    if (count > 0) {
        candidate = high - 1;
        low = -1;
        do {
            mid = candidate >> 1;
            probe_key = gtst_v2_entry_key(table, mid);
            if (probe_key == key)
                return mid;
            if (key <= probe_key) {
                high = mid;
                mid = low;
            }
            candidate = mid + high;
            low = mid;
        } while (mid + 1 < high);
    }
    return -1;
}
