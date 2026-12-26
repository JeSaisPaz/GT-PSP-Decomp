/* GT PSP EBOOT 0x00135f4c - Lock the row cache's lightweight mutex. */
#include "specdb.h"

void gtst_cache_lock(GtSpecCache *cache)
{
    gt_lwmutex_lock(cache->lock);
}
