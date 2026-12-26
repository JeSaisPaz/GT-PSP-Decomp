/* GT PSP EBOOT 0x003ec938 - true tail call to 0x0018d2e8. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003ec938(void *value)
{
    (void)value;
    return gen_tailcallee_003ec938_0018d2e8(((void *)value + -56));
}
