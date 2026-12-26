/* GT PSP EBOOT 0x003ec948 - true tail call to 0x0018e1a8. */
#include "g2m_b15.h"

u32 gen_tail_003ec948(void *value)
{
    (void)value;
    return gen_tailcallee_003ec948_0018e1a8(((void *)value + -56));
}
