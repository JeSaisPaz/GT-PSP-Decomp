/* GT PSP EBOOT 0x000D0810 - race_parameter_hash_online. */
#include "race.h"

u64 race_parameter_hash_online(const RaceParameterHandle *h)
{
    return race_hash64((const u8 *)GT_LOAD_P(RaceParameter, h->data), 0x60u);
}
