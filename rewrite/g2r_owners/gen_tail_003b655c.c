/* GT PSP EBOOT 0x003b655c - true tail call to 0x003b6564. */
#include "g2r_owners.h"

void gen_tail_003b655c(GenTailObj_003b655c *value)
{
    (void)value;
    gen_tailcallee_003b655c_003b6564(((void *)value + -4));
    return;
}
