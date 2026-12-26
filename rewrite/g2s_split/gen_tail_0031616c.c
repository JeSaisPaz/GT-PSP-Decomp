/* GT PSP EBOOT 0x0031616c - true tail call to 0x00316130. */
#include "g2s_split.h"

u32 gen_tail_0031616c(GenTailObj_0031616c *value)
{
    (void)value;
    return gen_tailcallee_0031616c_00316130(value->f_0);
}
