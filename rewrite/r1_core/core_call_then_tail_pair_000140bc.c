/* GT PSP EBOOT 0x000140bc - core_call_then_tail_pair_000140bc. */
#include "r1_core.h"

u32 core_call_then_tail_pair_000140bc(GtObjectPrefix *self, s32 *argument, u32 a2, u32 a3)
{
    core_first_00272ab4(self, core_ref_004f2ed8, a2, a3);
    return core_tailfn_00013f20(self, argument);
}
