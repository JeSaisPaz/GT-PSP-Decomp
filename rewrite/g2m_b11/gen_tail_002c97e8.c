/* GT PSP EBOOT 0x002c97e8 - true tail call to 0x002c95d4. */
#include "g2m_b11.h"

void gen_tail_002c97e8(GenTailObj_002c97e8 *value)
{
    (void)value;
    gen_tailcallee_002c97e8_002c95d4(value->f_b0, value);
}
