/* GT PSP EBOOT 0x00093574 - CarDriverParameter::set_type */
#include "gtparams.h"

CarDriverParameterData *CarDriverParameter__set_type(CarDriverParameter *self, u32 value)
{
    CarDriverParameterData *data = GT_LOAD_P(CarDriverParameterData, self->data);

    data->type = car_parameter_bswap32(value);
    return data;
}
