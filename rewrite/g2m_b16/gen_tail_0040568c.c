/* GT PSP EBOOT 0x0040568c - true tail call to 0x001e1084. */
#include "g2m_b16.h"

void gen_tail_0040568c(GenTailObj_0040568c *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_0040568c_001e1084(((void *)value + -56), value2, value3);
    return;
}
