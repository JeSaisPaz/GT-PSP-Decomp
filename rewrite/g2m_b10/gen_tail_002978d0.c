/* GT PSP EBOOT 0x002978d0 - true tail call to 0x00297808. */
#include "g2m_b10.h"

void gen_tail_002978d0(void)
{
    gen_tailcallee_002978d0_00297808(GT_LOAD_P(void, gen_ptr_004fb6e0));
}
