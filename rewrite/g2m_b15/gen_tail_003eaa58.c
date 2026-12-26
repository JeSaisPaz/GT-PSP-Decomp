/* GT PSP EBOOT 0x003eaa58 - true tail call to 0x0017a4f0. */
#include "g2m_b15.h"

void gen_tail_003eaa58(GenTailObj_003eaa58 *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_003eaa58_0017a4f0(((void *)value + -56), value2, value3);
    return;
}
