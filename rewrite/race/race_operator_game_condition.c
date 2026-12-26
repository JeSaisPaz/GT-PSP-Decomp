/* GT PSP EBOOT 0x00057EA4 - race_operator_game_condition. */
#include "race.h"

void *race_operator_game_condition(RaceOperatorHandle *h)
{
    return GT_LOAD_P(void, GT_LOAD_P(RaceOperatorData, h->data)->game_condition);
}
