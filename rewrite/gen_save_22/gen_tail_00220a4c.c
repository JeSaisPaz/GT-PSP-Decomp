/* GT PSP EBOOT 0x00220a4c - true tail call to 0x00220a2c. */
#include "gen_save_22.h"

void gen_tail_00220a4c(GenTailObj_00220a4c *value, u32 value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_00220a4c_00220a2c(value->f_14, gt_ptr_from_u32(value2));
    return;
}
