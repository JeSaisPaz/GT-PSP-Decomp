/* GT PSP EBOOT 0x000842b8 - true tail call to 0x00084280. */
#include "g2m_b02.h"

u32 gen_tail_000842b8(u32 value)
{
    (void)value;
    return gen_tailcallee_000842b8_00084280(value);
}
