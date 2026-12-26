/* GT PSP EBOOT 0x000583A4 - race_operator_get_memory_assign_expand_memory. */
#include "race.h"

RaceOperatorMemoryAssign *race_operator_get_memory_assign_expand_memory(RaceOperatorHandle *h)
{
    return &GT_LOAD_P(RaceOperatorData, h->data)->memory_assign[1];
}
