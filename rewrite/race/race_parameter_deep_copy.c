/* GT PSP EBOOT 0x000D0824 - race_parameter_deep_copy. */
#include "race.h"

void race_parameter_deep_copy(RaceParameterHandle *dst, const RaceParameterHandle *src)
{
    u8 *d = (u8 *)GT_LOAD_P(RaceParameter, dst->data);
    const u8 *s = (const u8 *)GT_LOAD_P(RaceParameter, src->data);
    u32 i;
    for (i = 0; i < 0x116u; i++)
        d[i] = s[i];
}
