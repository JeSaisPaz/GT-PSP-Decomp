/* GT PSP EBOOT 0x00404004 - true tail call to 0x001dba40. */
#include "g2m_b16.h"

void gen_tail_00404004(GenTailObj_00404004 *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_00404004_001dba40(((void *)value + -56), value2, value3);
    return;
}
