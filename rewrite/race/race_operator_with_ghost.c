/* GT PSP EBOOT 0x00057C9C - race_operator_with_ghost. */
#include "race.h"

u32 race_operator_with_ghost(RaceOperatorHandle *h)
{
    return (u8) (GT_LOAD_P(RaceOperatorData, h->data)->with_ghost);
}
