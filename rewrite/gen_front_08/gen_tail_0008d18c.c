/* GT PSP EBOOT 0x0008d18c - true tail call to 0x0008c554. */
#include "gen_front_08.h"

u32 gen_tail_0008d18c(void *value)
{
    (void)value;
    return gen_tailcallee_0008d18c_0008c554(((void *)value + 8));
}
