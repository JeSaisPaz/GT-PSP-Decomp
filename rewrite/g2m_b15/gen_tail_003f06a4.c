/* GT PSP EBOOT 0x003f06a4 - true tail call to 0x0019c738. */
#include "g2m_b15.h"

void gen_tail_003f06a4(GenTailObj_003f06a4 *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_003f06a4_0019c738(((void *)value + -56), value2, value3);
    return;
}
