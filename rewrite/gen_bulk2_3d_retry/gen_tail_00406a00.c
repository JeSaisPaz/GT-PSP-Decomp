/* GT PSP EBOOT 0x00406a00 - true tail call to 0x001e9370. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_00406a00(void *value)
{
    (void)value;
    return gen_tailcallee_00406a00_001e9370(((void *)value + -56));
}
