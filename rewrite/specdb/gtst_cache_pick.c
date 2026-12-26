/* GT PSP EBOOT 0x00136210 - Pick the least-used cache slot (a free slot, age -1, first). */
/* gt-byte-format: gtdb */
#include "specdb.h"

s32 gtst_cache_pick(GtSpecCache *cache)
{
    s32 picked = -1;
    s32 count = (s32)cache->slot_count;
    if (count > 0) {
        s32 best = 0x7FFFFFFF;
        s32 i = 0;
        do {
            const u8 *agep = gtst_cache_slot_age(cache, i);
            u32 age = spec_rd32(agep);
            if ((s32)age < best) {
                best = (s32)age;
                picked = i;
            }
            i++;
        } while (best != -1 && i != count);
    }
    return picked;
}
