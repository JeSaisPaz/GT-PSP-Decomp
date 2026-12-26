/* GT PSP EBOOT 0x00313444 - true tail call to 0x003133ec. */
#include "g2m_b12.h"

void gen_tail_00313444(GenTailObj_00313444 *value)
{
    (void)value;
    value->f_19dc = (u8) 1u;
    gen_tailcallee_00313444_003133ec(value);
}
