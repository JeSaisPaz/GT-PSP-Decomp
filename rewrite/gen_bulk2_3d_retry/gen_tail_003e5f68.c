/* GT PSP EBOOT 0x003e5f68 - true tail call to 0x00167abc. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003e5f68(void *value)
{
    (void)value;
    return gen_tailcallee_003e5f68_00167abc(((void *)value + -56));
}
