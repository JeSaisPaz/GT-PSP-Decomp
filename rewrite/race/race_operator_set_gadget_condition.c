/* GT PSP EBOOT 0x00057EBC - race_operator_set_gadget_condition. */
#include "race.h"

void race_operator_set_gadget_condition(RaceOperatorHandle *h, void *source)
{
    organizer_set_gadget_condition_object_0008fc40(GT_LOAD_P(void, GT_LOAD_P(RaceOperatorData, h->data)->gadget_condition), source);
}
