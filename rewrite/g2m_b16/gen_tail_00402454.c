/* GT PSP EBOOT 0x00402454 - true tail call to 0x001d6950. */
#include "g2m_b16.h"

void gen_tail_00402454(GenTailObj_00402454 *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_00402454_001d6950(((void *)value + -56), value2, value3);
    return;
}
