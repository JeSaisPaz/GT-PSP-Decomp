/* GT PSP EBOOT 0x003a6174 - true tail call to 0x003a617c. */
#include "g2m_b14.h"

void gen_tail_003a6174(void *value)
{
    (void)value;
    gen_tailcallee_003a6174_003a617c(((void *)value + -8));
    return;
}
