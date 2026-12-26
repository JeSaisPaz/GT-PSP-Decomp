/* GT PSP EBOOT 0x0009379c - CarDriverParameter::get_controller_port */
#include "gtparams.h"

s32 CarDriverParameter__get_controller_port(const CarDriverParameter *self)
{
    const CarDriverParameterData *data = GT_LOAD_P(CarDriverParameterData, self->data);

    if (car_parameter_bswap32(data->type) != 0)
        return -1;
    return (s32)car_parameter_bswap32(data->player_number);
}
