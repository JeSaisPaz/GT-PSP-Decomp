/* GT PSP EBOOT 0x003eca40 - true tail call to 0x00190e10. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003eca40(void *value)
{
    (void)value;
    return gen_tailcallee_003eca40_00190e10(((void *)value + -56));
}
