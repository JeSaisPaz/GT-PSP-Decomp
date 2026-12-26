/* GT PSP EBOOT 0x000930d4 - CarDriverParameter::state */
#include "r1b_leaves.h"

CarDriverParameterState *CarDriverParameter__state(CarDriverParameter *self)
{
    return &GT_LOAD_P(CarDriverParameterData, self->data)->state;
}
