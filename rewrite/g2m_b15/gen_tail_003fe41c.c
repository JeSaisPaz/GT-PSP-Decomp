/* GT PSP EBOOT 0x003fe41c - true tail call to 0x001c8a5c. */
#include "g2m_b15.h"

void gen_tail_003fe41c(GenTailObj_003fe41c *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_003fe41c_001c8a5c(((void *)value + -56), value2, value3);
    return;
}
