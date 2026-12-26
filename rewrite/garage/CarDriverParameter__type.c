/* GT PSP EBOOT 0x000937d4 - CarDriverParameter::type */
#include "gtparams.h"

u32 CarDriverParameter__type(const CarDriverParameter *self)
{
    return car_parameter_bswap32(GT_LOAD_P(CarDriverParameterData, self->data)->type);
}
