/* GT PSP EBOOT 0x003fddb8 - true tail call to 0x001c6724. */
#include "g2m_b15.h"

void gen_tail_003fddb8(GenTailObj_003fddb8 *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_003fddb8_001c6724(((void *)value + -56), value2, value3);
    return;
}
