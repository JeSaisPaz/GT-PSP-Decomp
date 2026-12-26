/* GT PSP EBOOT 0x00092fc0 - CarDriverParameter::manual */
#include "gtparams.h"

u32 CarDriverParameter__manual(const CarDriverParameter *self)
{
    return GT_LOAD_P(CarDriverParameterData, self->data)->state.manual != 0;
}
