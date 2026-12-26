/* GT PSP EBOOT 0x0040b07c - true tail call to 0x001fbde4. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_0040b07c(void *value)
{
    (void)value;
    return gen_tailcallee_0040b07c_001fbde4(((void *)value + -56));
}
