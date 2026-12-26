/* GT PSP EBOOT 0x003e8c4c - true tail call to 0x00170e9c. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003e8c4c(void *value)
{
    (void)value;
    return gen_tailcallee_003e8c4c_00170e9c(((void *)value + -56));
}
