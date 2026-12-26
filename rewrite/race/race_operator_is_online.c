/* GT PSP EBOOT 0x00057E14 - race_operator_is_online. */
#include "race.h"

u32 race_operator_is_online(RaceOperatorHandle *h)
{
    return (u8) (race_parameter_is_online_000d0c9c(GT_LOAD_P(RaceParameterHandle, GT_LOAD_P(RaceOperatorData, h->data)->race_parameter)));
}
