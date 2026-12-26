/* GT PSP EBOOT 0x00093014 - CarDriverParameter::physics_pro */
#include "gtparams.h"

u32 CarDriverParameter__physics_pro(const CarDriverParameter *self)
{
    return GT_LOAD_P(CarDriverParameterData, self->data)->state.physics_pro != 0;
}
