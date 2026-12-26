/* GT PSP EBOOT 0x00093054 - CarDriverParameter::set_active_steering */
#include "gtparams.h"

CarDriverParameterData *CarDriverParameter__set_active_steering(CarDriverParameter *self, u32 value_word)
{
    u8 value = (u8) value_word;
    CarDriverParameterData *data = GT_LOAD_P(CarDriverParameterData, self->data);

    data->state.active_steering = (s8)value;
    return data;
}
