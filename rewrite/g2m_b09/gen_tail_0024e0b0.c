/* GT PSP EBOOT 0x0024e0b0 - true tail call to 0x0024dfd0. */
#include "g2m_b09.h"

u32 gen_tail_0024e0b0(void)
{
    return gen_tailcallee_0024e0b0_0024dfd0(GT_LOAD_P(void, gen_ptr_004f2d78));
}
