/* GT PSP EBOOT 0x003fbc08 - true tail call to 0x001bbdf4. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003fbc08(void *value)
{
    (void)value;
    return gen_tailcallee_003fbc08_001bbdf4(((void *)value + -56));
}
