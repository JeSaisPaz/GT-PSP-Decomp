/* GT PSP EBOOT 0x0044fe04 - true tail call to 0x0035aea0. */
#include "g2m_b17.h"

void gen_tail_0044fe04(GenTailObj_0044fe04 *value)
{
    (void)value;
    value->f_0 = gt_u32_from_ptr(gen_arru8_004d6d18);
    gen_tailcallee_0044fe04_0035aea0(value);
}
