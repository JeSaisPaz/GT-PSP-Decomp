/* GT PSP EBOOT 0x0040aca4 - true tail call to 0x001f8788. */
#include "g2m_b16.h"

u32 gen_tail_0040aca4(void *value)
{
    (void)value;
    return gen_tailcallee_0040aca4_001f8788(((void *)value + -56));
}
