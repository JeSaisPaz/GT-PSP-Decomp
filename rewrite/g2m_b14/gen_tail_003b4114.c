/* GT PSP EBOOT 0x003b4114 - true tail call to 0x003b4124. */
#include "g2m_b14.h"

void gen_tail_003b4114(void *value)
{
    (void)value;
    gen_tailcallee_003b4114_003b4124(((void *)value + -8));
    return;
}
