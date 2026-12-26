/* GT PSP EBOOT 0x000D0DAC - race_parameter_set_with_ghost. */
#include "race.h"

void race_parameter_set_with_ghost(RaceParameterHandle *h, u32 value)
{
    GT_LOAD_P(RaceParameter, h->data)->with_ghost = (s8)(value & 0xFFu);
}
