/* GT PSP EBOOT 0x003fa6d8 - true tail call to 0x001b654c. */
#include "g2m_b15.h"

void gen_tail_003fa6d8(GenTailObj_003fa6d8 *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_003fa6d8_001b654c(((void *)value + -56), value2, value3);
    return;
}
