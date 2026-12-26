/* GT PSP EBOOT 0x00095e34 - afterfire active flag */
#include "r1b_leaves.h"

u32 r1b_afterfire_active_00095e34(R1bAfterfireRef *self)
{
    u32 result = GT_LOAD_P(R1bAfterfireState, self->state)->active;
    r1b_leave_v1(GT_LOAD_P(R1bAfterfireState, self->state));
    return result;
}
