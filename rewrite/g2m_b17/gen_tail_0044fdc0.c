/* GT PSP EBOOT 0x0044fdc0 - true tail call to 0x0035aa98. */
#include "g2m_b17.h"

void gen_tail_0044fdc0(GenTailObj_0044fdc0 *value)
{
    (void)value;
    value->f_0 = gt_u32_from_ptr(gen_arru8_004d6d50);
    gen_tailcallee_0044fdc0_0035aa98(value);
}
