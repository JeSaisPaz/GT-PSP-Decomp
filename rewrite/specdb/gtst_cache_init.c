/* GT PSP EBOOT 0x0013631c - Size the row cache (slot stride align8(item)+0x18) and clear slots. */
#include "specdb.h"

u32 gtst_cache_init(GtSpecCache *cache, u32 item_size, s32 slot_count)
{
    u32 stride = (item_size - item_size % 8u) + 0x18u;

    gtst_cache_lock(cache);
    if (GT_LOAD_P(u8, cache->storage) == NULL) {
        cache->slot_stride = stride;
        GT_STORE_P(cache->storage , gt_alloc4(stride * (u32)slot_count));
        cache->item_size = item_size;
        cache->slot_count = (u32)slot_count;
    }
    gtst_cache_unlock(cache);
    return gtst_cache_clear(cache);
}
