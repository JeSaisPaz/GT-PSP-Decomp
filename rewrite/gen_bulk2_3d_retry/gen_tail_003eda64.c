/* GT PSP EBOOT 0x003eda64 - true tail call to 0x00193b2c. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003eda64(void *value)
{
    (void)value;
    return gen_tailcallee_003eda64_00193b2c(((void *)value + -56));
}
