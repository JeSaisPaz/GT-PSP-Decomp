/* GT PSP EBOOT 0x002c8db4 - true tail call to 0x002c8d68. */
#include "g2m_b11.h"

u32 gen_tail_002c8db4(u32 value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    return gen_tailcallee_002c8db4_002c8d68(value3, value, value2);
}
