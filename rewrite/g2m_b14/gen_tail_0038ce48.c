/* GT PSP EBOOT 0x0038ce48 - true tail call to 0x0038ce50. */
#include "g2m_b14.h"

u32 gen_tail_0038ce48(void *value)
{
    (void)value;
    return gen_tailcallee_0038ce48_0038ce50(((void *)value + -100));
}
