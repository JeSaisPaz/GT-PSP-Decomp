/* GT PSP EBOOT 0x003fe258 - true tail call to 0x001c7164. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003fe258(void *value)
{
    (void)value;
    return gen_tailcallee_003fe258_001c7164(((void *)value + -56));
}
