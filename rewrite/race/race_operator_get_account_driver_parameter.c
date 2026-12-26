/* GT PSP EBOOT 0x00058228 - race_operator_get_account_driver_parameter. */
#include "race.h"

CarDriverParameterHandle *race_operator_get_account_driver_parameter(RaceOperatorHandle *h, s32 slot,
                                                                    s32 driver)
{
    return race_operator_slot_account_driver_parameter_0005956c(&GT_LOAD_P(RaceOperatorSlot, GT_LOAD_P(RaceOperatorData, h->data)->slots)[slot], driver);
}
