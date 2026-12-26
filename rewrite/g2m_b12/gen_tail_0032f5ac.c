/* GT PSP EBOOT 0x0032f5ac - true tail call to 0x0031676c. */
#include "g2m_b12.h"

void gen_tail_0032f5ac(GenTailObj_0032f5ac *value)
{
    (void)value;
    value->f_0 = gt_u32_from_ptr(gen_arru8_004d6860);
    gen_tailcallee_0032f5ac_0031676c(value);
}
