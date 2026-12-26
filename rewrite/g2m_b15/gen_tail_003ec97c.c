/* GT PSP EBOOT 0x003ec97c - true tail call to 0x0018f278. */
#include "g2m_b15.h"

void gen_tail_003ec97c(GenTailObj_003ec97c *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_003ec97c_0018f278(((void *)value + -56), value2, value3);
    return;
}
