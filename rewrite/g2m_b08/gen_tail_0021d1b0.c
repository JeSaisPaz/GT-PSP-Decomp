/* GT PSP EBOOT 0x0021d1b0 - true tail call to 0x0021d054. */
#include "g2m_b08.h"

u32 gen_tail_0021d1b0(void)
{
    return gen_tailcallee_0021d1b0_0021d054(GT_LOAD_P(void, gen_ptr_004f2484));
}
