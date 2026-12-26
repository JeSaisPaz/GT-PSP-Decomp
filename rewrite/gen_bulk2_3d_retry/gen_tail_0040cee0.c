/* GT PSP EBOOT 0x0040cee0 - true tail call to 0x00201c98. */
#include "gen_bulk2_3d_retry.h"

void *gen_tail_0040cee0(GenTailObj_0040cee0 *value)
{
    (void)value;
    return gt_ptr_from_u32(gen_tailcallee_0040cee0_00201c98(((void *)value + -56)));
}
