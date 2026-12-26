/* GT PSP EBOOT 0x00400598 - true tail call to 0x001d43b8. */
#include "g2m_b16.h"

void gen_tail_00400598(GenTailObj_00400598 *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_00400598_001d43b8(((void *)value + -56), value2, value3);
    return;
}
