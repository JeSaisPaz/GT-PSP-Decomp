/* GT PSP EBOOT 0x003eda5c - true tail call to 0x00193a4c. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003eda5c(void *value)
{
    (void)value;
    return gen_tailcallee_003eda5c_00193a4c(((void *)value + -56));
}
