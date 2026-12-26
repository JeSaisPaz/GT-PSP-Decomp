/* GT PSP EBOOT 0x003ef488 - true tail call to 0x00196a2c. */
#include "g2m_b15.h"

void gen_tail_003ef488(GenTailObj_003ef488 *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_003ef488_00196a2c(((void *)value + -56), value2, value3);
    return;
}
