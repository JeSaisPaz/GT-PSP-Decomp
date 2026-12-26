/* GT PSP EBOOT 0x000d4764 - true tail call to 0x000d41c4. */
#include "g2m_b03.h"

void gen_tail_000d4764(u32 value)
{
    (void)value;
    gen_tailcallee_000d4764_000d41c4(value);
    return;
}
