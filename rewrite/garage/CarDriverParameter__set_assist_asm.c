/* GT PSP EBOOT 0x00093008 - CarDriverParameter::set_assist_asm */
#include "gtparams.h"

CarDriverParameterData *CarDriverParameter__set_assist_asm(CarDriverParameter *self, u32 value_word)
{
    u8 value = (u8) value_word;
    CarDriverParameterData *data = GT_LOAD_P(CarDriverParameterData, self->data);

    data->state.assist_asm = (s8)value;
    return data;
}
