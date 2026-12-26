/* GT PSP EBOOT 0x001363dc - Pointer to slot data area, or NULL for out-of-range slot. */
#include "specdb.h"

u8 *gtst_cache_slot_data(GtSpecCache *cache, s32 slot)
{
    if (slot < 0 || slot >= (s32)cache->slot_count)
        return NULL;
    return GT_LOAD_P(u8, cache->storage) + (u32)slot * cache->slot_stride + 0x10;
}
