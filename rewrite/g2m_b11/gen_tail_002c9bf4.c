/* GT PSP EBOOT 0x002c9bf4 - true tail call to 0x002c9920. */
#include "g2m_b11.h"

void gen_tail_002c9bf4(GenTailObj_002c9bf4 *value)
{
    (void)value;
    gen_tailcallee_002c9bf4_002c9920(value->f_ac, value);
}
