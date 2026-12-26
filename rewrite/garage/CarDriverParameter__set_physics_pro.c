/* GT PSP EBOOT 0x00093024 - CarDriverParameter::set_physics_pro */
#include "gtparams.h"

CarDriverParameterData *CarDriverParameter__set_physics_pro(CarDriverParameter *self, u32 value_word)
{
    u8 value = (u8) value_word;
    CarDriverParameterData *data = GT_LOAD_P(CarDriverParameterData, self->data);

    data->state.physics_pro = (s8)value;
    return data;
}
