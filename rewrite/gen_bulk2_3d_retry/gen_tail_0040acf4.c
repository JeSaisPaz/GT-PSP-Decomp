/* GT PSP EBOOT 0x0040acf4 - true tail call to 0x001f9040. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_0040acf4(void *value)
{
    (void)value;
    return gen_tailcallee_0040acf4_001f9040(((void *)value + -56));
}
