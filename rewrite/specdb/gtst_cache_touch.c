/* GT PSP EBOOT 0x0013613c - Increment a cache slot's use counter unless saturated. */
/* gt-byte-format: gtdb */
#include "specdb.h"

void gtst_cache_touch(GtSpecCache *cache, s32 slot)
{
    u8 *age = gtst_cache_slot_age(cache, slot);
    u32 value = spec_rd32(age);
    if (value != 0x7FFFFFFFu)
        spec_wr32(age, value + 1);
}
