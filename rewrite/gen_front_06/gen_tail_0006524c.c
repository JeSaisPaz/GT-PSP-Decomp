/* GT PSP EBOOT 0x0006524c - true tail call to 0x00065ef0. */
#include "gen_front_06.h"

u32 gen_tail_0006524c(GenTailObj_0006524c *value, u32 value2)
{
    (void)value;
    (void)value2;
    return gen_tailcallee_0006524c_00065ef0(((void *)value + 432), gt_ptr_from_u32(value2));
}
