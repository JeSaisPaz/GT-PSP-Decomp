/* GT PSP EBOOT 0x00057E70 - race_operator_set_race_parameter. */
#include "race.h"

void race_operator_set_race_parameter(RaceOperatorHandle *h, RaceParameterHandle *source)
{
    if (source == 0)
        return;
    race_parameter_deep_copy(GT_LOAD_P(RaceParameterHandle, GT_LOAD_P(RaceOperatorData, h->data)->race_parameter), source);
}
