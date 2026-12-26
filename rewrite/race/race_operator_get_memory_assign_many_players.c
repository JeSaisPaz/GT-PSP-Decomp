/* GT PSP EBOOT 0x00058398 - race_operator_get_memory_assign_many_players. */
#include "race.h"

RaceOperatorMemoryAssign *race_operator_get_memory_assign_many_players(RaceOperatorHandle *h)
{
    return &GT_LOAD_P(RaceOperatorData, h->data)->memory_assign[5];
}
