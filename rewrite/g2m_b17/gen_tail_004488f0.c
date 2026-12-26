/* GT PSP EBOOT 0x004488f0 - true tail call to 0x0030e108. */
#include "g2m_b17.h"

void gen_tail_004488f0(GenTailObj_004488f0 *value)
{
    (void)value;
    gen_tailcallee_004488f0_0030e108(((void *)value + -160));
    return;
}
