/* GT PSP EBOOT 0x002ca6d4 - true tail call to 0x002ca5cc. */
#include "g2m_b11.h"

void gen_tail_002ca6d4(GenTailObj_002ca6d4 *value)
{
    (void)value;
    gen_tailcallee_002ca6d4_002ca5cc(value->f_ac, value);
}
