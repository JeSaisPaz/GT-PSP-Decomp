/* GT PSP EBOOT 0x0005838C - race_operator_get_memory_assign_with_ghost. */
#include "race.h"

RaceOperatorMemoryAssign *race_operator_get_memory_assign_with_ghost(RaceOperatorHandle *h)
{
    return &GT_LOAD_P(RaceOperatorData, h->data)->memory_assign[4];
}
