/* GT PSP EBOOT 0x002f67e0 - true tail call to 0x0034ed48. */
#include "g2m_b11.h"

u32 gen_tail_002f67e0(void *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    return gen_tailcallee_002f67e0_0034ed48(((void *)value + 44), value2, value3);
}
