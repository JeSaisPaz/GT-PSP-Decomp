/* GT PSP EBOOT 0x003eca90 - true tail call to 0x0019174c. */
#include "g2m_b15.h"

u32 gen_tail_003eca90(void *value)
{
    (void)value;
    return gen_tailcallee_003eca90_0019174c(((void *)value + -56));
}
