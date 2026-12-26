/* GT PSP EBOOT 0x003acc50 - true tail call to 0x000ad930. */
#include "g2m_b14.h"

void gen_tail_003acc50(GenTailObj_003acc50 *value)
{
    (void)value;
    gen_tailcallee_003acc50_000ad930(((void *)value + -4));
    return;
}
