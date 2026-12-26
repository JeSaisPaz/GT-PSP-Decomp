/* GT PSP EBOOT 0x0038cd98 - true tail call to 0x00062900. */
#include "g2m_b14.h"

void gen_tail_0038cd98(GenTailObj_0038cd98 *value)
{
    (void)value;
    gen_tailcallee_0038cd98_00062900(((void *)value + -100));
    return;
}
