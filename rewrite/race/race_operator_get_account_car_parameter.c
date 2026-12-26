/* GT PSP EBOOT 0x00058188 - race_operator_get_account_car_parameter. */
#include "race.h"

CarParameterHandle *race_operator_get_account_car_parameter(RaceOperatorHandle *h, s32 slot)
{
    return race_operator_slot_account_car_parameter_0005954c(&GT_LOAD_P(RaceOperatorSlot, GT_LOAD_P(RaceOperatorData, h->data)->slots)[slot]);
}
