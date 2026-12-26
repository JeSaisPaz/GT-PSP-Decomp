/* GT PSP EBOOT 0x003d9788 - true tail call to 0x003d9790. */
#include "g2r_owners.h"

u32 gen_tail_003d9788(void *value)
{
    (void)value;
    return gen_tailcallee_003d9788_003d9790(((void *)value + -4));
}
