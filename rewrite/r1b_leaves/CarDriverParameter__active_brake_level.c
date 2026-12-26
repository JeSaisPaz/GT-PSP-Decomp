/* GT PSP EBOOT 0x0009307c - CarDriverParameter::active_brake_level */
#include "r1b_leaves.h"

s32 CarDriverParameter__active_brake_level(CarDriverParameter *self)
{
    return GT_LOAD_P(CarDriverParameterData, self->data)->state.active_brake_level;
}
