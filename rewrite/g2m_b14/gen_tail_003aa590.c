/* GT PSP EBOOT 0x003aa590 - true tail call to 0x003aa598. */
#include "g2m_b14.h"

void gen_tail_003aa590(void *value)
{
    (void)value;
    gen_tailcallee_003aa590_003aa598(((void *)value + -4));
    return;
}
