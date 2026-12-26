/* GT PSP EBOOT 0x00093788 - CarDriverParameter::is_human */
#include "gtparams.h"

u32 CarDriverParameter__is_human(const CarDriverParameter *self)
{
    return car_parameter_bswap32(GT_LOAD_P(CarDriverParameterData, self->data)->type) == 0 ? 1u : 0u;
}
