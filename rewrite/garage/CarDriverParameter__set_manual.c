/* GT PSP EBOOT 0x00092fd0 - CarDriverParameter::set_manual */
#include "gtparams.h"

CarDriverParameterData *CarDriverParameter__set_manual(CarDriverParameter *self, u32 value_word)
{
    u8 value = (u8) value_word;
    CarDriverParameterData *data = GT_LOAD_P(CarDriverParameterData, self->data);

    data->state.manual = (s8)value;
    return data;
}
