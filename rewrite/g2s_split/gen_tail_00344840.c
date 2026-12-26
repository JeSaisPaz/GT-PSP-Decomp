/* GT PSP EBOOT 0x00344840 - true tail call to 0x00331fd8. */
#include "g2s_split.h"

u32 gen_tail_00344840(void *value, GenTailObj_00344840 *value2)
{
    (void)value;
    (void)value2;
    return gen_tailcallee_00344840_00331fd8(value, value2->f_0);
}
