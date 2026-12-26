/* GT PSP EBOOT 0x000ca7f0 - true tail call to 0x000d77d8. */
#include "g2m_b03.h"

u32 gen_tail_000ca7f0(GenTailObj_000ca7f0 *value)
{
    (void)value;
    return gen_tailcallee_000ca7f0_000d77d8(value->f_4);
}
