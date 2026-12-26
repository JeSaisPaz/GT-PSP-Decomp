/* GT PSP EBOOT 0x003e4e04 - true tail call to 0x00161da0. */
#include "g2m_b15.h"

void gen_tail_003e4e04(GenTailObj_003e4e04 *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_003e4e04_00161da0(((void *)value + -56), value2, value3);
    return;
}
