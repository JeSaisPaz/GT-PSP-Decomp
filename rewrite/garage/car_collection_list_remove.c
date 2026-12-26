/* GT PSP EBOOT 0x00016b64 - remove a car entry from a 100-entry list. */
#include "gtgarage.h"

u32 car_collection_list_remove(GtCarCollectionData *c, GtCarListEntry *list, u32 car_id,
                               u32 unused, u32 flag)
{
    s32 found;
    s32 index;
    s32 last;
    s32 j;
    u32 key;
    u32 tag;
    u32 entry_key;

    (void)c;
    (void)unused;
    key = car_id & 0xffffu;
    tag = flag & 0xffu;
    found = -1;
    index = 0;
    last = 100;
    for (;;) {
        entry_key = list[index].car_id;
        if (entry_key == key && ((u32)(u8)list[index].flag ^ tag) == 0)
            found = index;
        if (entry_key == 0) {
            last = index - 1;
            break;
        }
        index++;
        if (index == 100) {
            last = 99;
            break;
        }
    }
    if (found >= 0) {
        if (found < last) {
            for (j = found; j < last; ++j)
                list[j] = list[j + 1];
        }
        list[last].car_id = 0;
        list[last].flag = 0;
        return 1;
    }
    return 0;
}
