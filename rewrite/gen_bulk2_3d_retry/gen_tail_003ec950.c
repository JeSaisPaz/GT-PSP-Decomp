/* GT PSP EBOOT 0x003ec950 - true tail call to 0x0018f15c. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003ec950(void *value)
{
    (void)value;
    return gen_tailcallee_003ec950_0018f15c(((void *)value + -56));
}
