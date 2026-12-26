/* GT PSP EBOOT 0x000583B0 - race_operator_get_memory_assign_without_replay. */
#include "race.h"

RaceOperatorMemoryAssign *race_operator_get_memory_assign_without_replay(RaceOperatorHandle *h)
{
    return &GT_LOAD_P(RaceOperatorData, h->data)->memory_assign[2];
}
