/* GT PSP EBOOT 0x003b7540 - true tail call to 0x003b7550. */
#include "g2m_b14.h"

u32 gen_tail_003b7540(void *value)
{
    (void)value;
    return gen_tailcallee_003b7540_003b7550(((void *)value + -24));
}
