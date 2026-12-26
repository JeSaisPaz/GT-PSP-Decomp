/* GT PSP EBOOT 0x00135fa4 - Row cache constructor: mount vtable, init lw mutex, empty slots. */
#include "specdb.h"

void gtst_cache_ctor(GtSpecCache *cache)
{
    GT_STORE_P(cache->vtbl , specdb_vtable_cache_004c2808);
    gt_lwmutex_init(cache->lock);
    cache->slot_stride = 0xFFFFFFFFu;
    GT_STORE_P(cache->storage , NULL);
    cache->item_size = 0xFFFFFFFFu;
    cache->slot_count = 0xFFFFFFFFu;
}
