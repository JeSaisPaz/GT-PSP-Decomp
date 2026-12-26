/* GT PSP EBOOT 0x000D07F4 - race_parameter_hash. */
#include "race.h"

u64 race_parameter_hash(const RaceParameterHandle *h)
{
    return race_hash64((const u8 *)GT_LOAD_P(RaceParameter, h->data), 0x118u);
}
