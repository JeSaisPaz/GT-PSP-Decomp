/* GT PSP EBOOT 0x0005d528 - true tail call to 0x0005d2c0. */
#include "g2m_b01.h"

void gen_tail_0005d528(u32 value, GenTailObj_0005d528 *value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_0005d528_0005d2c0(value2->f_8, value, value2);
}
