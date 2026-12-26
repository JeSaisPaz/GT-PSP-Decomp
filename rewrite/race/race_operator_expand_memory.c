/* GT PSP EBOOT 0x00058374 - race_operator_expand_memory. */
#include "race.h"

u32 race_operator_expand_memory(RaceOperatorHandle *h)
{
    return (u8) (GT_LOAD_P(RaceOperatorData, h->data)->expand_memory);
}
