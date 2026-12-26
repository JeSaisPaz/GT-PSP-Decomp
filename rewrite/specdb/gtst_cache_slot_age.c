/* GT PSP EBOOT 0x00136104 - Byte pointer to slot age field, or NULL for out-of-range slot. */
#include "specdb.h"

u8 *gtst_cache_slot_age(GtSpecCache *cache, s32 slot)
{
    if (slot < 0 || ((s32) ((u32)slot)) >= ((s32) (cache->slot_count)))
        return NULL;
    return GT_LOAD_P(u8, cache->storage) + (u32)slot * cache->slot_stride + 4;
}
