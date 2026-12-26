/* GT PSP EBOOT 0x00136068 - Row cache destructor (delete lw mutex, keep object). */
#include "specdb.h"

u32 gtst_cache_dtor2(GtSpecCache *cache)
{
    GT_STORE_P(cache->vtbl , specdb_vtable_cache_004c2808);
    gtst_cache_dtor(cache);
    return gt_lwmutex_destroy(cache->lock);
}
