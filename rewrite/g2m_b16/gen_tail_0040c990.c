/* GT PSP EBOOT 0x0040c990 - true tail call to 0x00200c3c. */
#include "g2m_b16.h"

void gen_tail_0040c990(GenTailObj_0040c990 *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_0040c990_00200c3c(((void *)value + -56), value2, value3);
    return;
}
