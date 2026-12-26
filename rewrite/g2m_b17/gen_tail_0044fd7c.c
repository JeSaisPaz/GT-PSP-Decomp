/* GT PSP EBOOT 0x0044fd7c - true tail call to 0x0035aa98. */
#include "g2m_b17.h"

void gen_tail_0044fd7c(GenTailObj_0044fd7c *value)
{
    (void)value;
    value->f_0 = gt_u32_from_ptr(gen_arru8_004d6d88);
    gen_tailcallee_0044fd7c_0035aa98(value);
}
