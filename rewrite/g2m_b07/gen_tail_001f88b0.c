/* GT PSP EBOOT 0x001f88b0 - true tail call to 0x001f87d0. */
#include "g2m_b07.h"

u32 gen_tail_001f88b0(void)
{
    return gen_tailcallee_001f88b0_001f87d0(GT_LOAD_P(void, gen_ptr_004f1b5c));
}
