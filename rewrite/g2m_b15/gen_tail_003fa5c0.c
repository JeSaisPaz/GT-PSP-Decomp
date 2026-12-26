/* GT PSP EBOOT 0x003fa5c0 - true tail call to 0x001b5370. */
#include "g2m_b15.h"

void gen_tail_003fa5c0(GenTailObj_003fa5c0 *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_003fa5c0_001b5370(((void *)value + -56), value2, value3);
    return;
}
