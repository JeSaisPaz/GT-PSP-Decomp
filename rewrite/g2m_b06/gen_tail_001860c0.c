/* GT PSP EBOOT 0x001860c0 - true tail call to 0x00185b34. */
#include "g2m_b06.h"

u32 gen_tail_001860c0(void)
{
    return gen_tailcallee_001860c0_00185b34(GT_LOAD_P(void, gen_ptr_004f02f4));
}
