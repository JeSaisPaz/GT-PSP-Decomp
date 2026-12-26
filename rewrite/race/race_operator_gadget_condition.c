/* GT PSP EBOOT 0x00057EC8 - race_operator_gadget_condition. */
#include "race.h"

void *race_operator_gadget_condition(RaceOperatorHandle *h)
{
    return GT_LOAD_P(void, GT_LOAD_P(RaceOperatorData, h->data)->gadget_condition);
}
