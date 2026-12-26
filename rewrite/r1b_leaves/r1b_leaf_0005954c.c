/* GT PSP EBOOT 0x0005954c - RaceOperatorSlot account car parameter */
#include "r1b_leaves.h"

CarParameterHandle *race_operator_slot_account_car_parameter(RaceOperatorSlot *self)
{
    return self->active ? &self->saved_car_parameter : 0;
}
