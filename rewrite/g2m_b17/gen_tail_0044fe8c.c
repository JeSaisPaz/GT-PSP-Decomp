/* GT PSP EBOOT 0x0044fe8c - true tail call to 0x0035aea0. */
#include "g2m_b17.h"

void gen_tail_0044fe8c(GenTailObj_0044fe8c *value)
{
    (void)value;
    value->f_0 = gt_u32_from_ptr(gen_arru8_004d6ca8);
    gen_tailcallee_0044fe8c_0035aea0(value);
}
