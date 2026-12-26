/* GT PSP EBOOT 0x00099dd0 - true tail call to 0x00099d54. */
#include "g2m_b02.h"

u32 gen_tail_00099dd0(GenTailObj_00099dd0 *value, u32 value2)
{
    (void)value;
    return gen_tailcallee_00099dd0_00099d54(((void *)value + 4), value2);
}
