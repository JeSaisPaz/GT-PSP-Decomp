/* GT PSP EBOOT 0x00093048 - CarDriverParameter::active_steering */
#include "gtparams.h"

s32 CarDriverParameter__active_steering(const CarDriverParameter *self)
{
    return (s32)GT_LOAD_P(CarDriverParameterData, self->data)->state.active_steering;
}
