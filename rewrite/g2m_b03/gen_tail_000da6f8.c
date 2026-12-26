/* GT PSP EBOOT 0x000da6f8 - true tail call to 0x000da5f4. */
#include "g2m_b03.h"

u32 gen_tail_000da6f8(u32 value)
{
    (void)value;
    return gen_tailcallee_000da6f8_000da5f4(value);
}
