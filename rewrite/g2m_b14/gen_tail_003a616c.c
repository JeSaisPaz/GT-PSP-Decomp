/* GT PSP EBOOT 0x003a616c - true tail call to 0x000859cc. */
#include "g2m_b14.h"

u32 gen_tail_003a616c(GenTailObj_003a616c *value)
{
    (void)value;
    return gen_tailcallee_003a616c_000859cc(((void *)value + -8));
}
