/* GT PSP EBOOT 0x003e9c58 - true tail call to 0x00172b80. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003e9c58(void *value)
{
    (void)value;
    return gen_tailcallee_003e9c58_00172b80(((void *)value + -56));
}
