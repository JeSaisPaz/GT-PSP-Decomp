/* GT PSP EBOOT 0x0013661c - Fetch cached row data by (key, entry index); returns 1 on hit. */
#include "specdb.h"

u32 gtst_cache_get_by_pair(GtSpecCache *cache, u32 key, u32 index, void *out)
{
    s32 slot;
    u32 found;

    gtst_cache_lock(cache);
    slot = gtst_cache_find_by_pair(cache, key, index);
    found = slot != -1;
    if (found) {
        gt_memcpy(out, gtst_cache_slot_data(cache, slot), cache->item_size);
        gtst_cache_touch(cache, slot);
    }
    gtst_cache_unlock(cache);
    return found;
}
