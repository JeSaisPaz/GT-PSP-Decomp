/* GT PSP EBOOT 0x003fe260 - true tail call to 0x001c72b4. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003fe260(void *value)
{
    (void)value;
    return gen_tailcallee_003fe260_001c72b4(((void *)value + -56));
}
