/* GT PSP EBOOT 0x0040c0f0 - true tail call to 0x001ff944. */
#include "g2m_b16.h"

u32 gen_tail_0040c0f0(void *value)
{
    (void)value;
    return gen_tailcallee_0040c0f0_001ff944(((void *)value + -56));
}
