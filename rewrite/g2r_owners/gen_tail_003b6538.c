/* GT PSP EBOOT 0x003b6538 - true tail call to 0x003b6540. */
#include "g2r_owners.h"

void * gen_tail_003b6538(GenTailObj_003b6538 *value)
{
    (void)value;
    return gen_tailcallee_003b6538_003b6540(((void *)value + -4));
}
