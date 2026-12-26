/* GT PSP EBOOT 0x000D0D24 - race_parameter_clear_delay_start_second. */
#include "race.h"

void race_parameter_clear_delay_start_second(RaceParameterHandle *h)
{
    u32 i;
    for (i = 0; i < 4; i++)
        GT_LOAD_P(RaceParameter, h->data)->delay_start_second[i] = 0;
}
