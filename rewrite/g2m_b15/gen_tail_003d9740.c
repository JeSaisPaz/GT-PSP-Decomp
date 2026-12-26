/* GT PSP EBOOT 0x003d9740 - true tail call to 0x00125618. */
#include "g2m_b15.h"

void gen_tail_003d9740(GenTailObj_003d9740 *value)
{
    (void)value;
    gen_tailcallee_003d9740_00125618(((void *)value + -4));
    return;
}
