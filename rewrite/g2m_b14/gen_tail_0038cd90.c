/* GT PSP EBOOT 0x0038cd90 - true tail call to 0x000628f8. */
#include "g2m_b14.h"

void gen_tail_0038cd90(GenTailObj_0038cd90 *value)
{
    (void)value;
    gen_tailcallee_0038cd90_000628f8(((void *)value + -100));
    return;
}
