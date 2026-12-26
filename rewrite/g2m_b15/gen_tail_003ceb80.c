/* GT PSP EBOOT 0x003ceb80 - true tail call to 0x003ceb90. */
#include "g2m_b15.h"

void gen_tail_003ceb80(void *value)
{
    (void)value;
    gen_tailcallee_003ceb80_003ceb90(((void *)value + -8));
    return;
}
