/* GT PSP EBOOT 0x00404f6c - true tail call to 0x001de548. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_00404f6c(void *value)
{
    (void)value;
    return gen_tailcallee_00404f6c_001de548(((void *)value + -56));
}
