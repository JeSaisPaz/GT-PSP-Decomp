/* GT PSP EBOOT 0x003134c8 - true tail call to 0x00313450. */
#include "g2m_b12.h"

void gen_tail_003134c8(GenTailObj_003134c8 *value)
{
    (void)value;
    value->f_19dc = (u8) 1u;
    gen_tailcallee_003134c8_00313450(value);
}
