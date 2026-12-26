/* GT PSP EBOOT 0x00034ffc - core_call_then_tail_00034ffc. */
#include "r1_core.h"

u32 core_call_then_tail_00034ffc(GtObjectPrefix *self, s32 *argument, u32 a2, u32 a3)
{
    core_first_00272ab4(self, core_ref_004f2ed8, a2, a3);
    return core_tailfn_00034f10(self, argument);
}
