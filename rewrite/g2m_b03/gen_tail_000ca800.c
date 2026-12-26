/* GT PSP EBOOT 0x000ca800 - true tail call to 0x000d6680. */
#include "g2m_b03.h"

u32 gen_tail_000ca800(GenTailObj_000ca800 *value)
{
    (void)value;
    return gen_tailcallee_000ca800_000d6680(value->f_4);
}
