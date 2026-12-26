/* GT PSP EBOOT 0x003e5f70 - true tail call to 0x00167b6c. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003e5f70(void *value)
{
    (void)value;
    return gen_tailcallee_003e5f70_00167b6c(((void *)value + -56));
}
