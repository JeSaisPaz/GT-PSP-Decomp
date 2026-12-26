/* GT PSP EBOOT 0x000adb5c - true tail call to 0x000ada90. */
#include "g2m_b02.h"

void gen_tail_000adb5c(GenTailObj_000adb5c *value)
{
    (void)value;
    gen_tailcallee_000adb5c_000ada90(value->f_4);
    return;
}
