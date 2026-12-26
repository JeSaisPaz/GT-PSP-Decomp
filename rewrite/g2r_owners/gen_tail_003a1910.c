/* GT PSP EBOOT 0x003a1910 - true tail call to 0x003a1918. */
#include "g2r_owners.h"

u32 gen_tail_003a1910(void *value)
{
    (void)value;
    return gen_tailcallee_003a1910_003a1918(((void *)value + -4));
}
