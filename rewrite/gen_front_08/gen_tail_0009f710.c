/* GT PSP EBOOT 0x0009f710 - true tail call to 0x000a1e5c. */
#include "gen_front_08.h"

void gen_tail_0009f710(void *value, u32 value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_0009f710_000a1e5c(((void *)value + 8), value2);
    return;
}
