/* GT PSP EBOOT 0x003ec8a0 - true tail call to 0x00189a54. */
#include "g2m_b15.h"

u32 gen_tail_003ec8a0(GenTailObj_003ec8a0 *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    return gen_tailcallee_003ec8a0_00189a54(((void *)value + -56), value2, value3);
}
