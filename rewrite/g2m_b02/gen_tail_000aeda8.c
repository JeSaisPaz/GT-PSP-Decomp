/* GT PSP EBOOT 0x000aeda8 - true tail call to 0x000aec48. */
#include "g2m_b02.h"

void gen_tail_000aeda8(GenTailObj_000aeda8 *value, u32 value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_000aeda8_000aec48(value->f_4, value2);
    return;
}
