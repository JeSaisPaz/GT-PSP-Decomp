/* GT PSP EBOOT 0x003eca38 - true tail call to 0x00190dc4. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003eca38(void *value)
{
    (void)value;
    return gen_tailcallee_003eca38_00190dc4(((void *)value + -56));
}
