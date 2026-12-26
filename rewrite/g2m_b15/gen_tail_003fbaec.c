/* GT PSP EBOOT 0x003fbaec - true tail call to 0x001ba884. */
#include "g2m_b15.h"

void gen_tail_003fbaec(GenTailObj_003fbaec *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_003fbaec_001ba884(((void *)value + -56), value2, value3);
    return;
}
