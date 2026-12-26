/* GT PSP EBOOT 0x003eca64 - true tail call to 0x001910fc. */
#include "g2m_b15.h"

void gen_tail_003eca64(GenTailObj_003eca64 *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_003eca64_001910fc(((void *)value + -56), value2, value3);
    return;
}
