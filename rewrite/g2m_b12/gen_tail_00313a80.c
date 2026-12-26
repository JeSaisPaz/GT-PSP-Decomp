/* GT PSP EBOOT 0x00313a80 - true tail call to 0x00313a38. */
#include "g2m_b12.h"

u32 gen_tail_00313a80(u32 value, u32 value2)
{
    (void)value;
    (void)value2;
    return gen_tailcallee_00313a80_00313a38(value2);
}
