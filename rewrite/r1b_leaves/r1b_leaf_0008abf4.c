/* GT PSP EBOOT 0x0008abf4 - MReplayInfo driver parameter at index/slot */
#include "r1b_leaves.h"

CarDriverParameter *mreplayinfo_driver_parameter(MReplayInfo *self, u32 index, u32 slot)
{
    return GT_LOAD_P(CarDriverParameter, GT_LOAD_P(MReplayInfoData, self->data)->driver_parameters[index][slot]);
}
