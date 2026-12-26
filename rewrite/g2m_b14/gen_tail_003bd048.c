/* GT PSP EBOOT 0x003bd048 - true tail call to 0x003bd058. */
#include "g2m_b14.h"

u32 gen_tail_003bd048(void *value)
{
    (void)value;
    return gen_tailcallee_003bd048_003bd058(((void *)value + -12));
}
