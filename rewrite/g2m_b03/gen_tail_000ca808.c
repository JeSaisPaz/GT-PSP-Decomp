/* GT PSP EBOOT 0x000ca808 - true tail call to 0x000d66a0. */
#include "g2m_b03.h"

u32 gen_tail_000ca808(GenTailObj_000ca808 *value)
{
    (void)value;
    return gen_tailcallee_000ca808_000d66a0(value->f_4);
}
