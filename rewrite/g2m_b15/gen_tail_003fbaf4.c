/* GT PSP EBOOT 0x003fbaf4 - true tail call to 0x001ba8c0. */
#include "g2m_b15.h"

u32 gen_tail_003fbaf4(GenTailObj_003fbaf4 *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    return gen_tailcallee_003fbaf4_001ba8c0(((void *)value + -56), value2, value3);
}
