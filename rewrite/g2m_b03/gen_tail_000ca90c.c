/* GT PSP EBOOT 0x000ca90c - true tail call to 0x000d6d08. */
#include "g2m_b03.h"

u32 gen_tail_000ca90c(GenTailObj_000ca90c *value)
{
    (void)value;
    return gen_tailcallee_000ca90c_000d6d08(value->f_4);
}
