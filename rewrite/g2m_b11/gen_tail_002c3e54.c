/* GT PSP EBOOT 0x002c3e54 - true tail call to 0x002c3d34. */
#include "g2m_b11.h"

void gen_tail_002c3e54(u32 value)
{
    (void)value;
    gen_tailcallee_002c3e54_002c3d34(value);
    return;
}
