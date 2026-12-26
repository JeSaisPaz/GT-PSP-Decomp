/* GT PSP EBOOT 0x000930b8 - CarDriverParameter::academy_flag */
#include "r1b_leaves.h"

u32 CarDriverParameter__academy_flag(CarDriverParameter *self)
{
    return GT_LOAD_P(CarDriverParameterData, self->data)->state.academy_flag != 0;
}
