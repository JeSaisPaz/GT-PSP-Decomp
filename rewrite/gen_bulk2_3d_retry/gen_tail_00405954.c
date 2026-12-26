/* GT PSP EBOOT 0x00405954 - true tail call to 0x001e28f8. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_00405954(void *value)
{
    (void)value;
    return gen_tailcallee_00405954_001e28f8(((void *)value + -56));
}
