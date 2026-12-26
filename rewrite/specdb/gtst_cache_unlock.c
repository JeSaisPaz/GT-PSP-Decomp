/* GT PSP EBOOT 0x00135f54 - Unlock the row cache's lightweight mutex. */
#include "specdb.h"

u32 gtst_cache_unlock(GtSpecCache *cache)
{
    return gt_lwmutex_unlock(cache->lock);
}
