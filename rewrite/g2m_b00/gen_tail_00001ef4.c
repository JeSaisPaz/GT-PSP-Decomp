/* GT PSP EBOOT 0x00001ef4 - true tail call to 0x00360654. */
#include "g2m_b00.h"

void gen_tail_00001ef4(u32 value)
{
    (void)value;
    gen_tailcallee_00001ef4_00360654(value);
    return;
}
