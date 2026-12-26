/* GT PSP EBOOT 0x00093030 - CarDriverParameter::steering_assist_type */
#include "r1b_leaves.h"

s32 CarDriverParameter__steering_assist_type(CarDriverParameter *self)
{
    return GT_LOAD_P(CarDriverParameterData, self->data)->state.steering_assist_type;
}
