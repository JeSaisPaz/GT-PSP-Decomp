/* GT PSP EBOOT 0x00058380 - race_operator_get_memory_assign_standard. */
#include "race.h"

RaceOperatorMemoryAssign *race_operator_get_memory_assign_standard(RaceOperatorHandle *h)
{
    return &GT_LOAD_P(RaceOperatorData, h->data)->memory_assign[0];
}
