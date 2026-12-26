/* GT PSP EBOOT 0x002c2414 - true tail call to 0x002c124c. */
#include "g2m_b11.h"

void gen_tail_002c2414(u32 value)
{
    (void)value;
    gen_tailcallee_002c2414_002c124c(value);
    return;
}
