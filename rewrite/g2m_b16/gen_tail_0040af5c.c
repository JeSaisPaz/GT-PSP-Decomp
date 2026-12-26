/* GT PSP EBOOT 0x0040af5c - true tail call to 0x001fb214. */
#include "g2m_b16.h"

void gen_tail_0040af5c(GenTailObj_0040af5c *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_0040af5c_001fb214(((void *)value + -56), value2, value3);
    return;
}
