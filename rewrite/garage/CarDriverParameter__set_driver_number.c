/* GT PSP EBOOT 0x000935b4 - CarDriverParameter::set_driver_number byte */
#include "gtparams.h"

CarDriverParameterData *CarDriverParameter__set_driver_number(CarDriverParameter *self, u32 value)
{
    CarDriverParameterData *data = GT_LOAD_P(CarDriverParameterData, self->data);

    data->driver_number = car_parameter_bswap32(value & 0xFFu);
    return data;
}
