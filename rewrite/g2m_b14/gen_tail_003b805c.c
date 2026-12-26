/* GT PSP EBOOT 0x003b805c - true tail call to 0x000f7adc. */
#include "g2m_b14.h"

void gen_tail_003b805c(GenTailObj_003b805c *value)
{
    (void)value;
    gen_tailcallee_003b805c_000f7adc(((void *)value + -8));
    return;
}
