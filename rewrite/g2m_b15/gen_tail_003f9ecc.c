/* GT PSP EBOOT 0x003f9ecc - true tail call to 0x001b16b0. */
#include "g2m_b15.h"

u32 gen_tail_003f9ecc(void *value)
{
    (void)value;
    return gen_tailcallee_003f9ecc_001b16b0(((void *)value + -56));
}
