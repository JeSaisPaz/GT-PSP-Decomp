/* GT PSP EBOOT 0x00134770 - Count GTDB entries with a key, or -1 when the key is absent. */
/* gt-byte-format: gtdb */
#include "specdb.h"

u32 gtdb_count_key(GtSpecDataTable *table, u32 key)
{
    const u8 *buf = (const u8 *)GT_LOAD_P(u8, table->file);
    u32 count = spec_rd32(buf + 8);
    u32 first = gtdb_find_key_first(table, key);
    u32 matches;
    u32 cur;

    if (first == 0xFFFFFFFFu)
        return 0xFFFFFFFFu;
    matches = 1;
    cur = first;
    for (;;) {
        u32 next = cur + 1;
        u32 next_key;
        if (((s32) next) >= ((s32) count))
            next_key = 0xFFFFFFFFu;
        else
            next_key = spec_rd32(buf + 0x10 + next * 8);
        if (next_key != key || ((s32) cur) >= ((s32) count))
            break;
        matches++;
        cur = next;
    }
    return matches;
}
