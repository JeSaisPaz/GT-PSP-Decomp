/* GT PSP EBOOT 0x004488f8 - true tail call to 0x0030e118. */
#include "g2m_b17.h"

void gen_tail_004488f8(GenTailObj_004488f8 *value)
{
    (void)value;
    gen_tailcallee_004488f8_0030e118(((void *)value + -160));
    return;
}
