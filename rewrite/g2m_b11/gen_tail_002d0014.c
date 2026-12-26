/* GT PSP EBOOT 0x002d0014 - true tail call to 0x002d0004. */
#include "g2m_b11.h"

void gen_tail_002d0014(u32 value)
{
    (void)value;
    gen_tailcallee_002d0014_002d0004(value);
    return;
}
