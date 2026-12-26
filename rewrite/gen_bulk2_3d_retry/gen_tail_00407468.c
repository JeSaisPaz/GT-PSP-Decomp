/* GT PSP EBOOT 0x00407468 - true tail call to 0x001eff30. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_00407468(void *value)
{
    (void)value;
    return gen_tailcallee_00407468_001eff30(((void *)value + -56));
}
