/* GT PSP EBOOT 0x004088a0 - true tail call to 0x001f4a88. */
#include "gen_bulk2_3d_retry.h"

void *gen_tail_004088a0(GenTailObj_004088a0 *value)
{
    (void)value;
    return gt_ptr_from_u32(gen_tailcallee_004088a0_001f4a88(((void *)value + -56)));
}
