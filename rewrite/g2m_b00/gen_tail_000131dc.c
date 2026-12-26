/* GT PSP EBOOT 0x000131dc - true tail call to 0x000122f4. */
#include "g2m_b00.h"

void gen_tail_000131dc(GenTailObj_000131dc *value, u32 value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_000131dc_000122f4(value->f_e8, value2);
    return;
}
