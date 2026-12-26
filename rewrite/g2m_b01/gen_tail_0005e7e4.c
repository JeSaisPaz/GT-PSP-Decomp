/* GT PSP EBOOT 0x0005e7e4 - true tail call to 0x0005e438. */
#include "g2m_b01.h"

void gen_tail_0005e7e4(u32 value, GenTailObj_0005e7e4 *value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_0005e7e4_0005e438(value2->f_4, value, value2);
}
