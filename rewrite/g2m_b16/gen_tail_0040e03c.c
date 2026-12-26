/* GT PSP EBOOT 0x0040e03c - true tail call to 0x00202e58. */
#include "g2m_b16.h"

void gen_tail_0040e03c(GenTailObj_0040e03c *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_0040e03c_00202e58(((void *)value + -56), value2, value3);
    return;
}
