/* GT PSP EBOOT 0x003ebcf8 - true tail call to 0x00184fbc. */
#include "g2m_b15.h"

void gen_tail_003ebcf8(GenTailObj_003ebcf8 *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_003ebcf8_00184fbc(((void *)value + -56), value2, value3);
    return;
}
