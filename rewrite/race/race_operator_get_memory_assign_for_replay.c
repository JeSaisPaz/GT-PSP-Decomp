/* GT PSP EBOOT 0x000583BC - race_operator_get_memory_assign_for_replay. */
#include "race.h"

RaceOperatorMemoryAssign *race_operator_get_memory_assign_for_replay(RaceOperatorHandle *h)
{
    return &GT_LOAD_P(RaceOperatorData, h->data)->memory_assign[3];
}
