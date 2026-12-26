/* GT PSP EBOOT 0x00407444 - true tail call to 0x001ed7b0. */
#include "g2m_b16.h"

void gen_tail_00407444(GenTailObj_00407444 *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_00407444_001ed7b0(((void *)value + -56), value2, value3);
    return;
}
