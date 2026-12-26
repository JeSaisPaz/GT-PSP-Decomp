/* GT PSP EBOOT 0x00408328 - true tail call to 0x001f38cc. */
#include "g2m_b16.h"

void gen_tail_00408328(GenTailObj_00408328 *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_00408328_001f38cc(((void *)value + -56), value2, value3);
    return;
}
