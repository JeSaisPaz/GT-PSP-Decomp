/* GT PSP EBOOT 0x002b6d68 - true tail call to 0x002b6c94. */
#include "g2m_b10.h"

void gen_tail_002b6d68(u32 value)
{
    (void)value;
    gen_tailcallee_002b6d68_002b6c94(value);
    return;
}
