/* GT PSP EBOOT 0x0013602c - Row cache deleting destructor. */
#include "specdb.h"

void gtst_cache_delete(GtSpecCache *cache)
{
    GT_STORE_P(cache->vtbl , specdb_vtable_cache_004c2808);
    gtst_cache_dtor(cache);
    gt_lwmutex_destroy(cache->lock);
    spec_operator_delete(cache);
}
