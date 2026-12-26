/* GT PSP EBOOT 0x00093554 - CarDriverParameter::set_player */
#include "gtparams.h"

CarDriverParameterData *CarDriverParameter__set_player(CarDriverParameter *self, u32 value)
{
    CarDriverParameterData *data = GT_LOAD_P(CarDriverParameterData, self->data);

    data->type = car_parameter_bswap32(0u);
    data->player_number = car_parameter_bswap32(value);
    return data;
}
