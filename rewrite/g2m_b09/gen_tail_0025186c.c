/* GT PSP EBOOT 0x0025186c - true tail call to 0x00251774. */
#include "g2m_b09.h"

u32 gen_tail_0025186c(void)
{
    return gen_tailcallee_0025186c_00251774(GT_LOAD_P(void, gen_ptr_004f2de8));
}
