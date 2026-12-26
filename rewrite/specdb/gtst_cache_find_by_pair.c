/* GT PSP EBOOT 0x0013655c - Find a used cache slot matching both key and entry index. */
/* gt-byte-format: gtdb */
#include "specdb.h"

s32 gtst_cache_find_by_pair(GtSpecCache *cache, u32 key, u32 index)
{
    s32 count = (s32)cache->slot_count;
    if (count > 0) {
        s32 i;
        for (i = 0; i < count; i++) {
            const u8 *age = gtst_cache_slot_age(cache, i);
            if (spec_rd32(age) != 0xFFFFFFFFu) {
                const u8 *kp = gtst_cache_slot_key(cache, i);
                if (spec_rd32(kp) == key) {
                    const u8 *ip = gtst_cache_slot_index(cache, i);
                    if (spec_rd32(ip) == index)
                        return i;
                }
            }
        }
    }
    return -1;
}
