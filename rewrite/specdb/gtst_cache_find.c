/* GT PSP EBOOT 0x00136174 - Find the cache slot holding a key (used slots only), or -1. */
/* gt-byte-format: gtdb */
#include "specdb.h"

s32 gtst_cache_find(GtSpecCache *cache, u32 key)
{
    s32 count = (s32)cache->slot_count;
    if (count > 0) {
        s32 i;
        for (i = 0; i < count; i++) {
            const u8 *age = gtst_cache_slot_age(cache, i);
            if (spec_rd32(age) != 0xFFFFFFFFu) {
                const u8 *kp = gtst_cache_slot_key(cache, i);
                if (spec_rd32(kp) == key)
                    return i;
            }
        }
    }
    return -1;
}
