/* GT PSP EBOOT 0x0041075c - true tail call to 0x00209d78. */
#include "g2m_b16.h"

u32 gen_tail_0041075c(void *value)
{
    (void)value;
    return gen_tailcallee_0041075c_00209d78(((void *)value + -56));
}
