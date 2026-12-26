/* GT PSP EBOOT 0x00004908 - core_call_then_tail_with_argument_00004908. */
#include "r1_core.h"

u32 core_call_then_tail_with_argument_00004908(GtObjectPrefix *self, s32 *argument, u32 a2, u32 a3)
{
    core_first_00272ab4(self, core_ref_004f2ed8, a2, a3);
    return core_tailfn_0000481c(self, argument);
}
