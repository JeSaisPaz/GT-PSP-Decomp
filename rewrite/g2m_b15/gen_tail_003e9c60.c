/* GT PSP EBOOT 0x003e9c60 - true tail call to 0x00172b9c. */
#include "g2m_b15.h"

u32 gen_tail_003e9c60(void *value)
{
    (void)value;
    return gen_tailcallee_003e9c60_00172b9c(((void *)value + -56));
}
