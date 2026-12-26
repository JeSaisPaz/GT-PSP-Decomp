/* GT PSP EBOOT 0x004406a8 - true tail call to 0x004406b0. */
#include "g2r_owners.h"

u32 gen_tail_004406a8(void *value)
{
    (void)value;
    return gen_tailcallee_004406a8_004406b0(((void *)value + -212));
}
