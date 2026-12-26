/* GT PSP EBOOT 0x000D0D04 - race_parameter_set_delay_start_second. */
#include "race.h"

void race_parameter_set_delay_start_second(RaceParameterHandle *h, u32 index, u32 value)
{
    GT_LOAD_P(RaceParameter, h->data)->delay_start_second[index] = (s8)(value & 0xFFu);
}
