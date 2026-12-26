/* GT PSP EBOOT 0x000098bc - core_call_then_tail_pair_000098bc. */
#include "r1_core.h"

u32 core_call_then_tail_pair_000098bc(GtObjectPrefix *self, s32 *argument, u32 a2, u32 a3)
{
    core_first_00165190(self, core_ref_004f2ed8, a2, a3);
    return core_tailfn_000097b0(self, argument);
}
