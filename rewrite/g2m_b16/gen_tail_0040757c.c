/* GT PSP EBOOT 0x0040757c - true tail call to 0x001f2300. */
#include "g2m_b16.h"

void gen_tail_0040757c(GenTailObj_0040757c *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_0040757c_001f2300(((void *)value + -56), value2, value3);
    return;
}
