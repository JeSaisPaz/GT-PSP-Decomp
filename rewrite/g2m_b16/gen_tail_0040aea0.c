/* GT PSP EBOOT 0x0040aea0 - true tail call to 0x001fa9c8. */
#include "g2m_b16.h"

u32 gen_tail_0040aea0(void *value)
{
    (void)value;
    return gen_tailcallee_0040aea0_001fa9c8(((void *)value + -56));
}
