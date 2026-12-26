/* GT PSP EBOOT 0x003f1994 - true tail call to 0x0019ea1c. */
#include "g2m_b15.h"

u32 gen_tail_003f1994(void *value)
{
    (void)value;
    return gen_tailcallee_003f1994_0019ea1c(((void *)value + -56));
}
