/* GT PSP EBOOT 0x000EB828 - reset the embedded penalty block to its defaults. */
#include "race.h"

extern const u8 race_penalty_defaults_004d9650[];

void race_parameter_penalty_defaults(u8 *block)
{
    u32 i;
    for (i = 0; i < 0x92u; i++)
        block[i] = race_penalty_defaults_004d9650[i];
}
