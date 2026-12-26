/* GT PSP EBOOT 0x001362ac - Mark every cache slot free (age -1) under the lock. */
/* gt-byte-format: gtdb */
#include "specdb.h"

u32 gtst_cache_clear(GtSpecCache *cache)
{
    s32 i;

    gtst_cache_lock(cache);
    if (cache->slot_count > 0 && (s32)cache->slot_count > 0) {
        for (i = 0; i < (s32)cache->slot_count; i++) {
            u8 *agep = gtst_cache_slot_age(cache, i);
            spec_wr32(agep, 0xFFFFFFFFu);
        }
    }
    return gtst_cache_unlock(cache);
}
