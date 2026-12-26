/* GT PSP EBOOT 0x003e9c68 - true tail call to 0x001730a4. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003e9c68(void *value)
{
    (void)value;
    return gen_tailcallee_003e9c68_001730a4(((void *)value + -56));
}
