/* GT PSP EBOOT 0x003845a0 - true tail call to 0x000068c0. */
#include "gen_bulk2_33_retry.h"

u32 gen_tail_003845a0(void *value)
{
    (void)value;
    return gen_tailcallee_003845a0_000068c0(((void *)value + -56));
}
