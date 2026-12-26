/* GT PSP EBOOT 0x0009ffe0 - true tail call to 0x000a195c. */
#include "gen_front_08.h"

u32 gen_tail_0009ffe0(void *value)
{
    (void)value;
    return gen_tailcallee_0009ffe0_000a195c(((void *)value + 8));
}
