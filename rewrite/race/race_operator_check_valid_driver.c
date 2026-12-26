/* GT PSP EBOOT 0x000581FC - race_operator_check_valid_driver. */
#include "race.h"

u32 race_operator_check_valid_driver(RaceOperatorHandle *h, s32 slot, s32 driver)
{
    return (u8) (GT_LOAD_P(RaceOperatorSlot, GT_LOAD_P(RaceOperatorData, h->data)->slots)[slot].driver_valid[driver]);
}
