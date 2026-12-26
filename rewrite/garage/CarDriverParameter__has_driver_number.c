/* GT PSP EBOOT 0x0009317c - CarDriverParameter::has_driver_number */
#include "gtparams.h"

u32 CarDriverParameter__has_driver_number(const CarDriverParameter *self)
{
    return car_parameter_bswap32(GT_LOAD_P(CarDriverParameterData, self->data)->driver_number) != 0;
}
