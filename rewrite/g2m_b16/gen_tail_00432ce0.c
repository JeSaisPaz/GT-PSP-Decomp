/* GT PSP EBOOT 0x00432ce0 - true tail call to 0x003815e0. */
#include "g2m_b16.h"

void * gen_tail_00432ce0(void *value, void *value2)
{
    (void)value;
    (void)value2;
    return gen_tailcallee_00432ce0_003815e0(((void *)value + 20), value2);
}
