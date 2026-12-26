/* GT PSP EBOOT 0x001c01f4 - true tail call to 0x00173e7c. */
#include "g2m_b07.h"

u32 gen_tail_001c01f4(u32 value, u32 value2)
{
    (void)value;
    return gen_tailcallee_001c01f4_00173e7c(value, value2);
}
