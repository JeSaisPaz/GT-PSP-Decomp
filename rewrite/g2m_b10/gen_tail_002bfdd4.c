/* GT PSP EBOOT 0x002bfdd4 - true tail call to 0x002bfba8. */
#include "g2m_b10.h"

void gen_tail_002bfdd4(u32 value)
{
    (void)value;
    gen_tailcallee_002bfdd4_002bfba8(value);
    return;
}
