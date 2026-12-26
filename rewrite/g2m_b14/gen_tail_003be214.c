/* GT PSP EBOOT 0x003be214 - true tail call to 0x003be224. */
#include "g2m_b14.h"

void gen_tail_003be214(void *value, u32 value2, u32 value3, float fvalue4)
{
    (void)value;
    gen_tailcallee_003be214_003be224(((void *)value + -12), value2, value3, fvalue4);
    return;
}
