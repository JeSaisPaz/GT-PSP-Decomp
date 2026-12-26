/* GT PSP EBOOT 0x00099dd8 - true tail call to 0x00099d5c. */
#include "g2m_b02.h"

u32 gen_tail_00099dd8(GenTailObj_00099dd8 *value)
{
    (void)value;
    return gen_tailcallee_00099dd8_00099d5c(((void *)value + 4));
}
