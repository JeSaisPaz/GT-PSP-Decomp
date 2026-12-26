/* GT PSP EBOOT 0x002f6788 - true tail call to 0x0034ec8c. */
#include "g2m_b11.h"

u32 gen_tail_002f6788(GenTailObj_002f6788 *value, u32 value2)
{
    (void)value;
    (void)value2;
    return gen_tailcallee_002f6788_0034ec8c(((void *)value + 44), value2);
}
