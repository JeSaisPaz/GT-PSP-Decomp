/* GT PSP EBOOT 0x003ef5a0 - true tail call to 0x00196fe8. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003ef5a0(void *value)
{
    (void)value;
    return gen_tailcallee_003ef5a0_00196fe8(((void *)value + -56));
}
