/* GT PSP EBOOT 0x0040acc8 - true tail call to 0x001f8908. */
#include "g2m_b16.h"

void gen_tail_0040acc8(GenTailObj_0040acc8 *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_0040acc8_001f8908(((void *)value + -56), value2, value3);
    return;
}
