/* GT PSP EBOOT 0x00025348 - true tail call to 0x00360654. */
#include "g2m_b00.h"

void gen_tail_00025348(u32 value)
{
    (void)value;
    gen_tailcallee_00025348_00360654(value);
    return;
}
