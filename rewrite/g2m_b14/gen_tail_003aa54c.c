/* GT PSP EBOOT 0x003aa54c - true tail call to 0x000a5b3c. */
#include "g2m_b14.h"

u32 gen_tail_003aa54c(GenTailObj_003aa54c *value, u32 value2)
{
    (void)value;
    (void)value2;
    return gen_tailcallee_003aa54c_000a5b3c(((void *)value + -4), value2);
}
