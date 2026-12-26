/* GT PSP EBOOT 0x0038516c - true tail call to 0x00009a14. */
#include "g2m_b14.h"

u32 gen_tail_0038516c(void *value)
{
    (void)value;
    return gen_tailcallee_0038516c_00009a14(((void *)value + -56));
}
