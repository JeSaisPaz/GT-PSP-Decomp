/* GT PSP EBOOT 0x00410a2c - true tail call to 0x0020c154. */
#include "gen_bulk2_3d_retry.h"

void *gen_tail_00410a2c(GenTailObj_00410a2c *value)
{
    (void)value;
    return gt_ptr_from_u32(gen_tailcallee_00410a2c_0020c154(((void *)value + -56)));
}
