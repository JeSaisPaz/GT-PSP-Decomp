/* GT PSP EBOOT 0x0005835C - race_operator_is_theater. */
#include "race.h"

u32 race_operator_is_theater(RaceOperatorHandle *h)
{
    return (u8) (GT_LOAD_P(RaceOperatorData, h->data)->theater);
}
