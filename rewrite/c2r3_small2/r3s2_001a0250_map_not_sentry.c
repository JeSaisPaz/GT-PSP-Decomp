/* GT PSP EBOOT 0x001a0250 - whether the map lookup returned anything other than its sentry node. */
#include "c2r3_small2.h"

u32 r3s2_001a0250_map_not_sentry(R3SetOwner *owner, R3MapKeySlot *key)
{
    u8 *found = r3_small2_find_003f23a8(&owner->map_16c, key);
    return found != &owner->map_16c.sentry_04;
}
