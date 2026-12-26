/* GT PSP EBOOT 0x003aa6a4 - true tail call to 0x003aa6ac. */
#include "g2m_b14.h"

u32 gen_tail_003aa6a4(void *value)
{
    (void)value;
    return gen_tailcallee_003aa6a4_003aa6ac(((void *)value + -4));
}
