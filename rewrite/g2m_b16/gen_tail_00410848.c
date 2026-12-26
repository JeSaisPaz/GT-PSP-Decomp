/* GT PSP EBOOT 0x00410848 - true tail call to 0x0020b080. */
#include "g2m_b16.h"

void gen_tail_00410848(GenTailObj_00410848 *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_00410848_0020b080(((void *)value + -56), value2, value3);
    return;
}
