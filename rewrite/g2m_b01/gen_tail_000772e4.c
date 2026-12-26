/* GT PSP EBOOT 0x000772e4 - true tail call to 0x000771f4. */
#include "g2m_b01.h"

void gen_tail_000772e4(GenTailObj_000772e4 *value, u32 value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_000772e4_000771f4(value->f_4, value2);
    return;
}
