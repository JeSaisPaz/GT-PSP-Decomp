/* GT PSP EBOOT 0x00057F50 - race_operator_race_build_parameter. */
#include "race.h"

void *race_operator_race_build_parameter(RaceOperatorHandle *h)
{
    return GT_LOAD_P(void, GT_LOAD_P(RaceOperatorData, h->data)->race_build_parameter);
}
