/* GT PSP EBOOT 0x003fbddc - true tail call to 0x001bd778. */
#include "g2m_b15.h"

void gen_tail_003fbddc(GenTailObj_003fbddc *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_003fbddc_001bd778(((void *)value + -56), value2, value3);
    return;
}
