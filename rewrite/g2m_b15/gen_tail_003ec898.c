/* GT PSP EBOOT 0x003ec898 - true tail call to 0x00189a18. */
#include "g2m_b15.h"

void gen_tail_003ec898(GenTailObj_003ec898 *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_003ec898_00189a18(((void *)value + -56), value2, value3);
    return;
}
