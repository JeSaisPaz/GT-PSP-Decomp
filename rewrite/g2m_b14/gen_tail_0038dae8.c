/* GT PSP EBOOT 0x0038dae8 - true tail call to 0x0038daf0. */
#include "g2m_b14.h"

u32 gen_tail_0038dae8(void *value)
{
    (void)value;
    return gen_tailcallee_0038dae8_0038daf0(((void *)value + -100));
}
