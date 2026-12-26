/* GT PSP EBOOT 0x00057C90 - race_operator_set_with_ghost. */
#include "race.h"

void race_operator_set_with_ghost(RaceOperatorHandle *h, u32 value_word)
{
    u8 value = (u8) value_word;
    GT_LOAD_P(RaceOperatorData, h->data)->with_ghost = value;
}
