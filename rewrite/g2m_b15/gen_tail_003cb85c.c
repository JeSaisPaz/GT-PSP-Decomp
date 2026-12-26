/* GT PSP EBOOT 0x003cb85c - true tail call to 0x00360654. */
#include "g2m_b15.h"

void gen_tail_003cb85c(GenTailObj_003cb85c *value)
{
    (void)value;
    value->f_0 = gt_u32_from_ptr(gen_arru8_004c1388);
    gen_tailcallee_003cb85c_00360654(value);
}
