/* GT PSP EBOOT 0x0032e3cc - true tail call to 0x0032e394. */
#include "g2m_b12.h"

void gen_tail_0032e3cc(u32 value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_0032e3cc_0032e394(value3, value, value2);
}
