/* GT PSP EBOOT 0x003f9ef8 - true tail call to 0x001b1994. */
#include "g2m_b15.h"

void gen_tail_003f9ef8(GenTailObj_003f9ef8 *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_003f9ef8_001b1994(((void *)value + -56), value2, value3);
    return;
}
