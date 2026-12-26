/* GT PSP EBOOT 0x002c3d2c - true tail call to 0x002c3a98. */
#include "g2m_b11.h"

void gen_tail_002c3d2c(u32 value)
{
    (void)value;
    gen_tailcallee_002c3d2c_002c3a98(value);
    return;
}
