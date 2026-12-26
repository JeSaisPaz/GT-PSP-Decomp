/* GT PSP EBOOT 0x002f6574 - true tail call to 0x0034eaf8. */
#include "g2m_b11.h"

void gen_tail_002f6574(GenTailObj_002f6574 *value)
{
    (void)value;
    gen_tailcallee_002f6574_0034eaf8(((void *)value + 44));
    return;
}
