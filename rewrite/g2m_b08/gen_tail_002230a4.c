/* GT PSP EBOOT 0x002230a4 - true tail call to 0x0022303c. */
#include "g2m_b08.h"

u32 gen_tail_002230a4(u32 value)
{
    (void)value;
    return gen_tailcallee_002230a4_0022303c(value);
}
