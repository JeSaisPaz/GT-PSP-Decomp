/* GT PSP EBOOT 0x00005e50 - core_dispatch_pair_00005e50. */
#include "r1_core.h"

u32 core_dispatch_pair_00005e50(GtObjectPrefix *self, s32 *argument, u32 a2, u32 a3)
{
    core_first_001fd3d0(self, core_ref_004f2ed8, a2, a3);
    return core_tailfn_00005d10(self, argument);
}
