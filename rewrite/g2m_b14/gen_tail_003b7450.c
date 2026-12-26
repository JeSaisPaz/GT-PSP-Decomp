/* GT PSP EBOOT 0x003b7450 - true tail call to 0x003b7460. */
#include "g2m_b14.h"

u32 gen_tail_003b7450(void *value)
{
    (void)value;
    return gen_tailcallee_003b7450_003b7460(((void *)value + -24));
}
