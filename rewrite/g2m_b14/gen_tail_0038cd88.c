/* GT PSP EBOOT 0x0038cd88 - true tail call to 0x000628f0. */
#include "g2m_b14.h"

u32 gen_tail_0038cd88(GenTailObj_0038cd88 *value)
{
    (void)value;
    return gen_tailcallee_0038cd88_000628f0(((void *)value + -100));
}
