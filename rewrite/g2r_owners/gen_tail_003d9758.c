/* GT PSP EBOOT 0x003d9758 - true tail call to 0x003d9760. */
#include "g2r_owners.h"

void gen_tail_003d9758(void *value)
{
    (void)value;
    gen_tailcallee_003d9758_003d9760(((void *)value + -4));
    return;
}
