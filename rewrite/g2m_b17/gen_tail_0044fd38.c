/* GT PSP EBOOT 0x0044fd38 - true tail call to 0x0035aa98. */
#include "g2m_b17.h"

void gen_tail_0044fd38(GenTailObj_0044fd38 *value)
{
    (void)value;
    value->f_0 = gt_u32_from_ptr(gen_arru8_004d6dc8);
    gen_tailcallee_0044fd38_0035aa98(value);
}
