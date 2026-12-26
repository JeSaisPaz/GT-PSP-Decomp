/* GT PSP EBOOT 0x00406abc - true tail call to 0x001e9bfc. */
#include "g2m_b16.h"

void gen_tail_00406abc(GenTailObj_00406abc *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_00406abc_001e9bfc(((void *)value + -56), value2, value3);
    return;
}
