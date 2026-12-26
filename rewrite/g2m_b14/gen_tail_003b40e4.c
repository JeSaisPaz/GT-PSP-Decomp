/* GT PSP EBOOT 0x003b40e4 - true tail call to 0x000c0eb8. */
#include "g2m_b14.h"

u32 gen_tail_003b40e4(GenTailObj_003b40e4 *value, u32 value2, void *value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    return gen_tailcallee_003b40e4_000c0eb8(((void *)value + -4), value2, value3);
}
