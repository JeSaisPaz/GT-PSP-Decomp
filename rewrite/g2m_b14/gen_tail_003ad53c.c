/* GT PSP EBOOT 0x003ad53c - true tail call to 0x000ae30c. */
#include "g2m_b14.h"

u32 gen_tail_003ad53c(void *value)
{
    (void)value;
    return gen_tailcallee_003ad53c_000ae30c(((void *)value + -4));
}
