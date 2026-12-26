/* GT PSP EBOOT 0x00093470 - copy driver data and profile between handles */
#include "gtparams.h"

CarDriverParameterHandle *car_driver_parameter_handle_copy(CarDriverParameterHandle *dst,
                                                           CarDriverParameterHandle *src)
{
    *GT_LOAD_P(CarDriverParameterData, dst->data) = *GT_LOAD_P(CarDriverParameterData, src->data);
    (void)FUN_00092e38(&dst->profile, &src->profile);
    return dst;
}
