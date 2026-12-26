/* GT PSP EBOOT 0x003b410c - true tail call to 0x003b4124. */
#include "g2m_b14.h"

void gen_tail_003b410c(void *value)
{
    (void)value;
    gen_tailcallee_003b410c_003b4124(((void *)value + -12));
    return;
}
