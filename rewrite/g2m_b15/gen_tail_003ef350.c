/* GT PSP EBOOT 0x003ef350 - true tail call to 0x00195708. */
#include "g2m_b15.h"

void gen_tail_003ef350(GenTailObj_003ef350 *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_003ef350_00195708(((void *)value + -56), value2, value3);
    return;
}
