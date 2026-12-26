/* GT PSP EBOOT 0x002c4484 - true tail call to 0x002c4110. */
#include "g2m_b11.h"

void gen_tail_002c4484(u32 value)
{
    (void)value;
    gen_tailcallee_002c4484_002c4110(value);
    return;
}
