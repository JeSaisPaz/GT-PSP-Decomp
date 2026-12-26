/* GT PSP EBOOT 0x001346dc - Find the first GTDB entry with a key (walk back over duplicates). */
/* gt-byte-format: gtdb */
#include "specdb.h"

u32 gtdb_find_key_first(GtSpecDataTable *table, u32 key)
{
    const u8 *buf = (const u8 *)GT_LOAD_P(u8, table->file);
    u32 count = spec_rd32(buf + 8);
    s32 index = gtdb_find_key_index(table, key);
    s32 first;
    s32 steps;

    if (index == -1)
        return 0xFFFFFFFFu;
    first = index;
    steps = 0;
    for (;;) {
        s32 prev = first - 1;
        u32 prev_key;
        if (prev < 0 || ((s32) ((u32)prev)) >= ((s32) count))
            prev_key = 0xFFFFFFFFu;
        else
            prev_key = spec_rd32(buf + 0x10 + (s32) ((u32)prev * 8));
        steps++;
        if (prev_key != key || index + 1 == steps)
            break;
        first = prev;
    }
    return (u32)first;
}
