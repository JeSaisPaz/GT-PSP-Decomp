/* GT PSP EBOOT 0x003b764c - true tail call to 0x003b7654. */
#include "g2r_owners.h"

u32 gen_tail_003b764c(void *value)
{
    (void)value;
    return gen_tailcallee_003b764c_003b7654(((void *)value + -4));
}
