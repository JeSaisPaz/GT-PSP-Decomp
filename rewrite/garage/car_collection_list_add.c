/* GT PSP EBOOT 0x00016a94 - insert/replace a car in a 100-entry list. */
#include "gtgarage.h"

u32 car_collection_list_add(GtCarCollectionData *c, GtCarListEntry *list, u32 car_id,
                            u32 unused, u32 flag)
{
    s32 found;
    s32 index;
    s32 last;
    s32 j;
    u32 key;
    u32 tag;
    u32 entry_key;
    u32 zero_key;

    (void)c;
    (void)unused;
    key = car_id & 0xffffu;
    tag = flag & 0xffu;
    found = -1;
    index = 0;
    zero_key = 0;
    for (;;) {
        entry_key = list[index].car_id;
        if (entry_key == key && ((u32)(u8)list[index].flag ^ tag) == 0)
            found = index;
        if (entry_key == 0) {
            zero_key = 1;
            break;
        }
        if (index == 99 && found < 0)
            found = 0;
        index++;
        if (index == 100)
            break;
    }
    if (zero_key && found < 0) {
        last = index;
    } else {
        last = zero_key ? index - 1 : 99;
        if (found >= 0 && found < last) {
            for (j = found; j < last; ++j)
                list[j] = list[j + 1];
        }
    }
    list[last].car_id = (u16)key;
    list[last].flag = (s8)tag;
    return 1;
}
