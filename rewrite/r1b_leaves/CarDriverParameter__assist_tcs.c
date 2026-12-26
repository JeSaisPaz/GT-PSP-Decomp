/* GT PSP EBOOT 0x00092fdc - CarDriverParameter::assist_tcs */
#include "r1b_leaves.h"

u32 CarDriverParameter__assist_tcs(CarDriverParameter *self)
{
    return GT_LOAD_P(CarDriverParameterData, self->data)->state.assist_tcs != 0;
}
