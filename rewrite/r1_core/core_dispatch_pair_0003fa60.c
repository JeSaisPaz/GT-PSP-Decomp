/* GT PSP EBOOT 0x0003fa60 - core_dispatch_pair_0003fa60. */
#include "r1_core.h"

u32 core_dispatch_pair_0003fa60(GtObjectPrefix *self, s32 *argument, u32 a2, u32 a3)
{
    core_first_00272ab4(self, core_ref_004f2ed8, a2, a3);
    return core_tailfn_0003f4fc(self, argument);
}
