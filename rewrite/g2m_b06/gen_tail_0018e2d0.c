/* GT PSP EBOOT 0x0018e2d0 - true tail call to 0x0018e1f0. */
#include "g2m_b06.h"

u32 gen_tail_0018e2d0(void)
{
    return gen_tailcallee_0018e2d0_0018e1f0(GT_LOAD_P(void, gen_ptr_004f03ac));
}
