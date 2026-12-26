/* GT PSP EBOOT 0x00080ef0 - true tail call to 0x00331254. */
#include "g2m_b02.h"

void gen_tail_00080ef0(u32 value)
{
    (void)value;
    gen_tailcallee_00080ef0_00331254(value);
    return;
}
