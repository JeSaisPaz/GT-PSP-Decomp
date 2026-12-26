/* GT PSP EBOOT 0x00408648 - true tail call to 0x001f4674. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_00408648(void *value)
{
    (void)value;
    return gen_tailcallee_00408648_001f4674(((void *)value + -56));
}
