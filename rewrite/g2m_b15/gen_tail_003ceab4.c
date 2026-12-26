/* GT PSP EBOOT 0x003ceab4 - true tail call to 0x000fc0f4. */
#include "g2m_b15.h"

void gen_tail_003ceab4(GenTailObj_003ceab4 *value)
{
    (void)value;
    gen_tailcallee_003ceab4_000fc0f4(((void *)value + -4));
    return;
}
