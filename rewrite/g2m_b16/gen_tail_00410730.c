/* GT PSP EBOOT 0x00410730 - true tail call to 0x00209090. */
#include "g2m_b16.h"

void gen_tail_00410730(GenTailObj_00410730 *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_00410730_00209090(((void *)value + -56), value2, value3);
    return;
}
