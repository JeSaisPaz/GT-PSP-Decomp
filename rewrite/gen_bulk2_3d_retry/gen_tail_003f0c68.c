/* GT PSP EBOOT 0x003f0c68 - true tail call to 0x0019d628. */
#include "gen_bulk2_3d_retry.h"

void *gen_tail_003f0c68(GenTailObj_003f0c68 *value)
{
    (void)value;
    return gt_ptr_from_u32(gen_tailcallee_003f0c68_0019d628(((void *)value + -56)));
}
