/* GT PSP EBOOT 0x003845a8 - true tail call to 0x000068dc. */
#include "g2m_b14.h"

u32 gen_tail_003845a8(void *value)
{
    (void)value;
    return gen_tailcallee_003845a8_000068dc(((void *)value + -56));
}
