/* GT PSP EBOOT 0x003f00b8 - true tail call to 0x001995d4. */
#include "g2m_b15.h"

void gen_tail_003f00b8(GenTailObj_003f00b8 *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_003f00b8_001995d4(((void *)value + -56), value2, value3);
    return;
}
