/* GT PSP EBOOT 0x003a9d8c - true tail call to 0x0009d538. */
#include "g2m_b14.h"

void gen_tail_003a9d8c(GenTailObj_003a9d8c *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_003a9d8c_0009d538(((void *)value + -4), value2, value3);
    return;
}
