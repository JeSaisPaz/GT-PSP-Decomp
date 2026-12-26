/* GT PSP EBOOT 0x003eca88 - true tail call to 0x00191730. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003eca88(void *value)
{
    (void)value;
    return gen_tailcallee_003eca88_00191730(((void *)value + -56));
}
