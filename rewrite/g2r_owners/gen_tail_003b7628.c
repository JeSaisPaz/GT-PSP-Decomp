/* GT PSP EBOOT 0x003b7628 - true tail call to 0x003b7630. */
#include "g2r_owners.h"

u32 gen_tail_003b7628(void *value)
{
    (void)value;
    return gen_tailcallee_003b7628_003b7630(((void *)value + -4));
}
