/* GT PSP EBOOT 0x003b9588 - true tail call to 0x003b9598. */
#include "g2m_b14.h"

void gen_tail_003b9588(void *value)
{
    (void)value;
    gen_tailcallee_003b9588_003b9598(((void *)value + -12));
    return;
}
