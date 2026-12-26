/* GT PSP EBOOT 0x0034480c - true tail call to 0x00331fd8. */
#include "g2s_split.h"

u32 gen_tail_0034480c(void *value, GenTailObj_0034480c *value2)
{
    (void)value;
    (void)value2;
    return gen_tailcallee_0034480c_00331fd8(value, value2->f_0);
}
