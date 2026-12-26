/* GT PSP EBOOT 0x003ff5ac - true tail call to 0x001cc3dc. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003ff5ac(void *value)
{
    (void)value;
    return gen_tailcallee_003ff5ac_001cc3dc(((void *)value + -56));
}
