/* GT PSP EBOOT 0x0009303c - CarDriverParameter::set_steering_assist_type */
#include "r1b_leaves.h"

CarDriverParameterData *CarDriverParameter__set_steering_assist_type(CarDriverParameter *self, u32 value_word)
{
    u8 value = (u8) value_word;
    GT_LOAD_P(CarDriverParameterData, self->data)->state.steering_assist_type = (s8)value;
    return GT_LOAD_P(CarDriverParameterData, self->data);
}
