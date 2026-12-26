/* GT PSP EBOOT 0x003e8c44 - true tail call to 0x00170e28. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003e8c44(void *value)
{
    (void)value;
    return gen_tailcallee_003e8c44_00170e28(((void *)value + -56));
}
