/* GT PSP EBOOT 0x003be2fc - true tail call to 0x003be30c. */
#include "g2m_b14.h"

u32 gen_tail_003be2fc(void *value, u32 value2, u32 value3)
{
    (void)value;
    return gen_tailcallee_003be2fc_003be30c(((void *)value + -12), value2, value3);
}
