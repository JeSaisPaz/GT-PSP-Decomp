/* GT PSP EBOOT 0x001731e8 - true tail call to 0x00173108. */
#include "g2m_b05.h"

u32 gen_tail_001731e8(void)
{
    return gen_tailcallee_001731e8_00173108(GT_LOAD_P(void, gen_ptr_004f0044));
}
