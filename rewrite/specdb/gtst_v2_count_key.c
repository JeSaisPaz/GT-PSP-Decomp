/* GT PSP EBOOT 0x00135a50 - Count GTST v2 entries with a key, or -1 when the key is absent. */
/* gt-byte-format: gtdb */
#include "specdb.h"

u32 gtst_v2_count_key(GtSpecTbiTable *table, u32 key)
{
    u32 first = gtst_v2_find_key_first(table, key);
    s32 count = -1;

    if (first != 0xFFFFFFFFu) {
        count = 1;
        for (;;) {
            u32 next_key = gtst_v2_entry_key(table, (s32)first + 1);
            if (key != next_key)
                break;
            if (spec_rd32(GT_LOAD_P(const u8, table->file) + 0x14) <= first)
                return (u32)count;
            count++;
            first++;
        }
    }
    return (u32)count;
}
