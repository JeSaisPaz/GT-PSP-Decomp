/* GT PSP EBOOT 0x0040b5d8 - true tail call to 0x001fc48c. */
#include "g2m_b16.h"

void gen_tail_0040b5d8(GenTailObj_0040b5d8 *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_0040b5d8_001fc48c(((void *)value + -56), value2, value3);
    return;
}
