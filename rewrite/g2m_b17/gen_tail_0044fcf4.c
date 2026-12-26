/* GT PSP EBOOT 0x0044fcf4 - true tail call to 0x0035aa98. */
#include "g2m_b17.h"

void gen_tail_0044fcf4(GenTailObj_0044fcf4 *value)
{
    (void)value;
    value->f_0 = gt_u32_from_ptr(gen_arru8_004d6e00);
    gen_tailcallee_0044fcf4_0035aa98(value);
}
