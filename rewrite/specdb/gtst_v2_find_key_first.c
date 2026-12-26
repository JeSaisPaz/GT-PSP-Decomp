/* GT PSP EBOOT 0x001359b8 - Find the first GTST v2 entry with a key (walk back over duplicates). */
#include "specdb.h"

u32 gtst_v2_find_key_first(GtSpecTbiTable *table, u32 key)
{
    s32 index = gtst_v2_find_key_index(table, key);
    s32 first = -1;
    s32 steps;

    if (index != -1) {
        first = index;
        steps = 0;
        for (;;) {
            u32 prev_key = gtst_v2_entry_key(table, first - 1);
            steps++;
            if (prev_key != key)
                break;
            if (index + 1 == steps)
                return (u32)first;
            first--;
        }
    }
    return (u32)first;
}
