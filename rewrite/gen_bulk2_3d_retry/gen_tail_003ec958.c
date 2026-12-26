/* GT PSP EBOOT 0x003ec958 - true tail call to 0x0018f1c0. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003ec958(void *value)
{
    (void)value;
    return gen_tailcallee_003ec958_0018f1c0(((void *)value + -56));
}
