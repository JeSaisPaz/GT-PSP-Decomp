/* GT PSP EBOOT 0x00057E8C - race_operator_race_parameter. */
#include "race.h"

RaceParameterHandle *race_operator_race_parameter(RaceOperatorHandle *h)
{
    return GT_LOAD_P(RaceParameterHandle, GT_LOAD_P(RaceOperatorData, h->data)->race_parameter);
}
