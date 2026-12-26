/* GT PSP EBOOT 0x000ca7f8 - true tail call to 0x000d6660. */
#include "g2m_b03.h"

u32 gen_tail_000ca7f8(GenTailObj_000ca7f8 *value)
{
    (void)value;
    return gen_tailcallee_000ca7f8_000d6660(value->f_4);
}
