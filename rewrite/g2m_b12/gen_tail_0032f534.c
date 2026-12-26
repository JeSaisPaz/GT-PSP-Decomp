/* GT PSP EBOOT 0x0032f534 - true tail call to 0x0032f3c8. */
#include "g2m_b12.h"

void gen_tail_0032f534(u32 value)
{
    (void)value;
    gen_tailcallee_0032f534_0032f3c8(value);
    return;
}
