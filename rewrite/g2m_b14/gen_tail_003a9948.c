/* GT PSP EBOOT 0x003a9948 - true tail call to 0x0009bdc4. */
#include "g2m_b14.h"

u32 gen_tail_003a9948(GenTailObj_003a9948 *value, u32 value2)
{
    (void)value;
    (void)value2;
    return gen_tailcallee_003a9948_0009bdc4(((void *)value + -4), value2);
}
