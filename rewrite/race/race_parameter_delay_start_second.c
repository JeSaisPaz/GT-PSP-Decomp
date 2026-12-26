/* GT PSP EBOOT 0x000D0D14 - race_parameter_delay_start_second. */
#include "race.h"

s32 race_parameter_delay_start_second(const RaceParameterHandle *h, u32 index)
{
    return (s32)GT_LOAD_P(RaceParameter, h->data)->delay_start_second[index];
}
