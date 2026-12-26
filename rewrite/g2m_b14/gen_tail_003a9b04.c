/* GT PSP EBOOT 0x003a9b04 - true tail call to 0x003a9b0c. */
#include "g2m_b14.h"

void gen_tail_003a9b04(void *value)
{
    (void)value;
    gen_tailcallee_003a9b04_003a9b0c(((void *)value + -4));
    return;
}
