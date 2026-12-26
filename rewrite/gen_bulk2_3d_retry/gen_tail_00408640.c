/* GT PSP EBOOT 0x00408640 - true tail call to 0x001f45e0. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_00408640(void *value)
{
    (void)value;
    return gen_tailcallee_00408640_001f45e0(((void *)value + -56));
}
