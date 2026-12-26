/* GT PSP EBOOT 0x0013609c - Row cache destructor variant. */
#include "specdb.h"

u32 gtst_cache_dtor3(GtSpecCache *cache)
{
    GT_STORE_P(cache->vtbl , specdb_vtable_cache_004c2808);
    gtst_cache_dtor(cache);
    return gt_lwmutex_destroy(cache->lock);
}
