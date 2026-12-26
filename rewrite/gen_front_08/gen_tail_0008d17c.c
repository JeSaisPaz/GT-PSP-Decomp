/* GT PSP EBOOT 0x0008d17c - true tail call to 0x0008c788. */
#include "gen_front_08.h"

u32 gen_tail_0008d17c(void *value)
{
    (void)value;
    return gen_tailcallee_0008d17c_0008c788(((void *)value + 8));
}
