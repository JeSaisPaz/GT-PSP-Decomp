/* GT PSP EBOOT 0x003ef374 - true tail call to 0x00196490. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003ef374(void *value)
{
    (void)value;
    return gen_tailcallee_003ef374_00196490(((void *)value + -56));
}
