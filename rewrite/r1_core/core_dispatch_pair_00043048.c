/* GT PSP EBOOT 0x00043048 - core_dispatch_pair_00043048. */
#include "r1_core.h"

u32 core_dispatch_pair_00043048(GtObjectPrefix *self, s32 *argument, u32 a2, u32 a3)
{
    core_first_00272ab4(self, core_ref_004f2ed8, a2, a3);
    return core_tailfn_00042f5c(self, argument);
}
