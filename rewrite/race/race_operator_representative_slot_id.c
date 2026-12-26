/* GT PSP EBOOT 0x000580DC - race_operator_representative_slot_id. */
#include "race.h"

u32 race_operator_representative_slot_id(RaceOperatorHandle *h)
{
    return (u32)GT_LOAD_P(RaceOperatorData, h->data)->representative_slot_id;
}
