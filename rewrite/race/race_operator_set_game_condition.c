/* GT PSP EBOOT 0x00057E98 - race_operator_set_game_condition. */
#include "race.h"

void race_operator_set_game_condition(RaceOperatorHandle *h, void *source)
{
    organizer_set_game_condition_object_00090098(GT_LOAD_P(void, GT_LOAD_P(RaceOperatorData, h->data)->game_condition), source);
}
