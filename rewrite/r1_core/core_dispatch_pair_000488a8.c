/* GT PSP EBOOT 0x000488a8 - core_dispatch_pair_000488a8. */
#include "r1_core.h"

u32 core_dispatch_pair_000488a8(GtObjectPrefix *self, s32 *argument, u32 a2, u32 a3)
{
    core_first_00272ab4(self, core_ref_004f2ed8, a2, a3);
    return core_tailfn_000487bc(self, argument);
}
