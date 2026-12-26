/* GT PSP EBOOT 0x0005955c - RaceOperatorSlot account fixed car parameter */
#include "r1b_leaves.h"

CarParameterHandle *race_operator_slot_account_fixed_car_parameter(RaceOperatorSlot *self)
{
    return self->active ? &self->car_parameter : 0;
}
