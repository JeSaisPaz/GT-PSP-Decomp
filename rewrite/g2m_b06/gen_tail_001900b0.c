/* GT PSP EBOOT 0x001900b0 - true tail call to 0x0018ffcc. */
#include "g2m_b06.h"

u32 gen_tail_001900b0(void)
{
    return gen_tailcallee_001900b0_0018ffcc(GT_LOAD_P(void, gen_ptr_004f03f4));
}
