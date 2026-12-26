/* GT PSP EBOOT 0x003eaa7c - true tail call to 0x0017a52c. */
#include "g2m_b15.h"

u32 gen_tail_003eaa7c(GenTailObj_003eaa7c *value, u32 value2, u32 value3, u32 value4)
{
    (void)value;
    (void)value2;
    (void)value3;
    return gen_tailcallee_003eaa7c_0017a52c(((void *)value + -56), value2, value3, value4);
}
