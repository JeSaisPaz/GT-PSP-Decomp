/* GT PSP EBOOT 0x003eb028 - true tail call to 0x0017f25c. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003eb028(void *value)
{
    (void)value;
    return gen_tailcallee_003eb028_0017f25c(((void *)value + -56));
}
