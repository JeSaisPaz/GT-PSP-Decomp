/* GT PSP EBOOT 0x00080ee8 - true tail call to 0x003275e0. */
#include "g2m_b02.h"

u32 gen_tail_00080ee8(u32 value)
{
    (void)value;
    return gen_tailcallee_00080ee8_003275e0(value);
}
