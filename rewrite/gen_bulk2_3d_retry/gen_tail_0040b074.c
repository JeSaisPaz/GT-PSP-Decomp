/* GT PSP EBOOT 0x0040b074 - true tail call to 0x001fbda0. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_0040b074(void *value)
{
    (void)value;
    return gen_tailcallee_0040b074_001fbda0(((void *)value + -56));
}
