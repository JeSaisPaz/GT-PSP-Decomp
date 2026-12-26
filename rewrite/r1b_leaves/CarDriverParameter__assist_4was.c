/* GT PSP EBOOT 0x00093060 - CarDriverParameter::assist_4was */
#include "r1b_leaves.h"

u32 CarDriverParameter__assist_4was(CarDriverParameter *self)
{
    return GT_LOAD_P(CarDriverParameterData, self->data)->state.assist_4was != 0;
}
