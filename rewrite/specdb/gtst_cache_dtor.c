/* GT PSP EBOOT 0x00135fec - Row cache destructor body: free slot storage under the lock. */
#include "specdb.h"

void gtst_cache_dtor(GtSpecCache *cache)
{
    gtst_cache_lock(cache);
    if (GT_LOAD_P(u8, cache->storage) != NULL) {
        gt_free(GT_LOAD_P(u8, cache->storage));
        GT_STORE_P(cache->storage , NULL);
    }
    gtst_cache_unlock(cache);
}
