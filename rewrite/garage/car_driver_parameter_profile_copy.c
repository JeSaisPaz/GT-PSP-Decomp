/* GT PSP EBOOT 0x00092e38 - copy a CarDriverParameter profile record */
#include "gtparams.h"

CarDriverParameterProfile *car_driver_parameter_profile_copy(
    CarDriverParameterProfile *dst, const CarDriverParameterProfile *src)
{
    u32 i;

    dst->f_00 = src->f_00;
    dst->f_04 = src->f_04;
    for (i = 0; i < 0x18u; ++i)
        dst->text_08[i] = src->text_08[i];
    dst->tail = src->tail;
    return dst;
}
