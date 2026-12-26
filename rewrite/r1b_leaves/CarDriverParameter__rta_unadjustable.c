/* GT PSP EBOOT 0x00093094 - CarDriverParameter::rta_unadjustable */
#include "r1b_leaves.h"

u32 CarDriverParameter__rta_unadjustable(CarDriverParameter *self)
{
    return GT_LOAD_P(CarDriverParameterData, self->data)->state.rta_unadjustable;
}
