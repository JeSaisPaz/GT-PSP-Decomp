/* GT PSP EBOOT 0x003f1ab8 - true tail call to 0x0019ebac. */
#include "g2m_b15.h"

void gen_tail_003f1ab8(GenTailObj_003f1ab8 *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_003f1ab8_0019ebac(((void *)value + -56), value2, value3);
    return;
}
