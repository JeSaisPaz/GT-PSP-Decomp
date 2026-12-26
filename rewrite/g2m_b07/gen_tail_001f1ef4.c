/* GT PSP EBOOT 0x001f1ef4 - true tail call to 0x001f1dfc. */
#include "g2m_b07.h"

u32 gen_tail_001f1ef4(void)
{
    return gen_tailcallee_001f1ef4_001f1dfc(GT_LOAD_P(void, gen_ptr_004f19c8));
}
