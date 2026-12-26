/* GT PSP EBOOT 0x00026690 - core_call_then_tail_00026690. */
#include "r1_core.h"

u32 core_call_then_tail_00026690(GtObjectPrefix *self, s32 *argument, u32 a2, u32 a3)
{
    core_first_00226218(self, core_ref_004f2ed8, a2, a3);
    return core_tailfn_000256fc(self, argument);
}
