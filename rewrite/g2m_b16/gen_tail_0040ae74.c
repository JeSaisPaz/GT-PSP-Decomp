/* GT PSP EBOOT 0x0040ae74 - true tail call to 0x001fa4f8. */
#include "g2m_b16.h"

void gen_tail_0040ae74(GenTailObj_0040ae74 *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_0040ae74_001fa4f8(((void *)value + -56), value2, value3);
    return;
}
