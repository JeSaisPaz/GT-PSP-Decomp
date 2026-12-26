/* GT PSP EBOOT 0x00342868 - true tail call to 0x00342800. */
#include "g2m_b13.h"

void gen_tail_00342868(void *value, u32 value2, void *value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_00342868_00342800(value3, value, value2);
}
