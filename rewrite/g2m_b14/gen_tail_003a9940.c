/* GT PSP EBOOT 0x003a9940 - true tail call to 0x0009bdb4. */
#include "g2m_b14.h"

u32 gen_tail_003a9940(GenTailObj_003a9940 *value)
{
    (void)value;
    return gen_tailcallee_003a9940_0009bdb4(((void *)value + -4));
}
