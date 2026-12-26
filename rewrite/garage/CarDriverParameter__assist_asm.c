/* GT PSP EBOOT 0x00092ff8 - CarDriverParameter::assist_asm */
#include "gtparams.h"

u32 CarDriverParameter__assist_asm(const CarDriverParameter *self)
{
    return GT_LOAD_P(CarDriverParameterData, self->data)->state.assist_asm != 0;
}
