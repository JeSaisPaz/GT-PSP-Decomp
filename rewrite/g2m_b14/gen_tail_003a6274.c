/* GT PSP EBOOT 0x003a6274 - true tail call to 0x003a627c. */
#include "g2m_b14.h"

void gen_tail_003a6274(void *value)
{
    (void)value;
    gen_tailcallee_003a6274_003a627c(((void *)value + -8));
    return;
}
