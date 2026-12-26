/* GT PSP EBOOT 0x003e88c4 - true tail call to 0x00170310. */
#include "g2m_b15.h"

void gen_tail_003e88c4(GenTailObj_003e88c4 *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_003e88c4_00170310(((void *)value + -56), value2, value3);
    return;
}
