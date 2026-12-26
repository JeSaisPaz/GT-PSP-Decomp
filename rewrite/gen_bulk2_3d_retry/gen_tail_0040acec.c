/* GT PSP EBOOT 0x0040acec - true tail call to 0x001f8fb8. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_0040acec(void *value)
{
    (void)value;
    return gen_tailcallee_0040acec_001f8fb8(((void *)value + -56));
}
