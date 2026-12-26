/* GT PSP EBOOT 0x003eaec8 - true tail call to 0x0017aa6c. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003eaec8(void *value)
{
    (void)value;
    return gen_tailcallee_003eaec8_0017aa6c(((void *)value + -56));
}
