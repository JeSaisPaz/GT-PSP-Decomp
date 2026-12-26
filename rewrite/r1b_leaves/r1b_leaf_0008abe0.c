/* GT PSP EBOOT 0x0008abe0 - MReplayInfo car parameter at index */
#include "r1b_leaves.h"

CarParameter *mreplayinfo_car_parameter(MReplayInfo *self, u32 index)
{
    return GT_LOAD_P(CarParameter, GT_LOAD_P(MReplayInfoData, self->data)->car_parameters[index]);
}
