/* GT PSP EBOOT 0x000a1944 - CarParameter::team_id */
#include "r1b_leaves.h"

s32 CarParameter__team_id(CarParameter *self)
{
    return GT_LOAD_P(CarParameterData, self->data)->team_id;
}
