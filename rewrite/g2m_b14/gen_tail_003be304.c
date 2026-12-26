/* GT PSP EBOOT 0x003be304 - true tail call to 0x003be30c. */
#include "g2m_b14.h"

u32 gen_tail_003be304(void *value, u32 value2, u32 value3)
{
    (void)value;
    return gen_tailcallee_003be304_003be30c(((void *)value + -8), value2, value3);
}
