/* GT PSP EBOOT 0x0015AA50 - true when either setup flag byte (+0x68 or +0x69) is set. */
#include "r3_leaves.h"

u32 leaf_0015aa50_setup_flag_any(const R3CarSetupFlags *self)
{
    if (r3_fn_0015aa38(self) != 0u)
        return 1u;
    if (r3_fn_0015aa44(self) != 0u)
        return 1u;
    return 0u;
}
