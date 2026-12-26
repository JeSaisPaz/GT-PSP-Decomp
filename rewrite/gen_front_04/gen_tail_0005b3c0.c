/* GT PSP EBOOT 0x0005b3c0 - true tail call to 0x0015e75c. */
#include "gen_front_04.h"

void gen_tail_0005b3c0(void *value)
{
    (void)value;
    gen_tailcallee_0005b3c0_0015e75c(((void *)value + 17596));
    return;
}
