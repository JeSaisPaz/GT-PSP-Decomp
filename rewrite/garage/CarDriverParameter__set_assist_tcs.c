/* GT PSP EBOOT 0x00092fec - CarDriverParameter::set_assist_tcs */
#include "gtparams.h"

CarDriverParameterData *CarDriverParameter__set_assist_tcs(CarDriverParameter *self, u32 value_word)
{
    u8 value = (u8) value_word;
    CarDriverParameterData *data = GT_LOAD_P(CarDriverParameterData, self->data);

    data->state.assist_tcs = (s8)value;
    return data;
}
