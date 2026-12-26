/* GT PSP EBOOT 0x00058368 - race_operator_set_expand_memory. */
#include "race.h"

void race_operator_set_expand_memory(RaceOperatorHandle *h, u32 value_word)
{
    u8 value = (u8) value_word;
    GT_LOAD_P(RaceOperatorData, h->data)->expand_memory = value;
}
