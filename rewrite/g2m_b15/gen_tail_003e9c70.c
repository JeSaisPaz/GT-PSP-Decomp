/* GT PSP EBOOT 0x003e9c70 - true tail call to 0x001730c0. */
#include "g2m_b15.h"

u32 gen_tail_003e9c70(void *value)
{
    (void)value;
    return gen_tailcallee_003e9c70_001730c0(((void *)value + -56));
}
