/* GT PSP EBOOT 0x003be3e8 - true tail call to 0x003be3f8. */
#include "g2m_b14.h"

void gen_tail_003be3e8(void *value)
{
    (void)value;
    gen_tailcallee_003be3e8_003be3f8(((void *)value + -12));
    return;
}
