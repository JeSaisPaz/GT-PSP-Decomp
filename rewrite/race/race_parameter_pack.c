/* GT PSP EBOOT 0x000D11BC - race_parameter_pack. */
#include "race.h"

u8 * race_parameter_pack(const RaceParameterHandle *h, u8 *out)
{
    const u8 *s = (const u8 *)GT_LOAD_P(RaceParameter, h->data);
    u32 size = race_parameter_pack_size();
    u32 i;
    if ((s32)(size - 0x116u) > 0)
        memset(out, 0, size);
    for (i = 0; i < 0x116u; i++)
        out[i] = s[i];
    return out + size;
}
