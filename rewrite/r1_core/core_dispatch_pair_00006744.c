/* GT PSP EBOOT 0x00006744 - core_dispatch_pair_00006744. */
#include "r1_core.h"

u32 core_dispatch_pair_00006744(GtObjectPrefix *self, s32 *argument, u32 a2, u32 a3)
{
    core_first_00165190(self, core_ref_004f2ed8, a2, a3);
    return core_tailfn_00006698(self, argument);
}
