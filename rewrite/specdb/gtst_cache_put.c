/* GT PSP EBOOT 0x001364ac - Store a row in the least-used cache slot under the lock. */
/* gt-byte-format: gtdb */
#include "specdb.h"

u32 gtst_cache_put(GtSpecCache *cache, u32 key, u32 index, const void *data)
{
    s32 slot;

    gtst_cache_lock(cache);
    slot = gtst_cache_pick(cache);
    {
        u8 *kp = gtst_cache_slot_key(cache, slot);
        spec_wr32(kp, key);
    }
    {
        u8 *ip = gtst_cache_slot_index(cache, slot);
        spec_wr32(ip, index);
    }
    {
        u8 *agep = gtst_cache_slot_age(cache, slot);
        spec_wr32(agep, 1);
    }
    gt_memcpy(gtst_cache_slot_data(cache, slot), data, cache->item_size);
    return gtst_cache_unlock(cache);
}
