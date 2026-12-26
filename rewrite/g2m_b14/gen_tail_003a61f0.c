/* GT PSP EBOOT 0x003a61f0 - true tail call to 0x003a61f8. */
#include "g2m_b14.h"

u32 gen_tail_003a61f0(void *value)
{
    (void)value;
    return gen_tailcallee_003a61f0_003a61f8(((void *)value + -8));
}
