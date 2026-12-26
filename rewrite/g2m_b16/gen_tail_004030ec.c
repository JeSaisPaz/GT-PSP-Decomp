/* GT PSP EBOOT 0x004030ec - true tail call to 0x001d7b68. */
#include "g2m_b16.h"

u32 gen_tail_004030ec(void *value)
{
    (void)value;
    return gen_tailcallee_004030ec_001d7b68(((void *)value + -56));
}
