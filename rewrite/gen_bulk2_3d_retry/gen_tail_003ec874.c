/* GT PSP EBOOT 0x003ec874 - true tail call to 0x001896d8. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003ec874(void *value)
{
    (void)value;
    return gen_tailcallee_003ec874_001896d8(((void *)value + -56));
}
