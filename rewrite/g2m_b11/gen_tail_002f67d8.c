/* GT PSP EBOOT 0x002f67d8 - true tail call to 0x0034ed40. */
#include "g2m_b11.h"

void gen_tail_002f67d8(GenTailObj_002f67d8 *value)
{
    (void)value;
    gen_tailcallee_002f67d8_0034ed40(((void *)value + 44));
    return;
}
