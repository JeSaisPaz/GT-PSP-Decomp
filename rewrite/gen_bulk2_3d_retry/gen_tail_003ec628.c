/* GT PSP EBOOT 0x003ec628 - true tail call to 0x001859ec. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003ec628(void *value)
{
    (void)value;
    return gen_tailcallee_003ec628_001859ec(((void *)value + -56));
}
