/* GT PSP EBOOT 0x00441cd8 - true tail call to 0x00441ce0. */
#include "g2r_owners.h"

u32 gen_tail_00441cd8(void *value)
{
    (void)value;
    return gen_tailcallee_00441cd8_00441ce0(((void *)value + -212));
}
